# lib386/ail

The game's sound, on Miles Sound System 3.6B (release 3.6B of
7-Mar-97, copyright RAD Game Tools), which LBA2.DOS links and LBA2.EXE
calls in MSS32.DLL.

`mss` holds the part of MSS that LBA2.DOS links: six modules of assembly
written from LBA2.DOS's code and data, which WASM or MASM 6.11d, as each
module's first lines say, assemble back to its bytes, and which the
build gathers into MSS.LIB. `mss/mss32.lbc` names the functions LBA2.EXE
imports, from which wlib makes MSS32.LIB. `lib386/h/ail/mss.h` and
`mssw.h` declare those functions as the two executables call them.
