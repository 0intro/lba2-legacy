; smkmss.asm: Smacker 3.0h's sound through MSS, SMACKSOUNDUSEMSS, _TEXT
; at 0x8b67b (1452 bytes), _DATA at 0xd08e0 (20 bytes), _BSS at 0x11fc10
; (36 bytes) in LBA2.DOS, written from it for WASM.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
_BSS		segment	byte public use32 'BSS'
_BSS		ends
_DATA		segment	byte public use32 'DATA'
		extrn	L11f910:byte
		extrn	L11f914:byte
		extrn	L11f918:byte
		extrn	L11f91c:byte
		extrn	Lcf914:byte
		extrn	Lcf918:byte
		extrn	Lcf91c:byte
		extrn	Lcf920:byte
		extrn	Ld08fc:byte
_DATA		ends
DGROUP		group	_DATA, _BSS
		public	L11fc10
		public	L11fc14
		public	L11fc18
		public	L11fc1c
		public	L11fc20
		public	L11fc30
		public	L8b720
		public	L8b790
		public	L8b7a0
		public	L8b7b0
		public	L8b830
		public	L8b860
		public	L8ba40
		public	L8bad0
		public	L8bb20
		public	Ld08e0
		public	Ld08e4
		public	Ld08e8
		public	Ld08ec
		public	Ld08f0
		public	SMACKSOUNDUSEMSS
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	L6c3b0:near
		extrn	L8c25e:near
		extrn	RADFREE:near
		extrn	RADMALLOC:near
		extrn	_AIL_allocate_sample_handle:near
		extrn	_AIL_end_sample:near
		extrn	_AIL_init_sample:near
		extrn	_AIL_install_DIG_driver_image:near
		extrn	_AIL_load_sample_buffer:near
		extrn	_AIL_minimum_sample_buffer_size:near
		extrn	_AIL_release_sample_handle:near
		extrn	_AIL_sample_buffer_info:near
		extrn	_AIL_sample_buffer_ready:near
		extrn	_AIL_set_preference:near
		extrn	_AIL_set_sample_pan:near
		extrn	_AIL_set_sample_playback_rate:near
		extrn	_AIL_set_sample_type:near
		extrn	_AIL_set_sample_user_data:near
		extrn	_AIL_set_sample_volume:near
		extrn	_AIL_vmm_lock:near
		extrn	_AIL_vmm_unlock:near
		org	4a5h
L8bb20:
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov esi, dword ptr [Ld08e0]
		test esi, esi
		; je 0x8bc20
		db	0fh,84h,0ech,0h,0h,0h
L8bb34:
		push 0h
		push 0h
		push 0h
		push 0h
		mov edx, dword ptr [esi+40h]
		push edx
		call _AIL_sample_buffer_info
		add esp, 14h
		test eax, eax
		je short L8bb53
		mov dword ptr [esi+58h], 1h
L8bb53:
		mov eax, dword ptr [esi+10h]
		cmp eax, dword ptr [esi+74h]
		ja short L8bb6e
		cmp dword ptr [esi+4ch], 0h
		; je 0x8bc15
		db	0fh,84h,0b0h,0h,0h,0h
		cmp eax, 3h
		; jbe 0x8bc15
		db	0fh,86h,0a7h,0h,0h,0h
L8bb6e:
		mov ebp, dword ptr [esi+40h]
		push ebp
		call _AIL_sample_buffer_ready
		add esp, 4h
		mov ebp, eax
		cmp eax, 1h
		; ja 0x8bc15
		db	0fh,87h,90h,0h,0h,0h
		call dword ptr [Ld08f0]
		mov edi, dword ptr [esi+10h]
		mov dword ptr [esp], eax
		; and di,0xfffc
		db	66h,83h,0e7h,0fch
		mov eax, dword ptr [esi+44h]
		cmp edi, eax
		; jbe 0x8bba2
		db	76h,6h
		mov edi, eax
		; and di,0xfffc
		db	66h,83h,0e7h,0fch
L8bba2:
		mov edx, dword ptr [esi+ebp*4+64h]
		push edx
		mov ebx, dword ptr [esi+8h]
		push ebx
		mov ecx, dword ptr [esi]
		push ecx
		mov eax, dword ptr [esi+4h]
		push eax
		push edi
		call L6c3b0
		mov edx, dword ptr [esi+7ch]
		mov dword ptr [esi+8h], eax
		test edx, edx
		je short L8bbda
		push 0h
		push 0h
		push 0h
		push 0h
		mov ebx, dword ptr [esi+40h]
		push ebx
		call _AIL_sample_buffer_info
		add esp, 14h
		test eax, eax
		je short L8bbf2
