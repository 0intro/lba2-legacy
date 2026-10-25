; smkc.asm: Smacker 3.0h's C code, SMACKOPEN to SMACKWAIT, _TEXT at
; 0x6c3ae (13182 bytes), _DATA at 0xcf904 (128 bytes), _BSS at 0x11f910
; (16 bytes) in LBA2.DOS, written from it for WASM.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
_BSS		segment	byte public use32 'BSS'
_BSS		ends
_DATA		segment	byte public use32 'DATA'
		extrn	L11fc30:byte
		extrn	Ld08f0:byte
		extrn	Ld08fc:byte
_DATA		ends
DGROUP		group	_DATA, _BSS
		public	L11f910
		public	L11f914
		public	L11f918
		public	L11f91c
		public	L6c3b0
		public	L6c560
		public	L6c610
		public	L6c680
		public	L6c930
		public	L6c970
		public	L6caa0
		public	L6cd30
		public	L6d500
		public	L6d600
		public	L6d720
		public	L6d930
		public	L6d9b0
		public	L6df10
		public	L6e150
		public	L6e170
		public	L6e9f0
		public	L6ec70
		public	L6eca0
		public	L6f030
		public	L6f2b0
		public	L6f300
		public	L6f5f0
		public	L6f700
		public	Lcf904
		public	Lcf908
		public	Lcf90c
		public	Lcf910
		public	Lcf914
		public	Lcf918
		public	Lcf91c
		public	Lcf920
		public	Lcf941
		public	SMACKCLOSE
		public	SMACKDOFRAME
		public	SMACKNEXTFRAME
		public	SMACKOPEN
		public	SMACKTOBUFFER
		public	SMACKVOLUMEPAN
		public	SMACKWAIT
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	L8c000:near
		extrn	L8c059:near
		extrn	L8c0f1:near
		extrn	L8c115:near
		extrn	L8c121:near
		extrn	La0a90:near
		extrn	La0aa0:near
		extrn	La3720:near
		extrn	La3af0:near
		extrn	La4320:near
		extrn	La4340:near
		extrn	La4460:near
		extrn	RADFREE:near
		extrn	RADMALLOC:near
		org	2h
L6c3b0:
		push esi
		push edi
		push ebp
		mov edx, dword ptr [esp+1ch]
		mov ebp, dword ptr [esp+14h]
		mov ebx, dword ptr [esp+10h]
		sub ebp, edx
		cmp ebp, ebx
		ja short L6c3f8
		test ebp, ebp
		je short L6c3f4
		mov edi, dword ptr [esp+20h]
		mov ecx, ebp
		mov esi, edx
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		mov ecx, dword ptr [esp+20h]
		mov esi, dword ptr [esp+10h]
		add ecx, ebp
		sub esi, ebp
		mov dword ptr [esp+20h], ecx
		mov dword ptr [esp+10h], esi
L6c3f4:
		mov edx, dword ptr [esp+18h]
L6c3f8:
		mov edi, dword ptr [esp+10h]
		test edi, edi
		je short L6c41d
		mov ecx, edi
		mov esi, edx
		mov edi, dword ptr [esp+20h]
		mov ebp, dword ptr [esp+10h]
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		add edx, ebp
L6c41d:
		mov eax, edx
		pop ebp
		pop edi
		pop esi
		ret 14h
		org	982h
L6cd30:
		push esi
		push edi
		cmp dword ptr [esp+10h], 0h
		je short L6cd70
		cmp dword ptr [Lcf904], 0h
		je short L6cd48
		call dword ptr [L11f914]
L6cd48:
		mov ecx, dword ptr [esp+0ch]
		mov eax, dword ptr [esp+10h]
		push ecx
		mov esi, dword ptr [eax+3ach]
		push esi
		call La4460
		mov edi, dword ptr [Lcf904]
		add esp, 8h
		test edi, edi
		je short L6cd70
		call dword ptr [L11f914]
L6cd70:
		pop edi
		pop esi
		ret 8h
		org	9d2h
SMACKTOBUFFER:
		push esi
		push edi
		push ebp
		sub esp, 10h
		mov esi, dword ptr [esp+38h]
		test esi, esi
		je near ptr L6cf97
		cmp dword ptr [esp+24h], 0h
		jne short L6cdd0
		mov ecx, dword ptr [esi+3b0h]
		test ecx, ecx
		je near ptr L6cf97
		push ecx
		call RADFREE
		mov eax, dword ptr [esi+3b4h]
		mov ebp, dword ptr [esi+46ch]
		mov dword ptr [esi+3b0h], 0h
		sub ebp, eax
		mov dword ptr [esi+46ch], ebp
		jmp near ptr L6cf97
L6cdd0:
		mov ebx, 3h
		mov ebp, dword ptr [esp+2ch]
		mov eax, dword ptr [esi+8h]
		mov dl, byte ptr [esi+392h]
		mov dword ptr [esp+8h], ebx
		mov dword ptr [esp+0ch], eax
		shr eax, 1
		test dl, 10h
		je short L6cdf9
		mov dword ptr [esp+0ch], eax
		add ebp, ebp
		jmp short L6ce0b
L6cdf9:
		test dl, 20h
		je short L6ce0b
		mov ecx, 7h
		mov dword ptr [esp+0ch], eax
		mov dword ptr [esp+8h], ecx
L6ce0b:
		mov edi, dword ptr [esi+3b0h]
		test edi, edi
		je short L6ce34
		mov bl, byte ptr [edi]
		mov eax, edi
		cmp bl, 1h
		je near ptr L6cea4
		push edi
		call RADFREE
		mov eax, dword ptr [esi+3b4h]
		sub dword ptr [esi+46ch], eax
L6ce34:
		mov ebx, dword ptr [esp+0ch]
		push ebx
		mov ecx, dword ptr [esi+4h]
		push ecx
		call La4320
		add esp, 8h
		lea edi, dword ptr [eax+20h]
		mov ebx, dword ptr [esi+4ach]
		mov eax, dword ptr [esi+46ch]
		mov dword ptr [esi+3b4h], edi
		add eax, edi
		mov edx, edi
		mov dword ptr [esi+46ch], eax
		cmp eax, ebx
		jbe short L6ce6e
		mov dword ptr [esi+4ach], eax
L6ce6e:
		push edx
		call RADMALLOC
		mov dword ptr [esi+3b0h], eax
		test eax, eax
		je near ptr L6cf97
		mov edx, eax
		mov ecx, edi
		mov edi, edx
		xor al, al
		cld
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
L6cea4:
		mov eax, dword ptr [esp+30h]
		mov dword ptr [esi+398h], eax
		mov eax, dword ptr [esp+34h]
		mov dword ptr [esi+394h], eax
		mov eax, dword ptr [esi+3b0h]
		mov byte ptr [eax], 1h
		test byte ptr [esi+392h], 20h
		setne dl
		add eax, 4h
		and edx, 0ffh
		mov edi, dword ptr [esp+20h]
		mov byte ptr [eax-3h], dl
		test edi, edi
		je short L6ceea
		mov edx, dword ptr [esp+28h]
		sub edx, dword ptr [esp+30h]
		dec edx
		jmp short L6ceee
L6ceea:
		mov edx, dword ptr [esp+30h]
L6ceee:
		mov ebx, dword ptr [esp+2ch]
		imul ebx, edx
		mov ecx, dword ptr [esp+34h]
		mov edx, dword ptr [esp+24h]
		add edx, ecx
		add edx, ebx
		mov ebx, dword ptr [esp+8h]
		imul ebx, ebp
		mov dword ptr [eax], edx
		mov edx, dword ptr [esi+4h]
		add eax, 4h
		shr edx, 2h
		mov dword ptr [eax], edx
		mov edx, dword ptr [esp+0ch]
		add eax, 4h
		shr edx, 2h
		mov dword ptr [eax], edx
		lea edx, dword ptr [eax+8h]
		lea ecx, dword ptr [edx+4h]
		lea edi, dword ptr [edx+8h]
		mov dword ptr [esp+4h], ecx
		lea ecx, dword ptr [edx+0ch]
		mov dword ptr [esp], ecx
		mov ecx, dword ptr [esp+20h]
		add eax, 4h
		test ecx, ecx
		je short L6cf6e
		lea ecx, dword ptr [ebx+4h]
		neg ecx
		neg ebx
		mov dword ptr [eax], ecx
		mov eax, ebp
		mov dword ptr [edx], ebx
		mov edx, dword ptr [esp+4h]
		neg eax
		mov dword ptr [edx], eax
		mov eax, dword ptr [esp+8h]
		add eax, 2h
		imul eax, ebp
		mov edx, ebp
		sub edx, dword ptr [esi+4h]
		sub eax, edx
		neg eax
		mov dword ptr [edi], eax
		mov eax, dword ptr [esp]
		jmp short L6cf85
L6cf6e:
		lea ecx, dword ptr [ebx-4h]
		mov dword ptr [eax], ecx
		mov eax, dword ptr [esp+4h]
		mov dword ptr [edx], ebx
		mov dword ptr [eax], ebp
		sub ebp, dword ptr [esi+4h]
		add ebx, ebp
		mov eax, dword ptr [esp]
		mov dword ptr [edi], ebx
L6cf85:
		add eax, 4h
		add eax, 4h
		mov edx, dword ptr [esi+4h]
		mov dword ptr [eax-4h], edx
		mov edx, dword ptr [esp+0ch]
		mov dword ptr [eax], edx
L6cf97:
		add esp, 10h
		pop ebp
		pop edi
		pop esi
		ret 1ch
		push esi
		push edi
		push ebp
		sub esp, 34h
		mov edi, dword ptr [esp+4ch]
		xor edx, edx
		mov ebx, dword ptr [esp+58h]
		mov dword ptr [esp], edx
		test ebx, ebx
		je near ptr L6d4ef
		cmp edi, 140h
		jne short L6cfd0
		mov esi, 0a0000h
		mov dword ptr [esp+44h], edx
		mov dword ptr [esp+48h], esi
L6cfd0:
		mov eax, dword ptr [esp+58h]
		mov ebp, dword ptr [eax+3b0h]
		test ebp, ebp
		je short L6d019
		mov dl, byte ptr [ebp+0h]
		mov eax, ebp
		cmp dl, 1h
		jne short L6cff5
		mov edx, dword ptr [ebp+18h]
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [esp+18h], edx
		mov dword ptr [esp], eax
L6cff5:
		mov eax, dword ptr [esp+58h]
		mov edx, dword ptr [eax+3b0h]
		push edx
		call RADFREE
		mov eax, dword ptr [esp+58h]
		mov edx, dword ptr [esp+58h]
		mov eax, dword ptr [eax+3b4h]
		sub dword ptr [edx+46ch], eax
L6d019:
		mov ebp, dword ptr [esp+58h]
		mov ecx, 4h
		mov edx, 3h
		mov ebx, dword ptr [esp+58h]
		mov esi, edi
		mov dword ptr [esp+24h], edi
		xor eax, eax
		mov dword ptr [esp+2ch], ecx
		mov dword ptr [esp+0ch], eax
		mov ebp, dword ptr [ebp+8h]
		mov dword ptr [esp+20h], edx
		mov edx, ebp
		lea eax, dword ptr [edi*2+0h]
		mov cl, byte ptr [ebx+392h]
		shr edx, 1
		test cl, 10h
		je short L6d062
		mov dword ptr [esp+24h], eax
		mov esi, eax
		mov ebp, edx
		jmp short L6d081
L6d062:
		test cl, 20h
		je short L6d081
		mov ebx, 8h
		mov ecx, 7h
		mov dword ptr [esp+0ch], edi
		mov esi, eax
		mov ebp, edx
		mov dword ptr [esp+2ch], ebx
		mov dword ptr [esp+20h], ecx
L6d081:
		mov edx, dword ptr [esp+58h]
		mov ebx, dword ptr [edx+4h]
		mov edx, dword ptr [esp+50h]
		imul edx, edi
		lea eax, dword ptr [esi*4+0h]
		sub eax, esi
		mov ecx, dword ptr [esp+0ch]
		add eax, ebx
		add ecx, eax
		mov eax, esi
		imul eax, ebp
		add edx, eax
		mov eax, dword ptr [esp+58h]
		mov ebx, dword ptr [esp+2ch]
		mov eax, dword ptr [eax+4h]
		imul eax, ebx
		shr edx, 10h
		imul eax, edx
		mov edx, dword ptr [esp+58h]
		add eax, 400h
		mov ebx, dword ptr [esp+58h]
		mov dword ptr [edx+3b4h], eax
		mov dword ptr [esp+0ch], ecx
		mov ecx, dword ptr [ebx+46ch]
		add ecx, eax
		mov edx, eax
		mov dword ptr [ebx+46ch], ecx
		mov eax, ecx
		cmp eax, dword ptr [ebx+4ach]
		jbe short L6d0f2
		mov dword ptr [ebx+4ach], eax
L6d0f2:
		push edx
		call RADMALLOC
		mov edx, dword ptr [esp+58h]
		mov dword ptr [edx+3b0h], eax
		test eax, eax
		je near ptr L6d4ef
		and byte ptr [esp+54h], 0fch
		mov eax, dword ptr [esp+50h]
		mov dword ptr [edx+398h], eax
		mov eax, dword ptr [esp+54h]
		mov dword ptr [edx+394h], eax
		mov eax, dword ptr [edx+3b0h]
		add eax, 400h
		mov dword ptr [esp+30h], eax
		mov eax, dword ptr [edx+3b0h]
		mov byte ptr [eax], 0h
		test byte ptr [edx+392h], 20h
		setne dl
		imul edi, dword ptr [esp+50h]
		mov byte ptr [eax+1h], dl
		mov edx, dword ptr [esp+54h]
		add edx, edi
		add eax, 4h
		mov dword ptr [esp+8h], edx
		shr edx, 10h
		add eax, 4h
		mov dword ptr [esp+4h], edx
		mov edx, dword ptr [esp+44h]
		mov ebx, dword ptr [esp+58h]
		mov dword ptr [eax-4h], edx
		mov edx, dword ptr [esp+24h]
		mov cx, word ptr [ebx+4h]
		add eax, 2h
		sub edx, ecx
		mov ecx, dword ptr [esp+44h]
		mov word ptr [eax-2h], dx
		test ecx, ecx
		jne short L6d18f
		mov edx, 0fffeh
		jmp short L6d1ad
L6d18f:
		mov edx, dword ptr [esp+4h]
		mov edi, dword ptr [esp+4h]
		mov ebx, dword ptr [esp+48h]
		add edx, edx
		inc edi
		add edx, ebx
		mov dword ptr [esp+4h], edi
		mov dx, word ptr [edx]
		and edx, 0ffffh
L6d1ad:
		mov ecx, dword ptr [esp+2ch]
		mov ebx, dword ptr [esp+58h]
		mov word ptr [eax], dx
		add eax, 2h
		mov edx, dword ptr [esp+24h]
		push ecx
		mov ebx, dword ptr [ebx+4h]
		mov ecx, dword ptr [esp+24h]
		mov edi, dword ptr [esp+48h]
		call L6d500
		lea edx, dword ptr [eax+4h]
		test edi, edi
		jne short L6d1f9
		mov ebx, dword ptr [esp+48h]
		mov ecx, dword ptr [esp+8h]
		add ebx, ecx
		mov dword ptr [eax], ebx
		mov eax, ebp
		add edx, 2h
		shr eax, 2h
		mov word ptr [edx-2h], ax
		mov word ptr [edx], 0ffffh
		jmp near ptr L6d4ef
