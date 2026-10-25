"""omf.py: read OMF objects and libraries, and find their code in an image.

    omf.py -l file...                    list each module: segments, publics, externals, COMDATs
    omf.py -f image [-m n] [-d] file...  find each module's functions in image
    omf.py -c image [-a va] name file... show the function name beside the image
    omf.py -x name file...               write the module named name as an object
    omf.py -r file...                    list each segment's fixups and their targets

A file is an object (.obj) or a library (.lib) of the Intel OMF that
Watcom C/C++, MASM and wlib write, 16- or 32-bit records alike. Each
module's segments are laid out from their LEDATA and LIDATA records, and
every fixup site is masked: the bytes a linker fills in (an offset, a
segment, a relative displacement to another segment or an external).

With -f, each public of a code segment (class CODE, or a name ending in
TEXT) is a function running to the next public of its segment or the
segment's end, and each code COMDAT a function of its own, their padding
at the end (zeros, nops, int3) left out. Each is searched in the image's
executable segments, its masked bytes matching anything: the image is an
ELF file from le2elf.py or a PE file. A line a function:

    module  public  size  matches

matches being the addresses where the function lies, "-" where it
is absent. Functions shorter than n bytes (8 by default) are passed by, as
they match too often to say anything. With -d, an absent function gets a
fifth column, near:n, the place in the image it comes nearest and the
count of its bytes that differ there: its runs of 8 bytes vote for the
places holding them. -c prints the function named name beside the
image's bytes at that place, or at the address va, 16 a line, a byte
that differs marked with *, a masked one shown as ..

With -x, the module's records are written to standard output as they lie
in the library, a THEADR to its MODEND: an object wlink takes.

With -r, each fixup is a line:

    module  segment  offset  size  abs|rel  target  displacement

the target being a segment of the module (seg:NAME), a group (grp:NAME),
an external (ext:NAME) or a frame number (frame:n).
"""
import os
import struct
import sys

CODE_CLASSES = ("CODE",)
PAD = (0x00, 0x90, 0xCC)


def fail(msg):
    sys.stderr.write("omf.py: %s\n" % msg)
    sys.exit(1)


class Reader:
    """A record's body, read from the front."""

    def __init__(self, b, big):
        self.b = b
        self.o = 0
        self.big = big

    def left(self):
        return len(self.b) - self.o

    def byte(self):
        v = self.b[self.o]
        self.o += 1
        return v

    def word(self):
        v = struct.unpack_from("<H", self.b, self.o)[0]
        self.o += 2
        return v

    def dword(self):
        v = struct.unpack_from("<I", self.b, self.o)[0]
        self.o += 4
        return v

    def off(self):
        return self.dword() if self.big else self.word()

    def index(self):
        v = self.byte()
        if v & 0x80:
            v = ((v & 0x7F) << 8) | self.byte()
        return v

    def name(self):
        n = self.byte()
        s = self.b[self.o:self.o+n].decode("latin-1")
        self.o += n
        return s


class Segment:
    def __init__(self, name, cls, size, align):
        self.name = name
        self.cls = cls
        self.size = size
        self.align = align
        self.data = bytearray(size)
        self.mask = bytearray(size)
        self.fixups = []    # (offset, size, relative, kind, target, displacement)

    def code(self):
        return self.cls.upper() in CODE_CLASSES or self.name.upper().endswith("TEXT")


class Module:
    def __init__(self, name):
        self.name = name
        self.segs = []
        self.groups = []
        self.publics = []
        self.externs = []
        self.comdats = []   # (name, Segment): the code or data of a COMDAT
        self.raw = b""


LOCSIZE = {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2, 9: 4, 11: 6, 13: 4}


def iterated(r, big):
    """An LIDATA block, expanded."""
    count = r.off() if big else r.word()
    blocks = r.word()
    if blocks == 0:
        n = r.byte()
        content = r.b[r.o:r.o+n]
        r.o += n
        return bytes(content) * count
    body = b"".join(iterated(r, big) for _ in range(blocks))
    return body * count


def records(b, start):
    """The records of one module from start: (type, body, end)."""
    o = start
    while o + 3 <= len(b):
        typ = b[o]
        n = struct.unpack_from("<H", b, o + 1)[0]
        body = b[o+3:o+3+n-1]
        end = o + 3 + n
        yield typ, body, o, end
        if typ in (0x8A, 0x8B):
            return
        o = end