L8bbda:
		mov eax, dword ptr [esp]
		mov dword ptr [esi+7ch], eax
		mov ecx, dword ptr [esi+60h]
		mov eax, dword ptr [esi+78h]
		mov dword ptr [esi+78h], 0h
		add ecx, eax
		mov dword ptr [esi+60h], ecx
L8bbf2:
		push edi
		mov eax, dword ptr [esi+ebp*4+64h]
		push eax
		push ebp
		mov edx, dword ptr [esi+40h]
		push edx
		call _AIL_load_sample_buffer
		mov ebx, dword ptr [esi+78h]
		mov ecx, dword ptr [esi+10h]
		add ebx, edi
		sub ecx, edi
		mov dword ptr [esi+78h], ebx
		add esp, 10h
		mov dword ptr [esi+10h], ecx
L8bc15:
		mov esi, dword ptr [esi+3ch]
		test esi, esi
		jne near ptr L8bb34
L8bc20:
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		ret
		org	455h
L8bad0:
		push esi
		push edi
		mov esi, dword ptr [esp+0ch]
		call L8bb20
		cmp dword ptr [esi+7ch], 0h
		jne short L8bae6
		mov eax, dword ptr [esi+78h]
		jmp short L8baff
L8bae6:
		call dword ptr [Ld08f0]
		mov ecx, eax
		mov ebx, dword ptr [esi+7ch]
		mov eax, dword ptr [esi+14h]
		sub ecx, ebx
		mov ebx, 3e8h
		mul ecx
		div ebx
L8baff:
		mov edi, dword ptr [esi+78h]
		mov ecx, eax
		cmp eax, edi
		jbe short L8bb12
		mov dword ptr [esi+7ch], 0h
		mov ecx, dword ptr [esi+78h]
L8bb12:
		mov eax, dword ptr [esi+60h]
		add eax, ecx
		pop edi
		pop esi
		ret 4h
		org	1e5h
L8b860:
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+14h]
		mov edx, dword ptr [Ld08e4]
		test edx, edx
		jne near ptr L8b94a
		cmp dword ptr [Ld08e8], 0h
		je near ptr L8b92f
		cmp dword ptr [Ld08ec], 0h
		je near ptr L8b92f
		push edx
		push 6h
		call _AIL_set_preference
		add esp, 8h
		test byte ptr [esp+10h], 20h
		jne short L8b8a7
		cmp dword ptr [esi+54h], 0h
		je short L8b8ae
L8b8a7:
		mov eax, 1h
		jmp short L8b8b0
L8b8ae:
		xor eax, eax
L8b8b0:
		push eax
		push 7h
		call _AIL_set_preference
		mov ebp, dword ptr [esi+50h]
		add esp, 8h
		test ebp, ebp
		setne al
		and eax, 0ffh
		push eax
		push 8h
		call _AIL_set_preference
		add esp, 8h
		push 0h
		mov eax, dword ptr [L11fc18]
		push eax
		mov edx, dword ptr [Ld08ec]
		push edx
		call _AIL_install_DIG_driver_image
		add esp, 0ch
		mov dword ptr [Ld08e4], eax
		test eax, eax
		jne short L8b92f
		push eax
		mov ebx, dword ptr [L11fc1c]
		push ebx
		mov ecx, dword ptr [L11fc14]
		push ecx
		call _AIL_install_DIG_driver_image
		add esp, 0ch
		mov dword ptr [Ld08e4], eax
		test eax, eax
		jne short L8b92f
		push eax
		mov edi, dword ptr [L11fc20]
		push edi
		mov ebp, dword ptr [L11fc10]
		push ebp
		call _AIL_install_DIG_driver_image
		add esp, 0ch
		mov dword ptr [Ld08e4], eax
L8b92f:
		cmp dword ptr [Ld08e4], 0h
		jne short L8b94a
		mov ecx, 0ffffffffh
		xor al, al
		mov dword ptr [Ld08e4], ecx
		jmp near ptr L8ba34
L8b94a:
		cmp dword ptr [Ld08e4], 0ffffffffh
		jne short L8b95b
		xor al, al
		pop ebp
		pop edi
		pop esi
		ret 8h
L8b95b:
		cmp dword ptr [esi+50h], 0h
		je short L8b975
		cmp dword ptr [esi+54h], 0h
		je short L8b96e
		mov eax, 3h
		jmp short L8b984
