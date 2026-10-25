"""encoding.py: the tree's text encoding, checked, proved and mended.

    encoding.py check [file...]
    encoding.py prove rev
    encoding.py escape file...

Adeline wrote the sources in code page 437, which 2.21's release turned
into UTF-8 (5f14b3b), and in which the 1997 executables hold their
strings. The tree keeps its text in UTF-8, and each string or character
literal holding a character outside ASCII as its code page 437 bytes:
octal escapes in C and C++ ("Fran\\207ais", '\\332'), byte values in
assembly (087h), so that a build gives the bytes the executables hold.

check reads each file named, or every file of the tree (git ls-files),
and prints a line for each fault: a text that is not UTF-8, a byte order
mark, a sequence of a double conversion (UTF-8 read again as code page
437 or 1252), and a character outside ASCII in a literal. The binaries
(the extensions of BINARY) are passed by. It is silent and exits 0 when
the tree is clean.

prove holds rev's tree to the release's first import, f1e29ad, and to
080c6ac, which added SOURCES/3DEXT and imported the other files again.
Each binary must be f1e29ad's bytes. Each text file must be its original
read as code page 437, or as UTF-16 where f1e29ad's starts with its byte
order mark (ROT2DM.ASM, each byte from 0x80 up written as the character
0x280 above it, which 080c6ac imported as a ?), or as UTF-8 where 080c6ac
added it so, with
LF line ends and its literals escaped as above: 080c6ac's text where it
has the file, f1e29ad's otherwise. 2.21's own files (OWN) and the files
of neither commit are held to check alone. It reads the tree of rev,
step 1's or step 2's, its names matched whatever their case, whatever
the checkout, and prints a line for each file apart, then a count.

escape rewrites each file named with its literals escaped as above.
"""
import os
import re
import subprocess
import sys

BINARY = (".exe", ".res", ".ico", ".bmp", ".gif", ".pal", ".mid", ".xmi")
KEPT = ()
CSRC = (".c", ".cpp", ".h")
ASRC = (".asm", ".inc")
OWN = ("README.md", "LICENSE")
FIRST = "f1e29ad"
AGAIN = "080c6ac"
MOJIBAKE = re.compile("Γ[òôÇ]|Ã[\u0080-ÿ]|"
                      "â[€•\u0080-¿]|Â[ -¿]")
INCLUDE = re.compile(r"#\s*include")
COMMENT = re.compile(r"\s*comment\s+(\S)", re.I)


def fail(msg):
    sys.stderr.write("encoding.py: %s\n" % msg)
    sys.exit(1)


def cp437(ch):
    """ch's byte in code page 437."""
    try:
        return ch.encode("cp437")[0]
    except UnicodeEncodeError:
        fail("%r has no byte in code page 437" % ch)


