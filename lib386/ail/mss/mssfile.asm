; mssfile.asm: MSS 3.6B's file reading, AIL_vmm_lock and its kin, _TEXT
; at 0x6feca (1382 bytes), _DATA at 0xcf998 (12 bytes) in LBA2.DOS,
; written from it for WASM.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		extrn	Lcf9a8:byte
_DATA		ends
DGROUP		group	_DATA
		public	L6fed0
		public	L6ff60
		public	L6fff0
		public	L700f0
		public	L70150
		public	L702e0
		public	L70320
		public	L703b0
		public	L703e0
		public	L70410
		public	L70420
		public	Lcf998
		public	Lcf99c
		public	Lcf9a0
		public	_AIL_vmm_lock
		public	_AIL_vmm_lock_range
		public	_AIL_vmm_unlock
		public	_AIL_vmm_unlock_range
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	L8ccdb:near
		extrn	L8ccf7:near
		extrn	L8cd12:near
		extrn	L8cd51:near
		extrn	L8cd93:near
		extrn	L8cdd5:near
		extrn	L8cdff:near
		extrn	L8ce05:near
		org	96h
L6ff60:
		push ebx
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+1ch]
		mov ebx, dword ptr [esp+14h]
		xor edx, edx
		push ebx
		mov dword ptr [Lcf998], edx
		call L8ccf7
		mov ebx, eax
		add esp, 4h
		test eax, eax
		je short L6ff88
		cmp eax, 0ffffffffh
		jne short L6ff9a
L6ff88:
		mov ebp, 4h
		xor eax, eax
		mov dword ptr [Lcf998], ebp
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L6ff9a:
		push esi
		mov ecx, dword ptr [esp+1ch]
		push ecx
		push eax
		call L8cd93
		add esp, 0ch
		cmp eax, esi
		je short L6ffbf
		mov edi, 4h
		xor eax, eax
		mov dword ptr [Lcf998], edi
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L6ffbf:
		cmp esi, esi
		je short L6ffd5
		mov esi, 6h
		xor eax, eax
		mov dword ptr [Lcf998], esi
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L6ffd5:
		push ebx
		call L8ce05
		mov eax, 1h
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6h
L6fed0:
		push ebx
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+1ch]
		mov ebx, dword ptr [esp+14h]
		xor edx, edx
		push ebx
		mov dword ptr [Lcf998], edx
		call L8cd12
		mov ebx, eax
		add esp, 4h
		test eax, eax
		je short L6fef8
		cmp eax, 0ffffffffh
		jne short L6ff0a
L6fef8:
		mov ebp, 4h
		xor eax, eax
		mov dword ptr [Lcf998], ebp
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L6ff0a:
		push esi
		mov ecx, dword ptr [esp+1ch]
		push ecx
		push eax
		call L8cd93
		add esp, 0ch
		cmp eax, esi
		je short L6ff2f
		mov edi, 4h
		xor eax, eax
		mov dword ptr [Lcf998], edi
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L6ff2f:
		cmp esi, esi
		je short L6ff45
		mov esi, 6h
		xor eax, eax
		mov dword ptr [Lcf998], esi
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L6ff45:
		push ebx
		call L8ce05
		mov eax, 1h
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	556h
L70420:
		mov edx, dword ptr [esp+4h]
		mov eax, dword ptr [Lcf99c]
		mov dword ptr [Lcf99c], edx
		ret
		org	546h
L70410:
		mov edx, dword ptr [esp+4h]
		mov eax, dword ptr [Lcf9a0]
		mov dword ptr [Lcf9a0], edx
		ret
		org	516h
L703e0:
		push ebx
		push esi
		mov esi, dword ptr [esp+0ch]
		add esi, 4h
		push esi
		call dword ptr [Lcf99c]
		mov ebx, eax
		test eax, eax
		je short L70408
		add eax, esi
		dec eax
		push eax
		push ebx
		call _AIL_vmm_lock_range
		add esp, 8h
		lea eax, dword ptr [ebx+4h]
		mov dword ptr [ebx], esi
L70408:
		pop esi
		pop ebx
		ret
		org	4e6h
L703b0:
		push ebx
		mov ebx, dword ptr [esp+8h]
		test ebx, ebx
		je short L703d3
		mov eax, dword ptr [ebx-4h]
		add eax, ebx
		dec eax
		push eax
		push ebx
		call _AIL_vmm_unlock_range
		add esp, 8h
		sub ebx, 4h
		push ebx
		call dword ptr [Lcf9a0]