L8b96e:
		mov eax, 1h
		jmp short L8b984
L8b975:
		cmp dword ptr [esi+54h], 0h
		je short L8b982
		mov eax, 2h
		jmp short L8b984
L8b982:
		xor eax, eax
L8b984:
		push eax
		mov ebp, dword ptr [esi+48h]
		push ebp
		mov eax, dword ptr [Ld08e4]
		push eax
		call _AIL_minimum_sample_buffer_size
		add eax, 3h
		and al, 0fch
		mov dword ptr [esi+74h], eax
		mov eax, dword ptr [esi+14h]
		shr eax, 2h
		add eax, 0fffh
		xor al, al
		and ah, 0f0h
		mov dword ptr [esi+44h], eax
		mov eax, dword ptr [esi+74h]
		mov edx, dword ptr [esi+44h]
		add esp, 0ch
		cmp eax, edx
		jbe short L8b9bf
		mov dword ptr [esi+44h], eax
L8b9bf:
		mov eax, dword ptr [esi+44h]
		add eax, eax
		push eax
		call RADMALLOC
		mov dword ptr [esi+64h], eax
		test eax, eax
		jne short L8b9d9
		xor al, al
		pop ebp
		pop edi
		pop esi
		ret 8h
L8b9d9:
		mov eax, dword ptr [esi+44h]
		add eax, eax
		push eax
		mov ecx, dword ptr [esi+64h]
		push ecx
		call _AIL_vmm_lock
		add esp, 8h
		mov edi, dword ptr [Ld08e4]
		push edi
		call _AIL_allocate_sample_handle
		add esp, 4h
		mov dword ptr [esi+40h], eax
		test eax, eax
		jne short L8ba12
		mov ebx, dword ptr [esi+64h]
		push ebx
		call RADFREE
		xor al, al
		pop ebp
		pop edi
		pop esi
		ret 8h
L8ba12:
		mov eax, dword ptr [esi+64h]
		mov edx, dword ptr [esi+44h]
		add eax, edx
		mov dword ptr [esi+68h], eax
		mov eax, esi
		call L8ba40
		mov eax, dword ptr [Ld08e0]
		mov dword ptr [Ld08e0], esi
		mov dword ptr [esi+3ch], eax
		mov al, 1h
L8ba34:
		pop ebp
		pop edi
		pop esi
		ret 8h
		org	3c5h
L8ba40:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		mov ebx, eax
		mov edx, dword ptr [eax+40h]
		push edx
		call _AIL_init_sample
		mov ecx, dword ptr [ebx+50h]
		add esp, 4h
		test ecx, ecx
		setne al
		and eax, 0ffh
		push eax
		test ecx, ecx
		je short L8ba79
		cmp dword ptr [ebx+54h], 0h
		je short L8ba72
		mov eax, 3h
		jmp short L8ba88
L8ba72:
		mov eax, 1h
		jmp short L8ba88
L8ba79:
		cmp dword ptr [ebx+54h], 0h
		je short L8ba86
		mov eax, 2h
		jmp short L8ba88
L8ba86:
		xor eax, eax
L8ba88:
		push eax
		mov edx, dword ptr [ebx+40h]
		push edx
		call _AIL_set_sample_type
		add esp, 0ch
		mov ecx, dword ptr [ebx+48h]
		push ecx
		mov esi, dword ptr [ebx+40h]
		push esi
		call _AIL_set_sample_playback_rate
		add esp, 8h
		push ebx
		push 0h
		mov edi, dword ptr [ebx+40h]
		push edi
		call _AIL_set_sample_user_data
		add esp, 0ch
		; push 0x7f
		db	6ah,7fh
		mov eax, dword ptr [ebx+40h]
		push eax
		call _AIL_set_sample_volume
		add esp, 8h
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	135h
L8b7b0:
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+10h]
		cmp dword ptr [Ld08e0], 0h
		je short L8b824
		mov ebx, dword ptr [esi+40h]
		push ebx
		call _AIL_end_sample
		add esp, 4h
		mov ecx, dword ptr [esi+40h]
		push ecx
		call _AIL_release_sample_handle
		mov eax, dword ptr [esi+44h]
		add esp, 4h
		add eax, eax
		push eax
		mov edi, dword ptr [esi+64h]
		push edi
		call _AIL_vmm_unlock
		add esp, 8h
		mov ebp, dword ptr [esi+64h]
		push ebp
		call RADFREE
		mov eax, dword ptr [Ld08e0]
		cmp esi, eax
		jne short L8b806
		mov eax, dword ptr [eax+3ch]
		mov dword ptr [Ld08e0], eax
		jmp short L8b824
