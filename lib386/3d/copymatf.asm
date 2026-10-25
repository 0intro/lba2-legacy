;*══════════════════════════════════════════════════════════════════════════*

		.386p

		.model SMALL, SYSCALL

		include mat.inc

;*══════════════════════════════════════════════════════════════════════════*

		.CODE

		public	SYSCALL	CopyMatrixF

;*══════════════════════════════════════════════════════════════════════════*
;void	CopyMatrixF(S32 *MatDst, S32 *MatSrc) ;

;#pragma aux CopyMatrixF	"*"	\
;	parm		[edi] [esi]	\
;	modify exact	[]

CopyMatrixF	proc
		; FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through
		; fld and fstp of doubles, where a load quiets a signaling NaN,
		; so that 8 bytes that read as one come out changed. Copy them
		; through fild and fistp of 64-bit integers, which keep every
		; bit, here and below.
						; 0  1  2  3  4  5
IFDEF	FIXES
		fild	qword ptr [esi]		; 0
		fild	qword ptr [esi+8]	; 8  0
		fild	qword ptr [esi+16]	; 16 8  0
		fild	qword ptr [esi+24]	; 24 16 8  0
		fild	qword ptr [esi+32]	; 32 24 16 8  0
		fild	qword ptr [esi+40]	; 40 32 24 16 8  0
ELSE
		fld	qword ptr [esi]		; 0
		fld	qword ptr [esi+8]	; 8  0
		fld	qword ptr [esi+16]	; 16 8  0
		fld	qword ptr [esi+24]	; 24 16 8  0
		fld	qword ptr [esi+32]	; 32 24 16 8  0
		fld	qword ptr [esi+40]	; 40 32 24 16 8  0
ENDIF

		fxch	st(5)			; 0  32 24 16 8  40

IFDEF	FIXES
		fistp	qword ptr [edi]

		fistp	qword ptr [edi+32]

		fistp	qword ptr [edi+24]

		fistp	qword ptr [edi+16]

		fistp	qword ptr [edi+8]

		fistp	qword ptr [edi+40]
ELSE
		fstp	qword ptr [edi]

		fstp	qword ptr [edi+32]

		fstp	qword ptr [edi+24]

		fstp	qword ptr [edi+16]

		fstp	qword ptr [edi+8]

		fstp	qword ptr [edi+40]
ENDIF

		ret
CopyMatrixF	endp

;*══════════════════════════════════════════════════════════════════════════*
;		The
		END
