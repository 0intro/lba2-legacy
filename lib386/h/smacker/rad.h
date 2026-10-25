/*
 * rad.h: RAD Game Tools' common definitions that LBA2's code uses with
 * Smacker 3.0h, written from LBA2.DOS and LBA2.EXE.
 */
#ifndef RAD_H
#define RAD_H

#ifndef TYPEDEFS
#define TYPEDEFS
typedef unsigned char	U8;
typedef signed char	S8;
typedef unsigned short	U16;
typedef signed short	S16;
typedef unsigned long	U32;
typedef signed long	S32;
#endif

#define PTR4

#ifdef __cplusplus
#define RCFUNC		extern "C"
#else
#define RCFUNC
#endif

/*
 * Smacker calls the program as Pascal does on both systems. Its own
 * functions take their arguments as Pascal does on DOS, and as Windows
 * does from SMACKW32.DLL.
 */
#define RADLINK		__pascal
#ifdef _WIN32
#define RADEXPLINK	__stdcall
#define RADEXPFUNC	RCFUNC __declspec(dllimport)
#else
#define RADEXPLINK	__pascal
#define RADEXPFUNC	RCFUNC
#endif

/* the memory Smacker asks of the program, lib386/smacker/smacker.cpp's */
RCFUNC void PTR4 * RADLINK radmalloc(U32 numbytes);
RCFUNC void RADLINK radfree(void PTR4 *ptr);

#endif
