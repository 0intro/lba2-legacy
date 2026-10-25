; mssasm.asm: MSS 3.6B's assembly: interrupt handlers, calls to real
; mode, _TEXT at 0x8c24e (3120 bytes), _DATA at 0xd0f40 (3148 bytes) in
; LBA2.DOS, written from it for MASM 6.11d.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
_DATA		ends
DGROUP		group	_DATA
		public	L8c250
		public	L8c25e
		public	L8c2f4
		public	L8c312
		public	L8c4b5
		public	L8c4df
		public	L8c50e
		public	L8c68a
		public	L8c70c
		public	L8c713
		public	L8c722
		public	L8c728
		public	L8c73e
		public	L8c748
		public	L8c74f
		public	L8c9c0
		public	L8cb01
		public	L8ccdb
		public	L8ccf7
		public	L8cd12
		public	L8cd51
		public	L8cd93
		public	L8cdd5
		public	L8cdf9
		public	L8cdff
		public	L8ce05
		public	L8ce59
		public	Ld0f40
		public	Ld0f80
		public	Ld0fbc
		public	Ld0fc0
		public	Ld1000
		public	Ld1040
		public	Ld107c
		public	Ld1080
		public	Ld10c0
		public	Ld10c4
		public	Ld10c8
		public	Ld10cc
		public	Ld10d0
		public	Ld10d2
		public	Ld10d4
		public	Ld10d6
		public	Ld10da
		public	Ld10de
		public	Ld10e2
		public	Ld10e6
		public	Ld10ea
		public	Ld10ee
		public	Ld10f2
		public	Ld10f6
		public	Ld10fa
		public	Ld10fe
		public	Ld1104
		public	Ld1b04
		public	Ld1b08
		public	Ld1b0c
		public	_AIL_API_call_driver
		public	_AIL_API_get_real_vect
		public	_AIL_API_interrupt_divisor
		public	_AIL_API_register_timer
		public	_AIL_API_release_all_timers
		public	_AIL_API_release_timer_handle
		public	_AIL_API_restore_USE16_ISR
		public	_AIL_API_set_USE16_ISR
		public	_AIL_API_set_real_vect
		public	_AIL_API_set_timer_divisor
		public	_AIL_API_set_timer_frequency
		public	_AIL_API_set_timer_period
		public	_AIL_API_set_timer_user
		public	_AIL_API_start_all_timers
		public	_AIL_API_start_timer
		public	_AIL_API_stop_all_timers
		public	_AIL_API_stop_timer
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	L79760:near
		extrn	L79770:near
		extrn	_AIL_release_timer_handle:near
		extrn	_AIL_set_timer_period:near
		extrn	_AIL_start_timer:near
		extrn	_AIL_stop_timer:near
		extrn	_AIL_vmm_lock_range:near
		extrn	__int386x_:near
		org	2h
L8c250:
		inc dword ptr [Ld10ee]
		ret
		dec dword ptr [Ld10ee]
		ret
		org	10h
L8c25e:
		push ebx
		cmp dword ptr [Ld10d0], 0h
		jne short L8c272
		cmp word ptr [Ld10d4], 0h
		je short L8c27f
L8c272:
		mov eax, 101h
		; call FWORD PTR ds:0xd10d0
		db	0ffh,1dh
		dd	offset Ld10d0
		jmp short L8c2e0
L8c27f:
		mov ecx, dword ptr [Ld10c0]
		xor al, al
		out 43h, al
		jmp short L8c28b
L8c28b:
		in al, 40h
		mov ah, al
		jmp short L8c291
L8c291:
		in al, 40h
		xchg al, ah
		cmp ecx, dword ptr [Ld10c0]
		jne short L8c27f
		and eax, 0ffffh
		je short L8c2c8
		mov ebx, dword ptr [Ld10e2]
		cmp ebx, 0h
		jne short L8c2b4
		mov ebx, 10000h
L8c2b4:
		sub ebx, eax
		jae short L8c2ba
		xor ebx, ebx
L8c2ba:
		mov eax, 3e8h
		mul ebx
		mov ebx, 1234ddh
		div ebx
L8c2c8:
		mov ebx, eax
		mov eax, dword ptr [Ld10e6]
		mul ecx
		; FIXED: LBA2.DOS divides the timers' ticks times their period
		; by 1000 in one div, which faults where the quotient passes 32
		; bits, after 49.7 days of the game's 200 Hz timer. Divide in
		; two steps at L8ce7e, which keeps the quotient's low 32 bits.
IFDEF	FIXES
		call L8ce7e
		nop
		nop
ELSE
		mov ecx, 3e8h
		div ecx
ENDIF
		add eax, ebx
		add eax, dword ptr [Ld10c8]
L8c2e0:
		cmp eax, dword ptr [Ld10c4]
		jae short L8c2ed
		mov eax, dword ptr [Ld10c4]
L8c2ed:
		mov dword ptr [Ld10c4], eax
		pop ebx
		ret
		org	0a6h
L8c2f4:
		cmp dword ptr [Ld10c4], 0h
		je short L8c311
		call L8c25e
		mov dword ptr [Ld10c0], 0h
		mov dword ptr [Ld10c8], eax
