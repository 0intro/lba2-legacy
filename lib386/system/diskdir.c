//--------------------------------------------------------------------------//
#include <system/adeline.h>
#include <system/diskdir.h>

#include <stdlib.h>
#include <string.h>
#ifdef	__WATCOMC__
#include <dos.h>
#include <direct.h>
#endif//__WATCOMC__
#include <ctype.h>

//--------------------------------------------------------------------------//
void	ChDiskDir( char *path)
{
	unsigned int	n			;
	char 		drive[ _MAX_DRIVE ]	;

	_splitpath(path, drive, NULL, NULL, NULL);
	_dos_setdrive(toupper(drive[0])-'A'+1, &n);
	chdir(path)				;
}

//--------------------------------------------------------------------------//
