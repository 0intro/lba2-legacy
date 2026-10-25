; mssstart.asm: MSS 3.6B's AIL_startup, _TEXT at 0x8b2e8 (856 bytes),
; CONST at 0xc336c (292 bytes), _DATA at 0xd08dc (4 bytes), _BSS at
; 0x11fbec (36 bytes) in LBA2.DOS, written from it for WASM.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
CONST		segment	byte public use32 'DATA'
CONST		ends
_BSS		segment	byte public use32 'BSS'
_BSS		ends
_DATA		segment	byte public use32 'DATA'
		extrn	L11f920:byte
		extrn	L11f924:byte
		extrn	L11f928:byte
		extrn	L11f92c:byte
		extrn	L11f930:byte
		extrn	Lcf99c:byte
		extrn	Lcf9a0:byte
		extrn	Lcf9a4:byte
		extrn	Lcf9a8:byte
		extrn	Lcf9ac:byte
		extrn	Lcf9b0:byte
_DATA		ends
DGROUP		group	_DATA, CONST, _BSS
		public	L11fbec
		public	L11fc04
		public	L8b2f0
		public	L8b4d0
		public	L8b4e8
		public	L8b50c
		public	L8b51c
		public	L8b52f
		public	L8b546
		public	L8b561
		public	L8b580
		public	L8b5b0
		public	L8b5d0
		public	L8b5e0
		public	L8b5f0
		public	L8b600
		public	Lc336c
		public	Lc3378
		public	Lc3388
		public	Lc33dc
		public	Lc3418
		public	Lc3428
		public	Lc3480
		public	Ld08dc
		public	_AIL_startup
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	L79a60:near
		extrn	L79e30:near
		extrn	L79e60:near
		extrn	L7a040:near
		extrn	L8c25e:near
		extrn	L8cd12:near
		extrn	_AIL_vmm_lock_range:near
		extrn	_AIL_vmm_unlock_range:near
		extrn	asctime_:near
		extrn	free_:near
		extrn	getenv_:near
		extrn	int386_:near
		extrn	localtime_:near
		extrn	malloc_:near
		extrn	sprintf_:near
		extrn	time_:near
		org	318h
L8b600:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld08dc], 0h
		jne short L8b62e
		push offset L8b2f0
		push offset L8b600
		mov ebx, 1h
		call _AIL_vmm_lock_range
		add esp, 8h
		mov dword ptr [Ld08dc], ebx
		call L79e60
L8b62e:
		pop edx
		pop ecx
		pop ebx
		ret
		org	1e8h
L8b4d0:
		; or al,0xb5
		dd	offset L8b50c
		; sbb al,0xb5
		dd	offset L8b51c
		; das
		dd	offset L8b52f
		; inc esi
		dd	offset L8b546
		; popa
		dd	offset L8b561
		; xor BYTE PTR [ebp+0x57560008],0x55
		dd	offset L8b580
L8b4e8:
		push esi
		push edi
		push ebp
		mov eax, dword ptr [esp+10h]
		mov ecx, dword ptr [esp+14h]
		mov edx, dword ptr [esp+18h]
		mov ebx, dword ptr [esp+1ch]
		cmp ecx, 5h
		ja near ptr L8b59d
		; jmp DWORD PTR cs:[ecx*4+0x8b4d0]
		db	2eh,0ffh,24h,8dh
		dd	offset L8b4d0
L8b50c:
		push edx
		push ebx
		call sprintf_
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	234h
L8b51c:
		mov edi, dword ptr [eax]
		push edi
		push edx
		push ebx
		call sprintf_
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	247h
L8b52f:
		mov ecx, dword ptr [eax+4h]
		push ecx
		mov esi, dword ptr [eax]
		push esi
		push edx
		push ebx
		call sprintf_
		add esp, 10h
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	25eh
L8b546:
		mov esi, dword ptr [eax+8h]
		push esi
		mov edi, dword ptr [eax+4h]
		push edi
		mov ebp, dword ptr [eax]
		push ebp
		push edx
		push ebx
		call sprintf_
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	279h
L8b561:
		mov esi, dword ptr [eax+0ch]
		push esi
		mov edi, dword ptr [eax+8h]
		push edi
		mov ebp, dword ptr [eax+4h]
		push ebp
		mov ecx, dword ptr [eax]
		push ecx
		push edx
		push ebx
		call sprintf_
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	298h
L8b580:
		mov ecx, dword ptr [eax+10h]
		push ecx
		mov esi, dword ptr [eax+0ch]
		push esi
		mov edi, dword ptr [eax+8h]
		push edi
		mov ebp, dword ptr [eax+4h]
		push ebp
		mov ecx, dword ptr [eax]
		push ecx
		push edx
		push ebx
		call sprintf_
		add esp, 1ch
L8b59d:
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	2c8h
L8b5b0:
		mov ebx, dword ptr [esp+4h]
		mov edx, dword ptr [esp+8h]
		mov eax, dword ptr [esp+0ch]
		call int386_
		ret 0ch
		org	2e8h
L8b5d0:
		mov eax, dword ptr [esp+4h]
		call getenv_
		mov edx, eax
		mov eax, edx
		ret 4h
		org	2f8h