L8c311:
		ret
		org	0c4h
L8c312:
		push ds
		; data16 mov ds,WORD PTR cs:0xd10f2
		db	66h,2eh,8eh,1dh
		dd	offset Ld10f2
		inc dword ptr [Ld10c0]
		cmp dword ptr [Ld10ea], 0h
		; ja 0x8c4ad
		db	0fh,87h,7fh,1h,0h,0h
		pusha
		push es
		push fs
		push gs
		mov ebp, esp
		cld
		; data16 mov es,WORD PTR ds:0xd10f2
		db	66h,8eh,5h
		dd	offset Ld10f2
		inc dword ptr [Ld10ea]
		; mov WORD PTR ds:0xd1b04,ss
		db	8ch,15h
		dd	offset Ld1b04
		mov dword ptr [Ld1b08], esp
		; mov ax,ds
		db	66h,8ch,0d8h
		; mov ss,ax
		db	66h,8eh,0d0h
		mov esp, offset Ld1b04
		cmp dword ptr [Ld10d0], 0h
		jne short L8c36e
		cmp word ptr [Ld10d4], 0h
		je short L8c394
L8c36e:
		mov eax, 101h
		; call FWORD PTR ds:0xd10d0
		db	0ffh,1dh
		dd	offset Ld10d0
		mov ecx, 3e8h
		cmp dword ptr [Ld10cc], 0h
		jne short L8c3b5
		mov edx, dword ptr [Ld10e6]
		mov dword ptr [Ld10cc], eax
		jmp short L8c3d5
L8c394:
		mov eax, dword ptr [Ld10c0]
		cmp dword ptr [Ld10cc], 0h
		jne short L8c3af
		mov edx, dword ptr [Ld10e6]
		mov dword ptr [Ld10cc], eax
		jmp short L8c3d5
L8c3af:
		mov ecx, dword ptr [Ld10e6]
L8c3b5:
		mov edx, eax
		sub eax, dword ptr [Ld10cc]
		mov dword ptr [Ld10cc], edx
		xor edx, edx
		mul ecx
		mov edx, eax
		cmp eax, 0f4240h
		jb short L8c3d5
		mov edx, 0f4240h
L8c3d5:
		mov edi, 0h
L8c3da:
		cmp dword ptr [edi+Ld0f80], 2h
		jne short L8c407
		mov eax, dword ptr [edi+Ld0fc0]
		add eax, edx
L8c3eb:
		cmp eax, dword ptr [edi+Ld1000]
		jb short L8c401
		sub eax, dword ptr [edi+Ld1000]
		inc dword ptr [edi+Ld1040]
		jmp short L8c3eb
L8c401:
		mov dword ptr [edi+Ld0fc0], eax
L8c407:
		add edi, 4h
		cmp edi, 40h
		jb short L8c3da
		mov al, 20h
		out 20h, al
		sti
		cmp dword ptr [Ld10ee], 0h
		jg short L8c448
		mov edi, 0h
L8c422:
		cmp dword ptr [edi+Ld1040], 0h
		je short L8c440
		dec dword ptr [edi+Ld1040]
		mov eax, dword ptr [edi+Ld1080]
		push eax
		call dword ptr [edi+Ld0f40]
		jmp short L8c422
L8c440:
		add edi, 4h
		cmp edi, 3ch
		jb short L8c422
L8c448:
		cmp dword ptr [Ld107c], 0h
		je short L8c491
		dec dword ptr [Ld107c]
		; mov ss,WORD PTR ds:0xd1b04
		db	8eh,15h
		dd	offset Ld1b04
		mov esp, dword ptr [Ld1b08]
		dec dword ptr [Ld10ea]
		mov ecx, dword ptr [Ld10d6]
		movzx eax, word ptr [Ld10da]
		mov esp, ebp
		; mov ds,WORD PTR [ebp+0x2c]
		db	8eh,5dh,2ch
		mov dword ptr [ebp+2ch], eax
		mov eax, dword ptr [ebp+28h]
		mov dword ptr [ebp+28h], ecx
		pop gs
		pop fs
		pop es
		pop edi
		pop esi
		pop ebp
		pop ebx
		pop ebx
		pop edx
		pop ecx
		retf
L8c491:
		; mov ss,WORD PTR ds:0xd1b04
		db	8eh,15h
		dd	offset Ld1b04
		mov esp, dword ptr [Ld1b08]
		dec dword ptr [Ld10ea]
		mov esp, ebp
		pop gs
		pop fs
		pop es
		popa
		pop ds
		iretd
L8c4ad:
		push eax
		mov al, 20h
		out 20h, al
		pop eax
		pop ds
		iretd
		org	267h
L8c4b5:
		push ebp
		mov ebp, esp
		pushfd
		cli
		mov al, 34h
		out 43h, al
		mov eax, dword ptr [ebp+8h]
		mov dword ptr [Ld10e2], eax
		jmp short L8c4c8
L8c4c8:
		out 40h, al
		mov al, ah
		jmp short L8c4ce
