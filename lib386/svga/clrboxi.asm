;----------------------------------------------------------------------------
			.386

			.MODEL	FLAT, SYSCALL

;----------------------------------------------------------------------------
			.DATA

;----------------------------------------------------------------------------
			extrn	SYSCALL	ClearColor:DWORD

;----------------------------------------------------------------------------
			extrn	SYSCALL	TabOffLine:DWORD

;----------------------------------------------------------------------------
			.CODE

;----------------------------------------------------------------------------
			public	SYSCALL	ClearBoxI

;----------------------------------------------------------------------------
;void	ClearBoxI(void *dst, U32 *TabOffDst, T_BOX *box) ;

;#pragma aux ClearBoxI		       	\
;	parm	[edi] [edx] [ebx]	\
;	modify	[eax ecx esi]

ClearBoxI		PROC

			push	ebp
			mov	ebp, [ebx]		; ebp = eax = (XMin, YMin)

			mov	ebx, [ebx+4]		; ebx = (XMax, YMax)
			mov	eax, ebp

			shr	ebp, 16			; EBP = YMin
			and	eax, 0FFFFh		; EAX = XMin

			mov	ecx, ebx
			add	edi, eax

			add	edi, [edx+ebp*4]
			mov	edx, [edx+4]		; EDX = Pitch Dst

			shr	ebx, 16
			and	ecx, 0FFFFh

			sub	ecx, eax		; ECX = deltaX
			sub 	ebx, ebp		; EBX = deltaY

			sub	edx, ecx
			mov	eax, [ClearColor]

			; FIXED: LBA2.DOS and LBA2.EXE fill a line by 8 bytes,
			; after a long where bit 2 of the width is set, then start
			; the next line 4 to 7 bytes short of it there, take a
			; width of 36 to 39 for one of 4, fill 2^32 blocks for a
			; width below 8, 2^32 lines for a height of 0, and leave
			; the last 1 to 3 bytes of a width. Fill every byte of the
			; width, by longs then bytes, and nothing of a box 0 wide
			; or high or less. Taken from the Classic 3.2.4.
IFDEF	FIXES
			test	ecx, ecx
			jle	exit
			test	ebx, ebx
			jle	exit
			mov	esi, ecx
ELSE
			shr	ecx, 3
			mov	esi, ecx

			jc	odd
ENDIF
loopClear:
IFDEF	FIXES
			shr	ecx, 2
			rep	stosd
			mov	ecx, esi
			and	ecx, 3
			rep	stosb
ELSE
			mov	[edi], eax
			mov	[edi+4], eax
			add	edi, 8
			dec	ecx
			jnz	loopClear
ENDIF
			add	edi, edx
			mov	ecx, esi
			dec	ebx
			jnz	loopClear
IFDEF	FIXES
exit:
ELSE
			pop	ebp
			ret
odd:
			cmp	ecx,4
			je	@@Equal_4		; JBE :)
loopClearY:
			mov	[edi], eax
loopClearX:
			mov	[edi+4], eax
			mov	[edi+8], eax
			add	edi, 8
			dec	ecx
			jnz	loopClearX
			add	edi, edx
			mov	ecx, esi
			dec	ebx
			jnz	loopClearY
ClearBoxIEnd::
			pop	ebp
			ret
@@Equal_4:
			mov	[edi], eax
			add	edi, edx
			dec	ebx
			jnz	@@Equal_4
ENDIF
			pop	ebp
			ret

ClearBoxI		ENDP

;----------------------------------------------------------------------------
;			The
			End
