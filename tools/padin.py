"""padin.py: a record's keys as the gamepad's buttons that give them.

    python3 -I padin.py [-k] [-m key=button,...] [-a key=button,...] in > out

Reads a record of the port's input (sys/replay.c) and writes it with
keys pressed or let go as a gamepad's buttons pressed or let go at the
same pumps, which the replay hands to keyb.c's PadButton, which gives
the game each button's key through the gamepad's tables. A key is the
DOS game's code in hex, 80 for an extended key (c8 the arrow up), a
button the gamepad's code in decimal, 0 to 30 (sys/sdl.c), and a key
byte E0 goes with the key after it, as the keyboard's handler takes it.

-m maps keys the game reads as keys, in the game's and the menus'
tables: each press of the key, its repeats among them, becomes a press
of its button, and its release one of the button. Where each button
gives the key it stands for, the record and its gamepad's form show the
same screens.

-a maps keys typed in AsciiMode, through the typing's table: the key's
first press becomes a press of its button and its release one of the
button, its repeats and its BIOS's words dropped, the button's own
repeat (every 100 ms after 250) standing for them.

With -k a key in neither map stays as it is, with its BIOS's words,
where the record types with the keyboard. Without it such a key is an
error and every BIOS's word is dropped, the record typing nothing.
"""
import sys


def usage():
    sys.stderr.write("usage: padin.py [-k] [-m key=button,...] [-a key=button,...] in\n")
    sys.exit(2)


def keymap(s):
    m = {}
    for pair in s.split(","):
        key, sep, button = pair.partition("=")
        if not sep:
            usage()
        m[int(key, 16)] = int(button)
    return m


def main():
    args = sys.argv[1:]
    keep = False
    game = {}
    typed = {}
    while len(args) > 1:
        if args[0] == "-k":
            keep = True
            args = args[1:]
        elif args[0] == "-m":
            game = keymap(args[1])
            args = args[2:]
        elif args[0] == "-a":
            typed = keymap(args[1])
            args = args[2:]
        else:
            break
    if len(args) != 1:
        usage()
    name = args[0]
    ext = 0
    held = set()
    dropword = None
    out = []
    for n, line in enumerate(open(name, encoding="ascii"), 1):
        w = line.split()
        if not w or w[0].startswith("#") or w[1] == "e":
            out.append(line)
            continue
        if w[1] == "b":
            if (dropword is not None and dropword == w[0]) or not keep:
                dropword = None
                continue
            out.append(line)
            continue
        dropword = None
        if w[1] != "k":
            sys.exit("padin.py: %s:%d: a line of kind %s" % (name, n, w[1]))
        b = int(w[2], 16)
        if b == 0xE0:
            ext = 0x80
            pending = line
            continue
        key = (b & 0x7F) | ext
        up = b & 0x80
        if key in game:
            out.append("%s p %x\n" % (w[0], game[key] | up))
        elif key in typed:
            if up:
                held.discard(key)
                out.append("%s p %x\n" % (w[0], typed[key] | up))
            else:
                dropword = w[0]
                if key not in held:
                    held.add(key)
                    out.append("%s p %x\n" % (w[0], typed[key]))
        elif keep:
            if ext:
                out.append(pending)
            out.append(line)
        else:
            sys.exit("padin.py: %s:%d: key %x out of the maps" % (name, n, key))
        ext = 0
    sys.stdout.write("".join(out))


main()
