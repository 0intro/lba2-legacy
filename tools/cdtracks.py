"""cdtracks.py: a CD image's audio tracks as WAV files, as the port plays them.

    cdtracks.py image.cue dir [track[=as]...]

Writes each audio track of the cue sheet, or those listed, into dir as
trackNN.wav (NN its number, or the one given after =): 16-bit stereo at
44100 Hz, from the track's INDEX 01 to the next track's INDEX 01, or to
the image's end, which is the extent a CD's table of contents gives a
track and LBA's CD driver played. The sheet may name one BINARY file for
the whole disc or one per track (as Redump's do). The samples are raw
CD audio, 2352 bytes a frame, little-endian. Prints each file written
and its length in frames.

The PC CD's music is tracks 2 to 10. The PlayStation's disc carries the
same tunes as its tracks 2 to 9 and 27:

    cdtracks.py "Little Big Adventure (Europe) (En,Fr,De,Es,It).cue" \\
        ../tmp/pc 2 3 4 5 6 7 8 9 27=10
"""
import os
import re
import struct
import sys

FRAME = 2352


def fail(msg):
    sys.stderr.write("cdtracks.py: %s\n" % msg)
    sys.exit(1)


def msf(s):
    m, sec, f = (int(x) for x in s.split(":"))
    return (m * 60 + sec) * 75 + f


def parse(cue):
    """The sheet's tracks: (number, audio, file, INDEX 01 in frames of that file)."""
    base = os.path.dirname(cue)
    tracks = []
    path = None
    for line in open(cue, encoding="latin-1"):
        w = line.strip()
        m = re.match(r'FILE\s+"(.*)"\s+(\S+)$', w) or re.match(r'FILE\s+(\S+)\s+(\S+)$', w)
        if m:
            if m.group(2) != "BINARY":
                fail("%s: only BINARY files" % m.group(1))
            path = os.path.join(base, m.group(1))
            continue
        m = re.match(r"TRACK\s+(\d+)\s+(\S+)$", w)
        if m:
            if path is None:
                fail("a TRACK before any FILE")
            tracks.append([int(m.group(1)), m.group(2) == "AUDIO", path, None])
            continue
        m = re.match(r"INDEX\s+01\s+(\d+:\d+:\d+)$", w)
        if m and tracks:
            tracks[-1][3] = msf(m.group(1))
    for t in tracks:
        if t[3] is None:
            fail("track %d has no INDEX 01" % t[0])
    return tracks


def extent(tracks, i):
    """The pieces of track i: (file, first frame, frames) up to the next INDEX 01."""
    num, audio, path, start = tracks[i]
    frames = os.path.getsize(path) // FRAME
    if i + 1 < len(tracks) and tracks[i + 1][2] == path:
        return [(path, start, tracks[i + 1][3] - start)]
    pieces = [(path, start, frames - start)]
    if i + 1 < len(tracks):
        nxt = tracks[i + 1]
        pieces.append((nxt[2], 0, nxt[3]))
    return pieces


def write(pieces, out):
    n = sum(p[2] for p in pieces)
    with open(out, "wb") as w:
        w.write(b"RIFF" + struct.pack("<I", 36 + n * FRAME) + b"WAVE")
        w.write(b"fmt " + struct.pack("<IHHIIHH", 16, 1, 2, 44100, 44100 * 4, 4, 16))
        w.write(b"data" + struct.pack("<I", n * FRAME))
        for path, first, count in pieces:
            with open(path, "rb") as f:
                f.seek(first * FRAME)
                left = count * FRAME
                while left > 0:
                    b = f.read(min(left, 1 << 20))
                    if not b:
                        fail("%s: short" % path)
                    w.write(b)
                    left -= len(b)
    return n


def main(args):
    if len(args) < 2:
        fail("usage: cdtracks.py image.cue dir [track[=as]...]")
    tracks = parse(args[0])
    want = {}
    for a in args[2:]:
        m = re.match(r"(\d+)(?:=(\d+))?$", a)
        if not m:
            fail("bad track %s" % a)
        want[int(m.group(1))] = int(m.group(2) or m.group(1))
    for i, t in enumerate(tracks):
        if not t[1] or (want and t[0] not in want):
            continue
        out = os.path.join(args[1], "track%02d.wav" % want.get(t[0], t[0]))
        n = write(extent(tracks, i), out)
        print("%s\t%d frames" % (out, n))
        want.pop(t[0], None)
    for t in want:
        fail("no audio track %d" % t)


if __name__ == "__main__":
    main(sys.argv[1:])