L703d3:
		pop ebx
		ret
		org	456h
L70320:
		push ebx
		sub esp, 38h
		mov eax, dword ptr [esp+40h]
		push 31h
		mov dword ptr [esp+8h], eax
		lea eax, dword ptr [esp+4h]
		push eax
		lea eax, dword ptr [esp+24h]
		mov edx, 100h
		push eax
		mov dword ptr [esp+0ch], edx
		call dword ptr [Lcf9a8]
		cmp dword ptr [esp+34h], 0h
		je short L70352
		xor ebx, ebx
		jmp short L70385
L70352:
		mov eax, dword ptr [esp+1ch]
		mov edx, dword ptr [esp+48h]
		shl eax, 10h
		mov dword ptr [edx], eax
		mov eax, dword ptr [esp+28h]
		mov edx, dword ptr [esp+4ch]
		and eax, 0ffffh
		mov dword ptr [edx], eax
		mov eax, dword ptr [esp+1ch]
		and eax, 0ffffh
		mov edx, dword ptr [esp+44h]
		shl eax, 4h
		mov ebx, 1h
		mov dword ptr [edx], eax
L70385:
		test ebx, ebx
		je short L703a6
		mov eax, dword ptr [esp+48h]
		mov edx, dword ptr [esp+40h]
		mov eax, dword ptr [eax]
		shl edx, 4h
		shr eax, 0ch
		add edx, eax
		dec edx
		push edx
		push eax
		call _AIL_vmm_lock_range
		add esp, 8h
L703a6:
		mov eax, ebx
		add esp, 38h
		pop ebx
		ret
		org	416h
L702e0:
		push ebx
		sub esp, 38h
		mov eax, dword ptr [esp+48h]
		and eax, 0ffffh
		push 31h
		mov dword ptr [esp+10h], eax
		lea eax, dword ptr [esp+4h]
		push eax
		lea eax, dword ptr [esp+24h]
		mov edx, 101h
		push eax
		mov dword ptr [esp+0ch], edx
		call dword ptr [Lcf9a8]
		cmp dword ptr [esp+40h], 0h
		cmp dword ptr [esp+44h], 0h
		add esp, 38h
		pop ebx
		ret
		org	376h
_AIL_vmm_lock_range:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 38h
		mov ebp, dword ptr [esp+4ch]
		mov esi, dword ptr [esp+50h]
		mov ecx, 1ch
		mov edi, esp
		xor al, al
		mov ah, al
		mov bx, ax
		shl eax, 10h
		mov ax, bx
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep stosd
		mov cl, bl
		rep stosb
		cmp ebp, esi
		jae short L70279
		mov eax, ebp
		jmp short L7027b
L70279:
		mov eax, esi
L7027b:
		jbe short L70281
		mov edx, ebp
		jmp short L70283
L70281:
		mov edx, esi
L70283:
		mov ebx, 600h
		mov esi, eax
		sub edx, eax
		and eax, 0ffffh
		inc edx
		mov dword ptr [esp+8h], eax
		mov eax, edx
		push 31h
		shr eax, 10h
		mov dword ptr [esp+4h], ebx
		mov dword ptr [esp+14h], eax
		lea eax, dword ptr [esp+4h]
		shr esi, 10h
		push eax
		lea eax, dword ptr [esp+24h]
		and edx, 0ffffh
		push eax
		mov dword ptr [esp+10h], esi
		mov dword ptr [esp+20h], edx
		call dword ptr [Lcf9a8]
		cmp dword ptr [esp+34h], 0h
		sete al
		and eax, 0ffh
		add esp, 38h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2d6h
_AIL_vmm_unlock_range:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 38h
		mov edi, dword ptr [esp+4ch]
		mov eax, dword ptr [esp+50h]
		cmp edi, eax
		jae short L701b7
		mov esi, edi
		jmp short L701b9
L701b7:
		mov esi, eax
L701b9:
		jbe short L701bd
		mov eax, edi
