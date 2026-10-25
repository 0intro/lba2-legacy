; smkasm.asm: Smacker 3.0h's assembly called from its C, _TEXT at
; 0x8bee0 (684 bytes), _DATA at 0xd08f4 (12 bytes), _BSS at 0x11fc34 (12
; bytes) in LBA2.DOS, written from it for MASM 6.11d.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
_BSS		segment	byte public use32 'BSS'
_BSS		ends
_DATA		segment	byte public use32 'DATA'
		extrn	L11fc30:byte
		extrn	Ld08f0:byte
_DATA		ends
DGROUP		group	_DATA, _BSS
		public	L11fc36
		public	L11fc38
		public	L11fc3a
		public	L8bee0
		public	L8bf90
		public	L8bfa0
		public	L8bfc0
		public	L8c000
		public	L8c059
		public	L8c0f1
		public	L8c115
		public	L8c121
		public	Ld08f4
		public	Ld08f8
		public	Ld08fc
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		org	0e0h
L8bfc0:
		mov eax, 46ch
		mov edx, dword ptr [Ld08f8]
		mov eax, dword ptr [eax]
		; cmp eax,edx
		db	39h,0d0h
		jae short L8bfe1
		mov ebx, dword ptr [Ld08f4]
		; sub edx,eax
		db	29h,0c2h
		; add ebx,edx
		db	1h,0d3h
		mov dword ptr [Ld08f4], ebx
L8bfe1:
		mov ebx, 32h
		mov ecx, dword ptr [Ld08f4]
		mov dword ptr [Ld08f8], eax
		; add eax,ecx
		db	1h,0c8h
		mov ecx, 0abah
		mul ecx
		div ebx
		ret
		org	120h
L8c000:
		push ebp
		mov ebp, esp
		push ds
		push ebx
		push edx
		; mov ds,WORD PTR [ebp+0xc]
		db	8eh,5dh,0ch
		mov ah, 3dh
		mov al, byte ptr [ebp+10h]
		mov edx, dword ptr [ebp+8h]
		int 21h
		jae short L8c019
		mov ax, 0ffffh
L8c019:
		movsx eax, ax
		pop edx
		pop ebx
		pop ds
		pop ebp
		ret
		push ebp
		mov ebp, esp
		push ds
		push ebx
		push edx
		; mov ds,WORD PTR [ebp+0xc]
		db	8eh,5dh,0ch
		mov ah, 41h
		mov al, byte ptr [ebp+10h]
		mov edx, dword ptr [ebp+8h]
		int 21h
		pop edx
		pop ebx
		pop ds
		pop ebp
		ret
		push ebp
		mov ebp, esp
		push ds
		push ebx
		push edx
		; mov ds,WORD PTR [ebp+0xc]
		db	8eh,5dh,0ch
		mov ah, 3ch
		mov edx, dword ptr [ebp+8h]
		xor ecx, ecx
		int 21h
		jae short L8c051
		mov ax, 0ffffh
L8c051:
		movsx eax, ax
		pop edx
		pop ebx
		pop ds
		pop ebp
		ret
		org	179h
L8c059:
		push ebp
		mov ebp, esp
		push ebx
		push ecx
		push edx
		push ds
		; mov ds,WORD PTR [ebp+0x10]
		db	8eh,5dh,10h
		mov edx, dword ptr [ebp+0ch]
L8c066:
		mov ah, 3fh
		mov ecx, dword ptr [ebp+14h]
		cmp ecx, 0ffffh
		jbe short L8c078
		mov ecx, 0f000h
L8c078:
		mov ebx, dword ptr [ebp+8h]
		push ecx
		push edx
		int 21h
		pop edx
		pop ecx
		jb short L8c095
		and eax, 0ffffh
		je short L8c095
		add edx, eax
		cmp eax, ecx
		jb short L8c095
		sub dword ptr [ebp+14h], eax
		jne short L8c066
L8c095:
		sub edx, dword ptr [ebp+0ch]
		mov eax, edx
		mov edx, dword ptr [ebp+18h]
		pop ds
		mov dword ptr [edx], eax
		pop edx
		pop ecx
		pop ebx
		pop ebp
		ret
		push ebp
		mov ebp, esp
		push ebx
		push ecx
		push edx
		push ds
		; mov ds,WORD PTR [ebp+0x10]
		db	8eh,5dh,10h
		mov edx, dword ptr [ebp+0ch]
L8c0b2:
		mov ah, 40h
		mov ecx, dword ptr [ebp+14h]
		cmp ecx, 0ffffh
		jbe short L8c0c4
		mov ecx, 0f000h
