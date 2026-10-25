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
#ifdef __WATCOMC__
typedef unsigned short	U16;
typedef signed short	S16;
typedef unsigned long	U32;
typedef signed long	S32;
#else
typedef uint16_t	U16;
typedef int16_t		S16;
typedef uint32_t	U32;
typedef int32_t		S32;
#endif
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
 * does from SMACKW32.DLL. Other compilers than Watcom take C's
 * convention for both.
 */
#ifdef __WATCOMC__
#define RADLINK		__pascal
#ifdef _WIN32
#define RADEXPLINK	__stdcall
#define RADEXPFUNC	RCFUNC __declspec(dllimport)
#else
#define RADEXPLINK	__pascal
#define RADEXPFUNC	RCFUNC
#endif
#else
#define RADLINK
#define RADEXPLINK
#define RADEXPFUNC	RCFUNC
#endif

/* the memory Smacker asks of the program, lib386/smacker/smacker.c's */
RCFUNC void PTR4 * RADLINK radmalloc(U32 numbytes);
RCFUNC void RADLINK radfree(void PTR4 *ptr);

#endif