L6d1f9:
		xor edi, edi
		mov word ptr [esp+0ah], di
		mov ebx, dword ptr [esp+8h]
		add ebx, 0a0000h
		mov dword ptr [eax], ebx
		xor eax, eax
		mov dword ptr [esp+28h], eax
		mov eax, dword ptr [esp+58h]
		mov eax, dword ptr [eax+4h]
		imul eax, ebp
		mov dword ptr [esp+1ch], eax
		mov ebp, edx
		test eax, eax
		jbe near ptr L6d4de
		mov eax, dword ptr [esp+18h]
		shl esi, 2h
		shl eax, 2h
		mov dword ptr [esp+14h], esi
		mov dword ptr [esp+10h], eax
L6d23c:
		mov edi, dword ptr [esp+8h]
		cmp edi, 10000h
		jbe short L6d2ac
		mov eax, dword ptr [esp+28h]
		mov edx, dword ptr [esp+4h]
		add ebp, 2h
		mov ebx, dword ptr [esp+48h]
		mov ecx, dword ptr [esp+2ch]
		mov word ptr [ebp-2h], ax
		xor eax, eax
		inc edx
		mov dword ptr [esp+28h], eax
		mov eax, dword ptr [esp+4h]
		push ecx
		add eax, eax
		mov ecx, dword ptr [esp+24h]
		add eax, ebx
		mov dword ptr [esp+8h], edx
		mov edx, dword ptr [esp+28h]
		mov ax, word ptr [eax]
		mov ebx, dword ptr [esp+5ch]
		mov word ptr [ebp+0h], ax
		lea eax, dword ptr [ebp+2h]
		mov ebx, dword ptr [ebx+4h]
		call L6d500
		xor edx, edx
		mov word ptr [esp+0ah], dx
		mov edx, dword ptr [esp+8h]
		add edx, 0a0000h
		lea ebp, dword ptr [eax+4h]
		mov dword ptr [eax], edx
		jmp near ptr L6d4d3
L6d2ac:
		mov edx, dword ptr [esp+0ch]
		lea eax, dword ptr [edi+edx*1]
		cmp eax, 10000h
		jbe near ptr L6d497
		mov eax, dword ptr [esp+28h]
		mov edx, dword ptr [esp+2ch]
		add ebp, 2h
		mov ecx, dword ptr [esp+20h]
		push edx
		mov word ptr [ebp-2h], ax
		mov edx, dword ptr [esp+5ch]
		xor eax, eax
		mov word ptr [ebp+0h], 0fffeh
		mov dword ptr [esp+2ch], eax
		mov edx, dword ptr [edx+4h]
		lea eax, dword ptr [ebp+2h]
		mov ebx, edx
		call L6d500
		mov edx, dword ptr [esp+30h]
		lea ebp, dword ptr [eax+4h]
		mov dword ptr [eax], edx
		mov word ptr [ebp+0h], 1h
		add ebp, 2h
		mov word ptr [ebp+0h], 0fffdh
		mov ebx, dword ptr [esp]
		mov dword ptr [ebp+2h], edx
		add ebp, 2h
		test ebx, ebx
		je short L6d363
		mov edi, dword ptr [esp+2ch]
		xor edx, edx
		test edi, edi
		jbe short L6d378
L6d31e:
		mov ecx, dword ptr [esp+58h]
		mov esi, dword ptr [esp]
		mov edi, dword ptr [esp+30h]
		mov ecx, dword ptr [ecx+4h]
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		mov eax, dword ptr [esp+58h]
		inc edx
		mov esi, dword ptr [esp+30h]
		mov eax, dword ptr [eax+4h]
		mov edi, dword ptr [esp]
		add esi, eax
		mov eax, dword ptr [esp+18h]
		mov dword ptr [esp+30h], esi
		add edi, eax
		mov eax, dword ptr [esp+2ch]
		mov dword ptr [esp], edi
		cmp edx, eax
		jae short L6d378
		jmp short L6d31e
L6d363:
		mov eax, dword ptr [esp+58h]
		mov ecx, dword ptr [esp+2ch]
		mov eax, dword ptr [eax+4h]
		imul eax, ecx
		lea esi, dword ptr [edx+eax*1]
		mov dword ptr [esp+30h], esi
L6d378:
		mov eax, dword ptr [esp+8h]
		add ebp, 4h
		mov ebx, dword ptr [esp+24h]
		add ebp, 4h
		add eax, 0a0000h
		xor edx, edx
		mov dword ptr [ebp-4h], eax
L6d390:
		mov eax, dword ptr [esp+8h]
		add eax, ebx
		cmp eax, 10000h
		ja short L6d3a4
		inc edx
		mov dword ptr [esp+8h], eax
		jmp short L6d390
L6d3a4:
		add ebp, 2h
		mov ecx, dword ptr [esp+8h]
		mov word ptr [ebp-2h], dx
		cmp ecx, 10000h
		jbe short L6d3f3
		mov eax, dword ptr [esp+4h]
		mov ebx, dword ptr [esp+48h]
		mov word ptr [ebp+0h], 0h
		add eax, eax
		add ebp, 2h
		add eax, ebx
		add ebp, 2h
		mov ax, word ptr [eax]
		mov edi, dword ptr [esp+4h]
		mov word ptr [ebp-2h], ax
		inc edi
		mov word ptr [ebp+0h], 0h
		add ebp, 2h
		mov eax, dword ptr [esp+2ch]
		add ebp, 2h
		sub eax, edx
		mov dword ptr [esp+4h], edi
		jmp short L6d451
L6d3f3:
		mov ebx, dword ptr [esp+58h]
		mov eax, 10000h
		mov edi, dword ptr [ebx+4h]
		sub eax, ecx
		cmp eax, edi
		jbe short L6d407
		mov eax, edi
L6d407:
		mov ebx, eax
		shr ebx, 2h
		mov word ptr [ebp+0h], bx
		mov ebx, dword ptr [esp+4h]
		mov esi, dword ptr [esp+48h]
		add ebx, ebx
		add ebx, esi
		mov bx, word ptr [ebx]
		mov word ptr [ebp+2h], bx
		mov ebx, dword ptr [esp+58h]
		mov ebx, dword ptr [ebx+4h]
		mov ecx, dword ptr [esp+4h]
		sub ebx, eax
		add ebp, 2h
		mov eax, ebx
		add ebp, 2h
		shr eax, 2h
		inc ecx
		mov word ptr [ebp+0h], ax
		mov eax, dword ptr [esp+2ch]
		add ebp, 2h
		sub eax, edx
		add ebp, 2h
		dec eax
		mov dword ptr [esp+4h], ecx
L6d451:
		mov word ptr [ebp-2h], ax
		xor eax, eax
		mov ax, dx
		mov edx, dword ptr [esp+2ch]
		sub edx, eax
		mov ecx, dword ptr [esp+24h]
		mov eax, edx
		imul eax, ecx
		mov edi, dword ptr [esp+2ch]
		mov ebx, dword ptr [esp+58h]
		mov esi, dword ptr [esp+8h]
		push edi
		mov ebx, dword ptr [ebx+4h]
		add eax, esi
		mov edx, dword ptr [esp+28h]
		and eax, 0ffffh
		mov ecx, dword ptr [esp+24h]
		mov dword ptr [esp+0ch], eax
		mov eax, ebp
		call L6d500
		mov ebp, eax
		jmp short L6d4bf
L6d497:
		mov ebx, dword ptr [esp]
		test ebx, ebx
		je short L6d4a8
		mov eax, dword ptr [esp+10h]
		lea ecx, dword ptr [ebx+eax*1]
		mov dword ptr [esp], ecx
L6d4a8:
		mov esi, dword ptr [esp+28h]
		mov eax, dword ptr [esp+14h]
		mov edi, dword ptr [esp+8h]
		inc esi
		add edi, eax
		mov dword ptr [esp+28h], esi
		mov dword ptr [esp+8h], edi
L6d4bf:
		mov eax, dword ptr [esp+58h]
		mov eax, dword ptr [eax+4h]
		mov edx, dword ptr [esp+1ch]
		shl eax, 2h
		sub edx, eax
		mov dword ptr [esp+1ch], edx
L6d4d3:
		cmp dword ptr [esp+1ch], 0h
		ja near ptr L6d23c
L6d4de:
		add ebp, 2h
		mov eax, dword ptr [esp+28h]
		mov word ptr [ebp-2h], ax
		mov word ptr [ebp+0h], 0ffffh
L6d4ef:
		add esp, 34h
		pop ebp
		pop edi
		pop esi
		ret 18h
		org	1152h
L6d500:
		push esi
		imul ecx, edx
		mov esi, ebx
		mov word ptr [eax], dx
		shr esi, 2h
		mov word ptr [eax+2h], si
		mov esi, ecx
		sub esi, 4h
		mov word ptr [eax+4h], si
		mov word ptr [eax+6h], cx
		imul edx, dword ptr [esp+8h]
		add eax, 2h
		add eax, 2h
		add eax, 2h
		add eax, 2h
		add eax, 2h
		sub edx, ebx
		mov word ptr [eax-2h], dx
		pop esi
		ret 4h
		org	6f2h
L6caa0:
		push esi
		push edi
		push ebp
		sub esp, 128h
		cmp dword ptr [esp+144h], 0h
		je near ptr L6cd23
		cmp dword ptr [Lcf904], 0h
		je short L6cac6
		call dword ptr [L11f914]
L6cac6:
		cmp dword ptr [esp+13ch], 100h
		jbe short L6cade
		mov dword ptr [esp+13ch], 100h
L6cade:
		mov ebp, 1h
		xor edi, edi
		mov eax, 2h
		mov dword ptr [esp+110h], edi
		mov dword ptr [esp+10ch], ebp
		mov dword ptr [esp+114h], eax
		mov ah, byte ptr [esp+138h]
		mov edi, 3h
		test ah, 4h
		je short L6cb39
		mov edi, 4h
		test ah, 8h
		je short L6cb39
		mov ebx, 2h
		mov ecx, 3h
		mov dword ptr [esp+110h], ebp
		mov dword ptr [esp+10ch], ebx
		mov dword ptr [esp+114h], ecx
L6cb39:
		test byte ptr [esp+138h], 2h
		je short L6cb5f
		mov edx, dword ptr [esp+114h]
		mov eax, dword ptr [esp+110h]
		mov dword ptr [esp+110h], edx
		mov dword ptr [esp+114h], eax
L6cb5f:
		test byte ptr [esp+138h], 1h
		je short L6cb9b
		mov esi, dword ptr [esp+110h]
		mov ebp, dword ptr [esp+10ch]
		mov eax, dword ptr [esp+114h]
		add edi, edi
		add esi, esi
		add ebp, ebp
		add eax, eax
		mov dword ptr [esp+110h], esi
		mov dword ptr [esp+10ch], ebp
		mov dword ptr [esp+114h], eax
L6cb9b:
		mov eax, dword ptr [esp+144h]
		add eax, 6ch
		mov dword ptr [esp+104h], eax
		mov eax, dword ptr [esp+13ch]
		imul eax, edi
		mov edx, dword ptr [esp+140h]
		add edx, eax
		mov dword ptr [esp+108h], edx
		xor edx, edx
		mov dword ptr [esp+100h], edx
L6cbcf:
		mov ebx, dword ptr [esp+100h]
		imul ebx, edi
		mov edx, dword ptr [esp+104h]
		xor eax, eax
		mov al, byte ptr [edx]
		lea ebp, dword ptr [edx+1h]
		mov dword ptr [esp+118h], eax
		xor eax, eax
		mov ecx, dword ptr [esp+140h]
		mov al, byte ptr [ebp+0h]
		mov dword ptr [esp+104h], ebp
		mov dword ptr [esp+120h], eax
		lea eax, dword ptr [ebp+1h]
		xor esi, esi
		mov dword ptr [esp+104h], eax
		add ebx, ecx
		mov edx, dword ptr [esp+104h]
		xor eax, eax
		mov ebp, 0ffffffffh
		mov al, byte ptr [edx]
		inc edx
		mov dword ptr [esp+11ch], eax
		mov eax, dword ptr [esp+13ch]
		mov dword ptr [esp+104h], edx
		test eax, eax
		jbe near ptr L6cce3
L6cc44:
		cmp ebx, dword ptr [esp+108h]
		jb short L6cc54
		mov ebx, dword ptr [esp+140h]
L6cc54:
		mov eax, dword ptr [esp+110h]
		mov al, byte ptr [ebx+eax*1]
		mov edx, dword ptr [esp+118h]
		and eax, 0ffh
		sub edx, eax
		mov eax, edx
		mul eax
		mov ecx, eax
		mov eax, dword ptr [esp+10ch]
		mov al, byte ptr [ebx+eax*1]
		mov edx, dword ptr [esp+120h]
		and eax, 0ffh
		sub edx, eax
		mov eax, edx
		mul eax
		add ecx, eax
		mov eax, dword ptr [esp+114h]
		mov al, byte ptr [ebx+eax*1]
		mov edx, dword ptr [esp+11ch]
		and eax, 0ffh
		sub edx, eax
		mov eax, edx
		mul eax
		add ecx, eax
		cmp ecx, ebp
		jae short L6ccd1
		mov ebp, dword ptr [esp+140h]
		mov edx, ebx
		sub edx, ebp
		mov eax, edx
		sar edx, 1fh
		idiv edi
		mov byte ptr [esp+124h], al
		test ecx, ecx
		je short L6cce3
		mov ebp, ecx
L6ccd1:
		mov edx, dword ptr [esp+13ch]
		inc esi
		add ebx, edi
		cmp esi, edx
		jb near ptr L6cc44
L6cce3:
		mov edx, dword ptr [esp+100h]
		mov al, byte ptr [esp+124h]
		lea ebx, dword ptr [edx+1h]
		mov byte ptr [esp+edx*1], al
		mov dword ptr [esp+100h], ebx
		cmp ebx, 100h
		jb near ptr L6cbcf
		mov eax, esp
		push eax
		mov eax, dword ptr [esp+148h]
		mov esi, dword ptr [eax+3ach]
		push esi
		call La4460
		add esp, 8h
L6cd23:
		add esp, 128h
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	5c2h
L6c970:
		push esi
		push edi
		push ebp
		mov edi, dword ptr [esp+14h]
		mov ecx, dword ptr [esp+18h]
		test ecx, ecx
		jne short L6c986
		xor eax, eax
		jmp near ptr L6ca8e
L6c986:
		cmp dword ptr [ecx+39ch], 0h
		je short L6c997
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 0ch
L6c997:
		lea ebx, dword ptr [esp+10h]
		mov eax, 2000h
		xor dl, dl
L6c9a2:
		mov esi, dword ptr [ebx]
		test eax, esi
		je short L6c9b2
		not eax
		mov ebp, esi
		and ebp, eax
		mov dword ptr [ebx], ebp
		jmp short L6c9bd
L6c9b2:
		inc dl
		add eax, eax
		cmp dl, 7h
		jb short L6c9a2
		mov dl, 0ffh
L6c9bd:
		xor ah, ah
		mov al, dl
		; cmp ax,0x7
		db	66h,3dh,7h,0h
		jb short L6c9cf
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 0ch
L6c9cf:
		and eax, 0ffffh
		shl eax, 2h
		add eax, ecx
		mov ebp, dword ptr [eax+3d4h]
		test ebp, ebp
		jne short L6c9eb
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 0ch
L6c9eb:
		mov eax, dword ptr [eax+48h]
		shr eax, 18h
		test al, 80h
		je near ptr L6ca69
		mov eax, dword ptr [ebp+4h]
		test eax, eax
		je short L6ca60
		cmp eax, 0ffffffffh
		je short L6ca60
		cmp dword ptr [Lcf908], 0h
		jne short L6ca40
		mov ebx, 2000h
		mov esi, dword ptr [ecx+46ch]
		add esi, ebx
		mov edx, dword ptr [ecx+4ach]
		mov dword ptr [ecx+46ch], esi
		cmp esi, edx
		jbe short L6ca31
		mov dword ptr [ecx+4ach], esi
L6ca31:
		push ebx
		call RADMALLOC
		mov dword ptr [Lcf908], eax
		test eax, eax
		je short L6ca8e
