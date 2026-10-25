"""thunks.py: calls into the assembly, made from the headers' pragmas.

    thunks.py [-r] out.c out.h header...

Each function the headers declare with a #pragma aux, directly or
through the function type it is declared with (#pragma aux (Arg_X)
Func_X), gets in out.c a C function asm_NAME of its prototype, which
calls NAME in the DOS build's image as Watcom called it: each argument in
the register the pragma's parm names, those past them pushed on the
stack, the last first, and popped after by the caller when the pragma
says caller, by the routine otherwise. asm_NAME returns what the value
register holds (EAX by default), the 387 given fpucw before and saved in
fpusaved after (asmoracle.c), and fails the test when the call changed
a register the convention keeps: every one but those of modify, the
value's and, unless modify says exact, the parameters'. Each pointer to
a function declared through such a type (extern Func_X *NAME) gets
asmp_NAME, which calls through the image's pointer of that name as it
holds it at the call. out.h declares them. Interrupt and far routines,
which no call from C reaches, are left out, and named in a comment. The
headers are read as the DOS build with FIXES=1 reads them, whose
program the oracle runs: _WIN32, __cplusplus, 0 and LBA2BUILD == 970625
false, __WATCOMC__, FIXES and any other test true.

With -r the functions are a replay's, built without the image: each
returns 0 and does nothing.
"""
import os
import re
import sys

REGS = ["eax", "ebx", "ecx", "edx", "esi", "edi", "ebp"]
WATCALL = [["eax"], ["edx"], ["ebx"], ["ecx"]]
INTS = {"S32", "U32", "S16", "U16", "S8", "U8", "int", "long", "char", "short", "unsigned",
        "signed", "unsigned int", "unsigned long", "signed long", "unsigned char",
        "signed char", "unsigned short", "signed short", "LONG", "ULONG", "WORD", "UWORD",
        "BYTE", "UBYTE", "HQR_HANDLE"}


def fail(msg):
    sys.stderr.write("thunks.py: %s\n" % msg)
    sys.exit(1)


def strip(text):
    """The text with its comments blanked and its continued lines joined."""
    text = text.replace("\\\r\n", " ").replace("\\\n", " ")
    out = []
    i, n = 0, len(text)
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            out.append(" ")
            i = n if j < 0 else j + 2
        elif text[i] == '"':
            j = i + 1
            while j < n and text[j] != '"':
                j += 2 if text[j] == "\\" else 1
            out.append(text[i:j+1])
            i = j + 1
        else:
            out.append(text[i])
            i += 1
    return "".join(out)


def falsetest(line):
    """Whether a conditional's test is false in the DOS build."""
    m = re.match(r"#\s*(ifdef|ifndef|if)\s+(.*)", line)
    kind, test = m.group(1), m.group(2).strip()
    if kind == "ifdef":
        return test in ("_WIN32", "__cplusplus")
    if kind == "ifndef":
        return test in ("__WATCOMC__", "FIXES")
    if re.match(r"0\s*$", test) or re.search(r"LBA2BUILD\s*==\s*970625", test):
        return True
    if re.match(r"defined\s*\(?\s*_WIN32\s*\)?\s*$", test):
        return True
    return False


def active(text):
    """The lines the DOS build reads, the directives but #pragma dropped."""
    out = []
    stack = []      # [taking, taken] of each open conditional
    for line in text.split("\n"):
        s = line.strip()
        if re.match(r"#\s*(ifdef|ifndef|if)\b", s):
            take = all(t for t, _ in stack) and not falsetest(s)
            stack.append([take, take])
            continue
        if re.match(r"#\s*elif\b", s):
            if stack:
                stack[-1][0] = not stack[-1][1]
                stack[-1][1] = stack[-1][1] or stack[-1][0]
            continue
        if re.match(r"#\s*else\b", s):
            if stack:
                stack[-1][0] = not stack[-1][1]
            continue
        if re.match(r"#\s*endif\b", s):
            if stack:
                stack.pop()
            continue
        if not all(t for t, _ in stack):
            continue
        if s.startswith("#") and not re.match(r"#\s*pragma\b", s):
            continue
        out.append(line)
    return "\n".join(out)