L8c4ce:
		out 40h, al
		push ebp
		mov ebp, esp
		test byte ptr [ebp+5h], 2h
		cli
		je short L8c4db
		sti
L8c4db:
		pop ebp
		popfd
		leave
		ret
		org	291h
L8c4df:
		push ebp
		mov ebp, esp
		push ebx
		mov eax, 0h
		cmp dword ptr [ebp+8h], 0d68dh
		jae short L8c502
		mov eax, dword ptr [ebp+8h]
		mov ebx, 20bch
		mov ecx, 2710h
		mul ecx
		div ebx
L8c502:
		push eax
		call L8c4b5
		add esp, 4h
		pop ebx
		leave
		ret
		org	2c0h
L8c50e:
		push edi
		push es
		call L79770
		push ds
		pop es
		cld
		mov ecx, 0ffffffffh
		mov edi, 0h
L8c522:
		cmp dword ptr [edi+Ld0f80], 0h
		je short L8c537
		mov eax, dword ptr [edi+Ld1000]
		cmp eax, ecx
		jae short L8c537
		mov ecx, eax
L8c537:
		add edi, 4h
		cmp edi, 40h
		jb short L8c522
		cmp ecx, dword ptr [Ld10e6]
		je short L8c56c
		mov dword ptr [Ld10e6], ecx
		push ecx
		call L8c4df
		add esp, 4h
		mov eax, 0h
		mov edi, offset Ld0fc0
		mov ecx, 10h
		rep stosd
		call L8c2f4
L8c56c:
		call L79760
		pop es
		pop edi
		ret
		push ebx
		push edi
		push es
		pushfd
		cli
		push ds
		pop es
		cld
		; data16 mov WORD PTR ds:0xd10f2,ds
		db	66h,8ch,1dh
		dd	offset Ld10f2
		; data16 mov es,WORD PTR ds:0xd10f2
		db	66h,8eh,5h
		dd	offset Ld10f2
		; call 0x8ce59
		db	0e8h,0cah,8h,0h,0h
		mov dword ptr [Ld10ea], 0h
		mov dword ptr [Ld10ee], 0h
		mov dword ptr [Ld10e6], 0ffffffffh
		mov dword ptr [Ld10f6], 0ffffffffh
		mov eax, 0h
		mov edi, offset Ld0f80
		mov ecx, 10h
		rep stosd
		mov edi, offset Ld0fc0
		mov ecx, 10h
		rep stosd
		mov edi, offset Ld1000
		mov ecx, 10h
		rep stosd
		mov edi, offset Ld1040
		mov ecx, 10h
		rep stosd
		push es
		mov eax, 1684h
		mov ebx, 5h
		xor edi, edi
		; mov es,di
		db	66h,8eh,0c7h
		int 2fh
		mov word ptr [Ld10d0], di
		mov word ptr [Ld10d2], 0h
		; data16 mov WORD PTR ds:0xd10d4,es
		db	66h,8ch,5h
		dd	offset Ld10d4
		pop es
		mov eax, 8h
		push eax
		mov ebx, eax
		mov eax, 200h
		int 31h
		shl ecx, 10h
		mov cx, dx
		pop eax
		push ecx
		mov ah, 35h
		push es
		int 21h
		; mov dx,es
		db	66h,8ch,0c2h
		pop es
		pop ecx
		mov dword ptr [Ld10d6], ebx
		mov word ptr [Ld10da], dx
		mov dword ptr [Ld10de], ecx
		mov eax, 8h
		mov edx, offset L8c312
		; mov bx,cs
		db	66h,8ch,0cbh
		mov ah, 25h
		push ds
		; mov ds,bx
		db	66h,8eh,0dbh
		int 21h
		pop ds
		mov dword ptr [Ld0fbc], 2h
		push 0d68dh
		push 3ch
		call _AIL_set_timer_period
		add esp, 8h
		push ebp
		mov ebp, esp
		test byte ptr [ebp+5h], 2h
		cli
		je short L8c684
		sti
L8c684:
		pop ebp
		popfd
		pop es
		pop edi
		pop ebx
		ret
		org	43ch
L8c68a:
		push ebx
		pushfd
		cli
		push 0h
		call L8c4b5
		add esp, 4h
		mov eax, 8h
		mov edx, dword ptr [Ld10d6]
		movzx ebx, word ptr [Ld10da]
		mov ah, 25h
		push ds
		; mov ds,bx
		db	66h,8eh,0dbh
		int 21h
		pop ds
		push ebp
		mov ebp, esp
		test byte ptr [ebp+5h], 2h
		cli
		je short L8c6bd
		sti
L8c6bd:
		pop ebp
		popfd
		pop ebx
		ret
		org	473h
_AIL_API_get_real_vect:
		push ebp
		mov ebp, esp
		push ebx
		mov eax, dword ptr [ebp+8h]
		push eax
		mov ebx, eax
		mov eax, 200h
		int 31h
		shl ecx, 10h
		mov cx, dx
		pop eax
		push ecx
		mov ah, 35h
		push es
		int 21h
		; mov dx,es
		db	66h,8ch,0c2h
		pop es
		pop ecx
		mov eax, ecx
		pop ebx
		leave
		ret
		org	49bh
