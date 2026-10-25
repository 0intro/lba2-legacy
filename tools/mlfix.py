"""mlfix.py: write the segment-base fixups of ML 6.11d's objects as ML 6.11
writes them, for wlink 10.6.

    mlfix.py file.obj...

ML 6.11d, which assembled both 1997 builds, writes a fixup whose value
is a segment base (a selector load, the selector half of a 48-bit
pointer in CodeView symbols) with its frame given by a segment and its
target index 0, an index no record defines. wlink 10.6 resolves that
target through the index regardless: the DOS-hosted wlink of 1997 read
memory that DOS/4GW left readable and linked LBA2.DOS's selector to the
frame's segment, while wlink under Wine, or in DOSBox, faults. ML 6.11
writes the same fixup with its frame given by its target and its target
the segment, which wlink links to the bytes the CD holds.

Each file is rewritten in place, its records' checksums made anew. A file
without such fixups keeps its bytes.
"""
import os
import struct
import sys

FIXUPP = (0x9C, 0x9D)


def index(b, i):
    """An OMF index at b[i]: (value, the offset after it)."""
    if b[i] & 0x80:
        return (b[i] & 0x7F) << 8 | b[i+1], i + 2
    return b[i], i + 1


def putindex(v):
    if v >= 0x80:
        return bytes((0x80 | v >> 8, v & 0xFF))
    return bytes((v,))


def fixupp(body, big):
    """The body of a FIXUPP record with each fixup whose frame is a
    segment and whose target is index 0 rewritten: (body, count)."""
    out = bytearray()
    n = 0
    i = 0
    while i < len(body):
        c = body[i]
        if not c & 0x80:
            # a THREAD subrecord: its datum, if any, follows
            start = i
            method = (c >> 2) & 7
            i += 1
            if c & 0x40 == 0:
                method &= 3
            if method < 3:
                _, i = index(body, i)
            elif method == 3:
                i += 2
            out += body[start:i]
            continue
        start = i
        i += 2
        fd = body[i]
        i += 1
        explicitframe = not fd & 0x80
        frame = (fd >> 4) & 7
        fdat = None
        if explicitframe and frame < 3:
            fdat, i = index(body, i)
        elif explicitframe and frame == 3:
            i += 2
        explicittarget = not fd & 0x08
        tdat = None
        if explicittarget:
            if fd & 3 < 3:
                tdat, i = index(body, i)
            else:
                i += 2
        disp = b""
        if not fd & 0x04:
            disp = body[i:i + (4 if big else 2)]
            i += len(disp)
        if explicitframe and frame == 0 and explicittarget and fd & 3 == 0 and tdat == 0:
            out += body[start:start+2]
            out.append(0x50 | (fd & 0x04))
            out += putindex(fdat)
            out += disp
            n += 1
        else:
            out += body[start:i]
    return bytes(out), n


def fix(path):
    """Rewrite the file's fixups: the count rewritten."""
    b = open(path, "rb").read()
    out = bytearray()
    total = 0
    i = 0
    while i < len(b):
        typ = b[i]
        size, = struct.unpack_from("<H", b, i + 1)
        body = b[i+3:i+3+size-1]
        if typ in FIXUPP:
            body, n = fixupp(body, typ == 0x9D)
            total += n
        rec = bytes((typ,)) + struct.pack("<H", len(body) + 1) + body
        out += rec + bytes(((-sum(rec)) & 0xFF,))
        i += 3 + size
    if total:
        with open(path + ".tmp", "wb") as f:
            f.write(out)
        os.replace(path + ".tmp", path)
    return total


def main(args):
    if not args:
        sys.stderr.write("usage: mlfix.py file.obj...\n")
        sys.exit(2)
    for path in args:
        try:
            fix(path)
        except (OSError, IndexError, struct.error) as e:
            sys.stderr.write("mlfix.py: %s: %s\n" % (path, e))
            sys.exit(1)


if __name__ == "__main__":
    main(sys.argv[1:])