def regs(group):
    return [r for r in group.split() if r]


def pragma(rest):
    """A pragma aux's base, name and attributes, its code among them."""
    m = re.match(r"\s*(?:\(\s*(\w+)\s*\)\s*)?(\w+)\s*(.*)$", rest)
    if not m:
        return None
    base, name, attrs = m.group(1), m.group(2), m.group(3)
    a = {}
    m = re.match(r"=\s*((?:\"[^\"]*\"\s*)*)(.*)$", attrs)
    if m:
        a["code"] = re.findall(r"\"([^\"]*)\"", m.group(1))
        attrs = m.group(2)
    m = re.search(r"\bparm\b\s*((?:caller|routine)\b)?\s*((?:\[[^\]]*\]\s*)*)", attrs)
    if m:
        a["parm"] = [regs(g) for g in re.findall(r"\[([^\]]*)\]", m.group(2))]
        if m.group(1):
            a["pops"] = m.group(1)
    m = re.search(r"\bmodify\b\s*(exact\b)?\s*\[([^\]]*)\]", attrs)
    if m:
        a["modify"] = regs(m.group(2))
        a["exact"] = bool(m.group(1))
    m = re.search(r"\bvalue\b\s*\[([^\]]*)\]", attrs)
    if m:
        a["value"] = regs(m.group(1))
    return base, name, a


def inline(name, code):
    """
    The lines of GNU as, in Intel's syntax, of a routine inl_NAME made of a
    pragma's code and a ret, its labels its own, or None for code that
    calls, traps or reads the clock, which the oracle cannot run.
    """
    lines = []
    labels = []
    for s in code:
        s = s.strip()
        m = re.match(r"(\w+):\s*(.*)$", s)
        if m:
            labels.append(m.group(1))
            lines.append((m.group(1), m.group(2)))
        elif s:
            lines.append((None, s))
    out = []
    for label, ins in lines:
        if re.match(r"(?:int|call|rdtsc|in|out|cli|sti)\b|\.", ins):
            return None
        ins = re.sub(r"\b([0-9][0-9a-fA-F]*)[hH]\b", r"0x\1", ins)
        for l in labels:
            ins = re.sub(r"\b%s\b" % l, ".Linl_%s_%s" % (name, l), ins)
        if label is not None:
            out.append(".Linl_%s_%s:" % (name, label))
        if ins:
            out.append("\t" + re.sub(r"\s+", " ", ins))
    return ["inl_%s:" % name] + out + ["\tret"]


def params(text):
    """A parameter list's types: [] for (void) or ()."""
    text = text.strip()
    if text in ("", "void"):
        return []
    out = []
    depth, cur = 0, ""
    for c in text:
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
            continue
        depth += c in "(["
        depth -= c in ")]"
        cur += c
    out.append(cur)
    types = []
    for p in out:
        p = re.sub(r"\s+", " ", p.strip())
        p = re.sub(r"\[\s*\w*\s*\]$", "*", p)
        m = re.match(r"(.*?[\s*])(\w+)$", p)
        t = m.group(1).strip() if m and m.group(1).strip() not in ("", "unsigned", "signed") else p
        types.append(t)
    return types


def ctype(t, what):
    """The thunk's type for a declared type."""
    t = re.sub(r"\b(const|volatile|register)\b", "", t).strip()
    if "*" in t:
        return "const void*"
    t = re.sub(r"\s+", " ", t)
    if t == "void":
        return "void"
    if t in INTS:
        return t
    fail("%s: no thunk type for %r" % (what, t))


