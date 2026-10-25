;*══════════════════════════════════════════════════════════════════════════*

		.386p

		.model SMALL, SYSCALL


;*══════════════════════════════════════════════════════════════════════════*
		.CODE

		public	SYSCALL	RegleTrois
		public	SYSCALL	LongIDiv

;*══════════════════════════════════════════════════════════════════════════*
;S32	RegleTrois(S32 Val1, S32 Val2, S32 NbSteps, S32 CurrentStep);

;#pragma aux RegleTrois	"*"			\
;	parm caller	[ebx] [eax] [ecx] [edx]	\
;	modify exact	[eax edx]		\
;	value		[eax]

RegleTrois	proc

		test	ecx, ecx
		jle	exit

		sub	eax, ebx
		imul	edx			; EDX:EAX = (Val2-Val1)*CurrentStep

		; FIXED: LBA2.DOS and LBA2.EXE divide by idiv in place of
		; each call, which faults where the quotient passes 32 bits,
		; a CurrentStep far past NbSteps. Divide through LongIDiv,
		; which keeps the quotient's low 32 bits.
		push	ecx
		call	LongIDiv		; / NbSteps

		add	eax, ebx
exit:
		ret

RegleTrois	endp

;*══════════════════════════════════════════════════════════════════════════*
; LongIDiv: idiv of EDX:EAX by the long pushed before the call, in 64
; bits. EAX takes the quotient's low long and EDX the remainder, as idiv
; gives them, the carry set where the quotient leaves the longs, which
; faults idiv. A divisor of 0 gives 0 and 0, the carry set. Every other
; register stays, and the long is popped. A dividend within a long and
; a divisor neither 0 nor -1 go through idiv itself.

LongIDiv	proc

		push	ebx
		push	ecx
		push	esi
		push	edi

		mov	ecx, [esp+20]		; divisor
		mov	ebx, eax
		sar	ebx, 31
		cmp	ebx, edx		; the dividend within a long ?
		jne	divide
		lea	ebx, [ecx+1]
		cmp	ebx, 1			; the divisor 0 or -1 ?
		jbe	divide
		idiv	ecx
		clc
		jmp	done
divide:
		test	ecx, ecx
		jz	zero

		mov	edi, edx		; the remainder's sign, the dividend's
		mov	esi, edx
		xor	esi, ecx		; the quotient's sign
		test	edx, edx
		jns	dividend
		neg	edx
		neg	eax
		sbb	edx, 0			; |EDX:EAX|
dividend:
		test	ecx, ecx
		jns	divisor
		neg	ecx			; |divisor|
divisor:
		mov	ebx, eax
		mov	eax, edx
		xor	edx, edx
		div	ecx			; the high long's quotient
		xchg	eax, ebx
		div	ecx			; the low long's, and the remainder

		test	ebx, ebx		; |quotient| in EBX:EAX
		jnz	over
		cmp	eax, 80000000h
		jb	fits
		ja	over
		test	esi, esi		; 2^31 fits where it is negative
		js	fits
over:
		mov	ebx, 1
		jmp	sign
fits:
		xor	ebx, ebx
sign:
		test	esi, esi
		jns	quotient
		neg	eax
quotient:
		test	edi, edi
		jns	remainder
		neg	edx
remainder:
		shr	ebx, 1			; the carry, where it leaves the longs
done:
		pop	edi
		pop	esi
		pop	ecx
		pop	ebx

		ret	4
zero:
		xor	eax, eax
		xor	edx, edx
		stc
		jmp	done

LongIDiv	endp

;*══════════════════════════════════════════════════════════════════════════*
		END