L6ca40:
		push edi
		lea eax, dword ptr [edi+1000000h]
		push eax
		push edi
		mov ebx, dword ptr [Lcf908]
		push ebx
		mov ecx, dword ptr [ebp+4h]
		push ecx
		lea eax, dword ptr [ebp+8h]
		push eax
		call La3af0
		add esp, 18h
L6ca60:
		mov eax, dword ptr [ebp+4h]
		pop ebp
		pop edi
		pop esi
		ret 0ch
L6ca69:
		mov ecx, dword ptr [ebp+0h]
		sub ecx, 4h
		je short L6ca88
		cmp ecx, 0ffffffffh
		je short L6ca88
		lea esi, dword ptr [ebp+4h]
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
L6ca88:
		mov eax, dword ptr [ebp+0h]
		sub eax, 4h
L6ca8e:
		pop ebp
		pop edi
		pop esi
		ret 0ch
		org	2d2h
L6c680:
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov ebp, dword ptr [esp+28h]
		mov esi, dword ptr [esp+2ch]
		test esi, esi
		jne short L6c699
		xor eax, eax
		jmp near ptr L6c921
L6c699:
		cmp dword ptr [Lcf904], 0h
		je short L6c6a8
		call dword ptr [L11f914]
L6c6a8:
		mov ebx, dword ptr [esi+3f4h]
		test ebx, ebx
		je short L6c6b7
		cmp ebp, 2h
		jne short L6c6c2
L6c6b7:
		xor eax, eax
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		ret 8h
L6c6c2:
		cmp ebx, 3h
		jne short L6c6e4
		mov dword ptr [esi+3f4h], 0h
		cmp ebp, ebx
		je near ptr L6c75d
		xor eax, eax
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		ret 8h
L6c6e4:
		mov edi, dword ptr [esi+478h]
		test edi, edi
		jne short L6c725
		call dword ptr [Ld08f0]
		mov dword ptr [esi+478h], eax
		cmp dword ptr [esi+474h], 0h
		je short L6c725
		mov eax, dword ptr [esi+478h]
		mov edx, dword ptr [esi+474h]
		mov ebx, dword ptr [esi+494h]
		sub eax, edx
		mov dword ptr [esi+474h], edi
		add ebx, eax
		mov dword ptr [esi+494h], ebx
L6c725:
		cmp dword ptr [esi+3f4h], 1h
		jne short L6c79d
		lea eax, dword ptr [esi+3f8h]
		push eax
		mov edi, dword ptr [esi+3b0h]
		push edi
		call La4340
		add esp, 8h
		test al, al
		jne short L6c793
		mov eax, dword ptr [esi+68h]
		mov dword ptr [esi+3f4h], 0h
		test eax, eax
		je near ptr L6c921
L6c75d:
		mov dword ptr [esi+380h], 0h
		mov dword ptr [esi+384h], 0h
		mov dword ptr [esi+388h], 0h
		mov eax, 1h
		mov dword ptr [esi+38ch], 0h
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		ret 8h
L6c793:
		mov dword ptr [esi+3f4h], 2h
L6c79d:
		lea ecx, dword ptr [esi+3f8h]
		mov ebx, dword ptr [esi+3f8h]
		mov eax, dword ptr [esi+3fch]
		mov edi, dword ptr [esi+400h]
		mov edx, dword ptr [esi+404h]
		mov dword ptr [esp+10h], eax
		add eax, edx
		add edi, ebx
		mov dword ptr [esp+14h], eax
		cmp ebp, 1h
		jne short L6c818
		mov ebp, ecx
L6c7ce:
		push ebp
		mov ecx, dword ptr [esi+3b0h]
		push ecx
		call La4340
		add esp, 8h
		test al, al
		je near ptr L6c8bc
		mov eax, dword ptr [esi+3f8h]
		cmp ebx, eax
		jbe short L6c7f2
		mov ebx, eax
L6c7f2:
		mov eax, dword ptr [esi+3f8h]
		add eax, dword ptr [esi+400h]
		cmp eax, edi
		jbe short L6c804
		mov edi, eax
L6c804:
		mov eax, dword ptr [esi+3fch]
		mov ecx, dword ptr [esi+404h]
		add eax, ecx
		mov dword ptr [esp+14h], eax
		jmp short L6c7ce
L6c818:
		mov edx, dword ptr [esi+400h]
		imul edx, dword ptr [esi+404h]
		lea ebp, dword ptr [edx*4+0h]
		add ebp, edx
		mov dword ptr [esp+0ch], ecx
		shr ebp, 2h
L6c835:
		mov edx, dword ptr [esp+0ch]
		push edx
		mov ecx, dword ptr [esi+3b0h]
		push ecx
		call La4340
		add esp, 8h
		test al, al
		je short L6c8bc
		mov eax, dword ptr [esi+400h]
		imul eax, dword ptr [esi+404h]
		lea eax, dword ptr [eax+eax*4]
		shr eax, 2h
		mov ecx, dword ptr [esi+3f8h]
		add ebp, eax
		cmp ebx, ecx
		ja short L6c86e
		mov ecx, ebx
L6c86e:
		mov eax, dword ptr [esi+3f8h]
		add eax, dword ptr [esi+400h]
		cmp edi, eax
		jbe short L6c880
		mov eax, edi
L6c880:
		mov edx, dword ptr [esi+3fch]
		add edx, dword ptr [esi+404h]
		mov dword ptr [esp], edx
		sub edx, dword ptr [esp+10h]
		mov dword ptr [esp+4h], edx
		mov edx, eax
		sub edx, ecx
		mov dword ptr [esp+8h], edx
		mov edx, dword ptr [esp+4h]
		imul edx, dword ptr [esp+8h]
		cmp ebp, edx
		jb short L6c8c6
		mov edi, eax
		mov eax, dword ptr [esp]
		mov ebx, ecx
		mov dword ptr [esp+14h], eax
		jmp near ptr L6c835
L6c8bc:
		mov dword ptr [esi+3f4h], 3h
L6c8c6:
		test byte ptr [esi+392h], 30h
		je short L6c8e3
		mov ebp, dword ptr [esp+10h]
		mov eax, dword ptr [esp+14h]
		add ebp, ebp
		add eax, eax
		mov dword ptr [esp+10h], ebp
		mov dword ptr [esp+14h], eax
L6c8e3:
		mov eax, dword ptr [esi+394h]
		lea edx, dword ptr [ebx+eax*1]
		mov eax, dword ptr [esi+398h]
		mov dword ptr [esi+380h], edx
		mov edx, dword ptr [esp+10h]
		sub edi, ebx
		add edx, eax
		mov eax, dword ptr [esp+14h]
		mov dword ptr [esi+384h], edx
		mov edx, dword ptr [esp+10h]
		mov dword ptr [esi+388h], edi
		sub eax, edx
		mov dword ptr [esi+38ch], eax
		mov eax, 1h
L6c921:
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		ret 8h
		org	582h
L6c930:
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [esp+8h]
		test edx, edx
		je short L6c966
		cmp dword ptr [edx+39ch], 0h
		jne short L6c966
		test eax, eax
		je short L6c94a
		dec eax
L6c94a:
		cmp eax, dword ptr [edx+374h]
		je short L6c966
		mov dword ptr [edx+374h], eax
		mov eax, edx
		call L6f030
		mov eax, edx
		call L6eca0
L6c966:
		ret 8h
		org	1c2h
SMACKVOLUMEPAN:
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+10h]
		mov ebp, dword ptr [esp+14h]
		mov edi, dword ptr [esp+1ch]
		test edi, edi
		je near ptr L6c608
		cmp dword ptr [edi+430h], 0ffffffffh
		je near ptr L6c608
		cmp ebp, 10000h
		jbe short L6c5a1
		mov ebp, 10000h
L6c5a1:
		cmp esi, 10000h
		jbe short L6c5ae
		mov esi, 10000h
L6c5ae:
		test dword ptr [esp+18h], 0fe000h
		je short L6c608
		lea ebx, dword ptr [esp+18h]
		mov eax, 2000h
		xor dl, dl
L6c5c3:
		mov ecx, dword ptr [ebx]
		test eax, ecx
		je short L6c5d1
		not eax
		and ecx, eax
		mov dword ptr [ebx], ecx
		jmp short L6c5dc
L6c5d1:
		inc dl
		add eax, eax
		cmp dl, 7h
		jb short L6c5c3
		mov dl, 0ffh
L6c5dc:
		cmp dl, 7h
		jae short L6c5ae
		xor eax, eax
		mov al, dl
		shl eax, 2h
		add eax, edi
		mov edx, dword ptr [eax+414h]
		test edx, edx
		je short L6c5ae
		cmp dword ptr [Lcf920], 0h
		je short L6c5ae
		push edx
		push ebp
		push esi
		call dword ptr [Lcf920]
		jmp short L6c5ae
L6c608:
		pop ebp
		pop edi
		pop esi
		ret 10h
		org	262h
L6c610:
		push esi
		push edi
		mov ecx, dword ptr [esp+10h]
		test ecx, ecx
		je short L6c671
L6c61a:
		test dword ptr [esp+0ch], 0fe000h
		je short L6c671
		lea ebx, dword ptr [esp+0ch]
		mov eax, 2000h
		xor dl, dl
L6c62f:
		mov esi, dword ptr [ebx]
		test eax, esi
		je short L6c63f
		not eax
		mov edi, esi
		and edi, eax
		mov dword ptr [ebx], edi
		jmp short L6c64a
L6c63f:
		inc dl
		add eax, eax
		cmp dl, 7h
		jb short L6c62f
		mov dl, 0ffh
L6c64a:
		xor eax, eax
		mov al, dl
		shl eax, 2h
		add eax, ecx
		mov ebx, dword ptr [eax+48h]
		shr ebx, 18h
		test bl, 40h
		je short L6c61a
		test dword ptr [eax+48h], 0ffffffh
		je short L6c61a
		mov eax, 1h
		pop edi
		pop esi
		ret 8h
L6c671:
		xor eax, eax
		pop edi
		pop esi
		ret 8h
		org	1b2h
L6c560:
		cmp dword ptr [Lcf904], 0h
		je short L6c56f
		call dword ptr [L11f914]
L6c56f:
		ret
		org	82h
SMACKWAIT:
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+10h]
		test esi, esi
		jne short L6c442
		xor eax, eax
		jmp near ptr L6c55a
L6c442:
		cmp dword ptr [esi+39ch], 0h
		je short L6c453
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 4h
L6c453:
		cmp dword ptr [Lcf904], 0h
		je short L6c462
		call dword ptr [L11f914]
L6c462:
		mov ecx, dword ptr [esi+430h]
		cmp ecx, 0ffffffffh
		je short L6c4c9
		cmp dword ptr [esi+434h], 0h
		je short L6c47f
		cmp dword ptr [esi+438h], 0h
		je short L6c487
L6c47f:
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 4h
L6c487:
		mov eax, ecx
		mov ebx, dword ptr [esi+eax*4+414h]
		push ebx
		call dword ptr [L11f918]
		mov edx, dword ptr [esi+430h]
		mov edx, dword ptr [esi+edx*4+414h]
		mov ebx, dword ptr [edx+20h]
		mov ecx, dword ptr [edx+24h]
		shr ebx, 0ah
		add ebx, ecx
		cmp eax, ebx
		jb near ptr L6c54e
		mov dword ptr [esi+434h], 0h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 4h
L6c4c9:
		cmp dword ptr [esi+408h], 0h
		je short L6c4da
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 4h
L6c4da:
		call dword ptr [Ld08f0]
		mov edx, eax
		shl eax, 2h
		sub eax, edx
		shl eax, 3h
		add eax, edx
		mov ebp, dword ptr [esi+40ch]
		shl eax, 2h
		cmp ebp, 0ffffffffh
		jne short L6c50a
		mov edx, dword ptr [esi+410h]
		add eax, edx
		mov dword ptr [esi+40ch], eax
		jmp short L6c54e
L6c50a:
		cmp eax, ebp
		jb short L6c54e
		mov edx, dword ptr [esi+410h]
		lea ebx, dword ptr [edx+ebp*1]
		mov edx, eax
		mov edi, dword ptr [esi+410h]
		sub edx, ebx
		mov dword ptr [esi+40ch], ebx
		cmp edx, edi
		jbe short L6c533
		add eax, edi
		mov dword ptr [esi+40ch], eax
L6c533:
		cmp dword ptr [esi+410h], 0h
		je short L6c546
		mov dword ptr [esi+408h], 1h
L6c546:
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 4h
L6c54e:
		mov eax, esi
		call L6f5f0
		mov eax, 1h
L6c55a:
		pop ebp
		pop edi
		pop esi
		ret 4h
		org	28f2h
L6eca0:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		sub esp, 318h
		mov dword ptr [esp+308h], eax
		mov dword ptr [eax+408h], 0h
		mov edx, dword ptr [esp+308h]
		mov eax, dword ptr [eax+374h]
		sub eax, dword ptr [edx+0ch]
		test eax, eax
		jl near ptr L6ed4f
		test byte ptr [edx+14h], 1h
		je short L6ed39
		test eax, eax
		jne short L6ed2d
		test byte ptr [edx+391h], 2h
		jne short L6ed4f
		mov eax, dword ptr [edx+3bch]
		mov dword ptr [edx+3c0h], eax
		mov eax, dword ptr [esp+308h]
		mov edx, dword ptr [edx+374h]
		mov eax, dword ptr [eax+3c8h]
		mov eax, dword ptr [eax+edx*4]
		mov edx, dword ptr [esp+308h]
		mov ebx, eax
		mov dword ptr [edx+378h], eax
		mov eax, dword ptr [esp+308h]
		mov edx, dword ptr [edx+3bch]
		call L6f300
		jmp short L6ed4f
L6ed2d:
		mov dword ptr [edx+374h], 1h
		jmp short L6ed43
L6ed39:
		mov dword ptr [edx+374h], 0h
L6ed43:
		mov eax, dword ptr [esp+308h]
		call L6f030
L6ed4f:
		mov eax, dword ptr [esp+308h]
		mov edx, dword ptr [esp+308h]
		mov eax, dword ptr [eax+3c0h]
		mov dword ptr [edx+3d0h], eax
		mov ebx, dword ptr [esp+308h]
		mov edx, dword ptr [edx+3cch]
		add edx, dword ptr [ebx+374h]
		mov dl, byte ptr [edx]
		test dl, 1h
		je short L6ed8c
		xor ebx, ebx
		mov bl, byte ptr [eax]
		shl ebx, 2h
		add eax, ebx
L6ed8c:
		test dl, 2h
		je short L6ed95
		mov esi, eax
		jmp short L6ed97
L6ed95:
		xor esi, esi
L6ed97:
		mov ebx, dword ptr [esp+308h]
		mov dword ptr [ebx+3d4h], esi
		test esi, esi
		je short L6edaa
		add eax, dword ptr [eax]
L6edaa:
		test dl, 4h
		je short L6edb3
		mov esi, eax
		jmp short L6edb5
L6edb3:
		xor esi, esi
L6edb5:
		mov ebx, dword ptr [esp+308h]
		mov dword ptr [ebx+3d8h], esi
		test esi, esi
		je short L6edc8
		add eax, dword ptr [eax]
L6edc8:
		test dl, 8h
		je short L6edd1
		mov esi, eax
		jmp short L6edd3
L6edd1:
		xor esi, esi
L6edd3:
		mov ebx, dword ptr [esp+308h]
		mov dword ptr [ebx+3dch], esi
		test esi, esi
		je short L6ede6
		add eax, dword ptr [eax]
L6ede6:
		test dl, 10h
		je short L6edef
		mov esi, eax
		jmp short L6edf1
L6edef:
		xor esi, esi
