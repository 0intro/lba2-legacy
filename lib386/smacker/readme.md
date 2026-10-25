# lib386/smacker

The game's videos, on Smacker 3.0h (copyright 1994-97 RAD Game Tools),
which LBA2.DOS links and LBA2.EXE calls in SMACKW32.DLL.

`sdk` holds the part of Smacker that LBA2.DOS links: four modules of
assembly written from LBA2.DOS's code and data, which WASM or MASM
6.11d, as each module's first lines say, assemble back to its bytes, and
which the build gathers into SMACK.LIB. `sdk/smackw32.lbc` names the
functions LBA2.EXE imports, from which wlib makes SMACKW32.LIB.
`lib386/h/smacker/smack.h` and `rad.h` declare them as the two
executables call them.
