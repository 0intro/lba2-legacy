;----------------------------------------------------------------------------
			.386

			.MODEL	FLAT, SYSCALL

;----------------------------------------------------------------------------
			.DATA

;----------------------------------------------------------------------------
			extrn	SYSCALL TabOffPhysLine:DWORD

;----------------------------------------------------------------------------
			.CODE

;----------------------------------------------------------------------------
			extrn	SYSCALL	VirtualLinearFirst:PROC

;----------------------------------------------------------------------------
			public	SYSCALL	BlitBoxVESAF
			public	SYSCALL	BlitBoxVESAF1
			public	SYSCALL	BlitBoxVESAF2

;----------------------------------------------------------------------------
;void	BlitBoxVESAF(void *dst, void *src) ;

;#pragma aux BlitBoxVESAF	\
;	parm	[edi] [esi]	\
;	modify	[eax ebx ecx edx]

BlitBoxVESAF		PROC
			ASSUME	FS:_DATA

			mov	edx, offset TabOffPhysLine
			mov	ecx, 200

			mov	ebx, [edx+140*4]
			mov	eax, -320

			mov	edx, [edx+1*4]
			lea	edi, [edi+ebx+160+320]

			call	VirtualLinearFirst
loopCopy:
			; FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through
			; fld and fstp of doubles, where a load quiets a signaling NaN,
			; so that 8 bytes that read as one come out changed. Copy them
			; through fild and fistp of 64-bit integers, which keep every
			; bit, here and below.
IFDEF	FIXES
			fild	QWORD ptr [esi]
BlitBoxVESAF1::		fistp	QWORD ptr fs:[edi+eax]
			fild	QWORD ptr [esi+8]
			add	esi, 16
BlitBoxVESAF2::		fistp	QWORD ptr fs:[edi+eax+8]
ELSE
			fld	REAL8 ptr [esi]
BlitBoxVESAF1::		fstp	REAL8 ptr fs:[edi+eax]
			fld	REAL8 ptr [esi+8]
			add	esi, 16
BlitBoxVESAF2::		fstp	REAL8 ptr fs:[edi+eax+8]
ENDIF
			add	eax, 16
			jnz	loopCopy
			mov	eax, -320
			add	edi, edx
			dec	ecx
			jnz	loopCopy

			ret

BlitBoxVESAF		ENDP

;----------------------------------------------------------------------------
;			The
			End
