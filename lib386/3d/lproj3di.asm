;*══════════════════════════════════════════════════════════════════════════*

		.386p

		.model SMALL, SYSCALL

;*══════════════════════════════════════════════════════════════════════════*

		.DATA

;*══════════════════════════════════════════════════════════════════════════*

		extrn	SYSCALL CameraXr:DWORD
		extrn	SYSCALL CameraYr:DWORD
		extrn	SYSCALL CameraZr:DWORD

		extrn	SYSCALL CameraZrClip:DWORD

		extrn	SYSCALL LFactorX:DWORD
		extrn	SYSCALL LFactorY:DWORD

		extrn	SYSCALL XCentre:DWORD
		extrn	SYSCALL YCentre:DWORD

		extrn	SYSCALL	Xp:DWORD
		extrn	SYSCALL	Yp:DWORD

;*══════════════════════════════════════════════════════════════════════════*

		.CODE

IFDEF	FIXES
		extrn	SYSCALL	LongIDiv:PROC
ENDIF

;*══════════════════════════════════════════════════════════════════════════*

		public	SYSCALL	LongProjectPoint3DI

;*══════════════════════════════════════════════════════════════════════════*
;void	LongProjectPoint3DI(S32 x, S32 y, S32 z)		;

;#pragma aux LongProjectPoint3DI		\
;	parm		[eax] [ebx] [ecx]	\
;	modify		[edx]

LongProjectPoint3DI proc

		cmp	ecx, [CameraZrClip]	; -Z
		jg	error

		sub	eax, [CameraXr]
		sub	ebx, [CameraYr]

		neg	eax
		sub	ecx, [CameraZr]

		imul	[LFactorX]		; -X
		; FIXED: LBA2.DOS and LBA2.EXE divide by idiv, which
		; faults where z is 0 or the quotient leaves the longs.
		; Divide through LongIDiv, and take the point as behind
		; where it sets the carry.
IFDEF	FIXES
		push	ecx
		call	LongIDiv		; / -Z
		jc	error
ELSE
		idiv	ecx			; / -Z
ENDIF
		add	eax, [XCentre]

		mov	[Xp], eax		; result

		mov	eax, ebx
		imul	[LFactorY]              ; Y
IFDEF	FIXES
		push	ecx
		call	LongIDiv		; / -Z
		jc	error
ELSE
		idiv	ecx			; / -Z
ENDIF
		add	eax, [YCentre]

		mov	[Yp], eax		; result

		mov	eax, 1
		ret

error:          mov	ebx, 80000000h
		xor	eax, eax

		mov	[Xp], ebx
		mov	[Yp], ebx

		ret

LongProjectPoint3DI endp

;*══════════════════════════════════════════════════════════════════════════*
;		The
		END