_AIL_API_set_real_vect:
		push ebp
		mov ebp, esp
		push ebx
		mov eax, dword ptr [ebp+8h]
		mov ebx, dword ptr [ebp+0ch]
		mov ecx, ebx
		shr ecx, 10h
		mov edx, ebx
		and edx, 0ffffh
		mov ebx, eax
		mov eax, 201h
		int 31h
		pop ebx
		leave
		ret
		org	4beh
L8c70c:
		push ds
		push es
		push eax
		push ebx
		push ecx
		; mov ax,0x9999
		db	66h,0b8h
L8c713	label	byte
		db	99h,99h
		; mov ds,ax
		db	66h,8eh,0d8h
		; mov es,ax
		db	66h,8eh,0c0h
		; mov bx,ss
		db	66h,8ch,0d3h
		mov ecx, esp
		; mov ax,0x9999
		db	66h,0b8h
L8c722	label	byte
		db	99h,99h
		; mov ss,ax
		db	66h,8eh,0d0h
		; mov esp,0x99999999
		db	0bch
L8c728	label	byte
		db	99h,99h,99h,99h
		pushf
		pop ax
		mov word ptr [esp-2h], ax
		; mov WORD PTR [esp-0x4],cs
		db	8ch,4ch,24h,0fch
		; mov WORD PTR [esp-0x6],0x9999
		db	66h,0c7h,44h,24h,0fah
L8c73e	label	byte
		db	99h,99h
		sub esp, 6h
		; mov WORD PTR [esp-0x2],0x9999
		db	66h,0c7h,44h,24h,0feh
L8c748	label	byte
		db	99h,99h
		; mov WORD PTR [esp-0x4],0x9999
		db	66h,0c7h,44h,24h,0fch
L8c74f	label	byte
		db	99h,99h
		sub esp, 4h
		; retfw
		db	66h,0cbh
		; mov ss,bx
		db	66h,8eh,0d3h
		mov esp, ecx
		pop ecx
		pop ebx
		pop eax
		pop es
		pop ds
		iretd
		org	513h
_AIL_API_set_USE16_ISR:
		push ebp
		mov ebp, esp
		add esp, 0ffffffe4h
		push ebx
		push esi
		push edi
		push es
		cmp dword ptr [Ld10f6], 0ffffffffh
		; jne 0x8c971
		db	0fh,85h,0f9h,1h,0h,0h
		mov edx, dword ptr [ebp+0ch]
		mov eax, edx
		and edx, 0ffffh
		shr eax, 10h
		shl eax, 4h
		add eax, edx
		mov dword ptr [ebp-4h], eax
		mov eax, 0h
		mov ecx, 1h
		int 31h
		and eax, 0ffffh
		mov dword ptr [ebp-8h], eax
		mov eax, 7h
		mov ebx, dword ptr [ebp-8h]
		mov cx, word ptr [ebp-2h]
		mov dx, word ptr [ebp-4h]
		int 31h
		mov eax, 8h
		mov ebx, dword ptr [ebp-8h]
		mov ecx, 0h
		mov edx, 0ffffh
		int 31h
		mov eax, 9h
		mov ebx, dword ptr [ebp-8h]
		; mov edx,ds
		db	8ch,0dah
		lar ecx, edx
		shr ecx, 8h
		or cl, 8h
		mov ch, 0h
		int 31h
		mov eax, 0h
		mov ecx, 1h
		int 31h
		and eax, 0ffffh
		mov dword ptr [ebp-0ch], eax
		mov eax, 7h
		mov ebx, dword ptr [ebp-0ch]
		mov cx, word ptr [ebp-2h]
		mov dx, word ptr [ebp-4h]
		int 31h
		mov eax, 8h
		mov ebx, dword ptr [ebp-0ch]
		mov ecx, 0h
		mov edx, 0ffffh
		int 31h
		mov eax, 9h
		mov ebx, dword ptr [ebp-0ch]
		; mov edx,ds
		db	8ch,0dah
		lar ecx, edx
		shr ecx, 8h
		mov ch, 0h
		int 31h
		mov eax, 0h
		mov ecx, 1h
		int 31h
		and eax, 0ffffh
		mov dword ptr [ebp-10h], eax
		mov ecx, offset Ld1104
		and ecx, 0fffffff0h
		mov eax, offset Ld1104
		sub eax, ecx
		mov dword ptr [ebp-14h], eax
		mov eax, 7h
		mov ebx, dword ptr [ebp-10h]
		mov edx, ecx
		and edx, 0ffffh
		shr ecx, 10h
		int 31h
		mov eax, 8h
		mov ebx, dword ptr [ebp-10h]
		mov ecx, 0h
		mov edx, 0ffffh
		int 31h
		mov eax, 9h
		mov ebx, dword ptr [ebp-10h]
		; mov edx,ds
		db	8ch,0dah
		lar ecx, edx
		shr ecx, 8h
		mov ch, 0h
		int 31h
		mov eax, 0h
		mov ecx, 1h
		int 31h
		and eax, 0ffffh
		mov dword ptr [ebp-18h], eax
		mov ecx, offset L8c70c
		and ecx, 0fffffff0h
		mov eax, offset L8c70c
		sub eax, ecx
		mov dword ptr [ebp-1ch], eax
		mov eax, 7h
		mov ebx, dword ptr [ebp-18h]
		mov edx, ecx
		and edx, 0ffffh
		shr ecx, 10h
		int 31h
		mov eax, 8h
		mov ebx, dword ptr [ebp-18h]
		mov ecx, 0ffffh
		mov edx, 0ffffh
		int 31h
		mov eax, 9h
		mov ebx, dword ptr [ebp-18h]
		; mov edx,ds
		db	8ch,0dah
		lar ecx, edx
		shr ecx, 8h
		or cl, 8h
		mov ch, 0c0h
		int 31h
		mov eax, dword ptr [ebp-14h]
		add eax, 200h
		; mov ds:0x8c728,eax
		db	0a3h
		dd	offset L8c728
		mov eax, dword ptr [ebp-10h]
		; mov ds:0x8c722,ax
		db	66h,0a3h
		dd	offset L8c722
		mov eax, dword ptr [ebp-0ch]
		; mov ds:0x8c713,ax
		db	66h,0a3h
		dd	offset L8c713
		mov eax, dword ptr [ebp-8h]
		; mov ds:0x8c748,ax
		db	66h,0a3h
		dd	offset L8c748
		mov eax, dword ptr [ebp+10h]
		; mov ds:0x8c74f,ax
		db	66h,0a3h
		dd	offset L8c74f
		mov eax, 4ah
		add eax, dword ptr [ebp-1ch]
		; mov ds:0x8c73e,ax
		db	66h,0a3h
		dd	offset L8c73e
		mov ebx, dword ptr [ebp+8h]
		mov dword ptr [Ld10f6], ebx
		cmp ebx, 8h
		jb short L8c946
		add ebx, 60h
