"""scenesave.py: a save of LBA2 that starts a scene from its own start.

    python3 -I tools/scenesave.py save scene out

Writes into out the game of save (a save SaveGame wrote, of version 36,
packed or not) in scene number scene, from 0 to 254: the version byte
36, unpacked, NumCube set to scene, the save's name and picture, its
context up to the scene's checksum with SceneStartX at -1 and the
scene's variables at 0, as ChangeCube leaves them, then ValidePos and
LastValidePos at 1.

LoadContexte, finding SceneStartX at -1, puts the hero at the start of
the scene LoadScene has just read (CubeStartX, CubeStartY, CubeStartZ),
reads nothing past the checksum and returns TRUE, so that ChangeCube
loads every object's body and starts each from the scene's own data
(LoadFile3dObjects). The game's variables, the hero's behaviour, money,
magic, clovers and weapon, the holomap and the inventory are the save's.
LoadGame then reads ValidePos, whose 1 keeps it from reading the buffer
of a valid position, and LastValidePos, and ChangeCube sets both to
FALSE.

The game loads a save named as its first parameter (perso.c's main),
looked for in its directory, then in SAVE: LBA2 SCENE.LBA plays the
scene without the menu.
"""
import struct
import sys

VERSION = 36  # NUM_VERSION
PACKED = 0x80  # SAVE_COMPRESS
NCUBES = 255  # MAX_CUBE
PICTURE = 160 * 120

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
AT = {}
SIZE = {}
CONTEXT = 0
for name, size in FIELDS:
    AT[name], SIZE[name] = CONTEXT, size
    CONTEXT += size


def fail(msg):
    sys.stderr.write('scenesave.py: %s\n' % msg)
    sys.exit(1)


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


def read(path):
    """The save's name and its body, the picture and the context, unpacked."""
    try:
        d = open(path, 'rb').read()
    except OSError as e:
        fail('%s: %s' % (path, e.strerror))
    if len(d) < 6 or (d[0] & ~PACKED) != VERSION:
        fail('%s: not a save of version %d' % (path, VERSION))
    end = d.find(b'\0', 5)
    if end < 0:
        fail('%s: no name' % path)
    name = d[5:end]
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
    return name, body


def main():
    if len(sys.argv) != 4:
        sys.stderr.write('usage: scenesave.py save scene out\n')
        sys.exit(2)
    save, scene, out = sys.argv[1:]
    if not scene.isdigit() or int(scene) >= NCUBES:
        fail('scene %s: not a number from 0 to %d' % (scene, NCUBES - 1))
    name, body = read(save)
    ctx = bytearray(body[PICTURE:PICTURE + CONTEXT])
    ctx[AT['ListVarCube']:AT['ListVarCube'] + SIZE['ListVarCube']] = bytes(SIZE['ListVarCube'])
    struct.pack_into('<i', ctx, AT['SceneStartX'], -1)
    d = (bytes((VERSION,)) + struct.pack('<i', int(scene)) + name + b'\0'
         + body[:PICTURE] + ctx + struct.pack('<ii', 1, 1))
    try:
        with open(out, 'wb') as f:
            f.write(d)
    except OSError as e:
        fail('%s: %s' % (out, e.strerror))


main()
