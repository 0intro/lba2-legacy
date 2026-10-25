//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_3D
#define LIB_3D

//──────────────────────────────────────────────────────────────────────────
#ifndef	_BUILDING_LIB

#ifdef	_WIN32
#pragma library ("NT_3D.LIB")
#else//	_WIN32
#ifdef	cedric
#pragma library ("F:\PROJET\LIB386\3D\DOS_3D.LIB")
#else	// cedric
#pragma library ("DOS_3D.LIB")
#endif // cedric
#endif//_WIN32

#endif//_BUILDING_LIB

//──────────────────────────────────────────────────────────────────────────
#include <system/adeline.h>

//──────────────────────────────────────────────────────────────────────────
#include <3d/arcsin.h>
#include <3d/camera.h>
#include <3d/copymat.h>
#include <3d/datamat.h>
#include <3d/distance.h>
#include <3d/flipmat.h>
#include <3d/getang2d.h>
#include <3d/getang3d.h>
#include <3d/imat.h>
#include <3d/imat3ds.h>
#include <3d/imatstd.h>
#include <3d/imattra.h>
#include <3d/gmattra.h>
#include <3d/invcam.h>
#include <3d/light.h>
#include <3d/lirot3d.h>
#include <3d/proj.h>
#include <3d/lproj.h>
#include <3d/lrot2d.h>
#include <3d/lrot3d.h>
#include <3d/mat.h>
#include <3d/mulmat.h>
#include <3d/realval.h>
#include <3d/regle3.h>
#include <3d/rot2d.h>
#include <3d/rot3d.h>
#include <3d/irot3d.h>
#include <3d/rotlist.h>
#include <3d/rotralis.h>
#include <3d/lrotlist.h>
#include <3d/lrotrali.h>
#include <3d/rotmat.h>
#include <3d/rotvect.h>
#include <3d/sintab.h>
#include <3d/sintabf.h>
#include <3d/sqrroot.h>
#include <3d/tantab.h>
#include <3d/move.h>

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_3D

//──────────────────────────────────────────────────────────────────────────