L8c946:
		add ebx, 8h
		push ebx
		mov eax, 204h
		int 31h
		and ecx, 0ffffh
		mov dword ptr [Ld10fa], ecx
		mov dword ptr [Ld10fe], edx
		pop ebx
		mov eax, 205h
		mov ecx, dword ptr [ebp-18h]
		mov edx, dword ptr [ebp-1ch]
		int 31h
L8c971:
		pop es
		pop edi
		pop esi
		pop ebx
		leave
		ret
		org	729h
_AIL_API_restore_USE16_ISR:
		push ebp
		mov ebp, esp
		push ebx
		push esi
		push edi
		push es
		mov ebx, dword ptr [ebp+8h]
		cmp ebx, 0ffffffffh
		je short L8c9b6
		cmp ebx, dword ptr [Ld10f6]
		jne short L8c9b6
		cmp ebx, 8h
		jb short L8c996
		add ebx, 60h
L8c996:
		add ebx, 8h
		mov eax, 205h
		mov ecx, dword ptr [Ld10fa]
		mov edx, dword ptr [Ld10fe]
		int 31h
		mov dword ptr [Ld10f6], 0ffffffffh
L8c9b6:
		pop es
		pop edi
		pop esi
		pop ebx
		leave
		ret
		pushfd
		pop eax
		cli
		ret
		org	772h
L8c9c0:
		push ebp
		mov ebp, esp
		push dword ptr [ebp+8h]
		push ebp
		mov ebp, esp
		test byte ptr [ebp+5h], 2h
		cli
		je short L8c9d1
		sti
L8c9d1:
		pop ebp
		popfd
		leave
		ret
		mov eax, dword ptr [esp+10h]
		mov dword ptr [eax], esp
		mov eax, dword ptr [esp+14h]
		mov dword ptr [eax], ebp
		mov eax, dword ptr [esp+0ch]
		; mov WORD PTR [eax],ss
		db	8ch,10h
		mov eax, dword ptr [esp+4h]
		add eax, dword ptr [esp+8h]
		and eax, 0fffffffbh
		mov edx, dword ptr [esp]
		add esp, 18h
		sub ebp, esp
		; mov ecx,ds
		db	8ch,0d9h
		; mov ss,ecx
		db	8eh,0d1h
		mov esp, eax
		mov eax, ebp
		mov ebp, esp
		sub esp, eax
		sub esp, 14h
		jmp edx
		push ebp
		mov ebp, esp
		mov ecx, dword ptr [esp+4h]
		mov eax, dword ptr [ebp+8h]
		mov edx, dword ptr [ebp+0ch]
		mov ebp, dword ptr [ebp+10h]
		add edx, 18h
		; mov ss,eax
		db	8eh,0d0h
		mov esp, edx
		sub esp, 0ch
		jmp ecx
		org	7d9h
