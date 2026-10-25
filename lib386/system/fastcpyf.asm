;----------------------------------------------------------------------------
			.386

			.MODEL	SMALL, SYSCALL

;----------------------------------------------------------------------------
			.CODE

;----------------------------------------------------------------------------
			public	SYSCALL	FastCopyF

;----------------------------------------------------------------------------
;void	FastCopyF(void *dst, void *src, U32 len) ;

;#pragma aux FastCopyF	       	       	\
;	parm	[edi] [esi] [ecx]	\
;	modify	[eax ebx edx]

FastCopyF		PROC

			cmp	ecx, 8
			jb	cpybyte

			mov	edx, ecx
			and	ecx, 7

			shr	edx, 4
			jnc	loopcpy16

			; FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through
			; fld and fstp of doubles, where a load quiets a signaling NaN,
			; so that 8 bytes that read as one come out changed. Copy them
			; through fild and fistp of 64-bit integers, which keep every
			; bit, here and below.
IFDEF	FIXES
			fild	qword ptr[esi]
			lea	esi, [esi+8]
			fistp	qword ptr[edi]
ELSE
			fld	qword ptr[esi]
			lea	esi, [esi+8]
			fstp	qword ptr[edi]
ENDIF
			lea	edi, [edi+8]
			jz	cpybyte
loopcpy16:
IFDEF	FIXES
			fild	qword ptr[esi]
			fistp	qword ptr[edi]
			fild	qword ptr[esi+8]
			fistp	qword ptr[edi+8]
ELSE
			fld	qword ptr[esi]
			fstp	qword ptr[edi]
			fld	qword ptr[esi+8]
			fstp	qword ptr[edi+8]
ENDIF
			add	esi, 16
			add	edi, 16
			dec	edx
			jnz	loopcpy16
cpybyte:
			rep	movsb

			ret

FastCopyF		ENDP

;----------------------------------------------------------------------------
;			The
			End