def comlength(r):
    """A communal length of a COMDEF record."""
    n = r.byte()
    if n < 0x80:
        return n
    size = {0x81: 2, 0x84: 3, 0x88: 4}[n]
    v = int.from_bytes(r.b[r.o:r.o+size], "little")
    r.o += size
    return v


def module(b, start):
    """Parse the module at start: (Module, offset past its MODEND)."""
    lnames = [None]
    m = None
    last = None
    end = start
    targets = [None] * 4    # the target threads: (method, index)
    for typ, body, o, end in records(b, start):
        big = typ & 1
        r = Reader(body, big)
        if typ in (0x80, 0x82):
            # MASM writes one more for each file it includes
            if m is None:
                m = Module(r.name())
        elif m is None:
            fail("a record %#x before THEADR at %#x" % (typ, o))
        elif typ in (0x96, 0xCA):
            while r.left() > 0:
                lnames.append(r.name())
        elif typ in (0x98, 0x99):
            acbp = r.byte()
            if (acbp >> 5) == 0:
                r.word()
                r.byte()
            size = r.off()
            if acbp & 2:
                size = 1 << (32 if big else 16)
            name = lnames[r.index()]
            cls = lnames[r.index()]
            m.segs.append(Segment(name, cls, size, acbp >> 5))
        elif typ == 0x9A:
            m.groups.append(lnames[r.index()])
        elif typ in (0x8C, 0xB4, 0xB5, 0xBC):
            while r.left() > 0:
                if typ == 0xBC:
                    m.externs.append(lnames[r.index()])
                else:
                    m.externs.append(r.name())
                r.index()
        elif typ in (0xB0, 0xB8):
            while r.left() > 0:
                m.externs.append(r.name())
                r.index()
                kind = r.byte()
                comlength(r)
                if kind == 0x61:
                    comlength(r)
        elif typ in (0x90, 0x91, 0xB6, 0xB7):
            r.index()
            seg = r.index()
            if seg == 0:
                r.word()
            while r.left() > 0:
                name = r.name()
                off = r.off()
                r.index()
                m.publics.append((name, seg, off, typ in (0xB6, 0xB7)))
        elif typ in (0xA0, 0xA1):
            seg = m.segs[r.index() - 1]
            off = r.off()
            data = body[r.o:]
            seg.data[off:off+len(data)] = data
            last = (seg, off)
        elif typ in (0xA2, 0xA3):
            seg = m.segs[r.index() - 1]
            off = r.off()
            data = b""
            while r.left() > 0:
                data += iterated(r, big)
            seg.data[off:off+len(data)] = data
            last = (seg, off)
        elif typ in (0x9C, 0x9D):
            while r.left() > 0:
                h = r.byte()
                if not h & 0x80:
                    method = (h >> 2) & 7
                    index = None
                    if (h & 0x40) == 0 or method < 3:
                        index = r.index()
                    if (h & 0x40) == 0:
                        targets[h & 3] = (method & 3, index)
                    continue
                lo = r.byte()
                loc = (h >> 2) & 0xF
                where = ((h & 3) << 8) | lo
                fix = r.byte()
                if not fix & 0x80 and ((fix >> 4) & 7) < 3:
                    r.index()
                if fix & 0x08:
                    method, index = targets[fix & 3] or (None, None)
                else:
                    method, index = fix & 3, r.index()
                disp = 0
                if not fix & 0x04:
                    disp = r.off()
                if last is None:
                    continue
                seg, base = last
                size = LOCSIZE.get(loc, 4)
                for k in range(size):
                    if base + where + k < len(seg.mask):
                        seg.mask[base + where + k] = 1
                if method == 0:
                    kind, target = "seg", m.segs[index - 1].name
                elif method == 1:
                    kind, target = "grp", m.groups[index - 1] if index <= len(m.groups) else index
                elif method == 2:
                    kind, target = "ext", m.externs[index - 1]
                else:
                    kind, target = "frame", index
                seg.fixups.append((base + where, size, not h & 0x40, kind, target, disp))
        elif typ in (0xC2, 0xC3):
            # a COMDAT: an inline function or a template, which the
            # linker lays after the module's own contribution
            flags = r.byte()
            attr = r.byte()
            al = r.byte()
            off = r.off()
            r.index()
            if attr & 0xF == 0:
                grp = r.index()
                si = r.index()
                if si == 0:
                    r.word()
                segname = m.segs[si - 1].name if si else ""
                cls = m.segs[si - 1].cls if si else "CODE"
                if al == 0 and si:
                    al = m.segs[si - 1].align
            else:
                segname, cls = ("_TEXT", "CODE") if attr & 0xF in (1, 3) else ("_DATA", "DATA")
                if al == 0:
                    al = 3
            name = lnames[r.index()]
            data = body[r.o:]
            if flags & 1 and m.comdats and m.comdats[-1][0] == name:
                seg = m.comdats[-1][1]
            else:
                seg = Segment(segname, cls, 0, al)
                m.comdats.append((name, seg))
            if off + len(data) > seg.size:
                seg.data.extend(bytes(off + len(data) - seg.size))
                seg.mask.extend(bytes(off + len(data) - seg.size))
                seg.size = off + len(data)
            seg.data[off:off+len(data)] = data
            last = (seg, off)
    m.raw = b[start:end]
    return m, end