_AIL_API_call_driver:
		push ebp
		mov ebp, esp
		add esp, 0ffffffc4h
		push ebx
		push esi
		push edi
		push ds
		push es
		call L79770
		cld
		mov ecx, 32h
		push ds
		pop es
		lea edi, dword ptr [ebp-3ah]
		mov eax, 0h
		push ecx
		and ecx, 3h
		rep stosb
		pop ecx
		shr ecx, 2h
		rep stosd
		mov word ptr [ebp-16h], 0h
		mov word ptr [ebp-18h], 0h
		pushf
		pop ax
		mov word ptr [ebp-1ah], ax
		mov eax, dword ptr [ebp+0ch]
		mov word ptr [ebp-1eh], ax
		mov ebx, dword ptr [ebp+10h]
		cmp ebx, 0h
		je short L8ca96
		mov cx, word ptr [ebx+4h]
		mov dx, word ptr [ebx+6h]
		mov si, word ptr [ebx+8h]
		mov di, word ptr [ebx+0ah]
		mov word ptr [ebp-22h], cx
		mov word ptr [ebp-26h], dx
		mov word ptr [ebp-36h], si
		mov word ptr [ebp-3ah], di
L8ca96:
		mov ebx, dword ptr [ebp+8h]
		mov ebx, dword ptr [ebx+8h]
		movsx ebx, word ptr [ebx+32h]
		mov word ptr [ebp-2ah], bx
		mov eax, 300h
		mov ebx, 66h
		mov ecx, 0h
		lea edi, dword ptr [ebp-3ah]
		int 31h
		mov ebx, dword ptr [ebp+14h]
		cmp ebx, 0h
		je short L8caef
		mov ax, word ptr [ebp-1eh]
		mov cx, word ptr [ebp-22h]
		mov dx, word ptr [ebp-26h]
		mov si, word ptr [ebp-36h]
		mov di, word ptr [ebp-3ah]
		mov word ptr [ebx], ax
		mov word ptr [ebx+4h], cx
		mov word ptr [ebx+6h], dx
		mov word ptr [ebx+8h], si
		mov word ptr [ebx+0ah], di
		mov ax, word ptr [ebp-2ah]
		mov word ptr [ebx+2h], ax
L8caef:
		movsx eax, word ptr [ebp-1eh]
		push eax
		call L79760
		pop eax
		pop es
		pop ds
		pop edi
		pop esi
		pop ebx
		leave
		ret
		org	8b3h
L8cb01:
		mov eax, dword ptr [Ld10ea]
		ret
		org	8b9h
_AIL_API_register_timer:
		push ebp
		mov ebp, esp
		call L79770
		mov eax, 0h
L8cb14:
		cmp dword ptr [eax+Ld0f80], 0h
		je short L8cb2c
		add eax, 4h
		cmp eax, 3ch
		jb short L8cb14
		mov eax, 0ffffffffh
		jmp short L8cb3f
L8cb2c:
		mov dword ptr [eax+Ld0f80], 1h
		mov ecx, dword ptr [ebp+8h]
		mov dword ptr [eax+Ld0f40], ecx
L8cb3f:
		push eax
		call L79760
		pop eax
		leave
		ret
		org	8fah
_AIL_API_set_timer_user:
		push ebp
		mov ebp, esp
		call L79770
		mov ecx, dword ptr [ebp+8h]
		cmp ecx, 0ffffffffh
		je short L8cb61
		mov eax, dword ptr [ebp+0ch]
		xchg dword ptr [ecx+Ld1080], eax
L8cb61:
		push eax
		call L79760
		pop eax
		leave
		ret
		org	91ch
_AIL_API_release_timer_handle:
		push ebp
		mov ebp, esp
		call L79770
		mov eax, dword ptr [ebp+8h]
		cmp eax, 0ffffffffh
		je short L8cb84
		mov dword ptr [eax+Ld0f80], 0h
L8cb84:
		call L79760
		leave
		ret
		org	93dh
_AIL_API_release_all_timers:
		push esi
		call L79770
		mov esi, 38h
L8cb96:
		push esi
		call _AIL_release_timer_handle
		add esp, 4h
		sub esi, 4h
		jge short L8cb96
		call L79760
		pop esi
		ret
		org	95dh
_AIL_API_start_timer:
		push ebp
		mov ebp, esp
		call L79770
		mov ecx, dword ptr [ebp+8h]
		cmp ecx, 0ffffffffh
		je short L8cbce
		cmp dword ptr [ecx+Ld0f80], 1h
		jne short L8cbce
		mov dword ptr [ecx+Ld0f80], 2h
L8cbce:
		call L79760
		leave
		ret
		org	987h
_AIL_API_start_all_timers:
		push esi
		call L79770
		mov esi, 38h
L8cbe0:
		push esi
		call _AIL_start_timer
		add esp, 4h
		sub esi, 4h
		jge short L8cbe0
		call L79760
		pop esi
		ret
		org	9a7h
_AIL_API_stop_timer:
		push ebp
		mov ebp, esp
		call L79770
		mov ecx, dword ptr [ebp+8h]
		cmp ecx, 0ffffffffh
		je short L8cc18
		cmp dword ptr [ecx+Ld0f80], 2h
		jne short L8cc18
		mov dword ptr [ecx+Ld0f80], 1h
L8cc18:
		call L79760
		leave
		ret
		org	9d1h
_AIL_API_stop_all_timers:
		push esi
		call L79770
		mov esi, 38h
