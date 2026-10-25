;----------------------------------------------------------------------------
			.386

			.MODEL	FLAT, SYSCALL

;----------------------------------------------------------------------------
			.DATA

;----------------------------------------------------------------------------
			extrn	SYSCALL	TabOffLine:DWORD

;----------------------------------------------------------------------------
			.CODE

;----------------------------------------------------------------------------
			public	SYSCALL	CopyBoxF

;----------------------------------------------------------------------------
;void	CopyBoxF(void *dst, void *src, U32 *TabOffDst, T_BOX *box) ;

;#pragma aux CopyBoxF	       	       	\
;	parm	[edi] [esi] [edx] [ebx]	\
;	modify	[eax ecx]

CopyBoxF		PROC

			push	ebp
			mov	ebp, [ebx]

			mov	ebx, [ebx+4]
			mov	eax, ebp

			shr	ebp, 16
			and	eax, 0FFFFh

			add	esi, TabOffLine[ebp*4]
			mov	ecx, ebx

			add	edi, [edx+ebp*4]
			mov	edx, [edx+1*4]

			shr	ebx, 16
			and	ecx, 0FFFFh

			sub 	ebx, ebp		; deltaY
			sub	eax, ecx		; -deltaX

			add	esi, ecx
			add	edi, ecx

			mov	ebp, eax
			mov	ecx, TabOffLine[1*4]

			test	eax, 8
			jnz	odd
loopCopy:
			; FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through
			; fld and fstp of doubles, where a load quiets a signaling NaN,
			; so that 8 bytes that read as one come out changed. Copy them
			; through fild and fistp of 64-bit integers, which keep every
			; bit, here and below.
IFDEF	FIXES
			fild	QWORD ptr[esi+eax]
			fistp	QWORD ptr[edi+eax]
			fild	QWORD ptr[esi+eax+8]
			fistp	QWORD ptr[edi+eax+8]
ELSE
			fld	REAL8 ptr[esi+eax]
			fstp	REAL8 ptr[edi+eax]
			fld	REAL8 ptr[esi+eax+8]
			fstp	REAL8 ptr[edi+eax+8]
ENDIF
			add	eax, 16
			jnz	loopCopy
			add	esi, ecx
			mov	eax, ebp
			add	edi, edx
			dec	ebx
			jnz	loopCopy

			pop	ebp
			ret
odd:
			add	eax, 8
			je	@@Just_A_Col

			sub	esi, 8
			sub	edi, 8

			add	ebp, 8
loopCopyY:
IFDEF	FIXES
			fild	QWORD ptr[esi+eax]
			fistp	QWORD ptr[edi+eax]
ELSE
			fld	REAL8 ptr[esi+eax]
			fstp	REAL8 ptr[edi+eax]
ENDIF
loopCopyX:
IFDEF	FIXES
			fild	QWORD ptr[esi+eax+8]
			fistp	QWORD ptr[edi+eax+8]
			fild	QWORD ptr[esi+eax+16]
			fistp	QWORD ptr[edi+eax+16]
ELSE
			fld	REAL8 ptr[esi+eax+8]
			fstp	REAL8 ptr[edi+eax+8]
			fld	REAL8 ptr[esi+eax+16]
			fstp	REAL8 ptr[edi+eax+16]
ENDIF
			add	eax, 16
			jnz	loopCopyX
			add	esi, ecx
			mov	eax, ebp
			add	edi, edx
			dec	ebx
			jnz	loopCopyY
CopyBoxFEnd::
			pop	ebp
			ret

@@Just_A_Col:
IFDEF	FIXES
			fild	QWORD ptr[esi-8]
ELSE
			fld	REAL8 ptr[esi-8]
ENDIF

			add	esi, ecx
			dec	ebx

IFDEF	FIXES
			fistp	QWORD ptr[edi-8]
ELSE
			fstp	REAL8 ptr[edi-8]
ENDIF

			lea	edi, [edi+edx]
			jnz	@@Just_A_Col

			pop	ebp
			ret
CopyBoxF		ENDP

;----------------------------------------------------------------------------
;			The
			End