L701bd:
		sub eax, esi
		mov ecx, 1ch
		lea ebp, dword ptr [eax+1h]
		mov edi, esp
		xor al, al
		mov ah, al
		mov bx, ax
		shl eax, 10h
		mov ax, bx
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep stosd
		mov cl, bl
		rep stosb
		mov eax, esi
		shr eax, 10h
		mov edx, 601h
		mov dword ptr [esp+4h], eax
		mov eax, ebp
		push 31h
		shr eax, 10h
		mov dword ptr [esp+4h], edx
		mov dword ptr [esp+14h], eax
		lea eax, dword ptr [esp+4h]
		and esi, 0ffffh
		push eax
		lea eax, dword ptr [esp+24h]
		and ebp, 0ffffh
		push eax
		mov dword ptr [esp+14h], esi
		mov dword ptr [esp+20h], ebp
		call dword ptr [Lcf9a8]
		cmp dword ptr [esp+34h], 0h
		sete al
		and eax, 0ffh
		add esp, 38h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	286h
L70150:
		mov eax, dword ptr [Lcf998]
		ret
		org	296h
_AIL_vmm_unlock:
		mov edx, dword ptr [esp+4h]
		mov eax, dword ptr [esp+8h]
		add eax, edx
		dec eax
		push eax
		push edx
		call _AIL_vmm_unlock_range
		add esp, 8h
		ret
		org	226h
L700f0:
		push ebx
		push esi
		xor edx, edx
		push edx
		mov ebx, dword ptr [esp+10h]
		push ebx
		mov dword ptr [Lcf998], edx
		call L8ccdb
		add esp, 8h
		mov esi, eax
		test eax, eax
		je short L70113
		cmp eax, 0ffffffffh
		jne short L70126
L70113:
		mov esi, 3h
		mov eax, 0ffffffffh
		mov dword ptr [Lcf998], esi
		pop esi
		pop ebx
		ret
L70126:
		push 0h
		push eax
		call L8cdff
		add esp, 8h
		mov ebx, eax
		cmp eax, 0ffffffffh
		jne short L70142
		mov dword ptr [Lcf998], 5h
L70142:
		push esi
		call L8ce05
		add esp, 4h
		mov eax, ebx
		pop esi
		pop ebx
		ret
		org	2b6h
_AIL_vmm_lock:
		mov edx, dword ptr [esp+4h]
		mov eax, dword ptr [esp+8h]
		add eax, edx
		dec eax
		push eax
		push edx
		call _AIL_vmm_lock_range
		add esp, 8h
		ret
		org	126h
L6fff0:
		push ebx
		push esi
		push edi
		push ebp
		mov ebp, dword ptr [esp+18h]
		xor edx, edx
		push edx
		mov ebx, dword ptr [esp+18h]
		push ebx
		mov dword ptr [Lcf998], edx
		call L8ccdb
		mov ebx, eax
		add esp, 8h
		mov esi, eax
		test eax, eax
		je short L7001b
		cmp eax, 0ffffffffh
		jne short L7002c
L7001b:
		mov dword ptr [Lcf998], 3h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7002c:
		push 0h
		push eax
		call L8cdff
		add esp, 8h
		push 0h
		push ebx
		mov edi, eax
		call L8cdd5
		add esp, 8h
		test ebp, ebp
		je short L7004d
		cmp ebp, 0ffffffffh
		jne short L7005b
L7004d:
		lea eax, dword ptr [edi+4h]
		push eax
		call L703e0
		add esp, 4h
		jmp short L7005d
L7005b:
		mov eax, ebp
L7005d:
		mov ebx, eax
		mov edx, eax
		test eax, eax
		jne short L70080
		mov ebp, 2h
		push esi
		mov dword ptr [Lcf998], ebp
		call L8ce05
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L70080:
		cmp ebp, 0ffffffffh
		jne short L7008a
		lea edx, dword ptr [eax+4h]
		mov dword ptr [eax], edi
L7008a:
		push edi
		push edx
		push esi
		call L8cd51
		add esp, 0ch
		cmp eax, edi
		je short L700d3
		cmp ebp, ebx
		je short L700b8
		test ebx, ebx
		je short L700b8
		mov ecx, dword ptr [ebx-4h]
		push ecx
		push ebx
		call _AIL_vmm_unlock
		add esp, 8h
		sub ebx, 4h
		push ebx
		call dword ptr [Lcf9a0]
L700b8:
		mov edi, 5h
		push esi
		mov dword ptr [Lcf998], edi
		call L8ce05
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L700d3:
		push esi
		call L8ce05
		add esp, 4h
		mov eax, ebx
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Lcf998	label	byte
		db	0h,0h,0h,0h
Lcf99c	label	byte
		db	0h,0h,0h,0h
Lcf9a0	label	byte
		db	0h,0h,0h,0h
_DATA		ends
		end