L6edf1:
		mov ebx, dword ptr [esp+308h]
		mov dword ptr [ebx+3e0h], esi
		test esi, esi
		je short L6ee04
		add eax, dword ptr [eax]
L6ee04:
		test dl, 20h
		je short L6ee0d
		mov esi, eax
		jmp short L6ee0f
L6ee0d:
		xor esi, esi
L6ee0f:
		mov ebx, dword ptr [esp+308h]
		mov dword ptr [ebx+3e4h], esi
		test esi, esi
		je short L6ee22
		add eax, dword ptr [eax]
L6ee22:
		test dl, 40h
		je short L6ee2b
		mov esi, eax
		jmp short L6ee2d
L6ee2b:
		xor esi, esi
L6ee2d:
		mov ebx, dword ptr [esp+308h]
		mov dword ptr [ebx+3e8h], esi
		test esi, esi
		je short L6ee40
		add eax, dword ptr [eax]
L6ee40:
		test dl, 80h
		je short L6ee49
		mov esi, eax
		jmp short L6ee4b
L6ee49:
		xor esi, esi
L6ee4b:
		mov ebx, dword ptr [esp+308h]
		mov dword ptr [ebx+3ech], esi
		test esi, esi
		je short L6ee5e
		add eax, dword ptr [eax]
L6ee5e:
		mov ebx, dword ptr [esp+308h]
		mov ebp, dword ptr [ebx+3d0h]
		mov dword ptr [ebx+3f0h], eax
		sub eax, ebp
		mov dword ptr [ebx+37ch], eax
		test dl, 1h
		je near ptr L6f012
		mov ebp, dword ptr [esp+308h]
		mov ecx, 300h
		mov edi, esp
		mov edx, dword ptr [ebx+3c0h]
		add ebp, 6ch
		xor ebx, ebx
		mov esi, ebp
		mov dword ptr [esp+30ch], ebx
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		mov eax, esp
		inc edx
		mov dword ptr [esp+304h], eax
L6eebd:
		mov cl, byte ptr [edx]
		test cl, 80h
		je short L6ef34
		mov al, cl
		and al, 7fh
		inc al
		movzx esi, al
		lea esi, dword ptr [esi+esi*2]
		mov dword ptr [esp+300h], esi
		xor esi, esi
		mov si, word ptr [esp+30ch]
		mov ecx, dword ptr [esp+304h]
		lea esi, dword ptr [esi+esi*2]
		mov edi, ebp
		add esi, ecx
		mov ecx, dword ptr [esp+300h]
		mov byte ptr [esp+314h], al
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		mov esi, dword ptr [esp+300h]
		mov eax, dword ptr [esp+30ch]
		add ebp, esi
		movzx si, byte ptr [esp+314h]
		add eax, esi
		inc edx
		mov dword ptr [esp+30ch], eax
		jmp near ptr L6efdd
L6ef34:
		test cl, 40h
		je short L6efa2
		mov al, cl
		and al, 3fh
		inc al
		movzx esi, al
		mov edi, ebp
		lea esi, dword ptr [esi+esi*2]
		mov byte ptr [esp+310h], al
		mov dword ptr [esp+300h], esi
		movzx esi, byte ptr [edx+1h]
		mov eax, dword ptr [esp+304h]
		lea esi, dword ptr [esi+esi*2]
		mov ecx, dword ptr [esp+300h]
		add esi, eax
		add edx, 2h
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		movzx si, byte ptr [esp+310h]
		mov edi, dword ptr [esp+30ch]
		mov ebx, dword ptr [esp+300h]
		add edi, esi
		add ebp, ebx
		mov dword ptr [esp+30ch], edi
		jmp short L6efdd
L6efa2:
		movzx esi, cl
		inc ebp
		mov al, byte ptr [esi+Lcf941]
		inc edx
		mov byte ptr [ebp-1h], al
		mov ecx, dword ptr [esp+30ch]
		movzx esi, byte ptr [edx]
		inc edx
		mov al, byte ptr [esi+Lcf941]
		inc edx
		mov byte ptr [ebp+0h], al
		xor eax, eax
		inc ebp
		mov al, byte ptr [edx-1h]
		inc ebp
		inc ecx
		mov al, byte ptr [eax+Lcf941]
		mov dword ptr [esp+30ch], ecx
		mov byte ptr [ebp-1h], al
L6efdd:
		cmp word ptr [esp+30ch], 100h
		jb near ptr L6eebd
		mov eax, dword ptr [esp+308h]
		mov edx, dword ptr [esp+308h]
		mov eax, dword ptr [eax+3c4h]
		cmp eax, dword ptr [edx+374h]
		je short L6f012
		mov dword ptr [edx+68h], 1h
		jmp short L6f020
L6f012:
		mov eax, dword ptr [esp+308h]
		mov dword ptr [eax+68h], 0h
L6f020:
		add esp, 318h
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	2642h
L6e9f0:
		push ebx
		push ecx
		push esi
		push edi
		push ebp
		sub esp, 14h
		mov esi, eax
		mov byte ptr [esp+10h], dl
		cmp dword ptr [Lcf914], 0h
		jne short L6ea0e
		xor al, al
		jmp near ptr L6ec63
L6ea0e:
		xor eax, eax
		mov al, byte ptr [esp+10h]
		shl eax, 2h
		add eax, esi
		mov edx, dword ptr [eax+48h]
		shr edx, 18h
		test dl, 40h
		je short L6ea2e
		mov eax, dword ptr [eax+48h]
		and eax, 0ffffffh
		jmp short L6ea30
L6ea2e:
		xor eax, eax
L6ea30:
		mov dword ptr [esp], eax
		jne short L6ea40
		xor al, al
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
L6ea40:
		xor edx, edx
		mov dl, byte ptr [esp+10h]
		shl edx, 2h
		lea edi, dword ptr [esi+edx*1]
		mov edx, dword ptr [edi+48h]
		shr edx, 1ch
		and edx, 1h
		mov byte ptr [esp+0ch], dl
		mov edx, dword ptr [edi+48h]
		shr edx, 1dh
		and edx, 1h
		mov byte ptr [esp+8h], dl
		xor edx, edx
		mov dl, byte ptr [esp+8h]
		inc edx
		imul edx, eax
		xor eax, eax
		mov al, byte ptr [esp+0ch]
		inc eax
		imul edx, eax
		mov ebx, dword ptr [Lcf908]
		mov dword ptr [esp+4h], edx
		test ebx, ebx
		jne short L6eac5
		mov edx, 2000h
		mov ecx, dword ptr [esi+46ch]
		add ecx, edx
		mov edi, dword ptr [esi+4ach]
		mov dword ptr [esi+46ch], ecx
		cmp ecx, edi
		jbe short L6eaab
		mov dword ptr [esi+4ach], ecx
L6eaab:
		push edx
		call RADMALLOC
		mov dword ptr [Lcf908], eax
		test eax, eax
		jne short L6eac5
		xor al, al
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
L6eac5:
		xor eax, eax
		mov al, byte ptr [esp+10h]
		shl eax, 2h
		lea ebp, dword ptr [esi+eax*1]
		mov ecx, 84h
		mov edi, dword ptr [ebp+414h]
		xor al, al
		cld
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
		mov eax, dword ptr [esp+4h]
		mov ebx, 186a0h
		mov ecx, dword ptr [esi+410h]
		shl eax, 0ah
		mul ecx
		div ebx
		mov edx, dword ptr [ebp+414h]
		mov dword ptr [edx+1ch], eax
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [ebp+414h]
		shl eax, 9h
		mov dword ptr [edx+28h], eax
		mov eax, dword ptr [ebp+414h]
		mov edx, dword ptr [eax+1ch]
		mov ebx, dword ptr [esp+4h]
		shr edx, 9h
		add edx, ebx
		add edx, 0fffh
		xor dl, dl
		and dh, 0f0h
		mov dword ptr [eax+18h], edx
		mov eax, dword ptr [ebp+414h]
		cmp dword ptr [eax+18h], 2000h
		jae short L6eb5d
		mov dword ptr [eax+18h], 2000h
L6eb5d:
		xor eax, eax
		mov al, byte ptr [esp+10h]
		shl eax, 2h
		lea edi, dword ptr [esi+eax*1]
		mov edx, dword ptr [edi+414h]
		mov eax, esi
		mov edx, dword ptr [edx+18h]
		call L6f700
		mov ecx, dword ptr [edi+414h]
		mov dword ptr [ecx+8h], eax
		mov edx, eax
		mov eax, dword ptr [edi+414h]
		mov dword ptr [eax+0ch], edx
		mov eax, dword ptr [edi+414h]
		mov dword ptr [eax], edx
		mov eax, dword ptr [edi+414h]
		mov ebp, dword ptr [eax+18h]
		add edx, ebp
		mov dword ptr [eax+4h], edx
		mov eax, dword ptr [edi+414h]
		cmp dword ptr [eax], 0h
		jne short L6ebb9
		xor al, al
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
L6ebb9:
		mov edx, dword ptr [esp+4h]
		mov dword ptr [eax+14h], edx
		mov eax, dword ptr [edi+414h]
		mov edx, dword ptr [esp]
		mov dword ptr [eax+48h], edx
		xor eax, eax
		mov edx, dword ptr [edi+414h]
		mov al, byte ptr [esp+8h]
		mov dword ptr [edx+50h], eax
		xor edx, edx
		mov eax, dword ptr [edi+414h]
		mov dl, byte ptr [esp+0ch]
		mov dword ptr [eax+54h], edx
		mov ebx, dword ptr [edi+414h]
		push ebx
		mov ecx, dword ptr [esi+390h]
		push ecx
		call dword ptr [Lcf914]
		test al, al
		jne short L6ec30
		mov eax, dword ptr [edi+414h]
		mov edx, dword ptr [eax]
		push edx
		call RADFREE
		mov eax, dword ptr [edi+414h]
		mov ebx, dword ptr [esi+46ch]
		sub ebx, dword ptr [eax+18h]
		xor al, al
		mov dword ptr [esi+46ch], ebx
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
L6ec30:
		mov edx, dword ptr [edi+18h]
		mov eax, dword ptr [edi+414h]
		and dl, 0fch
		mov dword ptr [eax+38h], edx
		cmp dword ptr [esi+430h], 0ffffffffh
		jne short L6ec54
		xor eax, eax
		mov al, byte ptr [esp+10h]
		mov dword ptr [esi+430h], eax
L6ec54:
		mov ebp, dword ptr [Lcf904]
		inc ebp
		mov al, 1h
		mov dword ptr [Lcf904], ebp
L6ec63:
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
		org	28c2h
L6ec70:
		push ebx
		push ecx
		push edx
		push esi
		mov ebx, eax
		mov edx, 2000h
		xor al, al
L6ec7d:
		mov ecx, dword ptr [ebx]
		test edx, ecx
		je short L6ec90
		not edx
		mov esi, ecx
		and esi, edx
		mov dword ptr [ebx], esi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L6ec90:
		inc al
		add edx, edx
		cmp al, 7h
		jb short L6ec7d
		mov al, 0ffh
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	1dd2h
SMACKOPEN:
		push esi
		push edi
		push ebp
		sub esp, 20h
		mov esi, dword ptr [esp+38h]
		xor edx, edx
		xor ebp, ebp
		mov dword ptr [esp+4h], edx
		test esi, esi
		jne short L6e19d
		xor eax, eax
		jmp near ptr L6e9db
L6e19d:
		call dword ptr [Ld08fc]
		call dword ptr [Ld08f0]
		mov dword ptr [esp+8h], eax
		test byte ptr [esp+35h], 10h
		je short L6e1da
		test byte ptr [esp+37h], 2h
		je short L6e1bf
		mov eax, dword ptr [esi]
		jmp short L6e1c1
L6e1bf:
		mov eax, esi
L6e1c1:
		mov dword ptr [esp+0ch], eax
		cmp eax, 0ffffffffh
		je short L6e1f5
		push 0h
		push eax
		call L8c115
		add esp, 8h
		mov dword ptr [esp], eax
		jmp short L6e1f5
L6e1da:
		push ebp
		; mov eax,ds
		db	8ch,0d8h
		and eax, 0ffffh
		push eax
		push esi
		call L8c000
		add esp, 0ch
		xor ebx, ebx
		mov dword ptr [esp+0ch], eax
		mov dword ptr [esp], ebx
L6e1f5:
		cmp dword ptr [esp+0ch], 0ffffffffh
		jne short L6e20d
L6e1fc:
		call dword ptr [L11fc30]
		xor eax, eax
		add esp, 20h
		pop ebp
		pop edi
		pop esi
		ret 0ch
L6e20d:
		test byte ptr [esp+37h], 2h
		jne short L6e24b
		push 4bch
		call RADMALLOC
		mov esi, eax
		test eax, eax
		jne short L6e24b
L6e224:
		test byte ptr [esp+35h], 10h
		jne short L6e1fc
		mov ecx, dword ptr [esi+3a4h]
		push ecx
		call L8c121
		add esp, 4h
		call dword ptr [L11fc30]
		xor eax, eax
		add esp, 20h
		pop ebp
		pop edi
		pop esi
		ret 0ch
L6e24b:
		mov ecx, 4bch
		mov edi, esi
		xor al, al
		cld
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
		mov eax, dword ptr [esp+0ch]
		mov dword ptr [esi+46ch], 4bch
		mov dword ptr [esi+3a4h], eax
		mov eax, dword ptr [esp]
		mov dword ptr [esi+3b8h], eax
		test byte ptr [esp+35h], 8h
		je short L6e29d
		mov eax, dword ptr [Lcf90c]
		mov dword ptr [esi+4b0h], eax
L6e29d:
		xor edi, edi
		lea ebx, dword ptr [esi+64h]
		mov dword ptr [esp], edi
		mov edx, esi
		sub ebx, esi
		mov eax, esi
		add ebx, 4h
		mov dword ptr [esi], edi
		call L6f300
		cmp dword ptr [esi], 324b4d53h
		je short L6e2d3
L6e2bd:
		test byte ptr [esp+37h], 2h
		jne near ptr L6e224
		push esi
		call RADFREE
		jmp near ptr L6e224
L6e2d3:
		test byte ptr [esp+34h], 80h
		je short L6e2e2
		mov eax, dword ptr [Lcf910]
		mov dword ptr [esi+10h], eax
L6e2e2:
		mov edx, dword ptr [esi+10h]
		test edx, edx
		jge short L6e2ef
		mov eax, edx
		neg eax
		jmp short L6e300
L6e2ef:
		lea eax, dword ptr [edx*4+0h]
		sub eax, edx
		shl eax, 3h
		add eax, edx
		shl eax, 2h
L6e300:
		mov dword ptr [esi+410h], eax
		test eax, eax
		je short L6e31b
		mov eax, 186a0h
		mov ecx, dword ptr [esi+410h]
		xor edx, edx
		div ecx
		jmp short L6e320
L6e31b:
		mov eax, 186a0h
L6e320:
		mov dword ptr [esp+18h], eax
		test eax, eax
		jne short L6e32d
		inc eax
		mov dword ptr [esp+18h], eax
L6e32d:
		mov eax, dword ptr [esi+14h]
		mov edx, dword ptr [esi+0ch]
		and eax, 1h
		add edx, eax
		mov dword ptr [esp], edx
		lea eax, dword ptr [edx*4+0h]
		add eax, edx
		mov ebx, dword ptr [esi+46ch]
		add eax, 4h
		mov ecx, dword ptr [esi+4ach]
		add ebx, eax
		mov edx, eax
		mov eax, ebx
		mov dword ptr [esi+46ch], ebx
		cmp ebx, ecx
		jbe short L6e369
		mov dword ptr [esi+4ach], ebx