L8b5e0:
		mov eax, dword ptr [esp+4h]
		call free_
		ret 4h
		org	308h
L8b5f0:
		mov eax, dword ptr [esp+4h]
		call malloc_
		mov edx, eax
		mov eax, edx
		ret 4h
		org	38h
_AIL_startup:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 4h
		cmp dword ptr [Lcf9b0], 0h
		je short L8b337
		xor eax, eax
		jmp near ptr L8b4bc
L8b337:
		mov ebx, offset L8b5f0
		mov ecx, offset L8b5e0
		mov esi, offset L8b5d0
		mov edi, offset L8b5b0
		mov ebp, offset L8b4e8
		mov eax, dword ptr [Ld08dc]
		mov dword ptr [Lcf99c], ebx
		mov dword ptr [Lcf9a0], ecx
		mov dword ptr [Lcf9a4], esi
		mov dword ptr [Lcf9a8], edi
		mov dword ptr [Lcf9ac], ebp
		test eax, eax
		jne short L8b399
		push offset L8b2f0
		push offset L8b600
		call _AIL_vmm_lock_range
		mov edx, 1h
		add esp, 8h
		mov dword ptr [Ld08dc], edx
		call L79e60
L8b399:
		xor ebx, ebx
		mov eax, offset Lc336c
		mov dword ptr [L11f924], ebx
		mov dword ptr [L11f928], ebx
		call getenv_
		mov esi, eax
		mov edx, esi
		test esi, esi
		jne short L8b3d3
		call L7a040
		mov ecx, 1h
		mov dword ptr [Lcf9b0], ecx
		mov eax, ecx
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8b3d3:
		mov eax, offset Lc3378
		call getenv_
		mov esi, eax
		test esi, esi
		je short L8b3ed
		mov dword ptr [L11f928], 1h
L8b3ed:
		push edx
		call L8cd12
		add esp, 4h
		mov dword ptr [L11f930], eax
		cmp eax, 0ffffffffh
		jne short L8b41a
		mov ebx, 1h
		call L7a040
		mov dword ptr [Lcf9b0], ebx
		mov eax, ebx
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8b41a:
		mov eax, esp
		call time_
		mov eax, esp
		call localtime_
		mov esi, eax
		mov eax, esi
		mov edi, offset L11fbec
		call asctime_
		mov esi, eax
		mov edx, edi
L8b43a:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8b43a
		xor ah, ah
		push offset Lc3388
		mov byte ptr [L11fc04], ah
		call L79e30
		push offset Lc33dc
		call L79e30
		push offset Lc3418
		call L79e30
		push offset L11fbec
		call L79e30
		push offset Lc3428
		mov edi, 1h
		call L79e30
		call L7a040
		call L8c25e
		mov dword ptr [L11f92c], eax
		mov dword ptr [L11f924], edi
		mov dword ptr [L11f920], edi
		call L79a60
		xor eax, eax
		push offset Lc3480
		mov dword ptr [L11f920], eax
		call L79e30
		mov dword ptr [Lcf9b0], edi
		mov eax, edi
L8b4bc:
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	8h
L8b2f0:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld08dc], 0h
		je short L8b316
		push offset L8b2f0
		push offset L8b600
		xor ebx, ebx
		call _AIL_vmm_unlock_range
		add esp, 8h
		mov dword ptr [Ld08dc], ebx
L8b316:
		pop edx
		pop ecx
		pop ebx
		ret
_TEXT		ends
CONST		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Lc336c	label	byte
		db	4dh,53h,53h,5fh,44h,45h,42h,55h,47h,0h,0h,0h
Lc3378	label	byte
		db	4dh,53h,53h,5fh,53h,59h,53h,5fh,44h,45h,42h,55h,47h,0h,0h,0h
Lc3388	label	byte
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,0dh
		db	0ah,0h,0h,0h
Lc33dc	label	byte
		db	4dh,69h,6ch,65h,73h,20h,53h,6fh,75h,6eh,64h,20h,53h,79h,73h,74h
		db	65h,6dh,20h,75h,73h,61h,67h,65h,20h,73h,63h,72h,69h,70h,74h,20h
		db	67h,65h,6eh,65h,72h,61h,74h,65h,64h,20h,62h,79h,20h,4dh,53h,53h
		db	20h,56h,33h,2eh,36h,42h,0dh,0ah,0h,0h,0h,0h
Lc3418	label	byte
		db	53h,74h,61h,72h,74h,20h,74h,69h,6dh,65h,3ah,20h,0h,0h,0h,0h
Lc3428	label	byte
		db	0dh,0ah,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh,2dh
		db	2dh,0dh,0ah,0dh,0ah,0h,0h,0h
Lc3480	label	byte
		db	41h,49h,4ch,5fh,73h,74h,61h,72h,74h,75h,70h,28h,29h,0dh,0ah,0h
CONST		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Ld08dc	label	byte
		db	0h,0h,0h,0h
_DATA		ends
_BSS		segment	byte public use32 'BSS'
		assume	ds:DGROUP
L11fbec	label	byte
		db	24 dup (?)
L11fc04	label	byte
		db	12 dup (?)
_BSS		ends
		end