L8b806:
		cmp dword ptr [eax+3ch], 0h
		je short L8b824
L8b80c:
		mov ecx, dword ptr [eax+3ch]
		cmp esi, ecx
		jne short L8b81b
		mov esi, dword ptr [ecx+3ch]
		mov dword ptr [eax+3ch], esi
		jmp short L8b824
L8b81b:
		mov eax, dword ptr [eax+3ch]
		cmp dword ptr [eax+3ch], 0h
		jne short L8b80c
L8b824:
		pop ebp
		pop edi
		pop esi
		ret 4h
		org	1b5h
L8b830:
		mov ebx, dword ptr [esp+4h]
		mov edx, dword ptr [ebx+40h]
		push edx
		call _AIL_end_sample
		mov dword ptr [ebx+60h], 0h
		add esp, 4h
		mov dword ptr [ebx+78h], 0h
		mov eax, ebx
		mov dword ptr [ebx+7ch], 0h
		call L8ba40
		ret 4h
		org	5h
SMACKSOUNDUSEMSS:
		push esi
		push edi
		push ebp
		mov edx, dword ptr [Ld08f0]
		test edx, edx
		jne short L8b6f7
		mov ebx, offset L8bb20
		mov ecx, offset L8b860
		mov esi, offset L8b7b0
		mov edi, offset L8bad0
		mov ebp, offset L8b830
		mov dword ptr [Lcf91c], edx
		mov dword ptr [L11f914], ebx
		mov dword ptr [Lcf914], ecx
		mov dword ptr [L11f91c], esi
		mov dword ptr [L11f918], edi
		mov dword ptr [L11f910], ebp
		mov dword ptr [Lcf918], ebp
		mov ebx, offset L8b720
		mov ecx, offset L8b790
		mov esi, offset L8b7a0
		mov dword ptr [Lcf920], ebx
		mov dword ptr [Ld08fc], ecx
		mov dword ptr [Ld08f0], esi
		mov dword ptr [L11fc30], ecx
L8b6f7:
		cmp dword ptr [Ld08e0], 0h
		jne short L8b70d
		mov eax, dword ptr [esp+10h]
		mov dword ptr [Ld08e4], eax
		mov al, 1h
		jmp short L8b70f
L8b70d:
		xor al, al
L8b70f:
		pop ebp
		pop edi
		pop esi
		ret 4h
		org	0a5h
L8b720:
		mov eax, dword ptr [esp+8h]
		cmp eax, 8000h
		jbe short L8b730
		mov eax, 8000h
L8b730:
		mov ebx, 8000h
		mov ecx, 4f6h
		mul ecx
		div ebx
		mov ebx, 0ah
		add eax, 5h
		xor edx, edx
		div ebx
		push eax
		mov eax, dword ptr [esp+10h]
		mov edx, dword ptr [eax+40h]
		push edx
		mov ebx, 10000h
		call _AIL_set_sample_volume
		add esp, 8h
		mov ecx, 4f6h
		mov eax, dword ptr [esp+4h]
		mul ecx
		div ebx
		mov ebx, 0ah
		add eax, 5h
		xor edx, edx
		div ebx
		push eax
		mov eax, dword ptr [esp+10h]
		mov ebx, dword ptr [eax+40h]
		push ebx
		call _AIL_set_sample_pan
		add esp, 8h
		ret 0ch
		org	115h
L8b790:
		ret
		org	125h
L8b7a0:
		jmp near ptr L8c25e
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Ld08e0	label	byte
		db	0h,0h,0h,0h
Ld08e4	label	byte
		db	0h,0h,0h,0h
Ld08e8	label	byte
		db	0h,0h,0h,0h
Ld08ec	label	byte
		db	0h,0h,0h,0h
Ld08f0	label	byte
		db	0h,0h,0h,0h
_DATA		ends
_BSS		segment	byte public use32 'BSS'
		assume	ds:DGROUP
L11fc10	label	byte
		db	4 dup (?)
L11fc14	label	byte
		db	4 dup (?)
L11fc18	label	byte
		db	4 dup (?)
L11fc1c	label	byte
		db	4 dup (?)
L11fc20	label	byte
		db	16 dup (?)
L11fc30	label	byte
		db	4 dup (?)
_BSS		ends
		end