L6e369:
		push edx
		call RADMALLOC
		mov dword ptr [esi+3cch], eax
		test eax, eax
		je near ptr L6e2bd
		mov edx, dword ptr [esp]
		add edx, eax
		mov dword ptr [esi+3c8h], edx
		mov ebx, dword ptr [esp]
		mov eax, esi
		shl ebx, 2h
		call L6f300
		mov ebx, dword ptr [esp]
		mov eax, esi
		mov edx, dword ptr [esi+3cch]
		call L6f300
		mov eax, dword ptr [esp]
		mov edx, dword ptr [esp]
		shl eax, 2h
		mov ebx, dword ptr [esi+3b8h]
		add eax, edx
		add ebx, eax
		mov dword ptr [esi+3b8h], ebx
		call La0a90
		mov ecx, dword ptr [esi+38h]
		mov edi, dword ptr [esi+3ch]
		add eax, ecx
		mov edx, dword ptr [esi+40h]
		add eax, edi
		mov ebx, dword ptr [esi+44h]
		add eax, edx
		mov ecx, dword ptr [esi+46ch]
		add eax, ebx
		mov edi, dword ptr [esi+4ach]
		add ecx, eax
		mov edx, eax
		mov eax, ecx
		mov dword ptr [esi+46ch], ecx
		cmp ecx, edi
		jbe short L6e3f9
		mov dword ptr [esi+4ach], ecx
L6e3f9:
		push edx
		call RADMALLOC
		mov dword ptr [esi+3ach], eax
		test eax, eax
		jne short L6e41a
		mov ebx, dword ptr [esi+3cch]
		push ebx
		call RADFREE
		jmp near ptr L6e2bd
L6e41a:
		mov edx, dword ptr [esi+34h]
		add edx, 1003h
		and dl, 0fch
		mov eax, esi
		cmp edx, 2000h
		jae short L6e435
		mov edx, 2000h
L6e435:
		mov ecx, dword ptr [eax+46ch]
		mov ebx, edx
		add ecx, edx
		mov edi, dword ptr [eax+4ach]
		mov edx, ecx
		mov dword ptr [eax+46ch], ecx
		cmp ecx, edi
		jbe short L6e457
		mov dword ptr [eax+4ach], ecx
L6e457:
		push ebx
		call RADMALLOC
		mov edi, eax
		test eax, eax
		jne short L6e480
L6e463:
		mov edx, dword ptr [esi+3ach]
		push edx
		call RADFREE
		mov ebx, dword ptr [esi+3cch]
		push ebx
		call RADFREE
		jmp near ptr L6e2bd
L6e480:
		lea edx, dword ptr [eax+1000h]
		mov ebx, dword ptr [esi+34h]
		mov eax, esi
		call L6f300
		mov eax, dword ptr [esi+44h]
		push eax
		mov edx, dword ptr [esi+40h]
		push edx
		mov ebx, dword ptr [esi+3ch]
		push ebx
		mov ecx, dword ptr [esi+38h]
		push ecx
		mov eax, dword ptr [esi+3ach]
		push eax
		push edi
		call La0aa0
		add esp, 18h
		push edi
		call RADFREE
		mov eax, dword ptr [esi+34h]
		mov edx, dword ptr [esi+46ch]
		add eax, 1000h
		sub edx, eax
		lea eax, dword ptr [esi+64h]
		mov ebx, dword ptr [esi+34h]
		sub eax, esi
		mov ecx, dword ptr [esi+3b8h]
		add eax, 4h
		mov dword ptr [esi+46ch], edx
		add eax, ebx
		mov edx, dword ptr [esi+0ch]
		add ecx, eax
		mov eax, dword ptr [esi+14h]
		dec edx
		and eax, 1h
		mov dword ptr [esi+3b8h], ecx
		add edx, eax
		mov edi, dword ptr [esp+18h]
		mov dword ptr [esp], edx
		xor ecx, ecx
		mov eax, dword ptr [esi+3c8h]
		cmp edx, edi
		jae short L6e531
		mov dword ptr [esp+10h], ecx
		xor ebx, ebx
L6e50c:
		mov edi, dword ptr [eax]
		mov edx, edi
		add ecx, edi
		cmp edx, dword ptr [esp+4h]
		jbe short L6e51c
		mov dword ptr [esp+4h], edx
L6e51c:
		mov edi, dword ptr [esp]
		mov edx, dword ptr [eax]
		add eax, 4h
		inc ebx
		add ebp, edx
		cmp ebx, edi
		ja near ptr L6e5bf
		jmp short L6e50c
L6e531:
		xor edx, edx
		xor ebx, ebx
		test edi, edi
		jbe short L6e549
L6e539:
		mov edi, eax
		inc ebx
		add edx, dword ptr [edi]
		mov edi, dword ptr [esp+18h]
		add eax, 4h
		cmp ebx, edi
		jb short L6e539
L6e549:
		mov ebx, dword ptr [esp]
		mov edi, dword ptr [esp+18h]
		sub ebx, edi
		mov eax, dword ptr [esi+3c8h]
		mov dword ptr [esp+14h], ebx
		xor ebx, ebx
		shl edi, 2h
		add edi, eax
		mov dword ptr [esp+1ch], edi
L6e567:
		cmp edx, ecx
		jbe short L6e575
		test ebx, ebx
		je short L6e575
		mov ecx, edx
		mov dword ptr [esp+10h], ebx
L6e575:
		sub edx, dword ptr [eax]
		mov edi, dword ptr [esp+1ch]
		add edx, dword ptr [edi]
		mov edi, dword ptr [eax]
		cmp edi, dword ptr [esp+4h]
		jbe short L6e589
		mov dword ptr [esp+4h], edi
L6e589:
		add ebp, dword ptr [eax]
		mov edi, dword ptr [esp+1ch]
		add edi, 4h
		inc ebx
		mov dword ptr [esp+1ch], edi
		mov edi, dword ptr [esp+14h]
		add eax, 4h
		cmp ebx, edi
		ja short L6e5ba
		jmp short L6e567
L6e5a4:
		mov edi, dword ptr [esp+4h]
		mov edx, dword ptr [eax]
		cmp edx, edi
		jbe short L6e5b2
		mov dword ptr [esp+4h], edx
L6e5b2:
		mov edx, dword ptr [eax]
		add eax, 4h
		inc ebx
		add ebp, edx
L6e5ba:
		cmp ebx, dword ptr [esp]
		jbe short L6e5a4
L6e5bf:
		mov eax, dword ptr [esp+10h]
		xor edx, edx
		mov dword ptr [esi+4b8h], eax
		mov eax, ebp
		div ebx
		mov dword ptr [esi+4b4h], ecx
		mov dword ptr [esi+4a8h], eax
		test byte ptr [esp+35h], 2h
		je short L6e5ed
		mov dword ptr [esi+3a8h], ebp
		jmp near ptr L6e6e0
L6e5ed:
		cmp dword ptr [esp+30h], 0ffffffffh
		jne short L6e62d
		cmp dword ptr [esi+410h], 0h
		je short L6e605
		mov eax, dword ptr [esi+4b4h]
		jmp short L6e60a
L6e605:
		mov eax, 3000h
L6e60a:
		mov edx, ebp
		shr edx, 2h
		mov dword ptr [esp+30h], eax
		cmp eax, edx
		jbe short L6e61b
		mov dword ptr [esp+30h], edx
L6e61b:
		cmp dword ptr [esp+30h], 3000h
		jae short L6e62d
		mov dword ptr [esp+30h], 3000h
L6e62d:
		mov eax, dword ptr [esp+30h]
		add eax, 0fffh
		shr eax, 0ch
		shl eax, 0ch
		mov dword ptr [esp+30h], eax
		cmp eax, 2000h
		jae short L6e64f
		mov dword ptr [esp+30h], 2000h
L6e64f:
		mov ebx, 5h
		lea eax, dword ptr [ebp*4+0h]
		xor edx, edx
		div ebx
		mov edx, dword ptr [esp+30h]
		cmp eax, edx
		ja short L6e674
		or byte ptr [esp+35h], 2h
		mov dword ptr [esi+3a8h], ebp
		jmp short L6e6e0
L6e674:
		mov eax, dword ptr [esp+4h]
		mov dword ptr [esi+450h], edx
		mov dword ptr [esi+3a8h], eax
		test edx, edx
		je short L6e6e0
		lea eax, dword ptr [edx+1000h]
		mov ecx, dword ptr [esi+46ch]
		mov edi, dword ptr [esi+4ach]
		add ecx, eax
		mov edx, eax
		mov eax, ecx
		mov dword ptr [esi+46ch], ecx
		cmp ecx, edi
		jbe short L6e6b0
		mov dword ptr [esi+4ach], ecx
L6e6b0:
		push edx
		call RADMALLOC
		mov dword ptr [esi+43ch], eax
		mov dword ptr [esi+444h], eax
		mov dword ptr [esi+448h], eax
		test eax, eax
		je near ptr L6e463
		mov edx, eax
		mov eax, dword ptr [esi+450h]
		add edx, eax
		mov dword ptr [esi+440h], edx
L6e6e0:
		mov eax, dword ptr [esi+3a8h]
		mov ebx, dword ptr [esi+46ch]
		add eax, 8h
		mov ecx, dword ptr [esi+4ach]
		add ebx, eax
		mov edx, eax
		mov eax, ebx
		mov dword ptr [esi+46ch], ebx
		cmp ebx, ecx
		jbe short L6e70b
		mov dword ptr [esi+4ach], ebx
L6e70b:
		push edx
		call RADMALLOC
		mov dword ptr [esi+3bch], eax
		test eax, eax
		jne short L6e734
		mov ebp, dword ptr [esi+43ch]
		test ebp, ebp
		je near ptr L6e463
		push ebp
		call RADFREE
		jmp near ptr L6e463
L6e734:
		mov eax, dword ptr [esi+3b8h]
		mov dword ptr [esi+454h], eax
		test byte ptr [esp+35h], 2h
		je short L6e787
		mov ebx, ebp
		mov eax, esi
		mov edx, dword ptr [esi+3bch]
		call L6f300
		test byte ptr [esp+35h], 10h
		jne short L6e76c
		mov ecx, dword ptr [esi+3a4h]
		push ecx
		call L8c121
		add esp, 4h
L6e76c:
		mov dword ptr [esi+3a4h], 0ffffffffh
		mov eax, dword ptr [esi+3bch]
		mov dword ptr [esi+3c0h], eax
		jmp near ptr L6e816
L6e787:
		mov eax, dword ptr [esi+3b8h]
		and eax, 0fffh
		mov dword ptr [esp], eax
		je short L6e7dd
		mov eax, esp
		mov edx, dword ptr [esp]
		push eax
		mov eax, 1000h
		sub eax, edx
		push eax
		mov edx, dword ptr [esi+43ch]
		; mov eax,ds
		db	8ch,0d8h
		and eax, 0ffffh
		push eax
		push edx
		mov ebx, dword ptr [esi+3a4h]
		push ebx
		call L8c059
		add esp, 14h
		mov eax, dword ptr [esi+43ch]
		mov edx, dword ptr [esp]
		add edx, eax
		mov dword ptr [esi+448h], edx
		mov eax, dword ptr [esp]
		mov dword ptr [esi+44ch], eax
L6e7dd:
		test byte ptr [esi+391h], 2h
		jne short L6e816
		mov eax, dword ptr [esi+3bch]
		mov dword ptr [esi+3c0h], eax
		mov edx, dword ptr [esi+374h]
		mov eax, dword ptr [esi+3c8h]
		mov eax, dword ptr [eax+edx*4]
		mov ebx, eax
		mov edx, dword ptr [esi+3bch]
		mov dword ptr [esi+378h], eax
		mov eax, esi
		call L6f300
L6e816:
		mov eax, esi
		mov dword ptr [esi+3c4h], 0ffffffffh
		call L6eca0
		mov dword ptr [esi+430h], 0ffffffffh
		mov eax, dword ptr [esp+34h]
		and eax, 0ffc01fffh
		mov dword ptr [esi+390h], eax
		test dword ptr [esp+34h], 0fe000h
		je near ptr L6e8fb
		mov edi, 84h
L6e853:
		lea ebx, dword ptr [esp+34h]
		mov eax, 2000h
		xor dl, dl
L6e85e:
		mov ebp, dword ptr [ebx]
		test eax, ebp
		je short L6e86e
		not eax
		mov ecx, ebp
		and ecx, eax
		mov dword ptr [ebx], ecx
		jmp short L6e879
L6e86e:
		inc dl
		add eax, eax
		cmp dl, 7h
		jb short L6e85e
		mov dl, 0ffh
L6e879:
		xor eax, eax
		mov al, dl
		mov dword ptr [esp], eax
		mov edx, edi
		mov eax, esi
		call L6f700
		mov edx, dword ptr [esp]
		mov dword ptr [esi+edx*4+414h], eax
		mov eax, dword ptr [esp]
		cmp dword ptr [esi+eax*4+414h], 0h
		je short L6e8ed
		xor edx, edx
		mov eax, esi
		mov dl, byte ptr [esp]
		call L6e9f0
		test al, al
		je short L6e8c5
		mov ecx, dword ptr [esp]
		mov eax, 1h
		add ecx, 0dh
		shl eax, cl
		or dword ptr [esi+390h], eax
		jmp short L6e8ed
L6e8c5:
		mov eax, dword ptr [esp]
		mov edx, dword ptr [esi+eax*4+414h]
		push edx
		call RADFREE
		sub dword ptr [esi+46ch], 84h
		mov eax, dword ptr [esp]
		mov dword ptr [esi+eax*4+414h], 0h
L6e8ed:
		test dword ptr [esp+34h], 0fe000h
		jne near ptr L6e853
L6e8fb:
		mov dword ptr [esi+40ch], 0ffffffffh
		test byte ptr [esp+35h], 1h
		je short L6e917
L6e90c:
		mov eax, esi
		call L6f5f0
		test eax, eax
		jne short L6e90c
L6e917:
		mov eax, dword ptr [esp+34h]
		and eax, 300000h
		cmp eax, 200000h
		jb short L6e932
		jbe short L6e94a
		cmp eax, 300000h
		je short L6e93b
		jmp short L6e954
L6e932:
		cmp eax, 100000h
		je short L6e941
		jmp short L6e954
L6e93b:
		and byte ptr [esi+14h], 0f9h
		jmp short L6e954
L6e941:
		mov eax, dword ptr [esi+14h]
		and al, 0f9h
		or al, 2h
		jmp short L6e951
L6e94a:
		mov eax, dword ptr [esi+14h]
		and al, 0f9h
		or al, 4h
L6e951:
		mov dword ptr [esi+14h], eax
L6e954:
		mov eax, dword ptr [esi+14h]
		and eax, 6h
		cmp eax, 2h
		jb short L6e978
		jbe short L6e968
		cmp eax, 4h
		je short L6e971
		jmp short L6e978
L6e968:
		or byte ptr [esi+392h], 10h
		jmp short L6e978
L6e971:
		or byte ptr [esi+392h], 20h
L6e978:
		test byte ptr [esi+392h], 30h
		je short L6e989
		mov eax, dword ptr [esi+8h]
		add eax, eax
		mov dword ptr [esi+8h], eax
L6e989:
		call dword ptr [Ld08f0]
		mov edx, dword ptr [esp+8h]
		sub eax, edx
		mov dword ptr [esi+480h], eax
		mov ebx, dword ptr [esi+45ch]
		mov ecx, dword ptr [esi+458h]
		mov eax, dword ptr [esi+464h]
		mov dword ptr [esi+464h], 0h
		add ebx, eax
		mov eax, dword ptr [esi+460h]
		mov dword ptr [esi+45ch], ebx
		add ecx, eax
		mov eax, dword ptr [esi+45ch]
		mov dword ptr [esi+458h], ecx
		mov dword ptr [esi+484h], eax
		mov eax, esi
L6e9db:
		add esp, 20h
		pop ebp
		pop edi
		pop esi
		ret 0ch
		org	1dc2h
