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

		public	SYSCALL	ProjectList3DI

;*══════════════════════════════════════════════════════════════════════════*
;void	ProjectList3DF(S32 *Dst, S32 *Src, S32 NbPt, S32 OrgX, S32 OrgY, OrgZ);

;#pragma aux ProjectList3DF			\
;	parm		[edi] [esi] [ecx]	\
;	modify		[eax ebx edx]

;WARING: OrgX, OrgY OrgZ pushed on the stack

ProjectList3DI proc

		; FIXED: LBA2.DOS and LBA2.EXE test the count after each point,
		; so that from 0 or less they run through memory. Return at
		; once for it.
IFDEF	FIXES
		test	ecx, ecx
		jle	RetProj
ENDIF

		push	ebp
		lea	ebp, [ecx*4]

		lea	esi, [esi+ecx*8]
		neg	ebp

		lea	edi, [edi+ecx*4-4]
		jmp	EnterLoop
LoopProj:
		mov	[edi+ebp], eax
EnterLoop:
		movsx	ebx, word ptr[esi+ebp*2+4]

		mov	eax, [esi+ebp*2]
		mov	ecx, [esp+16]		; OrgZ

		sub	ecx, ebx

		cmp	ecx, [NearClip]		; Z
		jl	OverFlow

		mov	ebx, eax

		shl	eax, 16

		sar	ebx, 16

		sar	eax, 16
		sub	ebx, [esp+12]		; OrgY

		sub	eax, [esp+8]		; OrgX

		neg	ebx			; -Y

		; FIXED: LBA2.DOS and LBA2.EXE divide by idiv, which faults
		; where z is 0 or the quotient leaves the longs. Divide
		; through LongIDiv, and take the point as clipped where it
		; sets the carry.
		imul	[LFactorX]		; X
IFDEF	FIXES
		push	ecx
		call	LongIDiv		; / Z
		jc	OverFlow
ELSE
		idiv	ecx			; / Z
ENDIF

		xchg	eax, ebx

		imul	[LFactorY]              ; -Y
IFDEF	FIXES
		push	ecx
		call	LongIDiv		; / Z
		jc	OverFlow
ELSE
		idiv	ecx			; / Z
ENDIF

		mov	ecx, [XCentre]
		mov	edx, [YCentre]

		add	ebx, ecx		; Xe
		add	eax, edx		; Ye

		cmp	ebx, 32767
		jg	OverFlow

		cmp	ebx, -32767
		jl	OverFlow

		cmp	eax, 32767
		jg	OverFlow

		cmp	eax, -32767
		jl	OverFlow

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
		shl	eax, 16
		and	ebx, 0FFFFh

		or	eax, ebx
		add	ebp, 4

		jnz	LoopProj
Exit:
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
OverFlow:
		add	ebp, 4
		mov	eax, 80008000h

		jnz	LoopProj

		jmp	Exit

IFDEF	FIXES
RetProj:
		ret
ENDIF
ProjectList3DI endp

;*══════════════════════════════════════════════════════════════════════════*
;		The
		END