def main(args):
    replay = args[:1] == ["-r"]
    if replay:
        args = args[1:]
    if len(args) < 3:
        fail("usage: thunks.py [-r] out.c out.h header...")
    outc, outh, headers = args[0], args[1], args[2:]
    pragmas = {}        # name: (base, attrs)
    protos = {}         # name: (ret, [types])
    ftypes = {}         # Func_X: (ret, [types])
    viatype = {}        # name: Func_X, functions declared through a type
    pointers = {}       # name: Func_X, pointers of that type
    for h in headers:
        text = active(strip(open(h, encoding="utf-8", errors="replace").read()))
        for line in text.split("\n"):
            m = re.match(r"\s*#\s*pragma\s+aux\b(.*)$", line)
            if m:
                p = pragma(m.group(1))
                if p:
                    base, name, a = p
                    old = pragmas.get(name, (None, {}))
                    merged = dict(old[1])
                    merged.update(a)
                    pragmas[name] = (base or old[0], merged)
        body = re.sub(r"^\s*#.*$", "", text, flags=re.M)
        for st in body.split(";"):
            st = re.sub(r"\s+", " ", st).strip()
            st = re.sub(r"^.*[{}]\s*", "", st)
            m = re.match(r"typedef ([\w\s*]+?) ?\( ?(\w+) ?\) ?\((.*)\)$", st)
            if not m:
                m = re.match(r"typedef ([\w\s*]+?) ?(\w+) ?\((.*)\)$", st)
            if m:
                ftypes[m.group(2)] = (m.group(1).strip(), params(m.group(3)))
                continue
            m = re.match(r"(?:extern )?(\w+) (\*)? ?(\w+)$", st)
            if m and m.group(1).startswith("Func_"):
                (pointers if m.group(2) else viatype)[m.group(3)] = m.group(1)
                continue
            m = re.match(r"(?:extern |static )?([\w\s*]+?) ?(\w+) ?\((.*)\)$", st)
            if m and not re.match(r"(?:extern )?typedef\b", st) and "(*" not in st:
                ret = m.group(1).strip()
                if ret and ret not in ("return", "else", "if", "while", "for", "switch", "sizeof"):
                    protos[m.group(2)] = (ret, params(m.group(3)))

    def attrs(name, seen=()):
        if name not in pragmas or name in seen:
            return {}
        base, a = pragmas[name]
        out = dict(attrs(base, seen + (name,))) if base else {}
        out.update(a)
        return out

    def convention(name):
        a = {}
        if name in viatype:
            a.update(attrs(viatype[name]))
        a.update(attrs(name))
        return a

    funcs = []
    for name in sorted(set(protos) | set(viatype)):
        if name not in pragmas and name not in viatype:
            continue
        if name in viatype:
            if viatype[name] not in ftypes:
                continue
            ret, types = ftypes[viatype[name]]
        else:
            ret, types = protos[name]
        funcs.append((name, "asm_", ret, types, convention(name)))
    for name in sorted(pointers):
        if pointers[name] not in ftypes:
            continue
        ret, types = ftypes[pointers[name]]
        a = dict(attrs(pointers[name]))
        funcs.append((name, "asmp_", ret, types, a))

    c = ['/* made by tools/oracle/thunks.py from the headers: do not edit */',
         '#include <stddef.h>', '#include <stdint.h>', '#include <system/adeline.h>',
         '#include "abi.h"', '#include "asmoracle.h"', '#include "thunks.h"', '']
    h = ['/* made by tools/oracle/thunks.py from the headers: do not edit */', '']
    skipped = []
    trapped = []
    for name, prefix, ret, types, a in funcs:
        what = "%s%s" % (prefix, name)
        if re.search(r"\b(__interrupt|__far|far|_loadds)\b", " ".join([ret] + types)):
            skipped.append(name)
            continue
        code = None
        if "code" in a:
            code = inline(name, a["code"])
            if code is None:
                trapped.append(name)
                continue
        rt = ctype(ret, what)
        ts = [ctype(t, what) for t in types]
        parm = a.get("parm")
        if parm is None:
            parm = WATCALL
        inregs = [g for g in parm if g][:len(ts)]
        nstack = len(ts) - len(inregs)
        callerpops = a.get("pops") == "caller"
        value = a.get("value") or (["eax"] if rt != "void" else [])
        modified = set(a.get("modify", [])) | set(value)
        if not a.get("exact"):
            for g in inregs:
                modified |= set(g)
        kept = [r for r in REGS if r not in modified]
        decl = "%s\n%s(%s)" % (rt, what, ", ".join("%s a%d" % (t, i) for i, t in enumerate(ts)) or "void")
        h.append("%s\t%s(%s);" % (rt, what, ", ".join(ts) or "void"))
        if code is not None and not replay:
            c.append("void\tinl_%s(void);" % name)
            c.append("")
            c.append("__asm__(")
            c.append('\t".intel_syntax noprefix\\n"')
            c.append('\t".text\\n"')
            for l in code:
                c.append('\t"%s\\n"' % l.replace("\t", "\\t"))
            c.append('\t".att_syntax prefix\\n"')
            c.append(");")
            c.append("")
        c.append(decl)
        c.append("{")
        if replay:
            for i in range(len(ts)):
                c.append("\t(void)a%d;" % i)
            if rt != "void":
                c.append("\treturn (%s)0;" % rt)
            c.append("}")
            c.append("")
            continue
        if prefix == "asm_":
            c.append("\tstatic uintptr_t fn;")
        else:
            c.append("\tuintptr_t fn;")
        c.append("\tRegs r, in;")
        if nstack:
            c.append("\tuint32_t s[%d];" % nstack)
        c.append("")
        if code is not None:
            c.append("\tfn = (uintptr_t)inl_%s;" % name)
        elif prefix == "asm_":
            c.append("\tif (fn == 0)")
            c.append('\t\tfn = sym("%s");' % name)
        else:
            c.append('\tfn = *(uint32_t*)(uintptr_t)sym("%s");' % name)
        c.append("\tregsinit(&r);")
        for i, t in enumerate(ts):
            v = "(uint32_t)(uintptr_t)a%d" % i if "*" in t else "(uint32_t)a%d" % i
            if i < len(inregs):
                for reg in inregs[i]:
                    c.append("\tr.%s = %s;" % (reg, v))
            else:
                c.append("\ts[%d] = %s;" % (i - len(inregs), v))
        c.append("\tin = r;")
        c.append("\tfpuenter();")
        if nstack:
            c.append("\tregcalls(fn, &r, %d, s);" % nstack)
            c.append("\tif (regesp1 != regesp0 + %d)" % (0 if callerpops else 4*nstack))
            c.append('\t\tfail("%s: ESP %%+d", (int)(regesp1 - regesp0));' % what)
        else:
            c.append("\tregcall(fn, &r);")
        c.append("\tfpuleave();")
        mask = "|".join("R" + r.upper() for r in kept) or "0"
        c.append('\tregsame("%s", &r, &in, %s);' % (what, mask))
        if rt != "void":
            v = "r.%s" % value[0]
            if "*" in rt:
                c.append("\treturn (%s)(uintptr_t)%s;" % (rt, v))
            else:
                c.append("\treturn (%s)%s;" % (rt, v))
        c.append("}")
        c.append("")
    if skipped:
        c.append("/* interrupt and far routines, which no call from C reaches: %s */" % ", ".join(skipped))
        c.append("")
    if trapped:
        c.append("/* inline code that calls, traps or reads the clock: %s */" % ", ".join(trapped))
        c.append("")
    for path, text in ((outc, "\n".join(c)), (outh, "\n".join(h) + "\n")):
        with open(path + ".tmp", "w") as f:
            f.write(text)
        os.replace(path + ".tmp", path)


if __name__ == "__main__":
    main(sys.argv[1:])