L6e170:
		mov eax, dword ptr [esp+4h]
		mov dword ptr [Lcf90c], eax
		ret 4h
		org	1da2h
L6e150:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jle short L6e168
		mov ebx, eax
		mov eax, 186a0h
		mov edx, eax
		neg ebx
		sar edx, 1fh
		idiv ebx
L6e168:
		mov dword ptr [Lcf910], eax
		ret 4h
		org	1b62h
L6df10:
		push esi
		push edi
		push ebp
		sub esp, 0ch
		mov edx, dword ptr [esp+20h]
		test edx, edx
		jne short L6df25
		xor eax, eax
		jmp near ptr L6e141
L6df25:
		cmp dword ptr [edx+430h], 0ffffffffh
		jne short L6df39
		xor eax, eax
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		ret 8h
L6df39:
		mov ecx, dword ptr [esp+1ch]
		lea ebp, dword ptr [edx+1ch]
		test ecx, ecx
		je near ptr L6e0e0
		cmp dword ptr [edx+438h], 0h
		je near ptr L6e136
		mov dword ptr [esp+8h], edx
		mov dword ptr [esp+4h], ebp
		mov dword ptr [edx+438h], 0h
L6df67:
		mov eax, dword ptr [esp+8h]
		mov edx, dword ptr [eax+414h]
		test edx, edx
		je near ptr L6e0b5
		mov ebx, dword ptr [Lcf91c]
		mov esi, edx
		test ebx, ebx
		je short L6df9b
		push edx
		call dword ptr [Lcf91c]
		test al, al
		jne short L6df9b
		xor eax, eax
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		ret 8h
L6df9b:
		push esi
		call dword ptr [L11f918]
		mov dword ptr [esi+24h], eax
		mov ebp, dword ptr [esi+2ch]
		mov ecx, dword ptr [esi+20h]
		mov edi, dword ptr [esi+28h]
		mov dword ptr [esi+20h], 0h
		sub ebp, eax
		sub edi, ecx
		mov eax, dword ptr [esp+20h]
		mov dword ptr [esi+28h], edi
		cmp dword ptr [eax+374h], 0h
		je near ptr L6e0b5
		mov eax, dword ptr [esi+20h]
		mov ebx, dword ptr [esi+24h]
		shr eax, 0ah
		mov ecx, dword ptr [esi+38h]
		add eax, ebx
		sub ecx, eax
		mov eax, ecx
		and al, 0fch
		mov dword ptr [esp], eax
		cmp ebp, eax
		jae near ptr L6e0b5
		sub eax, ebp
		mov ebp, eax
		mov eax, dword ptr [esi+10h]
		mov edi, dword ptr [esi+18h]
		add eax, ebp
		cmp eax, edi
		jbe short L6e001
		mov ebp, edi
		sub ebp, dword ptr [esi+10h]
L6e001:
		mov edx, dword ptr [esi+50h]
		and ebp, 0fffffffch
		test edx, edx
		je short L6e00f
		xor eax, eax
		jmp short L6e014
L6e00f:
		mov eax, 80h
L6e014:
		mov dword ptr [esp], eax
		mov edi, dword ptr [esi+0ch]
		mov ebx, dword ptr [esi+4h]
		lea eax, dword ptr [edi+ebp*1]
		cmp eax, ebx
		jb short L6e083
		mov ecx, ebx
		mov al, byte ptr [esp]
		sub ecx, edi
		cld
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
		mov edi, dword ptr [esi+4h]
		mov eax, dword ptr [esi+0ch]
		mov ecx, ebp
		sub edi, eax
		mov al, byte ptr [esp]
		sub ecx, edi
		mov edi, dword ptr [esi]
		cld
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
		mov ecx, dword ptr [esi+4h]
		mov edx, dword ptr [esi+0ch]
		mov eax, dword ptr [esi]
		sub ecx, edx
		add eax, ebp
		sub eax, ecx
		mov dword ptr [esi+0ch], eax
		jmp short L6e0a5
L6e083:
		mov al, byte ptr [esp]
		mov ecx, ebp
		cld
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
		add dword ptr [esi+0ch], ebp
L6e0a5:
		mov ebx, dword ptr [esi+10h]
		mov ecx, dword ptr [esi+2ch]
		add ebx, ebp
		add ecx, ebp
		mov dword ptr [esi+10h], ebx
		mov dword ptr [esi+2ch], ecx
L6e0b5:
		mov esi, dword ptr [esp+8h]
		add esi, 4h
		mov edi, dword ptr [esp+4h]
		mov dword ptr [esp+8h], esi
		cmp esi, edi
		jb near ptr L6df67
		call dword ptr [L11f914]
		mov eax, 1h
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		ret 8h
L6e0e0:
		cmp dword ptr [edx+438h], 0h
		jne short L6e136
		mov edi, edx
		mov dword ptr [edx+438h], 1h
L6e0f5:
		mov eax, dword ptr [edi+414h]
		test eax, eax
		je short L6e12f
		cmp dword ptr [Lcf918], 0h
		je short L6e10f
		push eax
		call dword ptr [Lcf918]
L6e10f:
		mov esi, dword ptr [edi+414h]
		mov eax, dword ptr [esi]
		mov dword ptr [esi+0ch], eax
		mov dword ptr [esi+8h], eax
		mov ecx, dword ptr [esi+10h]
		mov eax, dword ptr [esi+2ch]
		mov dword ptr [esi+10h], 0h
		sub eax, ecx
		mov dword ptr [esi+2ch], eax
L6e12f:
		add edi, 4h
		cmp edi, ebp
		jne short L6e0f5
L6e136:
		call dword ptr [L11f914]
		mov eax, 1h
L6e141:
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		ret 8h
		org	1a12h
SMACKCLOSE:
		push esi
		push edi
		push ebp
		mov ebp, dword ptr [esp+10h]
		test ebp, ebp
		je near ptr L6defc
		cmp dword ptr [ebp+430h], 0ffffffffh
		je short L6de30
		mov esi, ebp
		lea edi, dword ptr [ebp+1ch]
L6dddd:
		mov ebx, dword ptr [esi+414h]
		test ebx, ebx
		je short L6de1f
		push ebx
		call dword ptr [L11f91c]
		mov eax, dword ptr [esi+414h]
		mov edx, dword ptr [eax]
		push edx
		call RADFREE
		mov ebx, dword ptr [esi+414h]
		push ebx
		call RADFREE
		mov ecx, dword ptr [Lcf904]
		dec ecx
		mov dword ptr [esi+414h], 0h
		mov dword ptr [Lcf904], ecx
L6de1f:
		add esi, 4h
		cmp esi, edi
		jne short L6dddd
		mov dword ptr [ebp+430h], 0ffffffffh
L6de30:
		mov esi, dword ptr [Lcf904]
		test esi, esi
		jne short L6de50
		mov edi, dword ptr [Lcf908]
		test edi, edi
		je short L6de50
		push edi
		call RADFREE
		mov dword ptr [Lcf908], esi
L6de50:
		mov ebx, dword ptr [ebp+3a4h]
		cmp ebx, 0ffffffffh
		je short L6de6d
		test byte ptr [ebp+391h], 10h
		jne short L6de6d
		push ebx
		call L8c121
		add esp, 4h
L6de6d:
		mov esi, dword ptr [ebp+3b0h]
		test esi, esi
		je short L6de7d
		push esi
		call RADFREE
L6de7d:
		mov eax, dword ptr [ebp+3ach]
		test eax, eax
		je short L6de8d
		push eax
		call RADFREE
L6de8d:
		mov ebx, dword ptr [ebp+3cch]
		test ebx, ebx
		je short L6de9d
		push ebx
		call RADFREE
L6de9d:
		mov esi, dword ptr [ebp+3bch]
		test esi, esi
		je short L6dead
		push esi
		call RADFREE
L6dead:
		mov eax, dword ptr [ebp+43ch]
		test eax, eax
		je short L6debd
		push eax
		call RADFREE
L6debd:
		mov ecx, 4bch
		mov edi, ebp
		mov esi, dword ptr [ebp+390h]
		xor al, al
		and esi, 2000000h
		cld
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
		test esi, esi
		jne short L6def6
		push ebp
		call RADFREE
L6def6:
		call dword ptr [L11fc30]
L6defc:
		pop ebp
		pop edi
		pop esi
		ret 4h
		org	1602h
L6d9b0:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		sub esp, 1ch
		mov dword ptr [esp], eax
		cmp dword ptr [eax+430h], 0ffffffffh
		je near ptr L6ddb0
		cmp dword ptr [eax+438h], 0h
		jne near ptr L6ddb0
		cmp dword ptr [eax+410h], 0h
		je short L6d9e9
		mov dword ptr [eax+434h], 1h
L6d9e9:
		mov eax, dword ptr [esp]
		mov eax, dword ptr [eax+430h]
		mov esi, dword ptr [esp]
		shl eax, 2h
		add eax, esi
		mov eax, dword ptr [eax+414h]
		mov dword ptr [esp+8h], eax
		mov edx, dword ptr [esp+8h]
		mov eax, dword ptr [eax+1ch]
		mov edi, dword ptr [edx+20h]
		mov ebp, dword ptr [edx+28h]
		add edi, eax
		mov eax, dword ptr [edx+1ch]
		mov dword ptr [edx+20h], edi
		add ebp, eax
		mov dword ptr [edx+28h], ebp
		cmp dword ptr [edx+20h], 0fa00000h
		jbe short L6da58
		mov eax, dword ptr [esp+8h]
		cmp dword ptr [eax+28h], 2000000h
		jbe short L6da58
		mov ecx, dword ptr [eax+20h]
		mov esi, dword ptr [eax+28h]
		mov edi, dword ptr [eax+24h]
		sub ecx, 0fa00000h
		sub esi, 0fa00000h
		mov dword ptr [eax+20h], ecx
		add edi, 3e800h
		mov dword ptr [eax+28h], esi
		mov dword ptr [eax+24h], edi
L6da58:
		mov eax, dword ptr [esp]
		lea ecx, dword ptr [esp+4h]
		mov eax, dword ptr [eax+390h]
		mov edx, 2000h
		mov dword ptr [esp+4h], eax
		xor al, al
L6da70:
		mov ebp, dword ptr [ecx]
		test edx, ebp
		je short L6da80
		not edx
		mov ebx, ebp
		and ebx, edx
		mov dword ptr [ecx], ebx
		jmp short L6da8a
L6da80:
		inc al
		add edx, edx
		cmp al, 7h
		jb short L6da70
		mov al, 0ffh
L6da8a:
		mov byte ptr [esp+18h], al
		and eax, 0ffh
		mov ecx, dword ptr [esp]
		shl eax, 2h
		add eax, ecx
		mov esi, dword ptr [eax+3d4h]
		test esi, esi
		jne short L6daa9
		xor eax, eax
		jmp short L6dab9
L6daa9:
		test byte ptr [eax+4bh], 80h
		je short L6dab4
		mov eax, dword ptr [esi+4h]
		jmp short L6dab9
L6dab4:
		mov eax, dword ptr [esi]
		sub eax, 4h
L6dab9:
		mov dword ptr [esp+10h], eax
		xor edx, edx
		test eax, eax
		sete al
		mov dl, al
		xor eax, eax
		mov al, byte ptr [esp+18h]
		mov edi, dword ptr [esp]
		shl eax, 2h
		add eax, edi
		mov eax, dword ptr [eax+414h]
		mov dword ptr [eax+4ch], edx
		test edx, edx
		jne near ptr L6dd7e
		cmp dword ptr [Lcf904], 0h
		je short L6daf4
		call dword ptr [L11f914]
L6daf4:
		xor eax, eax
		mov al, byte ptr [esp+18h]
		mov edx, dword ptr [esp]
		shl eax, 2h
		add eax, edx
		mov ebp, dword ptr [eax+414h]
		mov ebx, dword ptr [esp+10h]
		mov eax, dword ptr [ebp+10h]
		mov ecx, dword ptr [ebp+18h]
		add eax, ebx
		cmp eax, ecx
		jbe short L6db26
		mov eax, ecx
		mov edi, dword ptr [ebp+10h]
		sub eax, edi
		mov dword ptr [esp+10h], eax
		inc dword ptr [ebp+30h]
L6db26:
		cmp dword ptr [ebp+5ch], 0h
		je short L6db3a
		mov dword ptr [ebp+58h], 0h
		mov dword ptr [ebp+5ch], 0h
L6db3a:
		mov ebx, dword ptr [ebp+58h]
		test ebx, ebx
		je near ptr L6dc50
		mov eax, dword ptr [esp+10h]
		mov edi, dword ptr [ebp+38h]
		mov dword ptr [ebp+5ch], 1h
		cmp eax, edi
		jae near ptr L6dc48
		cmp dword ptr [ebp+2ch], 0h
		je near ptr L6dc48
		mov ebx, dword ptr [esp+10h]
		mov eax, edi
		sub eax, ebx
		mov dword ptr [esp+0ch], eax
		mov eax, dword ptr [ebp+10h]
		mov edi, dword ptr [esp+0ch]
		add eax, ebx
		mov edx, dword ptr [ebp+18h]
		add eax, edi
		cmp eax, edx
		jbe short L6db94
		mov eax, edx
		mov ebx, dword ptr [ebp+10h]
		mov ecx, dword ptr [esp+10h]
		sub eax, ebx
		sub eax, ecx
		mov dword ptr [esp+0ch], eax
L6db94:
		cmp dword ptr [esp+0ch], 0h
		je near ptr L6dc54
		mov eax, dword ptr [ebp+34h]
		inc eax
		mov edx, dword ptr [ebp+50h]
		mov dword ptr [ebp+34h], eax
		test edx, edx
		je short L6dbb1
		xor eax, eax
		jmp short L6dbb6
L6dbb1:
		mov eax, 80h
L6dbb6:
		mov byte ptr [esp+14h], al
		mov edi, dword ptr [ebp+0ch]
		mov eax, dword ptr [esp+0ch]
		mov ebx, dword ptr [ebp+4h]
		add eax, edi
		cmp eax, ebx
		jbe short L6dbfd
		mov ecx, ebx
		mov al, byte ptr [esp+14h]
		sub ecx, edi
		cld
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
		mov eax, dword ptr [ebp+4h]
		sub eax, dword ptr [ebp+0ch]
		mov ecx, dword ptr [esp+0ch]
		mov edi, dword ptr [ebp+0h]
		sub ecx, eax
		jmp short L6dc01
L6dbfd:
		mov ecx, dword ptr [esp+0ch]
L6dc01:
		mov al, byte ptr [esp+14h]
		cld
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
		mov eax, dword ptr [esp+0ch]
		mov edi, dword ptr [ebp+24h]
		add edi, eax
		mov edx, dword ptr [ebp+0ch]
		mov dword ptr [ebp+24h], edi
		add edx, eax
		mov ebx, dword ptr [ebp+4h]
		mov dword ptr [ebp+0ch], edx
		cmp edx, ebx
		jb short L6dc54
		mov eax, edx
		mov edx, dword ptr [ebp+0h]
		sub eax, ebx
		add edx, eax
		mov dword ptr [ebp+0ch], edx
		jmp short L6dc54
L6dc48:
		xor edx, edx
		mov dword ptr [esp+0ch], edx
		jmp short L6dc54
L6dc50:
		mov dword ptr [esp+0ch], ebx
L6dc54:
		xor eax, eax
		mov al, byte ptr [esp+18h]
		mov edi, dword ptr [esp]
		shl eax, 2h
		add eax, edi
		test byte ptr [eax+4bh], 80h
		je short L6dc8e
		mov edi, dword ptr [ebp+0ch]
		push edi
		mov eax, dword ptr [ebp+4h]
		push eax
		mov edx, dword ptr [ebp+0h]
		push edx
		mov ebx, dword ptr [Lcf908]
		push ebx
		mov ecx, dword ptr [esp+20h]
		push ecx
		add esi, 8h
		push esi
		call La3af0
		add esp, 18h
		jmp short L6dce2