L8c0c4:
		mov ebx, dword ptr [ebp+8h]
		push ecx
		push edx
		int 21h
		pop edx
		pop ecx
		jb short L8c0e1
		and eax, 0ffffh
		je short L8c0e1
		add edx, eax
		cmp eax, ecx
		jb short L8c0e1
		sub dword ptr [ebp+14h], eax
		jne short L8c0b2
L8c0e1:
		sub edx, dword ptr [ebp+0ch]
		mov eax, edx
		mov edx, dword ptr [ebp+18h]
		pop ds
		mov dword ptr [edx], eax
		pop edx
		pop ecx
		pop ebx
		pop ebp
		ret
		org	211h
L8c0f1:
		mov ax, 4200h
L8c0f5:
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
		org	235h
L8c115:
		mov ax, 4201h
		jmp short L8c0f5
		mov ax, 4202h
		jmp short L8c0f5
		org	241h
L8c121:
		push ebp
		mov ebp, esp
		push ebx
		mov ah, 3eh
		mov ebx, dword ptr [ebp+8h]
		int 21h
		pop ebx
		pop ebp
		ret
		push ebp
		mov ebp, esp
		push ebx
		push edx
		mov ax, 440ah
		mov ebx, dword ptr [ebp+8h]
		xor dx, dx
		int 21h
		mov ax, dx
		shr ax, 0fh
		and al, 1h
		pop edx
		pop ebx
		pop ebp
		ret
		push ebp
		mov ebp, esp
		push ebx
		push ecx
		mov ax, 5700h
		mov ebx, dword ptr [ebp+8h]
		int 21h
		mov ax, cx
		shl eax, 10h
		mov ax, dx
		pop ecx
		pop ebx
		pop ebp
		ret
		push ebp
		mov ebp, esp
		push ebx
		push ecx
		push edx
		mov edx, dword ptr [ebp+0ch]
		mov ecx, edx
		shr ecx, 10h
		and edx, 0ffffh
		mov ax, 5701h
		mov ebx, dword ptr [ebp+8h]
		int 21h
		pop edx
		pop ecx
		pop ebx
		pop ebp
		ret
		org	0c0h
L8bfa0:
		mov eax, 101h
		; call FWORD PTR ds:0x11fc36
		db	0ffh,1dh
		dd	offset L11fc36
		mov edx, dword ptr [Ld08f8]
		; cmp eax,edx
		db	39h,0d0h
		jae short L8bfb8
		; mov eax,edx
		db	89h,0d0h
		ret
L8bfb8:
		mov dword ptr [Ld08f8], eax
		ret
		org	0h
L8bee0:
		push esi
		push edi
		push ebp
		cmp dword ptr [Ld08f4], 0h
		jne near ptr L8bf84
		mov dword ptr [L11fc30], offset L8bf90
		push es
		mov ax, 1684h
		mov bx, 5h
		; xor di,di
		db	66h,31h,0ffh
		; mov es,edi
		db	8eh,0c7h
		int 2fh
		mov word ptr [L11fc36], di
		mov word ptr [L11fc38], 0h
		; data16 mov WORD PTR ds:0x11fc3a,es
		db	66h,8ch,5h
		dd	offset L11fc3a
		pop es
		mov ecx, dword ptr [L11fc36]
		mov dx, word ptr [L11fc3a]
		test ecx, ecx
		jne short L8bf38
		test dx, dx
		je short L8bf51
L8bf38:
		mov ebp, offset L8bfa0
		mov eax, 1h
		mov dword ptr [Ld08f0], ebp
		mov dword ptr [Ld08f4], eax
		pop ebp
		pop edi
		pop esi
		ret
L8bf51:
		mov eax, 46ch
		mov esi, offset L8bfc0
		mov eax, dword ptr [eax]
		; xor ebx,ebx
		db	31h,0dbh
		; mov edi,eax
		db	89h,0c7h
		mov dword ptr [Ld08f4], eax
		neg edi
		mov dword ptr [Ld08f0], esi
		mov dword ptr [Ld08f4], edi
		mov al, 34h
		out 43h, al
		jmp short L8bf7a
L8bf7a:
		; mov al,bl
		db	88h,0d8h
		out 40h, al
		jmp short L8bf80
L8bf80:
		; mov al,bh
		db	88h,0f8h
		out 40h, al
L8bf84:
		pop ebp
		pop edi
		pop esi
		ret
		org	0b0h
L8bf90:
		ret
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Ld08f4	label	byte
		db	0h,0h,0h,0h
Ld08f8	label	byte
		db	0h,0h,0h,0h
Ld08fc	label	byte
		dd	offset L8bee0
_DATA		ends
_BSS		segment	byte public use32 'BSS'
		assume	ds:DGROUP
		db	2 dup (?)
L11fc36	label	byte
		db	2 dup (?)
L11fc38	label	byte
		db	2 dup (?)
L11fc3a	label	byte
		db	6 dup (?)
_BSS		ends
		end