L8cc2a:
		push esi
		call _AIL_stop_timer
		add esp, 4h
		sub esi, 4h
		jge short L8cc2a
		call L79760
		pop esi
		ret
		org	9f1h
_AIL_API_set_timer_period:
		push ebp
		mov ebp, esp
		push ebx
		push esi
		push edi
		call L79770
		mov ecx, dword ptr [ebp+8h]
		mov eax, dword ptr [ebp+0ch]
		mov dword ptr [ecx+Ld1000], eax
		mov dword ptr [ecx+Ld0fc0], 0h
		call L8c50e
		call L79760
		pop edi
		pop esi
		pop ebx
		leave
		ret
		org	0a21h
_AIL_API_set_timer_frequency:
		push ebp
		mov ebp, esp
		call L79770
		mov edx, 0h
		mov eax, 0f4240h
		mov ecx, dword ptr [ebp+0ch]
		div ecx
		push eax
		push dword ptr [ebp+8h]
		call _AIL_set_timer_period
		add esp, 8h
		call L79760
		leave
		ret
		org	0a4bh
_AIL_API_set_timer_divisor:
		push ebp
		mov ebp, esp
		call L79770
		cmp dword ptr [ebp+0ch], 0h
		jne short L8ccae
		mov eax, 0d68dh
		jmp short L8ccc2
L8ccae:
		mov eax, 2710h
		mov edx, 0h
		mov ecx, 2e9ch
		mul dword ptr [ebp+0ch]
		div ecx
L8ccc2:
		push eax
		push dword ptr [ebp+8h]
		call _AIL_set_timer_period
		add esp, 8h
		call L79760
		leave
		ret
		org	0a87h
_AIL_API_interrupt_divisor:
		mov eax, dword ptr [Ld10e2]
		ret
		org	0a8dh
L8ccdb:
		push ebp
		mov ebp, esp
		push ebx
		push edx
		mov ah, 3dh
		mov al, byte ptr [ebp+0ch]
		mov edx, dword ptr [ebp+8h]
		int 21h
		jae short L8ccf0
		mov ax, 0ffffh
L8ccf0:
		movsx eax, ax
		pop edx
		pop ebx
		pop ebp
		ret
		org	0aa9h
L8ccf7:
		push ebp
		mov ebp, esp
		push ebx
		push edx
		mov ah, 3ch
		mov edx, dword ptr [ebp+8h]
		xor ecx, ecx
		int 21h
		jae short L8cd0b
		mov ax, 0ffffh
L8cd0b:
		movsx eax, ax
		pop edx
		pop ebx
		pop ebp
		ret
		org	0bb7h
L8ce05:
		push ebp
		mov ebp, esp
		push ebx
		mov ah, 3eh
		mov ebx, dword ptr [ebp+8h]
		int 21h
		pop ebx
		pop ebp
		ret
		or eax, 4d0a0d0ah
		; imul ebp,DWORD PTR [ebp+eiz*2+0x73],0x756f5320
		db	69h,6ch,65h,73h,20h,53h,6fh,75h
		outsb
		and byte ptr fs:[ebx+79h], dl
		; jae 0x8ce9b
		db	73h,74h
		; gs ins DWORD PTR es:[edi],dx
		db	65h,6dh
		or eax, 706f430ah
		; jns 0x8cea2
		db	79h,72h
		imul esp, dword ptr [edi+68h], 43282074h
		sub dword ptr [eax], esp
		xor dword ptr [ecx], edi
		cmp dword ptr [ecx], esi
		sub eax, 52203739h
		inc ecx
		inc esp
		and byte ptr [edi+61h], al
		insd
		and byte ptr gs:[edi+ebp*2+6fh], dl
		insb
		; jae 0x8ce7c
		db	73h,2ch
		and byte ptr [ecx+6eh], cl
		; arpl WORD PTR [esi],ebp
		db	63h,2eh
		; or eax,0x680a0d0a
		db	0dh,0ah,0dh,0ah
L8ce59	label	byte
		db	68h
		; or al,0x1b
		dd	offset Ld1b0c
		push offset Ld0f40
		call _AIL_vmm_lock_range
		add esp, 8h
		push offset L8ce59
		push offset L8c250
		call _AIL_vmm_lock_range
		; add esp,0x8
		db	83h,0c4h
L8ce7c	label	byte
		db	8h
		ret
		org	0ac4h
L8cd12:
		push ebp
		mov ebp, esp
		push ebx
		push edx
		push ecx
		mov ax, 3d01h
		mov edx, dword ptr [ebp+8h]
		int 21h
		jae short L8cd3d
		cmp ax, 2h
		je short L8cd30
L8cd29:
		mov eax, 0ffffffffh
		jmp short L8cd4c
L8cd30:
		mov ah, 3ch
		xor ecx, ecx
		int 21h
		jb short L8cd29
		movsx eax, ax
		jmp short L8cd4c
L8cd3d:
		movsx ebx, ax
		xor edx, edx
		xor ecx, ecx
		mov ax, 4202h
		int 21h
		mov eax, ebx