L6dc8e:
		mov eax, dword ptr [esp+10h]
		mov edi, dword ptr [ebp+0ch]
		mov ebx, dword ptr [ebp+4h]
		add eax, edi
		lea edx, dword ptr [esi+4h]
		cmp eax, ebx
		jbe short L6dccd
		mov ecx, ebx
		mov esi, edx
		sub ecx, edi
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		mov eax, dword ptr [ebp+4h]
		sub eax, dword ptr [ebp+0ch]
		mov ecx, dword ptr [esp+10h]
		sub ecx, eax
		shl eax, 2h
		mov edi, dword ptr [ebp+0h]
		lea esi, dword ptr [edx+eax*1]
		jmp short L6dcd3
L6dccd:
		mov ecx, dword ptr [esp+10h]
		mov esi, edx
L6dcd3:
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
L6dce2:
		mov eax, dword ptr [esp+10h]
		mov esi, dword ptr [esp+0ch]
		mov edi, dword ptr [ebp+2ch]
		mov edx, dword ptr [ebp+10h]
		add eax, esi
		mov ebx, dword ptr [ebp+0ch]
		add edi, eax
		add edx, eax
		mov dword ptr [ebp+2ch], edi
		mov eax, dword ptr [esp+10h]
		mov dword ptr [ebp+10h], edx
		add ebx, eax
		mov ecx, dword ptr [ebp+4h]
		mov dword ptr [ebp+0ch], ebx
		cmp ebx, ecx
		jb short L6dd1b
		mov eax, ebx
		mov edx, dword ptr [ebp+0h]
		sub eax, ecx
		add edx, eax
		mov dword ptr [ebp+0ch], edx
L6dd1b:
		lea ebp, dword ptr [esp+4h]
		mov edx, 2000h
		xor al, al
L6dd26:
		mov edi, dword ptr [ebp+0h]
		test edx, edi
		je short L6dd38
		not edx
		mov ebx, edi
		and ebx, edx
		mov dword ptr [ebp+0h], ebx
		jmp short L6dd42
L6dd38:
		inc al
		add edx, edx
		cmp al, 7h
		jb short L6dd26
		mov al, 0ffh
L6dd42:
		mov byte ptr [esp+18h], al
		cmp al, 0ffh
		je short L6dd7e
		and eax, 0ffh
		mov ecx, dword ptr [esp]
		shl eax, 2h
		add eax, ecx
		mov esi, dword ptr [eax+3d4h]
		test esi, esi
		jne short L6dd65
		xor eax, eax
		jmp short L6dd75
L6dd65:
		test byte ptr [eax+4bh], 80h
		je short L6dd70
		mov eax, dword ptr [esi+4h]
		jmp short L6dd75
L6dd70:
		mov eax, dword ptr [esi]
		sub eax, 4h
L6dd75:
		mov dword ptr [esp+10h], eax
		jmp near ptr L6daf4
L6dd7e:
		mov eax, dword ptr [esp+8h]
		mov edx, dword ptr [esp+8h]
		mov eax, dword ptr [eax+20h]
		mov esi, dword ptr [edx+24h]
		shr eax, 0ah
		mov edi, dword ptr [edx+2ch]
		add eax, esi
		cmp eax, edi
		jbe short L6ddb0
		mov eax, dword ptr [edx+20h]
		mov ebp, dword ptr [edx+28h]
		mov dword ptr [edx+20h], 0h
		sub ebp, eax
		mov eax, dword ptr [edx+2ch]
		mov dword ptr [edx+28h], ebp
		mov dword ptr [edx+24h], eax
L6ddb0:
		add esp, 1ch
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	1582h
L6d930:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		mov esi, eax
		mov edx, dword ptr [eax+430h]
		cmp edx, 0ffffffffh
		je short L6d998
		cmp dword ptr [eax+438h], 0h
		jne short L6d998
		cmp dword ptr [eax+434h], 0h
		jne short L6d959
		mov al, 1h
		jmp short L6d99a
L6d959:
		mov eax, edx
		mov eax, dword ptr [esi+eax*4+414h]
		mov edi, dword ptr [eax+4ch]
		test edi, edi
		jne short L6d998
		push eax
		call dword ptr [L11f918]
		mov edx, eax
		mov eax, dword ptr [esi+430h]
		mov eax, dword ptr [esi+eax*4+414h]
		mov ebx, dword ptr [eax+28h]
		mov ebp, dword ptr [eax+24h]
		shr ebx, 0ah
		add ebx, ebp
		cmp edx, ebx
		jb short L6d998
		mov al, 1h
		mov dword ptr [esi+434h], edi
		jmp short L6d99a
L6d998:
		xor al, al
L6d99a:
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	1492h
SMACKDOFRAME:
		push esi
		push edi
		sub esp, 4h
		mov esi, dword ptr [esp+10h]
		test esi, esi
		jne short L6d854
		xor eax, eax
		jmp near ptr L6d926
L6d854:
		cmp dword ptr [esi+39ch], 0h
		je short L6d867
		xor eax, eax
		add esp, 4h
		pop edi
		pop esi
		ret 4h
L6d867:
		call dword ptr [Ld08f0]
		mov dword ptr [esi+474h], eax
		mov ebx, dword ptr [esi+47ch]
		mov dword ptr [esi+470h], eax
		test ebx, ebx
		jne short L6d889
		mov dword ptr [esi+47ch], eax
L6d889:
		cmp dword ptr [esi+68h], 0h
		je short L6d89b
		mov eax, dword ptr [esi+374h]
		mov dword ptr [esi+3c4h], eax
L6d89b:
		mov edi, dword ptr [esi+488h]
		inc edi
		mov eax, esi
		mov dword ptr [esi+488h], edi
		call L6d9b0
		cmp dword ptr [esi+410h], 0h
		jne short L6d8c1
		xor dl, dl
		xor al, al
		mov byte ptr [esp], dl
		jmp short L6d8d6
L6d8c1:
		mov eax, esi
		call L6d930
		mov byte ptr [esp], al
		test byte ptr [esi+391h], 4h
		je short L6d8d6
		xor al, al
L6d8d6:
		cmp dword ptr [esi+3b0h], 0h
		je short L6d912
		test al, al
		je short L6d8eb
		inc dword ptr [esi+48ch]
		jmp short L6d912
L6d8eb:
		mov ebx, dword ptr [esi+3b0h]
		push ebx
		mov ecx, dword ptr [esi+3ach]
		push ecx
		mov edi, dword ptr [esi+3f0h]
		push edi
		mov dword ptr [esi+3f4h], 1h
		call La3720
		add esp, 0ch
L6d912:
		cmp dword ptr [Lcf904], 0h
		je short L6d921
		call dword ptr [L11f914]
L6d921:
		xor eax, eax
		mov al, byte ptr [esp]
L6d926:
		add esp, 4h
		pop edi
		pop esi
		ret 4h
		org	1372h
L6d720:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		mov esi, eax
		mov edx, dword ptr [esi+470h]
		mov eax, 0ffffffffh
		test edx, edx
		je near ptr L6d7c1
		call dword ptr [Ld08f0]
		mov edx, eax
		mov ebx, dword ptr [esi+470h]
		mov ecx, dword ptr [esi+498h]
		sub edx, ebx
		mov dword ptr [esi+470h], 0h
		cmp edx, ecx
		jbe short L6d799
		mov ebx, dword ptr [esi+4a0h]
		cmp ebx, dword ptr [esi+374h]
		je short L6d791
		mov ebx, dword ptr [esi+498h]
		mov dword ptr [esi+49ch], ebx
		mov ebx, dword ptr [esi+4a0h]
		mov dword ptr [esi+4a4h], ebx
		mov ebx, dword ptr [esi+374h]
		mov dword ptr [esi+4a0h], ebx
L6d791:
		mov dword ptr [esi+498h], edx
		jmp short L6d7c1
L6d799:
		cmp edx, dword ptr [esi+49ch]
		jbe short L6d7c1
		mov ebx, dword ptr [esi+4a0h]
		cmp ebx, dword ptr [esi+374h]
		je short L6d7c1
		mov dword ptr [esi+49ch], edx
		mov edx, dword ptr [esi+374h]
		mov dword ptr [esi+4a4h], edx
L6d7c1:
		cmp dword ptr [esi+478h], 0h
		je short L6d7f7
		cmp eax, 0ffffffffh
		jne short L6d7d5
		call dword ptr [Ld08f0]
L6d7d5:
		mov edx, eax
		mov ebp, dword ptr [esi+478h]
		mov ebx, dword ptr [esi+490h]
		sub edx, ebp
		mov dword ptr [esi+478h], 0h
		add ebx, edx
		mov dword ptr [esi+490h], ebx
L6d7f7:
		cmp dword ptr [esi+474h], 0h
		je short L6d82b
		cmp eax, 0ffffffffh
		jne short L6d80b
		call dword ptr [Ld08f0]
L6d80b:
		mov edi, dword ptr [esi+474h]
		mov ebp, dword ptr [esi+494h]
		sub eax, edi
		mov dword ptr [esi+474h], 0h
		add ebp, eax
		mov dword ptr [esi+494h], ebp
L6d82b:
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	1252h
L6d600:
		push esi
		push edi
		push ebp
		mov edi, dword ptr [esp+10h]
		mov esi, dword ptr [esp+14h]
		mov eax, esi
		call L6d720
		call dword ptr [Ld08f0]
		mov ebx, dword ptr [esi+47ch]
		sub eax, ebx
		mov dword ptr [edi], eax
		mov eax, dword ptr [esi+410h]
		mov dword ptr [edi+4h], eax
		mov eax, dword ptr [esi+480h]
		mov dword ptr [edi+8h], eax
		mov eax, dword ptr [esi+488h]
		mov dword ptr [edi+0ch], eax
		mov eax, dword ptr [esi+48ch]
		mov dword ptr [edi+10h], eax
		mov eax, dword ptr [esi+490h]
		mov dword ptr [edi+18h], eax
		mov eax, dword ptr [esi+45ch]
		mov edx, dword ptr [esi+484h]
		sub eax, edx
		mov dword ptr [edi+1ch], eax
		mov eax, dword ptr [esi+464h]
		mov dword ptr [edi+24h], eax
		mov eax, dword ptr [esi+494h]
		mov dword ptr [edi+20h], eax
		mov ebx, dword ptr [esi+45ch]
		add ebx, dword ptr [esi+464h]
		je short L6d699
		mov eax, dword ptr [esi+458h]
		mov ebp, dword ptr [esi+460h]
		mov ecx, 3e8h
		add eax, ebp
		mul ecx
		div ebx
		jmp short L6d69b
L6d699:
		xor eax, eax
L6d69b:
		mov dword ptr [edi+28h], eax
		mov eax, dword ptr [esi+498h]
		mov dword ptr [edi+2ch], eax
		mov eax, dword ptr [esi+4a0h]
		inc eax
		mov dword ptr [edi+34h], eax
		mov eax, dword ptr [esi+49ch]
		mov dword ptr [edi+30h], eax
		mov eax, dword ptr [esi+4a4h]
		inc eax
		mov dword ptr [edi+38h], eax
		mov eax, dword ptr [esi+4a8h]
		mov dword ptr [edi+3ch], eax
		mov eax, dword ptr [esi+4ach]
		mov dword ptr [edi+48h], eax
		mov eax, dword ptr [esi+450h]
		mov dword ptr [edi+4ch], eax
		mov eax, dword ptr [esi+468h]
		mov dword ptr [edi+50h], eax
		mov eax, dword ptr [esi+4b4h]
		mov dword ptr [edi+40h], eax
		mov eax, dword ptr [esi+4b8h]
		inc eax
		mov dword ptr [edi+44h], eax
		mov eax, dword ptr [esi+430h]
		cmp eax, 0ffffffffh
		je short L6d712
		mov eax, dword ptr [esi+eax*4+414h]
		mov eax, dword ptr [eax+34h]
		jmp short L6d714
L6d712:
		xor eax, eax
L6d714:
		mov dword ptr [edi+14h], eax
		pop ebp
		pop edi
		pop esi
		ret 8h
		org	1192h
SMACKNEXTFRAME:
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+10h]
		test esi, esi
		je near ptr L6d5f9
		cmp dword ptr [esi+39ch], 0h
		je short L6d563
		inc dword ptr [esi+374h]
		jmp near ptr L6d5f9
L6d563:
		cmp dword ptr [Lcf904], 0h
		je short L6d572
		call dword ptr [L11f914]
L6d572:
		mov eax, esi
		call L6d720
		mov edx, dword ptr [esi+374h]
		mov ebx, dword ptr [esi+3c8h]
		mov edi, dword ptr [esi+374h]
		mov ecx, dword ptr [esi+3c0h]
		inc edi
		mov edx, dword ptr [ebx+edx*4]
		mov dword ptr [esi+374h], edi
		add ecx, edx
		mov ebp, dword ptr [esi+0ch]
		mov dword ptr [esi+3c0h], ecx
		cmp edi, ebp
		jae short L6d5e3
		test byte ptr [esi+391h], 2h
		jne short L6d5e3
		mov edx, dword ptr [esi+3bch]
		mov dword ptr [esi+3c0h], edx
		mov ebx, dword ptr [esi+3c8h]
		mov edx, dword ptr [esi+374h]
		mov edx, dword ptr [ebx+edx*4]
		mov eax, esi
		mov dword ptr [esi+378h], edx
		mov ebx, edx
		mov edx, dword ptr [esi+3bch]
		call L6f300
L6d5e3:
		mov eax, esi
		call L6eca0
		cmp dword ptr [Lcf904], 0h
		je short L6d5f9
		call dword ptr [L11f914]
L6d5f9:
		pop ebp
		pop edi
		pop esi
		ret 4h
		org	3242h
L6f5f0:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov esi, eax
		xor edx, edx
		mov dword ptr [esp], edx
		mov eax, dword ptr [eax+374h]
		cmp eax, dword ptr [esi+0ch]
		jae near ptr L6f6f2
		mov eax, dword ptr [esi+450h]
		sub eax, dword ptr [esi+44ch]
		cmp eax, 1000h
		jl near ptr L6f6f2
		call dword ptr [Ld08f0]
		mov ebp, eax
		mov eax, esp
		push eax
		mov ebx, dword ptr [esi+448h]
		push 1000h
		; mov eax,ds
		db	8ch,0d8h
		and eax, 0ffffh
		push eax
		push ebx
		mov edi, dword ptr [esi+3a4h]
		push edi
		call L8c059
		add esp, 14h
		mov edx, dword ptr [esi+44ch]
		mov eax, dword ptr [esp]
		add edx, eax
		mov dword ptr [esi+44ch], edx
		mov ebx, dword ptr [esi+448h]
		add ebx, dword ptr [esp]
		mov ecx, dword ptr [esi+440h]
		mov eax, ebx
		mov dword ptr [esi+448h], ebx
		cmp ebx, ecx
		jbe short L6f692
		mov eax, dword ptr [esi+43ch]
		mov dword ptr [esi+440h], ebx
		mov dword ptr [esi+448h], eax
L6f692:
		mov eax, dword ptr [esi+44ch]
		cmp eax, dword ptr [esi+468h]
		jbe short L6f6a6
		mov dword ptr [esi+468h], eax
L6f6a6:
		mov eax, dword ptr [esp]
		mov edx, dword ptr [esi+460h]
		add edx, eax
		mov ebx, dword ptr [esi+4b0h]
		mov dword ptr [esi+460h], edx
		test ebx, ebx
		je short L6f6dc
		mov ecx, 3e8h
		mov eax, dword ptr [esp]
		mul ecx
		div ebx
		lea edi, dword ptr [eax+ebp*1]