def modules(path):
    """Every module of an object or a library."""
    b = open(path, "rb").read()
    out = []
    if b[0] == 0xF0:
        page = struct.unpack_from("<H", b, 1)[0] + 3
        o = page
        while o < len(b) and b[o] != 0xF1:
            m, end = module(b, o)
            out.append(m)
            o = (end + page - 1) // page * page
    else:
        o = 0
        while o < len(b) and b[o] in (0x80, 0x82):
            m, o = module(b, o)
            out.append(m)
    return out


def laid(m):
    """The module's segments as wlink lays them, its own and then its
    COMDATs, the last defined first, with their publics: (segments,
    publics), a COMDAT's public at the start of its segment."""
    segs = list(m.segs)
    pubs = list(m.publics)
    for name, seg in reversed(m.comdats):
        segs.append(seg)
        pubs.append((name, len(segs), 0, False))
    return segs, pubs


def functions(m):
    """The code publics of a module, its code COMDATs among them: (name,
    bytes, mask)."""
    out = []
    for name, seg in m.comdats:
        if seg.code():
            end = seg.size
            while end > 0 and seg.data[end-1] in PAD and not seg.mask[end-1]:
                end -= 1
            out.append((name, bytes(seg.data[:end]), bytes(seg.mask[:end])))
    for i, seg in enumerate(m.segs, 1):
        if not seg.code():
            continue
        pubs = sorted((off, name) for name, s, off, local in m.publics if s == i)
        for k, (off, name) in enumerate(pubs):
            end = pubs[k+1][0] if k + 1 < len(pubs) else seg.size
            while end > off and seg.data[end-1] in PAD and not seg.mask[end-1]:
                end -= 1
            out.append((name, bytes(seg.data[off:end]), bytes(seg.mask[off:end])))
    return out


def image(path):
    """The executable segments of an ELF or PE image: [(va, bytes)]."""
    b = open(path, "rb").read()
    out = []
    if b[:4] == b"\x7fELF":
        phoff = struct.unpack_from("<I", b, 28)[0]
        phsz, phn = struct.unpack_from("<HH", b, 42)
        for i in range(phn):
            typ, off, va, _, fsz, msz, flags, _ = struct.unpack_from("<8I", b, phoff + i*phsz)
            if typ == 1 and flags & 1:
                out.append((va, b[off:off+fsz]))
        return out
    pe = struct.unpack_from("<I", b, 0x3c)[0]
    nsec, = struct.unpack_from("<H", b, pe + 6)
    optsz, = struct.unpack_from("<H", b, pe + 20)
    base, = struct.unpack_from("<I", b, pe + 24 + 28)
    for i in range(nsec):
        name, vsz, va, rsz, rp, _, _, _, _, ch = struct.unpack_from("<8sIIIIIIHHI", b, pe + 24 + optsz + 40*i)
        if ch & 0x20000000 or ch & 0x20:
            out.append((base + va, b[rp:rp+rsz]))
    return out


def find(segs, data, mask):
    """Every address where data lies, its masked bytes matching anything."""
    best = (0, 0)
    run = 0
    for i in range(len(data) + 1):
        if i < len(data) and not mask[i]:
            run += 1
            continue
        if run > best[1] - best[0]:
            best = (i - run, i)
        run = 0
    a, z = best
    if z - a < 4:
        return None
    anchor = data[a:z]
    hits = []
    for va, b in segs:
        o = b.find(anchor)
        while o >= 0:
            s = o - a
            if s >= 0 and s + len(data) <= len(b):
                ok = True
                for k in range(len(data)):
                    if not mask[k] and b[s+k] != data[k]:
                        ok = False
                        break
                if ok:
                    hits.append(va + s)
            o = b.find(anchor, o + 1)
    return hits


