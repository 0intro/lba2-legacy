;*══════════════════════════════════════════════════════════════════════════*

		.386p

		.model SMALL, SYSCALL

;*══════════════════════════════════════════════════════════════════════════*

		.DATA

;*══════════════════════════════════════════════════════════════════════════*

		extrn	SYSCALL NearClip:DWORD

		extrn	SYSCALL LFactorX:DWORD
		extrn	SYSCALL LFactorY:DWORD

		extrn	SYSCALL XCentre:DWORD
		extrn	SYSCALL YCentre:DWORD

		extrn	SYSCALL ScreenXMin:DWORD
		extrn	SYSCALL ScreenXMax:DWORD
		extrn	SYSCALL ScreenYMin:DWORD
		extrn	SYSCALL ScreenYMax:DWORD

;*══════════════════════════════════════════════════════════════════════════*

		.CODE

IFDEF	FIXES
		extrn	SYSCALL	LongIDiv:PROC
ENDIF

;*══════════════════════════════════════════════════════════════════════════*

		public	SYSCALL	LongProjectList3DI

;*══════════════════════════════════════════════════════════════════════════*
;void	LongProjectList3DF(S32 *Dst, S32 *Src, S32 NbPt, S32 OrgX, S32 OrgY, OrgZ);

;#pragma aux LongProjectList3DF			\
;	parm		[edi] [esi] [ecx]	\
;	modify		[eax ebx edx]

;WARING: OrgX, OrgY OrgZ pushed on the stack

LongProjectList3DI proc

		; FIXED: LBA2.DOS and LBA2.EXE test the count after each point,
		; so that from 0 or less they run through memory. Return at
		; once for it.
IFDEF	FIXES
		test	ecx, ecx
		jle	RetProj
ENDIF

		push	ebp
		lea	ebp, [ecx*4]

		neg	ebp

		lea	edi, [edi+ecx*4-4]
		jmp	EnterLoop

LoopProj:
		cmp	edx, 32767*2
		ja	OverFlow
FixedOverFlow:
		mov	[edi+ebp], eax
EnterLoop:
		mov	ebx, [esi+8]
		mov	ecx, [esp+16]		; OrgZ

		sub	ecx, ebx
		mov	ebx, [NearClip]

		cmp	ecx, ebx		; Z
		jl	Clip

		mov	eax, [esi]
		mov	ebx, [esp+12]		; OrgY

		sub	eax, [esp+8]		; OrgX
		sub	ebx, [esi+4]

		; FIXED: LBA2.DOS and LBA2.EXE divide by idiv, which faults
		; where z is 0 or the quotient leaves the longs. Divide
		; through LongIDiv, and take the point as off the words where
		; it sets the carry.
		imul	[LFactorX]		; X
IFDEF	FIXES
		push	ecx
		call	LongIDiv		; / Z
		jc	Clip
ELSE
		idiv	ecx			; / Z
ENDIF

		xchg	eax, ebx
		add	esi, 12

		imul	[LFactorY]              ; -Y
IFDEF	FIXES
		push	ecx
		call	LongIDiv		; / Z
		jc	ClipNext
ELSE
		idiv	ecx			; / Z
ENDIF

		mov	ecx, [XCentre]
		mov	edx, [YCentre]

		add	ebx, ecx		; Xe
		add	eax, edx		; Ye

		mov	ecx, [ScreenXMin]
		mov	edx, [ScreenXMax]

		cmp	ebx, ecx
		jl	UpdateXMin
OkXMin:
		cmp	ebx, edx
		jg	UpdateXMax
OkXMax:
		mov	ecx, [ScreenYMin]
		mov	edx, [ScreenYMax]

		cmp	eax, ecx
		jl	UpdateYMin
OkYMin:
		cmp	eax, edx
		jg	UpdateYMax
OkYMax:
		lea	edx, [ebx+32767]	; Saturation
		lea	ecx, [eax+32767]

		shl	eax, 16
		and	ebx, 0FFFFh

		; FIXED: LBA2.DOS and LBA2.EXE test the OR of the two words
		; plus 32767, which passes 32767*2 for some points within
		; the words. Test the larger of the two.
IFDEF	FIXES
		cmp	edx, ecx
		jae	SatMax
		mov	edx, ecx
SatMax:
ELSE
		or	edx, ecx
ENDIF
		or	eax, ebx

		add	ebp, 4
		jnz	LoopProj

		cmp	edx, 32767*2
		ja	OverFlow2
FixedOverFlow2:
		mov	[edi+ebp], eax
		pop	ebp

		ret
UpdateXMin:
		mov	[ScreenXMin], ebx
		jmp	OkXMin
UpdateXMax:
		mov	[ScreenXMax], ebx
		jmp	OkXMax
UpdateYMin:
		mov	[ScreenYMin], eax
		jmp	OkYMin
UpdateYMax:
		mov	[ScreenYMax], eax
		jmp	OkYMax
Clip:
		; FIXED: LBA2.DOS and LBA2.EXE leave ESI on a point nearer
		; than NearClip, so that each next point reads it again and
		; comes out clipped. Step to the next.
IFDEF	FIXES
		add	esi, 12
ClipNext:
ENDIF
		mov	eax, 80008000h

		add	ebp, 4
		jz	FixedOverFlow2

		jmp	FixedOverFlow

OverFlow:
		mov	eax, 80008000h
		jmp	FixedOverFlow
OverFlow2:
		mov	eax, 80008000h
		jmp	FixedOverFlow2

IFDEF	FIXES
RetProj:
		ret
ENDIF
LongProjectList3DI endp

;*══════════════════════════════════════════════════════════════════════════*
;		The
		END
