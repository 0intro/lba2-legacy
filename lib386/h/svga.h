//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_SVGA
#define	LIB_SVGA

//──────────────────────────────────────────────────────────────────────────
#ifndef	_BUILDING_LIB

#ifdef	_WIN32

#ifdef cedric

#ifdef	__SW_3R
#pragma library ("F:\PROJET\LIB386\SVGA\NT_SVGR.LIB")
#else//	__SW_3R
#pragma library ("F:\PROJET\LIB386\SVGA\NT_SVGS.LIB")
#endif//__SW_3R

#else//cedric

#ifdef	__SW_3R
#pragma library ("NT_SVGR.LIB")
#else//	__SW_3R
#pragma library ("NT_SVGS.LIB")
#endif//__SW_3R

#endif//cedric



#pragma library ("DDRAW.LIB")

#else//	_WIN32

#ifdef cedric

#ifdef	__SW_3R
#pragma library ("F:\PROJET\LIB386\SVGA\DOS_SVGR.LIB")
#else//	__SW_3R
#pragma library ("F:\PROJET\LIB386\SVGA\DOS_SVGS.LIB")
#endif//__SW_3R

#else //cedric

#ifdef	__SW_3R
#pragma library ("DOS_SVGR.LIB")
#else//	__SW_3R
#pragma library ("DOS_SVGS.LIB")
#endif//__SW_3R

#endif //cedric

#endif//_WIN32

#endif//_BUILDING_LIB

//──────────────────────────────────────────────────────────────────────────
#include <system/adeline.h>

//──────────────────────────────────────────────────────────────────────────
#include <polygon.h>

//──────────────────────────────────────────────────────────────────────────
#include <svga/screenxy.h>
#include <svga/copybox.h>
#include <svga/copybov.h>
#include <svga/blitbox.h>
#include <svga/blitbov.h>
#include <svga/clrbox.h>
#include <svga/cleabov.h>
#include <svga/dirtybox.h>
#include <svga/logphys.h>
#include <svga/initmode.h>
#include <svga/vesa.h>
#include <svga/ddraw.h>
#include <svga/affstr.h>
#include <svga/mask.h>
#include <svga/calcmask.h>
#include <svga/copymask.h>
#include <svga/graph.h>
#include <svga/font.h>
#include <svga/gprintf.h>
#include <svga/clip.h>
#include <svga/shade.h>
#include <svga/cpyblock.h>
#include <svga/cpybloci.h>
#include <svga/resblock.h>
#include <svga/savblock.h>
#include <svga/box.h>
#include <svga/fil_line.h>
#include <svga/rect.h>
#include <svga/plot.h>
#include <svga/scalebox.h>
#include <svga/scalespt.h>
#include <svga/scalespi.h>
#include <svga/inimouse.h>
#include <svga/mouse.h>
#include <svga/pal.h>

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_SVGA

//──────────────────────────────────────────────────────────────────────────
