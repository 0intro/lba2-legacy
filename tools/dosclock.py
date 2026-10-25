"""dosclock.py: write a DOS program that stops the clock at a given time.

    dosclock.py MM/DD/YYYY HH:MM:SS file.com

The program, run in DOSBox, stays resident and answers DOS's get date
(INT 21h AH=2Ah) and get time (AH=2Ch) with that date and time, the
hundredths 0, and passes every other call on. A tool run after it reads
the same time however long it runs: Watcom's run-time takes __DATE__,
__TIME__ and time() from those calls, which DOS/4GW passes to real mode.
time() then subtracts the zone TZ names (EST5EDT when TZ is unset).

The program, 69 bytes:

	0100  jmp install
	0102  dd old INT 21h vector
	0106  handler: cmp ah,2Ah / je date / cmp ah,2Ch / je time /
	      jmp far [old]
	      date: mov cx,year / mov dh,month / mov dl,day /
	      mov al,weekday / iret
	      time: mov ch,hour / mov cl,minute / mov dh,second /
	      mov dl,0 / iret
	      install: save the old vector (AX=3521h), set the handler
	      (AX=2521h), stay resident (AX=3100h) with the paragraphs up to
	      install
"""
import datetime
import struct
import sys

ORG = 0x100


def program(when):
    def short(src, dst):
        return dst - (src + 2)

    old = ORG + 2
    handler = old + 4
    # handler: cmp, je, cmp, je, jmp far
    date = handler + 3 + 2 + 3 + 2 + 5
    time = date + 3 + 2 + 2 + 2 + 1
    install = time + 2 + 2 + 2 + 2 + 1
    code = bytearray()
    code += bytes((0xEB, short(ORG, install) & 0xFF))
    code += bytes(4)
    code += bytes((0x80, 0xFC, 0x2A, 0x74, short(handler + 3, date) & 0xFF))
    code += bytes((0x80, 0xFC, 0x2C, 0x74, short(handler + 8, time) & 0xFF))
    code += bytes((0x2E, 0xFF, 0x2E)) + struct.pack("<H", old)
    # Python counts Monday 0, DOS Sunday 0
    weekday = (when.weekday() + 1) % 7
    code += bytes((0xB9,)) + struct.pack("<H", when.year)
    code += bytes((0xB6, when.month, 0xB2, when.day, 0xB0, weekday, 0xCF))
    code += bytes((0xB5, when.hour, 0xB1, when.minute, 0xB6, when.second, 0xB2, 0, 0xCF))
    assert ORG + len(code) == install
    code += bytes((0xB8, 0x21, 0x35, 0xCD, 0x21))
    code += bytes((0x89, 0x1E)) + struct.pack("<H", old)
    code += bytes((0x8C, 0x06)) + struct.pack("<H", old + 2)
    code += bytes((0xB8, 0x21, 0x25, 0xBA)) + struct.pack("<H", handler) + bytes((0xCD, 0x21))
    code += bytes((0xBA,)) + struct.pack("<H", (install + 15) // 16)
    code += bytes((0xB8, 0x00, 0x31, 0xCD, 0x21))
    return bytes(code)


def main(args):
    if len(args) != 3:
        sys.stderr.write("usage: dosclock.py MM/DD/YYYY HH:MM:SS file.com\n")
        sys.exit(2)
    try:
        when = datetime.datetime.strptime(args[0] + " " + args[1], "%m/%d/%Y %H:%M:%S")
    except ValueError as e:
        sys.stderr.write("dosclock.py: %s\n" % e)
        sys.exit(2)
    try:
        with open(args[2], "wb") as f:
            f.write(program(when))
    except OSError as e:
        sys.stderr.write("dosclock.py: %s\n" % e)
        sys.exit(1)


if __name__ == "__main__":
    main(sys.argv[1:])