L6f6d0:
		call dword ptr [Ld08f0]
		cmp eax, edi
		jb short L6f6d0
		jmp short L6f6e2
L6f6dc:
		call dword ptr [Ld08f0]
L6f6e2:
		mov ecx, dword ptr [esi+464h]
		sub eax, ebp
		add ecx, eax
		mov dword ptr [esi+464h], ecx
L6f6f2:
		mov eax, dword ptr [esp]
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	3352h
L6f700:
		push ebx
		push ecx
		mov ebx, dword ptr [eax+46ch]
		add ebx, edx
		mov ecx, dword ptr [eax+4ach]
		mov dword ptr [eax+46ch], ebx
		cmp ebx, ecx
		jbe short L6f720
		mov dword ptr [eax+4ach], ebx
L6f720:
		push edx
		call RADMALLOC
		pop ecx
		pop ebx
		ret
		org	2f52h
L6f300:
		push ecx
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov ebp, eax
		mov dword ptr [esp+10h], edx
		mov dword ptr [esp+14h], ebx
		xor edx, edx
		mov dword ptr [esp+0ch], edx
		mov dword ptr [esp], edx
		call dword ptr [Ld08f0]
		mov ecx, dword ptr [ebp+43ch]
		mov dword ptr [esp+8h], eax
		test ecx, ecx
		jne short L6f35e
		mov eax, esp
		push eax
		mov esi, dword ptr [esp+18h]
		push esi
		; mov eax,ds
		db	8ch,0d8h
		and eax, 0ffffh
		push eax
		mov edi, dword ptr [esp+1ch]
		push edi
		mov eax, dword ptr [ebp+3a4h]
		push eax
		call L8c059
		add esp, 14h
		mov eax, dword ptr [esp]
		mov dword ptr [esp+0ch], eax
		jmp near ptr L6f589
L6f35e:
		cmp dword ptr [ebp+44ch], 0h
		je near ptr L6f447
		mov eax, dword ptr [ebp+440h]
		sub eax, dword ptr [ebp+444h]
		mov ecx, dword ptr [esp+14h]
		mov dword ptr [esp+4h], eax
		cmp eax, ecx
		jbe short L6f387
		mov dword ptr [esp+4h], ecx
L6f387:
		mov esi, dword ptr [esp+4h]
		mov eax, dword ptr [ebp+44ch]
		cmp eax, esi
		jae short L6f399
		mov dword ptr [esp+4h], eax
L6f399:
		mov ecx, dword ptr [esp+4h]
		mov edi, dword ptr [esp+10h]
		mov esi, dword ptr [ebp+444h]
		cld
		mov bl, cl
		shr ecx, 2h
		rep movsd
		mov cl, bl
		and cl, 3h
		rep movsb
		mov eax, dword ptr [esp+4h]
		sub dword ptr [ebp+44ch], eax
		mov edx, dword ptr [ebp+454h]
		mov eax, dword ptr [esp+4h]
		add edx, eax
		mov dword ptr [ebp+454h], edx
		mov ebx, dword ptr [ebp+444h]
		add ebx, dword ptr [esp+4h]
		mov ecx, dword ptr [ebp+440h]
		mov dword ptr [ebp+444h], ebx
		cmp ebx, ecx
		jb short L6f41d
		mov eax, dword ptr [ebp+43ch]
		mov dword ptr [ebp+444h], eax
		mov esi, eax
		mov eax, dword ptr [ebp+450h]
		add esi, eax
		mov dword ptr [ebp+440h], esi
		cmp dword ptr [ebp+44ch], 0h
		jne short L6f41d
		mov eax, dword ptr [ebp+444h]
		mov dword ptr [ebp+448h], eax
L6f41d:
		mov eax, dword ptr [esp+4h]
		mov edi, dword ptr [esp+0ch]
		mov edx, dword ptr [esp+14h]
		mov ebx, dword ptr [esp+10h]
		add edi, eax
		sub edx, eax
		add ebx, eax
		mov dword ptr [esp+0ch], edi
		mov dword ptr [esp+14h], edx
		mov dword ptr [esp+10h], ebx
		test edx, edx
		jne near ptr L6f35e
L6f447:
		cmp dword ptr [Lcf904], 0h
		je short L6f456
		call dword ptr [L11f914]
L6f456:
		mov edi, dword ptr [esp+14h]
		cmp edi, 1000h
		jbe near ptr L6f508
		cmp edi, 4000h
		jbe short L6f475
		mov eax, 4000h
		jmp short L6f47d
L6f475:
		mov eax, edi
		shr eax, 0ch
		shl eax, 0ch
L6f47d:
		lea esi, dword ptr [esp+4h]
		push esi
		mov edi, eax
		push eax
		; mov eax,ds
		db	8ch,0d8h
		and eax, 0ffffh
		push eax
		mov edx, dword ptr [esp+1ch]
		push edx
		mov ebx, dword ptr [ebp+3a4h]
		push ebx
		call L8c059
		add esp, 14h
		mov eax, dword ptr [esp+4h]
		mov ecx, dword ptr [esp+14h]
		mov esi, dword ptr [esp+10h]
		mov edx, dword ptr [esp+0ch]
		mov ebx, dword ptr [esp]
		sub ecx, eax
		add esi, eax
		add edx, eax
		add ebx, eax
		mov dword ptr [esp+14h], ecx
		mov dword ptr [esp], ebx
		mov dword ptr [esp+10h], esi
		mov ecx, dword ptr [ebp+454h]
		mov dword ptr [esp+0ch], edx
		add ecx, eax
		mov esi, dword ptr [Lcf904]
		mov dword ptr [ebp+454h], ecx
		test esi, esi
		je short L6f4e9
		call dword ptr [L11f914]
L6f4e9:
		cmp edi, dword ptr [esp+4h]
		je near ptr L6f456
		cmp dword ptr [esp+14h], 0h
		je near ptr L6f456
		mov dword ptr [ebp+39ch], 1h
L6f508:
		mov ebx, dword ptr [esp+14h]
		test ebx, ebx
		je short L6f589
		lea eax, dword ptr [esp+4h]
		lea esi, dword ptr [ebx+0fffh]
		mov edi, dword ptr [ebp+43ch]
		shr esi, 0ch
		push eax
		shl esi, 0ch
		; mov eax,ds
		db	8ch,0d8h
		push esi
		and eax, 0ffffh
		push eax
		push edi
		mov ecx, dword ptr [ebp+3a4h]
		push ecx
		call L8c059
		add esp, 14h
		mov eax, dword ptr [esp+4h]
		add dword ptr [esp], eax
		mov eax, dword ptr [ebp+43ch]
		mov dword ptr [ebp+444h], eax
		mov ebx, dword ptr [esp+4h]
		add ebx, eax
		mov dword ptr [ebp+448h], ebx
		mov eax, dword ptr [esp+4h]
		mov dword ptr [ebp+44ch], eax
		cmp esi, eax
		je near ptr L6f35e
		mov eax, dword ptr [esp+14h]
		cmp eax, dword ptr [esp+4h]
		jbe near ptr L6f35e
		mov dword ptr [ebp+39ch], 1h
L6f589:
		mov eax, dword ptr [esp]
		mov ebx, dword ptr [ebp+458h]
		add ebx, eax
		mov ecx, dword ptr [ebp+4b0h]
		mov dword ptr [ebp+458h], ebx
		test ecx, ecx
		je short L6f5c8
		mov eax, dword ptr [esp]
		mov ebx, ecx
		mov ecx, 3e8h
		mul ecx
		div ebx
		mov ebx, dword ptr [esp+8h]
		add ebx, eax
		mov dword ptr [esp], ebx
L6f5bb:
		call dword ptr [Ld08f0]
		cmp eax, dword ptr [esp]
		jb short L6f5bb
		jmp short L6f5ce
L6f5c8:
		call dword ptr [Ld08f0]
L6f5ce:
		mov edi, dword ptr [esp+8h]
		mov edx, dword ptr [ebp+45ch]
		sub eax, edi
		add edx, eax
		mov eax, dword ptr [esp+0ch]
		mov dword ptr [ebp+45ch], edx
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ecx
		ret
		org	2c82h
L6f030:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov ebp, eax
		cmp dword ptr [eax+374h], 0h
		jne near ptr L6f113
		lea edi, dword ptr [eax+6ch]
		mov ecx, 304h
		xor al, al
		cld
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
		mov ebx, dword ptr [ebp+430h]
		cmp ebx, 0ffffffffh
		je near ptr L6f113
		mov eax, ebx
		mov eax, dword ptr [ebp+eax*4+414h]
		cmp dword ptr [eax+2ch], 0h
		je near ptr L6f113
		mov edx, 1h
		lea eax, dword ptr [ebx+edx*1]
		cmp eax, 7h
		jae short L6f0b9
		lea edi, dword ptr [eax*4+0h]
		add edi, ebp
		lea esi, dword ptr [ebp+1ch]
L6f0a7:
		cmp dword ptr [edi+414h], 0h
		je short L6f0b1
		inc edx
L6f0b1:
		add edi, 4h
		inc eax
		cmp edi, esi
		jb short L6f0a7
L6f0b9:
		cmp edx, dword ptr [Lcf904]
		jne short L6f113
		mov edi, ebp
		lea eax, dword ptr [ebp+1ch]
		mov dword ptr [esp], eax
L6f0c9:
		mov esi, dword ptr [edi+414h]
		test esi, esi
		je short L6f109
		push esi
		call dword ptr [L11f910]
		mov dword ptr [esi+10h], 0h
		mov dword ptr [esi+24h], 0h
		mov eax, dword ptr [esi]
		mov dword ptr [esi+2ch], 0h
		mov dword ptr [esi+0ch], eax
		mov dword ptr [esi+8h], eax
		mov edx, dword ptr [esi+28h]
		mov eax, dword ptr [esi+20h]
		mov dword ptr [esi+20h], 0h
		sub edx, eax
		mov dword ptr [esi+28h], edx
L6f109:
		mov ecx, dword ptr [esp]
		add edi, 4h
		cmp edi, ecx
		jne short L6f0c9
L6f113:
		mov ebx, dword ptr [ebp+374h]
		xor esi, esi
		xor eax, eax
		test ebx, ebx
		jbe short L6f139
		mov edx, dword ptr [ebp+3c8h]
L6f127:
		inc eax
		mov ecx, dword ptr [edx]
		add edx, 4h
		mov edi, dword ptr [ebp+374h]
		add esi, ecx
		cmp eax, edi
		jb short L6f127
L6f139:
		test byte ptr [ebp+391h], 2h
		je short L6f157
		mov eax, dword ptr [ebp+3bch]
		add eax, esi
		mov dword ptr [ebp+3c0h], eax
		xor eax, eax
		jmp near ptr L6f29a
L6f157:
		mov eax, dword ptr [ebp+3b8h]
		mov edx, dword ptr [ebp+454h]
		add esi, eax
		cmp esi, edx
		jb short L6f1c9
		mov ebx, dword ptr [ebp+44ch]
		lea eax, dword ptr [edx+ebx*1]
		cmp eax, esi
		jb short L6f1c9
		mov eax, esi
		sub eax, edx
		sub ebx, eax
		mov ecx, dword ptr [ebp+444h]
		mov dword ptr [ebp+44ch], ebx
		add ecx, eax
		mov edi, dword ptr [ebp+440h]
		mov dword ptr [ebp+444h], ecx
		cmp ecx, edi
		jb near ptr L6f24d
		mov eax, ecx
		mov edx, dword ptr [ebp+43ch]
		sub eax, edi
		add edx, eax
		mov dword ptr [ebp+444h], edx
		mov eax, dword ptr [ebp+43ch]
		mov edx, dword ptr [ebp+450h]
		add eax, edx
		mov dword ptr [ebp+440h], eax
		jmp near ptr L6f24d
L6f1c9:
		mov dword ptr [ebp+44ch], 0h
		push esi
		mov eax, dword ptr [ebp+43ch]
		mov edx, dword ptr [ebp+450h]
		mov ecx, dword ptr [ebp+3a4h]
		mov dword ptr [ebp+448h], eax
		push ecx
		mov dword ptr [ebp+444h], eax
		add eax, edx
		mov ebx, esi
		mov dword ptr [ebp+440h], eax
		call L8c0f1
		add esp, 8h
		and ebx, 0fffh
		je short L6f24d
		mov eax, 1000h
		sub eax, ebx
		mov edx, dword ptr [ebp+444h]
		mov ebx, eax
		mov eax, ebp
		mov dword ptr [ebp+43ch], 0h
		call L6f300
		mov edi, dword ptr [ebp+448h]
		mov dword ptr [ebp+44ch], eax
		add edi, eax
		mov eax, dword ptr [ebp+444h]
		mov dword ptr [ebp+448h], edi
		mov dword ptr [ebp+43ch], eax
L6f24d:
		mov dl, byte ptr [ebp+391h]
		mov dword ptr [ebp+454h], esi
		test dl, 2h
		je short L6f26a
		xor eax, eax
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L6f26a:
		mov eax, dword ptr [ebp+3bch]
		mov dword ptr [ebp+3c0h], eax
		mov edx, dword ptr [ebp+374h]
		mov eax, dword ptr [ebp+3c8h]
		mov eax, dword ptr [eax+edx*4]
		mov ebx, eax
		mov edx, dword ptr [ebp+3bch]
		mov dword ptr [ebp+378h], eax
		mov eax, ebp
		call L6f300
L6f29a:
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	2f02h
L6f2b0:
		push ebx
		push edx
		test byte ptr [eax+391h], 2h
		je short L6f2c0
		xor eax, eax
		pop edx
		pop ebx
		ret
L6f2c0:
		mov edx, dword ptr [eax+3bch]
		mov dword ptr [eax+3c0h], edx
		mov ebx, dword ptr [eax+3c8h]
		mov edx, dword ptr [eax+374h]
		mov edx, dword ptr [ebx+edx*4]
		mov dword ptr [eax+378h], edx
		mov ebx, edx
		mov edx, dword ptr [eax+3bch]
		call L6f300
		pop edx
		pop ebx
		ret
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Lcf904	label	byte
		db	0h,0h,0h,0h
Lcf908	label	byte
		db	0h,0h,0h,0h
Lcf90c	label	byte
		db	0h,0h,0h,0h
Lcf910	label	byte
		db	0h,0h,0h,0h
Lcf914	label	byte
		db	0h,0h,0h,0h
Lcf918	label	byte
		db	0h,0h,0h,0h
Lcf91c	label	byte
		db	0h,0h,0h,0h
Lcf920	label	byte
		db	0h,0h,0h,0h,2ah,2ah,2ah,20h,53h,6dh,61h,63h,6bh,65h,72h,20h
		db	56h,65h,72h,73h,69h,6fh,6eh,3ah,20h,33h,2eh,30h,68h,2ah,2ah,2ah
		db	0h
Lcf941	label	byte
		db	0h,4h,8h,0ch,10h,14h,18h,1ch,20h,24h,28h,2ch,30h,34h,38h,3ch
		db	41h,45h,49h,4dh,51h,55h,59h,5dh,61h,65h,69h,6dh,71h,75h,79h,7dh
		db	82h,86h,8ah,8eh,92h,96h,9ah,9eh,0a2h,0a6h,0aah,0aeh,0b2h,0b6h,0bah,0beh
		db	0c3h,0c7h,0cbh,0cfh,0d3h,0d7h,0dbh,0dfh,0e3h,0e7h,0ebh,0efh,0f3h,0f7h,0fbh,0ffh
		db	0h,0h,0h
_DATA		ends
_BSS		segment	byte public use32 'BSS'
		assume	ds:DGROUP
L11f910	label	byte
		db	4 dup (?)
L11f914	label	byte
		db	4 dup (?)
L11f918	label	byte
		db	4 dup (?)
L11f91c	label	byte
		db	4 dup (?)
_BSS		ends
		end