L8cd4c:
		pop ecx
		pop edx
		pop ebx
		pop ebp
		ret
		org	0b03h
L8cd51:
		push ebp
		mov ebp, esp
		push ebx
		push ecx
		push edx
		mov edx, dword ptr [ebp+0ch]
L8cd5a:
		mov ah, 3fh
		mov ecx, dword ptr [ebp+10h]
		cmp ecx, 0ffffh
		jbe short L8cd6c
		mov ecx, 0f000h
L8cd6c:
		mov ebx, dword ptr [ebp+8h]
		push ecx
		push edx
		int 21h
		pop edx
		pop ecx
		jb short L8cd89
		and eax, 0ffffh
		je short L8cd89
		add edx, eax
		cmp eax, ecx
		jb short L8cd89
		sub dword ptr [ebp+10h], eax
		jne short L8cd5a
L8cd89:
		sub edx, dword ptr [ebp+0ch]
		mov eax, edx
		pop edx
		pop ecx
		pop ebx
		pop ebp
		ret
		org	0b45h
L8cd93:
		push ebp
		mov ebp, esp
		push ebx
		push ecx
		push edx
		mov edx, dword ptr [ebp+0ch]
L8cd9c:
		mov ah, 40h
		mov ecx, dword ptr [ebp+10h]
		cmp ecx, 0ffffh
		jbe short L8cdae
		mov ecx, 0f000h
L8cdae:
		mov ebx, dword ptr [ebp+8h]
		push ecx
		push edx
		int 21h
		pop edx
		pop ecx
		jb short L8cdcb
		and eax, 0ffffh
		je short L8cdcb
		add edx, eax
		cmp eax, ecx
		jb short L8cdcb
		sub dword ptr [ebp+10h], eax
		jne short L8cd9c
L8cdcb:
		sub edx, dword ptr [ebp+0ch]
		mov eax, edx
		pop edx
		pop ecx
		pop ebx
		pop ebp
		ret
		org	0b87h
L8cdd5:
		mov ax, 4200h
L8cdd9:
		push ebp
		mov ebp, esp
		push ebx
		push ecx
		push edx
		mov ebx, dword ptr [ebp+8h]
		movzx edx, word ptr [ebp+0ch]
		movzx ecx, word ptr [ebp+0eh]
		int 21h
		shl edx, 10h
		mov dx, ax
		mov eax, edx
		pop ecx
		pop edx
		pop ebx
		pop ebp
		ret
		org	0babh
L8cdf9:
		mov ax, 4201h
		jmp short L8cdd9
		org	0bb1h
L8cdff:
		mov ax, 4202h
		jmp short L8cdd9
IFDEF	FIXES
		org	0c30h
L8ce7e:
		mov ecx, 3e8h
		push eax
		mov eax, edx
		xor edx, edx
		div ecx
		pop eax
		div ecx
		ret
ENDIF
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Ld0f40	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld0f80	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld0fbc	label	byte
		db	0h,0h,0h,0h
Ld0fc0	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld1000	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld1040	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld107c	label	byte
		db	0h,0h,0h,0h
Ld1080	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld10c0	label	byte
		db	0h,0h,0h,0h
Ld10c4	label	byte
		db	0h,0h,0h,0h
Ld10c8	label	byte
		db	0h,0h,0h,0h
Ld10cc	label	byte
		db	0h,0h,0h,0h
Ld10d0	label	byte
		db	0h,0h
Ld10d2	label	byte
		db	0h,0h
Ld10d4	label	byte
		db	0h,0h
Ld10d6	label	byte
		db	0h,0h,0h,0h
Ld10da	label	byte
		db	0h,0h,0h,0h
Ld10de	label	byte
		db	0h,0h,0h,0h
Ld10e2	label	byte
		db	0h,0h,0h,0h
Ld10e6	label	byte
		db	0h,0h,0h,0h
Ld10ea	label	byte
		db	0h,0h,0h,0h
Ld10ee	label	byte
		db	0h,0h,0h,0h
Ld10f2	label	byte
		db	0h,0h,0h,0h
Ld10f6	label	byte
		db	0h,0h,0h,0h
Ld10fa	label	byte
		db	0h,0h,0h,0h
Ld10fe	label	byte
		db	0h,0h,0h,0h,0h,0h
Ld1104	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld1b04	label	byte
		db	0h,0h,0h,0h
Ld1b08	label	byte
		db	0h,0h,0h,0h
Ld1b0c	label	byte
		db	0h,2h,4h,6h,8h,0ah,0ch,0eh,10h,12h,14h,16h,18h,1ah,1ch,1eh
		db	20h,22h,24h,26h,28h,2ah,2ch,2eh,30h,32h,34h,36h,38h,3ah,3ch,3eh
		db	40h,42h,44h,46h,48h,4ah,4ch,4eh,50h,52h,54h,56h,58h,5ah,5ch,5eh
		db	60h,62h,64h,66h,68h,6ah,6ch,6eh,70h,72h,74h,76h,78h,7ah,7ch,80h
		db	80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h
		db	80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h
		db	80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h
		db	80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h,80h
_DATA		ends
		end
