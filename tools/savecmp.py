"""savecmp.py: the games two saves of LBA2 hold, compared.

    python3 -I tools/savecmp.py a b

Compares the saves' scene and name, then the fields SaveContexte
(sources/savegame.c) writes up to the scene's checksum, but
savetimerrefhr, the game's clock at the save. Two runs of one course in
DOSBox save the same game, and their pictures, clocks and the scene's
actors after the checksum follow the frames each ran. Prints each part
that differs, a line each, and exits 1 when one does.
"""
import struct
import sys

VERSION = 36  # NUM_VERSION
PACKED = 0x80  # SAVE_COMPRESS
PICTURE = 160 * 120
CLOCK = 'savetimerrefhr'

# SaveContexte's fields up to the checksum, and their sizes
FIELDS = (
    ('ListVarGame', 2 * 256),
    ('ListVarCube', 80),
    ('Comportement', 1),
    ('money', 4),
    ('MagicLevel', 1),
    ('MagicPoint', 1),
    ('NbLittleKeys', 1),
    ('NbCloverBox', 2),
    ('SceneStartX', 4),
    ('SceneStartY', 4),
    ('SceneStartZ', 4),
    ('StartXCube', 4),
    ('StartYCube', 4),
    ('StartZCube', 4),
    ('Weapon', 1),
    ('savetimerrefhr', 4),
    ('NumObjFollow', 1),
    ('SaveComportementHero', 1),
    ('SaveBodyHero', 1),
    ('FlagHolo', 50 + 255),  # MAX_OBJECTIF+MAX_CUBE
    ('TabInv', 40 * (4 + 4 + 2)),  # MAX_INVENTORY: PtMagie, FlagInv, IdObj3D
    ('Checksum', 4),
)
CONTEXT = sum(size for _, size in FIELDS)


def fail(msg):
    sys.stderr.write('savecmp.py: %s\n' % msg)
    sys.exit(2)


def expand(src, size):
    """src expanded to size as LoadGame expands a packed save
    (lib386/system/lz.c's ExpandLZ, the shortest copy 2 bytes), or None
    for a stream that runs out or reaches before its start."""
    d = bytearray()
    s = 0
    while len(d) < size:
        if s >= len(src):
            return None
        flags = src[s]
        s += 1
        for bit in range(8):
            if len(d) >= size:
                break
            if flags & 1 << bit:
                if s >= len(src):
                    return None
                d.append(src[s])
                s += 1
                continue
            if s + 2 > len(src):
                return None
            w = src[s] | src[s + 1] << 8
            s += 2
            back = (w >> 4) + 1
            if back > len(d):
                return None
            for _ in range((w & 15) + 2):
                d.append(d[-back])
    return bytes(d[:size])


def game(path):
    """The parts of the game the save at path holds, by name."""
    try:
        d = open(path, 'rb').read()
    except OSError as e:
        fail('%s: %s' % (path, e.strerror))
    if len(d) < 6 or (d[0] & ~PACKED) != VERSION:
        fail('%s: not a save of version %d' % (path, VERSION))
    end = d.find(b'\0', 5)
    if end < 0:
        fail('%s: no name' % path)
    body = d[end + 1:]
    if d[0] & PACKED:
        if len(body) < 4:
            fail('%s: cut short' % path)
        size, = struct.unpack_from('<i', body)
        body = expand(body[4:], size) if size > 0 else None
        if body is None:
            fail('%s: damaged' % path)
    if len(body) < PICTURE + CONTEXT:
        fail('%s: cut short' % path)
    parts = [('scene', d[1:5]), ('name', d[5:end])]
    at = PICTURE
    for field, size in FIELDS:
        if field != CLOCK:
            parts.append((field, body[at:at + size]))
        at += size
    return parts


def main():
    if len(sys.argv) != 3:
        sys.stderr.write('usage: savecmp.py a b\n')
        sys.exit(2)
    differ = False
    for (field, x), (_, y) in zip(game(sys.argv[1]), game(sys.argv[2])):
        if x != y:
            print('%s: %s, %s' % (field, x.hex(), y.hex()))
            differ = True
    sys.exit(1 if differ else 0)


if __name__ == '__main__':
    main()