def cliterals(text):
    """The spans (start, end) of the C and C++ string and character
    literals of text, between their quotes."""
    out = []
    i, n = 0, len(text)
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
        elif text[i] == "#" and INCLUDE.match(text, i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        elif text[i] in "\"'":
            q = text[i]
            j = i + 1
            while j < n and text[j] != q and text[j] != "\n":
                if text[j] == "\\":
                    j += 1
                j += 1
            out.append((i + 1, min(j, n)))
            i = j + 1
        else:
            i += 1
    return out


def aliterals(text):
    """The spans of the assembly string literals of text, between their
    quotes, comments left out: a line's text after its semicolon, and a
    COMMENT block, from the directive to the line that holds its
    delimiter again."""
    out = []
    pos = 0
    delim = None
    for line in text.split("\n"):
        if delim is not None:
            if delim in line:
                delim = None
            pos += len(line) + 1
            continue
        m = COMMENT.match(line)
        if m:
            if m.group(1) not in line[m.end():]:
                delim = m.group(1)
            pos += len(line) + 1
            continue
        i = 0
        while i < len(line) and line[i] != ";":
            if line[i] in "\"'":
                j = line.find(line[i], i + 1)
                if j < 0:
                    j = len(line)
                out.append((pos + i + 1, pos + j))
                i = j + 1
            else:
                i += 1
        pos += len(line) + 1
    return out


def literals(path, text):
    p = path.lower()
    if p.endswith(CSRC):
        return cliterals(text)
    if p.endswith(ASRC):
        return aliterals(text)
    return []


def cescape(s):
    """s, its characters outside ASCII as octal escapes of their bytes."""
    out = []
    for ch in s:
        if ord(ch) > 127:
            out.append("\\%03o" % cp437(ch))
        else:
            out.append(ch)
    return "".join(out)


def aescape(q, s):
    """The assembly literal s, quoted by q, its runs of characters
    outside ASCII taken out of the quotes as byte values."""
    parts = []
    run = ""
    for ch in s:
        if ord(ch) > 127:
            if run:
                parts.append(q + run + q)
                run = ""
            parts.append("0%02Xh" % cp437(ch))
        else:
            run += ch
    if run:
        parts.append(q + run + q)
    return ", ".join(parts)


def escape(path, text):
    """text with its literals' characters outside ASCII as their bytes."""
    out = []
    last = 0
    for a, z in literals(path, text):
        s = text[a:z]
        if all(ord(c) < 128 for c in s):
            continue
        if path.lower().endswith(CSRC):
            out.append(text[last:a])
            out.append(cescape(s))
            last = z
        else:
            out.append(text[last:a-1])
            out.append(aescape(text[a-1], s))
            last = z + 1
    out.append(text[last:])
    return "".join(out)


def faults(path, b):
    """The encoding faults of a file's bytes, a message each."""
    if path.lower().endswith(BINARY) or path.startswith(KEPT):
        return []
    out = []
    if b.startswith(b"\xef\xbb\xbf"):
        out.append("a byte order mark")
    try:
        text = b.decode("utf-8")
    except UnicodeDecodeError as e:
        return ["not UTF-8 at byte %d" % e.start]
    for m in MOJIBAKE.finditer(text):
        out.append("line %d: a double conversion %r" % (text.count("\n", 0, m.start()) + 1, m.group()))
    for a, z in literals(path, text):
        if any(ord(c) > 127 for c in text[a:z]):
            out.append("line %d: a literal outside ASCII %r" % (text.count("\n", 0, a) + 1, text[a:z][:40]))
    return out


def git(repo, *args):
    r = subprocess.run(["git", "-C", repo] + list(args), capture_output=True)
    if r.returncode != 0:
        fail("git %s: %s" % (" ".join(args), r.stderr.decode().strip()))
    return r.stdout


def tracked(repo):
    return [p for p in git(repo, "ls-files", "-z").decode().split("\0") if p]


class Tree:
    """A commit's files, found whatever the case of their paths."""

    def __init__(self, repo, rev):
        self.repo = repo
        self.rev = rev
        out = git(repo, "ls-tree", "-r", "-z", "--name-only", rev).decode()
        self.names = {p.lower(): p for p in out.split("\0") if p}

    def get(self, path):
        p = self.names.get(path.lower())
        if p is None:
            return None
        return git(self.repo, "show", "%s:%s" % (self.rev, p))


def original(b):
    """A text file's original bytes as text with LF line ends. A UTF-16
    file holds each byte from 0x80 up as the character 0x280 above it
    (0xCD, code page 437's double horizontal line, as U+034D): those are
    read as the code page 437 characters of their bytes."""
    if b.startswith(b"\xff\xfe"):
        text = "".join(bytes([ord(c) - 0x280]).decode("cp437") if 0x300 <= ord(c) < 0x380 else c
                       for c in b[2:].decode("utf-16-le"))
    else:
        try:
            text = b.decode("utf-8")
        except UnicodeDecodeError:
            text = b.decode("cp437")
    return text.replace("\r\n", "\n")


def prove(repo, rev):
    first = Tree(repo, FIRST)
    again = Tree(repo, AGAIN)
    step = Tree(repo, rev)
    files = sorted(step.names.values())
    bad = 0
    for path in files:
        cur = step.get(path)
        f = first.get(path)
        a = again.get(path)
        msgs = []
        if path.lower().endswith(BINARY):
            if cur != (f if f is not None else a):
                msgs.append("not the release's bytes")
        elif (f is None and a is None) or path in OWN:
            msgs = faults(path, cur)
        else:
            orig = a if a is not None else f
            if f is not None and f.startswith(b"\xff\xfe"):
                orig = f
            if cur.decode("utf-8", "replace") != escape(path, original(orig)):
                msgs.append("not the release's text converted once")
            msgs += faults(path, cur)
        for m in msgs:
            print("%s: %s" % (path, m))
        bad += len(msgs) > 0
    print("%d files, %d apart" % (len(files), bad))
    return bad == 0


def main(args):
    usage = "usage: encoding.py check [file...] | prove rev | escape file..."
    if not args:
        fail(usage)
    cmd, rest = args[0], args[1:]
    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    if cmd == "check":
        bad = 0
        for path in rest or tracked(repo):
            full = path if rest else os.path.join(repo, path)
            for m in faults(path, open(full, "rb").read()):
                print("%s: %s" % (path, m))
                bad += 1
        sys.exit(1 if bad else 0)
    if cmd == "prove" and len(rest) == 1:
        sys.exit(0 if prove(repo, rest[0]) else 1)
    if cmd == "escape":
        for path in rest:
            text = open(path, encoding="utf-8", newline="").read()
            new = escape(path, text)
            if new != text:
                with open(path + ".tmp", "w", encoding="utf-8", newline="") as w:
                    w.write(new)
                os.replace(path + ".tmp", path)
        return
    fail(usage)


if __name__ == "__main__":
    main(sys.argv[1:])
