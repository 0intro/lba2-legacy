;*══════════════════════════════════════════════════════════════════════════*

		.386p

		.model SMALL, SYSCALL

		include iammx.inc
		include mat.inc

;*══════════════════════════════════════════════════════════════════════════*

		.CODE

		public	SYSCALL	InitMatrixTransM

;*══════════════════════════════════════════════════════════════════════════*
;void	InitMatrixTransM(S32 *MatDst, S32 tx, S32 ty, S32 tz) ;

;#pragma aux InitMatrixTransM	"*"		\
;	parm		[edi] [eax] [ebx] [ecx]	\
;	modify exact	[]

InitMatrixTransM	PROC

			; FIXED: LBA2.DOS and LBA2.EXE pack the translation's
			; words in EAX, EBX and ECX, which the pragma says this
			; keeps. Write the words from them, and keep them.
			mov	[edi+32], eax
			mov	[edi+36], ebx

IFDEF	FIXES
			mov	[edi+40], ecx

			mov	[edi+24], ax
			mov	[edi+26], bx

			mov	[edi+28], cx
			mov	word ptr [edi+30], 0
ELSE
			shl	ebx, 16
			and	eax, 0FFFFh

			mov	[edi+40], ecx
			or	eax, ebx

			and	ecx, 0FFFFh
			mov	[edi+24], eax

			mov	[edi+28], ecx
ENDIF

			ret

InitMatrixTransM	ENDP

;*══════════════════════════════════════════════════════════════════════════*
;			The
			End