def nearest(segs, data, mask):
    """The place where data comes nearest: (va, bytes apart), or None."""
    votes = {}
    for k in range(0, len(data) - 8 + 1, 4):
        if any(mask[k:k+8]):
            continue
        run = data[k:k+8]
        for va, b in segs:
            o = b.find(run)
            while o >= 0:
                start = va + o - k
                votes[start] = votes.get(start, 0) + 1
                o = b.find(run, o + 1)
    if not votes:
        return None
    va = max(votes, key=votes.get)
    return va, len(apart(segs, va, data, mask))


def at(segs, va, n):
    """n bytes of the image from va, or fewer at its end."""
    for base, b in segs:
        if base <= va < base + len(b):
            return b[va-base:va-base+n]
    return b""


def apart(segs, va, data, mask):
    """The offsets where data differs from the image at va."""
    b = at(segs, va, len(data))
    return [k for k in range(len(data)) if not mask[k] and (k >= len(b) or b[k] != data[k])]


def main(args):
    if len(args) >= 2 and args[0] == "-l":
        for path in args[1:]:
            for m in modules(path):
                print("module %s" % m.name)
                for i, s in enumerate(m.segs, 1):
                    print("  seg %d %s %s %#x align %d" % (i, s.name, s.cls, s.size, s.align))
                for name, seg, off, local in m.publics:
                    print("  pub %s %d:%#x%s" % (name, seg, off, " local" if local else ""))
                for e in m.externs:
                    print("  ext %s" % e)
                for name, seg in m.comdats:
                    print("  comdat %s %s %#x align %d" % (name, seg.name, seg.size, seg.align))
        return
    if len(args) >= 2 and args[0] == "-r":
        for path in args[1:]:
            for m in modules(path):
                for seg in m.segs:
                    for off, size, rel, kind, target, disp in seg.fixups:
                        print("%s\t%s\t%#x\t%d\t%s\t%s:%s\t%#x" % (m.name, seg.name, off, size,
                              "rel" if rel else "abs", kind, target, disp))
        return
    if len(args) >= 3 and args[0] == "-x":
        for path in args[2:]:
            for m in modules(path):
                if m.name.lower() == args[1].lower():
                    sys.stdout.buffer.write(m.raw)
                    return
        fail("%s: no such module" % args[1])
    if len(args) >= 3 and args[0] == "-f":
        img = image(args[1])
        rest = args[2:]
        shortest = 8
        near = False
        while rest and rest[0] in ("-m", "-d"):
            if rest[0] == "-m":
                shortest = int(rest[1])
                rest = rest[2:]
            else:
                near = True
                rest = rest[1:]
        for path in rest:
            for m in modules(path):
                for name, data, mask in functions(m):
                    if len(data) < shortest:
                        continue
                    hits = find(img, data, mask)
                    if hits is None:
                        where = "?"
                    elif not hits:
                        where = "-"
                        n = nearest(img, data, mask) if near else None
                        if n is not None:
                            where += "\t%#x:%d" % n
                    else:
                        where = ",".join("%#x" % h for h in hits)
                    print("%s\t%s\t%d\t%s" % (m.name, name, len(data), where))
        return
    if len(args) >= 4 and args[0] == "-c":
        img = image(args[1])
        rest = args[2:]
        va = None
        if rest[0] == "-a" and len(rest) >= 4:
            va = int(rest[1], 0)
            rest = rest[2:]
        for path in rest[1:]:
            for m in modules(path):
                for name, data, mask in functions(m):
                    if name != rest[0]:
                        continue
                    if va is None:
                        n = nearest(img, data, mask)
                        if n is None:
                            fail("%s: nowhere near" % name)
                        va = n[0]
                    b = at(img, va, len(data))
                    bad = set(apart(img, va, data, mask))
                    print("%s at %#x, %d of %d bytes apart" % (name, va, len(bad), len(data)))
                    for k in range(0, len(data), 16):
                        o = " ".join(".." if mask[i] else "%02x" % data[i] for i in range(k, min(k + 16, len(data))))
                        e = " ".join("%02x%s" % (b[i], "*" if i in bad else " ") if i < len(b) else "--" for i in range(k, min(k + 16, len(data))))
                        print("%#08x  %-47s  %s" % (va + k, o, e))
                    return
        fail("%s: no such function" % rest[0])
    fail("usage: omf.py -l file... | -f image [-m n] [-d] file... | -c image [-a va] name file... | -x name file... | -r file...")


if __name__ == "__main__":
    main(sys.argv[1:])
