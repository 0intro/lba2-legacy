#include <stddef.h>
#include <system/adeline.h>
#include <svga/mask.h>
#include <svga/font.h>

/* font.asm's data: the font, a bank of masks a character each, and the pixels after a character and a space */
void	*PtrFont;
S32	InterLeave = 1;
S32	InterSpace = 10;

enum
{
	Space = ' ',	/* a character drawn as InterSpace's pixels of nothing */
};

/* SizeFont is font.asm SizeFont: the pixels str covers in PtrFont */
S32
SizeFont(char *str)
{
	U8 *font;
	U32 c, n;

	font = PtrFont;
	n = 0;
	while ((c = (U8)*str++) != 0) {
		if (c == Space)
			n += (U32)InterSpace;
		else
			n += (U32)InterLeave + font[PeekU32(font + 4*c)];
	}
	return (S32)n;
}

/* CarFont is font.asm CarFont: c drawn at x, y in PtrFont, the pixels it covers returned */
S32
CarFont(S32 x, S32 y, char c)
{
	U8 *font;
	U32 n;

	if ((U8)c == Space)
		return InterSpace;
	font = PtrFont;
	n = font[PeekU32(font + 4*(U8)c)] + (U32)InterLeave;
	AffMask((U8)c, x, y, PtrFont);
	return (S32)n;
}

/*
 * Font is font.asm Font: str drawn from x, y in PtrFont, if any. It
 * returns what the assembly leaves in EAX: 0.
 */
S32
Font(S32 x, S32 y, char *str)
{
	U8 *font;
	U32 c, off;

	font = PtrFont;
	if (font == NULL)
		return 0;
	while ((c = (U8)*str++) != 0) {
		if (c == Space) {
			x = (S32)((U32)x + (U32)InterSpace);
			continue;
		}
		off = PeekU32(font + 4*c);
		AffMask(c, x, y, PtrFont);
		x = (S32)((U32)x + (U32)InterLeave + font[off]);
	}
	return 0;
}
