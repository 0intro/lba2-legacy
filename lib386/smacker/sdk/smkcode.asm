; smkcode.asm: Smacker 3.0h's decoder, the assembly in its page-aligned
; segment, SMKCODE at 0xa0600 (16288 bytes), _DATA at 0xd0900 (1600
; bytes) in LBA2.DOS, written from it for MASM 6.11d.

		.386p
		.387
SMKCODE		segment	page public use32 'CODE'
SMKCODE		ends
_BSS		segment	para public use32 'BSS'
_BSS		ends
_DATA		segment	byte public use32 'DATA'
_DATA		ends
DGROUP		group	_DATA, _BSS
		public	La0600
		public	La06a0
		public	La0990
		public	La0a00
		public	La0a90
		public	La0aa0
		public	La0de0
		public	La0e10
		public	La0e40
		public	La0e90
		public	La0ffc
		public	La1183
		public	La11a0
		public	La11f0
		public	La1993
		public	La19b0
		public	La1a00
		public	La1b43
		public	La1b60
		public	La1b6c
		public	La1b78
		public	La1b84
		public	La1b90
		public	La1ba0
		public	La1bb0
		public	La1bc0
		public	La1bd0
		public	La1bdc
		public	La1be8
		public	La1bf4
		public	La1c00
		public	La1c10
		public	La1c20
		public	La1c30
		public	La1c40
		public	La1c4c
		public	La1c58
		public	La1c68
		public	La1c74
		public	La1c84
		public	La1c94
		public	La1ca4
		public	La1cb4
		public	La1cc0
		public	La1ccc
		public	La1cd8
		public	La1ce4
		public	La1cf4
		public	La1d04
		public	La1d14
		public	La1d24
		public	La1d30
		public	La1d40
		public	La1d4c
		public	La1d58
		public	La1d68
		public	La1d78
		public	La1d88
		public	La1d98
		public	La1da4
		public	La1db0
		public	La1dbc
		public	La1dc8
		public	La1dd8
		public	La1de8
		public	La1df8
		public	La1e08
		public	La1e14
		public	La1e20
		public	La1e2c
		public	La1e38
		public	La1e48
		public	La1e58
		public	La1e68
		public	La1e78
		public	La1e84
		public	La1e90
		public	La1e9c
		public	La1ea8
		public	La1eb8
		public	La1ec8
		public	La1ed8
		public	La1ee8
		public	La1ef8
		public	La1f08
		public	La1f18
		public	La1f28
		public	La1f34
		public	La1f40
		public	La1f50
		public	La1f5c
		public	La1f68
		public	La1f74
		public	La1f80
		public	La1f8c
		public	La1f9c
		public	La1fac
		public	La1fbc
		public	La1fcc
		public	La1fdc
		public	La1fec
		public	La1ffc
		public	La200c
		public	La2018
		public	La2020
		public	La202c
		public	La2038
		public	La2044
		public	La2050
		public	La2058
		public	La2064
		public	La2074
		public	La2084
		public	La2094
		public	La20a4
		public	La20b4
		public	La20c4
		public	La20d4
		public	La20e4
		public	La20f4
		public	La2100
		public	La210c
		public	La211c
		public	La212c
		public	La2138
		public	La2144
		public	La2154
		public	La2164
		public	La2174
		public	La2184
		public	La2194
		public	La21a4
		public	La21b4
		public	La21c4
		public	La21d4
		public	La21e0
		public	La21ec
		public	La21fc
		public	La2208
		public	La2214
		public	La2220
		public	La222c
		public	La2238
		public	La2248
		public	La2258
		public	La2268
		public	La2278
		public	La2284
		public	La2290
		public	La229c
		public	La22a8
		public	La22b4
		public	La22c0
		public	La22d0
		public	La22dc
		public	La22e4
		public	La22f0
		public	La22f8
		public	La2300
		public	La230c
		public	La2318
		public	La2324
		public	La2330
		public	La233c
		public	La234c
		public	La2358
		public	La2364
		public	La2374
		public	La2380
		public	La238c
		public	La239c
		public	La23a8
		public	La23b4
		public	La23c0
		public	La23cc
		public	La23d8
		public	La23e8
		public	La23f4
		public	La2400
		public	La240c
		public	La2418
		public	La2424
		public	La2430
		public	La243c
		public	La2444
		public	La2450
		public	La245c
		public	La2464
		public	La2470
		public	La2478
		public	La2480
		public	La248c
		public	La2498
		public	La24a4
		public	La24b0
		public	La24bc
		public	La24c8
		public	La24d4
		public	La24e0
		public	La24ec
		public	La24f8
		public	La2508
		public	La2514
		public	La251c
		public	La2528
		public	La2530
		public	La2538
		public	La2544
		public	La2550
		public	La255c
		public	La2568
		public	La2578
		public	La2588
		public	La2598
		public	La25a8
		public	La25b8
		public	La25c8
		public	La25d8
		public	La25e8
		public	La25f4
		public	La2600
		public	La260c
		public	La2618
		public	La2624
		public	La2630
		public	La263c
		public	La2648
		public	La2658
		public	La2668
		public	La2678
		public	La2688
		public	La2698
		public	La26a8
		public	La26b8
		public	La26c8
		public	La26d4
		public	La26e0
		public	La26ec
		public	La26f8
		public	La2704
		public	La2710
		public	La2720
		public	La272c
		public	La273c
		public	La274c
		public	La275c
		public	La276c
		public	La277c
		public	La278c
		public	La279c
		public	La27ac
		public	La27b8
		public	La27c4
		public	La27d0
		public	La27dc
		public	La27e8
		public	La27f8
		public	La2804
		public	La2810
		public	La2820
		public	La2830
		public	La2840
		public	La2850
		public	La2860
		public	La2870
		public	La2880
		public	La2890
		public	La289c
		public	La28a8
		public	La28b4
		public	La28c0
		public	La28cc
		public	La28d8
		public	La28e4
		public	La28f0
		public	La2940
		public	La2c13
		public	La2c30
		public	La2c80
		public	La3423
		public	La3440
		public	La3484
		public	La3573
		public	La3590
		public	La35e0
		public	La3703
		public	La3720
		public	La3943
		public	La3af0
		public	La4320
		public	La4340
		public	La4460
		public	Ld0900
		public	Ld0904
		public	Ld0908
		public	Ld090c
		public	Ld0910
		public	Ld0914
		public	Ld0918
		public	Ld091c
		public	Ld0920
		public	Ld0924
		public	Ld0928
		public	Ld092c
		public	Ld0930
		public	Ld0934
		public	Ld0938
		public	Ld093c
		public	Ld0940
		public	Ld0944
		public	Ld0948
		public	Ld094c
		public	Ld0950
		public	Ld0954
		public	Ld0958
		public	Ld095c
		public	Ld0960
		public	Ld0964
		public	Ld0968
		public	Ld096c
		public	Ld0970
		public	Ld0974
		public	Ld0978
		public	Ld0980
		public	Ld0984
		public	Ld0988
		public	Ld098c
		public	Ld0990
		public	Ld0994
		public	Ld0998
		public	Ld099c
		public	Ld09a0
		public	Ld09a4
		public	Ld09a8
		public	Ld09ac
		public	Ld09b0
		public	Ld09b4
		public	Ld09c0
		public	Ld09d0
		public	Ld09e0
		public	Ld0ae0
		public	Ld0ae2
		public	Ld0ae4
		public	Ld0af0
		public	Ld0af4
		public	Ld0af8
		public	Ld0afc
		public	Ld0b00
		public	Ld0f00
		public	Ld0f04
		public	Ld0f08
		public	Ld0f0c
		public	Ld0f10
		public	Ld0f14
		public	Ld0f20
		public	Ld0f24
		public	Ld0f28
		public	Ld0f2c
		public	Ld0f30
SMKCODE		segment	page public use32 'CODE'
		assume	cs:SMKCODE, ds:DGROUP, es:DGROUP, ss:DGROUP
		org	0h
La0600:
		mov eax, 80000000h
		push 0ffffffffh
		push 0fffffffeh
La0609:
		dec byte ptr [Ld09c0]
		jne short La061d
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La061d:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jae short La0637
		pop ecx
		cmp ecx, 0fffffffeh
		je short La062f
		push ecx
		push edi
		add edi, 4h
		jmp short La0609
La062f:
		push 0fffffffeh
		push edi
		add edi, 4h
		jmp short La0609
La0637:
		pop ecx
		cmp ecx, 0ffffffffh
		je short La0693
		push ecx
		cmp byte ptr [Ld09c0], 9h
		jb short La0657
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La067d
La0657:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La067d:
		pop ecx
		mov dword ptr [edi], eax
		add edi, 4h
		cmp ecx, 0fffffffeh
		je short La0609
		mov edx, edi
		sub edx, ecx
		mov dword ptr [ecx], edx
		jmp near ptr La0609
La0693:
		ret
		jmp short La06a0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La06a0:
		cmp byte ptr [Ld09c0], 9h
		jb short La06b9
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La06df
La06b9:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La06df:
		mov ah, al
		cmp byte ptr [Ld09c0], 9h
		jb short La06fa
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La0720
La06fa:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La0720:
		xchg ah, al
		mov word ptr [Ld0ae0], ax
		cmp byte ptr [Ld09c0], 9h
		jb short La0741
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La0767
La0741:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La0767:
		mov ah, al
		cmp byte ptr [Ld09c0], 9h
		jb short La0782
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La07a8
La0782:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La07a8:
		xchg ah, al
		mov word ptr [Ld0ae2], ax
		cmp byte ptr [Ld09c0], 9h
		jb short La07c9
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La07ef
La07c9:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La07ef:
		mov ah, al
		cmp byte ptr [Ld09c0], 9h
		jb short La080a
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La0830
La080a:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La0830:
		xchg ah, al
		mov word ptr [Ld0ae4], ax
		mov dword ptr [edx], 0h
		mov dword ptr [edx+4h], 0h
		mov dword ptr [edx+8h], 0h
		mov dword ptr [edx+0ch], 0h
		push 0ffffffffh
		push 0fffffffeh
La0857:
		dec byte ptr [Ld09c0]
		jne short La086b
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La086b:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jae short La0885
		pop ecx
		cmp ecx, 0fffffffeh
		je short La087d
		push ecx
		push edi
		add edi, 4h
		jmp short La0857
La087d:
		push 0fffffffeh
		push edi
		add edi, 4h
		jmp short La0857
La0885:
		pop ecx
		cmp ecx, 0ffffffffh
		je near ptr La0962
		push edx
		push ecx
		mov edx, dword ptr [Ld098c]
		mov ecx, dword ptr [edx]
		test ecx, 80000000h
		jne short La08cb
La08a1:
		dec byte ptr [Ld09c0]
		jne short La08b5
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La08b5:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La08bf
		mov ecx, 4h
La08bf:
		add edx, ecx
		mov ecx, dword ptr [edx]
		test ecx, 80000000h
		je short La08a1
La08cb:
		mov ax, cx
		shl eax, 18h
		mov edx, dword ptr [Ld0990]
		mov ecx, dword ptr [edx]
		test ecx, 80000000h
		jne short La090b
La08e1:
		dec byte ptr [Ld09c0]
		jne short La08f5
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La08f5:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La08ff
		mov ecx, 4h
La08ff:
		add edx, ecx
		mov ecx, dword ptr [edx]
		test ecx, 80000000h
		je short La08e1
La090b:
		mov ax, cx
		pop ecx
		pop edx
		rol eax, 8h
		cmp word ptr [Ld0ae0], ax
		jne short La0923
		xor eax, eax
		mov dword ptr [edx+4h], edi
		jmp short La0941
La0923:
		cmp word ptr [Ld0ae2], ax
		jne short La0933
		xor eax, eax
		mov dword ptr [edx+8h], edi
		jmp short La0941
La0933:
		cmp word ptr [Ld0ae4], ax
		jne short La0941
		xor eax, eax
		mov dword ptr [edx+0ch], edi
La0941:
		shl eax, 10h
		mov al, 1h
		mov dword ptr [edi], eax
		add edi, 4h
		cmp ecx, 0fffffffeh
		je near ptr La0857
		mov eax, edi
		sub eax, ecx
		shl eax, 0dh
		mov dword ptr [ecx], eax
		jmp near ptr La0857
La0962:
		cmp dword ptr [edx+4h], 0h
		jne short La096b
		mov dword ptr [edx+4h], edi
La096b:
		cmp dword ptr [edx+8h], 0h
		jne short La0977
		add edi, 4h
		mov dword ptr [edx+8h], edi
La0977:
		cmp dword ptr [edx+0ch], 0h
		jne short La0983
		add edi, 4h
		mov dword ptr [edx+0ch], edi
La0983:
		ret
		jmp short La0990
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La0990:
		mov dword ptr [Ld0978], edx
		push ebp
		mov ebp, dword ptr [Ld09b4]
La099d:
		push ebp
		mov ax, bp
		dec ax
		mov cl, byte ptr [Ld09b0]
		mov edx, dword ptr [Ld0978]
		mov ebp, dword ptr [edx]
		test ebp, 0ffffh
		jne short La09df
La09b9:
		shr ebp, 0dh
		and ebp, 0ffff8h
		test cl, 0ffh
		je short La09df
		dec cl
		shr ax, 1
		jb short La09d3
		mov ebp, 4h
La09d3:
		add edx, ebp
		mov ebp, dword ptr [edx]
		test ebp, 0ffffh
		je short La09b9
La09df:
		pop ebp
		sub edx, dword ptr [Ld09a4]
		shl edx, 8h
		sub cl, byte ptr [Ld09b0]
		neg cl
		mov dl, cl
		mov dword ptr [edi+ebp*4-4h], edx
		dec ebp
		jne short La099d
		pop ebp
		ret
		xchg ebx, ebx
		xchg ecx, ecx
La0a00:
		dec byte ptr [Ld09c0]
		jne short La0a14
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La0a14:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La0a2a
		mov dword ptr [edx], 0h
		mov dword ptr [edx+4h], eax
		mov dword ptr [edx+8h], eax
		mov dword ptr [edx+0ch], eax
		jmp short La0a84
La0a2a:
		push edi
		push eax
		push edx
		push eax
		dec byte ptr [Ld09c0]
		jne short La0a42
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La0a42:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jae short La0a52
		mov edi, dword ptr [Ld098c]
		call La0600
La0a52:
		dec byte ptr [Ld09c0]
		jne short La0a66
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La0a66:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jae short La0a76
		mov edi, dword ptr [Ld0990]
		call La0600
La0a76:
		pop edi
		pop edx
		call La06a0
		pop edx
		pop edi
		call La0990
La0a84:
		ret
		jmp short La0a90
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La0a90:
		mov eax, 7468h
		ret
		jmp short La0aa0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La0aa0:
		push ebp
		mov ebp, esp
		push es
		push ebx
		push ecx
		push edx
		push edi
		push esi
		; mov ax,ds
		db	66h,8ch,0d8h
		; mov es,eax
		db	8eh,0c0h
		cld
		mov eax, dword ptr [ebp+8h]
		mov dword ptr [Ld0f00], eax
		mov eax, dword ptr [ebp+0ch]
		mov dword ptr [Ld0f04], eax
		mov eax, dword ptr [ebp+10h]
		mov dword ptr [Ld0f08], eax
		mov eax, dword ptr [ebp+14h]
		mov dword ptr [Ld0f0c], eax
		mov eax, dword ptr [ebp+18h]
		mov dword ptr [Ld0f10], eax
		mov eax, dword ptr [ebp+1ch]
		mov dword ptr [Ld0f14], eax
		mov esi, dword ptr [Ld0f00]
		mov dword ptr [Ld098c], esi
		add esi, 800h
		mov dword ptr [Ld0990], esi
		add esi, 800h
		xor ebp, ebp
		mov byte ptr [Ld09c0], 1h
		mov dword ptr [Ld09b0], 0bh
		mov dword ptr [Ld09b4], 800h
		mov edx, offset Ld0910
		mov edi, dword ptr [Ld0f04]
		lea eax, dword ptr [edi+7468h]
		mov dword ptr [Ld09a4], edi
		add edi, 10h
		call La0a00
		mov dword ptr [Ld09b0], 0ah
		mov dword ptr [Ld09b4], 400h
		mov edx, offset Ld0920
		mov edi, dword ptr [Ld0f04]
		lea eax, dword ptr [edi+7468h]
		add edi, 2010h
		add eax, dword ptr [Ld0f08]
		call La0a00
		mov dword ptr [Ld09b0], 0ch
		mov dword ptr [Ld09b4], 1000h
		mov edx, offset Ld0930
		mov edi, dword ptr [Ld0f04]
		lea eax, dword ptr [edi+7468h]
		add edi, 3010h
		add eax, dword ptr [Ld0f08]
		add eax, dword ptr [Ld0f0c]
		call La0a00
		mov dword ptr [Ld09b0], 8h
		mov dword ptr [Ld09b4], 100h
		mov edx, offset Ld0940
		mov edi, dword ptr [Ld0f04]
		lea eax, dword ptr [edi+7468h]
		add edi, 7010h
		add eax, dword ptr [Ld0f08]
		add eax, dword ptr [Ld0f0c]
		add eax, dword ptr [Ld0f10]
		call La0a00
		mov edi, dword ptr [Ld0f04]
		mov eax, dword ptr [Ld0f08]
		mov dword ptr [edi], eax
		mov eax, dword ptr [Ld0f0c]
		mov dword ptr [edi+4h], eax
		mov eax, dword ptr [Ld0f10]
		mov dword ptr [edi+8h], eax
		mov eax, dword ptr [Ld0f14]
		mov dword ptr [edi+0ch], eax
		add edi, 7414h
		mov esi, offset Ld0910
		mov ecx, 10h
		rep movsd
		mov edi, dword ptr [Ld0f00]
		xor eax, eax
		mov ecx, 800h
		rep stosd
		mov edi, dword ptr [Ld0f00]
		mov esi, dword ptr [Ld0f04]
		mov eax, dword ptr [esi]
		call La0de0
		mov esi, dword ptr [Ld0f04]
		mov eax, dword ptr [esi+4h]
		add esi, dword ptr [esi]
		call La0de0
		mov esi, dword ptr [Ld0f04]
		mov ecx, dword ptr [esi+4h]
		mov eax, dword ptr [esi+8h]
		add esi, dword ptr [esi]
		add esi, ecx
		call La0de0
		mov esi, dword ptr [Ld0f04]
		mov edx, dword ptr [esi+4h]
		mov ecx, dword ptr [esi+8h]
		mov eax, dword ptr [esi+0ch]
		add esi, dword ptr [esi]
		add esi, edx
		add esi, ecx
		call La0de0
		mov ecx, 800h
		mov eax, 0ffffffffh
		repe scasd
		sub edi, 4h
		mov eax, dword ptr [edi]
		sub edi, dword ptr [Ld0f00]
		xor eax, 0ffffffffh
		shl edi, 3h
		bsf edx, eax
		add edi, edx
		mov word ptr [Ld09d0], di
		mov esi, dword ptr [Ld0f04]
		add esi, 7410h
		mov word ptr [esi], di
		mov esi, dword ptr [Ld0f04]
		mov eax, dword ptr [esi]
		call La0e10
		mov esi, dword ptr [Ld0f04]
		mov eax, dword ptr [esi+4h]
		add esi, dword ptr [esi]
		call La0e10
		mov esi, dword ptr [Ld0f04]
		mov ecx, dword ptr [esi+4h]
		mov eax, dword ptr [esi+8h]
		add esi, dword ptr [esi]
		add esi, ecx
		call La0e10
		mov esi, dword ptr [Ld0f04]
		mov edx, dword ptr [esi+4h]
		mov ecx, dword ptr [esi+8h]
		mov eax, dword ptr [esi+0ch]
		add esi, dword ptr [esi]
		add esi, edx
		add esi, ecx
		call La0e10
		pop esi
		pop edi
		pop edx
		pop ecx
		pop ebx
		pop es
		pop ebp
		ret
		jmp short La0d20
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La0d20:
		push esi
		push ecx
		push edx
		mov edx, edi
		mov esi, dword ptr [edx+2h]
		mov edi, dword ptr [edx+6h]
		movzx ebx, word ptr [edx+0ah]
		cmp ebx, 0h
		je short La0d45
La0d34:
		mov ecx, dword ptr [Ld0974]
		rep movsd
		add edi, dword ptr [Ld0980]
		dec ebx
		jne short La0d34
La0d45:
		movzx ecx, word ptr [edx+0ch]
		rep movsd
		mov ax, word ptr [edx+0eh]
		call dword ptr [Ld099c]
		sub edi, 10000h
		movzx ecx, word ptr [edx+10h]
		rep movsd
		add edi, dword ptr [Ld0980]
		movzx ebx, word ptr [edx+12h]
		cmp ebx, 0h
		je short La0d81
La0d70:
		mov ecx, dword ptr [Ld0974]
		rep movsd
		add edi, dword ptr [Ld0980]
		dec ebx
		jne short La0d70
La0d81:
		xchg edx, edi
		add edi, 14h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi]
		add edi, 2h
		mov dword ptr [Ld0970], eax
		mov dword ptr [Ld09a0], edi
		mov edi, edx
		pop edx
		pop ecx
		pop esi
		ret
		jmp short La0de0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La0de0:
		add esi, 7468h
		shr eax, 2h
La0de9:
		test byte ptr [esi], 1h
		jne short La0df6
		add esi, 4h
		dec eax
		jne short La0de9
		jmp short La0e0f
La0df6:
		movzx edx, word ptr [esi+2h]
		mov ch, 1h
		mov cl, dl
		shr edx, 3h
		and cl, 7h
		shl ch, cl
		or byte ptr [edi+edx*1], ch
		add esi, 4h
		dec eax
		jne short La0de9
La0e0f:
		ret
		org	810h
La0e10:
		add esi, 7468h
		shr eax, 2h
		push ebp
		mov bp, word ptr [Ld09d0]
La0e21:
		test byte ptr [esi], 1h
		jne short La0e31
		mov word ptr [esi], bp
		add esi, 4h
		dec eax
		jne short La0e21
		jmp short La0e3e
La0e31:
		mov dx, word ptr [esi+2h]
		mov word ptr [esi], dx
		add esi, 4h
		dec eax
		jne short La0e21
La0e3e:
		pop ebp
		ret
		org	840h
La0e40:
		add dword ptr [Ld0af4], edx
		mov ecx, dword ptr [Ld0af4]
		cmp dword ptr [Ld0af0], ecx
		ja short La0e90
		mov ebx, dword ptr [Ld0af0]
		add ecx, 0fh
		shr ecx, 4h
		shr ebx, 4h
		cmp ebx, ecx
		je short La0e81
		add ebx, dword ptr [Ld0af8]
		add ecx, dword ptr [Ld0af8]
La0e73:
		mov byte ptr [ebx], 1h
		inc ebx
		cmp ebx, ecx
		jne short La0e73
		sub ecx, dword ptr [Ld0af8]
La0e81:
		shl ecx, 4h
		mov dword ptr [Ld0af0], ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La0e90:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ah
		ja short La0ee0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0904]
		or edx, ebp
		mov ebp, edx
		and edx, 3ffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La0f2c
		jmp short La0f05
		jmp short La0ee0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La0ee0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0904]
		and edx, 3ffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La0f2c
La0f05:
		shr edx, 0dh
		dec al
		jne short La0f13
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La0f13:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La0f23
		mov edx, 4h
La0f23:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La0f05
La0f2c:
		mov ecx, dword ptr [Ld0924]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La0f5d
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0928]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld092c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La0f5d:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0bh
		ja short La0fb0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0900]
		or edx, ebp
		mov ebp, edx
		and edx, 7ffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La0ffc
		jmp short La0fd5
		jmp short La0fb0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La0fb0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0900]
		and edx, 7ffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La0ffc
La0fd5:
		shr edx, 0dh
		dec al
		jne short La0fe3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La0fe3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La0ff3
		mov edx, 4h
La0ff3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La0fd5
		org	9fch
La0ffc:
		mov ecx, dword ptr [Ld0914]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La1034
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0918]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld091c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La1034:
		mov edx, eax
		mov ecx, eax
		ror eax, 10h
		mov dx, ax
		mov eax, ecx
		and eax, 0ffh
		call dword ptr [eax*4+Ld0b00]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, ch
		mov dword ptr [edi], ebx
		and eax, 0ffh
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], ebx
		add edi, dword ptr [Ld0960]
		call dword ptr [eax*4+Ld0b00]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], ebx
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], ebx
		sub edi, dword ptr [Ld096c]
		dec dword ptr [Ld0968]
		je short La10c0
		dec dword ptr [Ld0964]
		jne near ptr La0e90
		jmp near ptr La39c0
		jmp short La10c0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		nop
La10c0:
		dec dword ptr [Ld0970]
		je short La10f0
		add edi, dword ptr [Ld0988]
La10ce:
		mov eax, dword ptr [Ld0974]
		mov dword ptr [Ld0968], eax
		dec dword ptr [Ld0964]
		jne near ptr La0e90
		jmp near ptr La39c0
		jmp short La10f0
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La10f0:
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La1101:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La1130
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La1136
		ja near ptr La3ac0
		push offset La1183
		jmp near ptr La0d20
		jmp short La1130
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1130:
		call dword ptr [Ld099c]
La1136:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La1183:
		cmp dword ptr [Ld0970], 0h
		je near ptr La1101
		pop eax
		jmp near ptr La10ce
		jmp short La11a0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La11a0:
		add dword ptr [Ld0af4], edx
		mov ecx, dword ptr [Ld0af4]
		cmp dword ptr [Ld0af0], ecx
		ja short La11f0
		mov ebx, dword ptr [Ld0af0]
		add ecx, 0fh
		shr ecx, 4h
		shr ebx, 4h
		cmp ebx, ecx
		je short La11e1
		add ebx, dword ptr [Ld0af8]
		add ecx, dword ptr [Ld0af8]
La11d3:
		mov byte ptr [ebx], 1h
		inc ebx
		cmp ebx, ecx
		jne short La11d3
		sub ecx, dword ptr [Ld0af8]
La11e1:
		shl ecx, 4h
		mov dword ptr [Ld0af0], ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La11f0:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La1240
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La128c
		jmp short La1265
		jmp short La1240
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La1240:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La128c
La1265:
		shr edx, 0dh
		dec al
		jne short La1273
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La1273:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La1283
		mov edx, 4h
La1283:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La1265
La128c:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La12bd
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La12bd:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La1310
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La135c
		jmp short La1335
		jmp short La1310
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1310:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La135c
La1335:
		shr edx, 0dh
		dec al
		jne short La1343
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La1343:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La1353
		mov edx, 4h
La1353:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La1335
La135c:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La1394
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La1394:
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La13f0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La143c
		jmp short La1415
		jmp short La13f0
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La13f0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La143c
La1415:
		shr edx, 0dh
		dec al
		jne short La1423
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La1423:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La1433
		mov edx, 4h
La1433:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La1415
La143c:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La146d
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La146d:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La14c0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La150c
		jmp short La14e5
		jmp short La14c0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La14c0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La150c
La14e5:
		shr edx, 0dh
		dec al
		jne short La14f3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La14f3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La1503
		mov edx, 4h
La1503:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La14e5
La150c:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La1544
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La1544:
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La15a0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La15ec
		jmp short La15c5
		jmp short La15a0
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La15a0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La15ec
La15c5:
		shr edx, 0dh
		dec al
		jne short La15d3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La15d3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La15e3
		mov edx, 4h
La15e3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La15c5
La15ec:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La161d
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La161d:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La1670
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La16bc
		jmp short La1695
		jmp short La1670
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1670:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La16bc
La1695:
		shr edx, 0dh
		dec al
		jne short La16a3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La16a3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La16b3
		mov edx, 4h
La16b3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La1695
La16bc:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La16f4
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La16f4:
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La1750
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La179c
		jmp short La1775
		jmp short La1750
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La1750:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La179c
La1775:
		shr edx, 0dh
		dec al
		jne short La1783
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La1783:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La1793
		mov edx, 4h
La1793:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La1775
La179c:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La17cd
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La17cd:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La1820
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La186c
		jmp short La1845
		jmp short La1820
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1820:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La186c
La1845:
		shr edx, 0dh
		dec al
		jne short La1853
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La1853:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La1863
		mov edx, 4h
La1863:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La1845
La186c:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La18a4
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La18a4:
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], eax
		sub edi, dword ptr [Ld096c]
		dec dword ptr [Ld0968]
		je short La18d0
		dec dword ptr [Ld0964]
		jne near ptr La11f0
		jmp near ptr La39c0
		xchg ebx, ebx
		nop
La18d0:
		dec dword ptr [Ld0970]
		je short La1900
		add edi, dword ptr [Ld0988]
La18de:
		mov eax, dword ptr [Ld0974]
		mov dword ptr [Ld0968], eax
		dec dword ptr [Ld0964]
		jne near ptr La11f0
		jmp near ptr La39c0
		jmp short La1900
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La1900:
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La1911:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La1940
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La1946
		ja near ptr La3ac0
		push offset La1993
		jmp near ptr La0d20
		jmp short La1940
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1940:
		call dword ptr [Ld099c]
La1946:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La1993:
		cmp dword ptr [Ld0970], 0h
		je near ptr La1911
		pop eax
		jmp near ptr La18de
		jmp short La19b0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La19b0:
		add dword ptr [Ld0af4], edx
		mov ecx, dword ptr [Ld0af4]
		cmp dword ptr [Ld0af0], ecx
		ja short La1a00
		mov ebx, dword ptr [Ld0af0]
		add ecx, 0fh
		shr ecx, 4h
		shr ebx, 4h
		cmp ebx, ecx
		je short La19f1
		add ebx, dword ptr [Ld0af8]
		add ecx, dword ptr [Ld0af8]
La19e3:
		mov byte ptr [ebx], 1h
		inc ebx
		cmp ebx, ecx
		jne short La19e3
		sub ecx, dword ptr [Ld0af8]
La19f1:
		shl ecx, 4h
		mov dword ptr [Ld0af0], ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La1a00:
		mov al, ah
		mov ecx, eax
		shl eax, 10h
		mov ax, cx
La1a0a:
		mov ecx, dword ptr [Ld0968]
		cmp dword ptr [Ld0964], ecx
		jae short La1a1e
		mov ecx, dword ptr [Ld0964]
La1a1e:
		mov ebx, dword ptr [Ld0960]
		lea edx, dword ptr [ecx*4+0h]
		sub ebx, edx
		mov edx, ecx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		sub edi, dword ptr [Ld0984]
		sub dword ptr [Ld0968], edx
		je short La1a80
		sub dword ptr [Ld0964], edx
		jne short La1a0a
		jmp near ptr La39c0
		jmp short La1a80
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1a80:
		dec dword ptr [Ld0970]
		je short La1ab0
		add edi, dword ptr [Ld0988]
La1a8e:
		sub dword ptr [Ld0964], edx
		mov ecx, dword ptr [Ld0974]
		mov dword ptr [Ld0968], ecx
		jne near ptr La1a0a
		jmp near ptr La39c0
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La1ab0:
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La1ac1:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La1af0
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La1af6
		ja near ptr La3ac0
		push offset La1b43
		jmp near ptr La0d20
		jmp short La1af0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1af0:
		call dword ptr [Ld099c]
La1af6:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La1b43:
		cmp dword ptr [Ld0970], 0h
		je near ptr La1ac1
		pop eax
		jmp near ptr La1a8e
		jmp short La1b60
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La1b60:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ah, dl
		mov ebx, eax
		ret
		org	156ch
La1b6c:
		mov eax, edx
		mov ah, dl
		ror eax, 18h
		mov ebx, eax
		mov bl, dl
		ret
		org	1578h
La1b78:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		mov bh, dl
		ret
		org	1584h
La1b84:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		xchg al, bh
		ret
		org	1590h
La1b90:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 10h
		mov bh, dl
		ror eax, 8h
		ret
		nop
La1ba0:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror eax, 8h
		ror ebx, 10h
		mov bh, dl
		ret
		nop
La1bb0:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 8h
		ror ebx, 18h
		xchg ah, bl
		ret
		nop
La1bc0:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror eax, 8h
		ror ebx, 10h
		xchg ah, bh
		ret
		nop
La1bd0:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 10h
		mov bh, dl
		ret
		org	15dch
La1bdc:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 10h
		xchg al, bh
		ret
		org	15e8h
La1be8:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror ebx, 10h
		mov bh, dl
		ret
		org	15f4h
La1bf4:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror ebx, 18h
		mov bl, dl
		ret
		org	1600h
La1c00:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 18h
		xchg al, bl
		ror eax, 8h
		ret
		nop
La1c10:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ror ebx, 10h
		mov bh, dl
		ret
		nop
La1c20:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 10h
		ror ebx, 10h
		mov bh, dl
		ret
		nop
La1c30:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ror ebx, 10h
		xchg ah, bh
		ret
		nop
La1c40:
		mov eax, edx
		mov ah, dl
		ror eax, 18h
		mov ebx, eax
		mov al, dl
		ret
		org	164ch
La1c4c:
		mov eax, edx
		mov ah, dl
		ror eax, 18h
		mov ebx, eax
		ret
		xchg ebx, ebx
La1c58:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 10h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1c68:
		mov eax, edx
		mov ah, dl
		ror eax, 18h
		mov ebx, eax
		mov ah, dh
		ret
		org	1674h
La1c74:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 8h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1c84:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror eax, 8h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1c94:
		mov eax, edx
		mov ah, dl
		ror eax, 8h
		mov ebx, eax
		mov ah, dh
		ror ebx, 10h
		ret
		nop
La1ca4:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 18h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1cb4:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 18h
		ret
		xchg ebx, ebx
La1cc0:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov al, dh
		ror ebx, 18h
		ret
		org	16cch
La1ccc:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror ebx, 18h
		ret
		xchg ebx, ebx
La1cd8:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror ebx, 18h
		ret
		xchg ebx, ebx
La1ce4:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov al, dh
		ror ebx, 18h
		ror eax, 8h
		ret
		nop
La1cf4:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1d04:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 10h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1d14:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ror ebx, 18h
		mov ah, dh
		ret
		nop
La1d24:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		mov ah, dl
		ret
		org	1730h
La1d30:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 18h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La1d40:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		ret
		xchg ebx, ebx
La1d4c:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		mov al, dh
		ret
		org	1758h
La1d58:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 8h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La1d68:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror eax, 8h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La1d78:
		mov eax, edx
		mov ah, dl
		ror eax, 8h
		mov ebx, eax
		mov ah, dh
		ror ebx, 8h
		ret
		nop
La1d88:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 18h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La1d98:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 10h
		ret
		xchg ebx, ebx
La1da4:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov al, dh
		ror ebx, 10h
		ret
		org	17b0h
La1db0:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror ebx, 10h
		ret
		xchg ebx, ebx
La1dbc:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror ebx, 10h
		ret
		xchg ebx, ebx
La1dc8:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov al, dh
		ror ebx, 10h
		ror eax, 8h
		ret
		nop
La1dd8:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La1de8:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 10h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La1df8:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ror ebx, 10h
		mov ah, dh
		ret
		nop
La1e08:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		xchg ah, bl
		ret
		org	1814h
La1e14:
		mov eax, edx
		mov ah, dl
		ror eax, 18h
		mov ebx, eax
		mov bh, dh
		ret
		org	1820h
La1e20:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		mov bl, dh
		ret
		org	182ch
La1e2c:
		mov eax, edx
		mov al, dh
		mov ah, dl
		ror eax, 18h
		mov ebx, eax
		ret
		org	1838h
La1e38:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov bx, ax
		mov al, dl
		ror ebx, 18h
		ret
		org	1848h
La1e48:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		mov bx, ax
		ror ebx, 18h
		ret
		xchg ebx, ebx
La1e58:
		mov eax, edx
		ror eax, 8h
		mov ax, dx
		mov ebx, eax
		ror ebx, 8h
		ret
		xchg ebx, ebx
La1e68:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov bx, ax
		mov ah, dh
		ror ebx, 18h
		ret
		org	1878h
La1e78:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 10h
		mov bl, dh
		ret
		org	1884h
La1e84:
		mov eax, edx
		mov ah, dl
		mov al, dh
		mov ebx, eax
		ror ebx, 18h
		ret
		org	1890h
La1e90:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		mov bh, dl
		ror ebx, 18h
		ret
		org	189ch
La1e9c:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov bh, dl
		ror ebx, 18h
		ret
		org	18a8h
La1ea8:
		mov eax, edx
		mov al, dh
		mov ah, dl
		ror eax, 18h
		mov ebx, eax
		ror eax, 10h
		ret
		nop
La1eb8:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 8h
		mov bx, ax
		ror ebx, 18h
		ret
		org	18c8h
La1ec8:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov bh, dl
		ror eax, 10h
		ror ebx, 18h
		ret
		nop
La1ed8:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 8h
		xchg ax, bx
		ror ebx, 18h
		ret
		nop
La1ee8:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		mov ah, dl
		ror ebx, 18h
		ret
		nop
La1ef8:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 18h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La1f08:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 10h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La1f18:
		mov eax, edx
		mov ah, dl
		ror eax, 10h
		mov ebx, eax
		mov al, dh
		ror ebx, 18h
		ret
		nop
La1f28:
		mov eax, edx
		mov ah, dl
		ror eax, 8h
		mov ebx, eax
		ret
		xchg ebx, ebx
La1f34:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov bl, dl
		ret
		xchg ebx, ebx
La1f40:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov ax, dx
		mov bl, dl
		ret
		xchg ebx, ebx
		nop
La1f50:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		xchg ah, bl
		ret
		xchg ebx, ebx
La1f5c:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror ebx, 8h
		ret
		xchg ebx, ebx
La1f68:
		mov eax, edx
		mov ebx, edx
		mov ah, dl
		ror ebx, 18h
		xchg al, bl
		ret
		org	1974h
La1f74:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov bl, dl
		ret
		xchg ebx, ebx
La1f80:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		xchg al, bl
		ret
		xchg ebx, ebx
La1f8c:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov al, dh
		ror ebx, 8h
		ror eax, 8h
		ret
		nop
La1f9c:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La1fac:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 10h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La1fbc:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror ebx, 8h
		ror eax, 8h
		xchg ah, bl
		ret
		nop
La1fcc:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 10h
		mov ah, dl
		ror ebx, 8h
		ret
		nop
La1fdc:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 18h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1fec:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 10h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La1ffc:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov ax, dx
		ror eax, 8h
		ret
		xchg ebx, ebx
La200c:
		mov eax, edx
		ror eax, 18h
		mov ebx, eax
		mov al, dl
		ret
		xchg ebx, ebx
La2018:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		ret
		org	1a20h
La2020:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov ax, dx
		ret
		nop
La202c:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov ah, dh
		ret
		xchg ebx, ebx
La2038:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov ah, dl
		ret
		xchg ebx, ebx
La2044:
		mov eax, edx
		mov ebx, edx
		mov al, dh
		ror ebx, 8h
		mov ah, dl
		ret
		org	1a50h
La2050:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		ret
		org	1a58h
La2058:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov al, dh
		ret
		xchg ebx, ebx
La2064:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov ax, dx
		ror eax, 18h
		ret
		xchg ebx, ebx
La2074:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 8h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La2084:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror ebx, 8h
		ror eax, 10h
		ret
		xchg ebx, ebx
		nop
La2094:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 8h
		mov ah, dh
		ror ebx, 8h
		ret
		nop
La20a4:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 10h
		ror ebx, 8h
		xchg ah, bh
		ret
		nop
La20b4:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov bx, dx
		mov ah, dl
		ror eax, 18h
		ret
		org	1ac4h
La20c4:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov bx, dx
		mov ah, dl
		ror eax, 10h
		ret
		org	1ad4h
La20d4:
		mov eax, edx
		ror eax, 8h
		mov ax, dx
		mov ebx, eax
		ror eax, 8h
		ret
		xchg ebx, ebx
La20e4:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov bx, dx
		mov al, dl
		ret
		xchg ebx, ebx
		nop
La20f4:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov bx, dx
		ret
		nop
La2100:
		mov eax, edx
		ror eax, 8h
		mov ax, dx
		mov ebx, eax
		ret
		nop
La210c:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov bx, dx
		mov ah, dh
		ret
		xchg ebx, ebx
		nop
La211c:
		mov eax, edx
		mov ebx, edx
		ror ebx, 18h
		mov bx, ax
		mov ah, dl
		ret
		xchg ebx, ebx
		nop
La212c:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		xchg ax, bx
		ret
		xchg ebx, ebx
La2138:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov bx, ax
		ret
		nop
La2144:
		mov eax, edx
		mov ebx, edx
		ror ebx, 18h
		mov bx, dx
		mov al, dh
		ret
		xchg ebx, ebx
		nop
La2154:
		mov eax, edx
		ror eax, 18h
		mov ax, dx
		mov ebx, eax
		ror eax, 18h
		ret
		xchg ebx, ebx
La2164:
		mov eax, edx
		mov ebx, edx
		ror ebx, 18h
		mov bx, dx
		mov al, dh
		ror eax, 8h
		ret
		org	1b74h
La2174:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov bx, dx
		mov al, dh
		ror eax, 10h
		ret
		org	1b84h
La2184:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 8h
		ror ebx, 18h
		xchg ah, bl
		ret
		nop
La2194:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror ebx, 8h
		ror eax, 10h
		xchg ah, bh
		ret
		nop
La21a4:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 18h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La21b4:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La21c4:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov ah, dl
		ror ebx, 18h
		ror eax, 18h
		ret
		nop
La21d4:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		xchg al, bh
		ret
		xchg ebx, ebx
La21e0:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov bh, dh
		ret
		xchg ebx, ebx
La21ec:
		mov eax, edx
		ror eax, 8h
		mov ebx, eax
		mov ax, dx
		mov bh, dh
		ret
		xchg ebx, ebx
		nop
La21fc:
		mov eax, edx
		mov al, dh
		ror eax, 18h
		mov ebx, eax
		ret
		xchg ebx, ebx
La2208:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		xchg ah, bh
		ret
		xchg ebx, ebx
La2214:
		mov eax, edx
		mov ebx, edx
		mov al, dh
		ror ebx, 18h
		xchg ah, bh
		ret
		org	1c20h
La2220:
		mov eax, edx
		mov ebx, edx
		ror ebx, 8h
		mov bh, dh
		ret
		xchg ebx, ebx
La222c:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 18h
		ret
		xchg ebx, ebx
La2238:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		mov al, dl
		ror ebx, 10h
		ret
		nop
La2248:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 18h
		ror eax, 8h
		ret
		xchg ebx, ebx
		nop
La2258:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 10h
		ror ebx, 18h
		ret
		xchg ebx, ebx
		nop
La2268:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		mov ah, dh
		ror ebx, 10h
		ret
		nop
La2278:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 10h
		mov ah, dl
		ret
		org	1c84h
La2284:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 18h
		ret
		xchg ebx, ebx
La2290:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 10h
		ret
		xchg ebx, ebx
La229c:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 10h
		mov al, dh
		ret
		org	1ca8h
La22a8:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 8h
		ret
		xchg ebx, ebx
La22b4:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ror eax, 18h
		ret
		xchg ebx, ebx
La22c0:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov ax, dx
		mov bh, dl
		ret
		xchg ebx, ebx
		nop
La22d0:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		xchg ah, bh
		ret
		xchg ebx, ebx
La22dc:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ret
		nop
La22e4:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		mov ah, dl
		ret
		xchg ebx, ebx
		nop
La22f0:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		ret
		nop
La22f8:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ret
		nop
La2300:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov al, dh
		ror eax, 8h
		ret
		org	1d0ch
La230c:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 8h
		ret
		xchg ebx, ebx
La2318:
		mov eax, edx
		mov ebx, edx
		xchg al, bh
		ror eax, 10h
		ret
		xchg ebx, ebx
La2324:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 8h
		xchg ah, bh
		ret
		org	1d30h
La2330:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 10h
		xchg ah, bl
		ret
		org	1d3ch
La233c:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 18h
		mov bx, ax
		ret
		xchg ebx, ebx
		nop
La234c:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov bl, dh
		ror eax, 10h
		ret
		org	1d58h
La2358:
		mov eax, edx
		mov al, dh
		mov ah, dl
		mov ebx, eax
		ror eax, 18h
		ret
		org	1d64h
La2364:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		mov bx, ax
		mov al, dl
		ret
		xchg ebx, ebx
		nop
La2374:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov bx, ax
		ret
		nop
La2380:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		xchg ax, bx
		ret
		xchg ebx, ebx
La238c:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov bx, ax
		mov ah, dh
		ret
		xchg ebx, ebx
		nop
La239c:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		xchg ah, bl
		ret
		xchg ebx, ebx
		nop
La23a8:
		mov eax, edx
		mov ah, dl
		mov al, dh
		mov ebx, eax
		ret
		xchg ebx, ebx
		nop
La23b4:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		mov bh, dl
		ret
		xchg ebx, ebx
		nop
La23c0:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		xchg al, bh
		ret
		xchg ebx, ebx
		nop
La23cc:
		mov eax, edx
		mov al, dh
		mov ah, dl
		mov ebx, eax
		ror eax, 8h
		ret
		org	1dd8h
La23d8:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 8h
		mov bx, ax
		ret
		xchg ebx, ebx
		nop
La23e8:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov bh, dl
		ror eax, 10h
		ret
		org	1df4h
La23f4:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 8h
		xchg ah, bh
		ret
		org	1e00h
La2400:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 18h
		mov al, dl
		ret
		org	1e0ch
La240c:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 18h
		ret
		xchg ebx, ebx
La2418:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 10h
		ret
		xchg ebx, ebx
La2424:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 10h
		mov al, dh
		ret
		org	1e30h
La2430:
		mov eax, edx
		ror eax, 8h
		mov ebx, edx
		mov al, dl
		ret
		xchg ebx, ebx
La243c:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		ret
		org	1e44h
La2444:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		mov ax, dx
		ret
		nop
La2450:
		mov eax, edx
		ror eax, 8h
		mov ebx, edx
		mov ah, dh
		ret
		xchg ebx, ebx
La245c:
		mov eax, edx
		mov ebx, edx
		mov ah, dl
		ret
		nop
La2464:
		mov eax, edx
		mov ebx, edx
		mov ah, dl
		mov al, dh
		ret
		xchg ebx, ebx
		nop
La2470:
		mov eax, edx
		mov ebx, edx
		ret
		xchg ebx, ebx
		nop
La2478:
		mov eax, edx
		mov ebx, edx
		mov al, dh
		ret
		nop
La2480:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 10h
		mov ah, dl
		ret
		org	1e8ch
La248c:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 8h
		ret
		xchg ebx, ebx
La2498:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 10h
		ret
		xchg ebx, ebx
La24a4:
		mov eax, edx
		mov al, dh
		mov ebx, edx
		ror eax, 8h
		mov ah, dh
		ret
		org	1eb0h
La24b0:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 10h
		xchg ah, bl
		ret
		org	1ebch
La24bc:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 18h
		ret
		xchg ebx, ebx
La24c8:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ret
		xchg ebx, ebx
La24d4:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov ah, dl
		ror eax, 18h
		ret
		org	1ee0h
La24e0:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		xchg al, bl
		ret
		xchg ebx, ebx
La24ec:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov bl, dh
		ret
		xchg ebx, ebx
La24f8:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov ax, dx
		mov bl, dh
		ret
		xchg ebx, ebx
		nop
La2508:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 18h
		ret
		xchg ebx, ebx
La2514:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ret
		nop
La251c:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		mov al, dh
		ret
		xchg ebx, ebx
		nop
La2528:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ret
		nop
La2530:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ret
		nop
La2538:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 8h
		mov al, dl
		ret
		org	1f44h
La2544:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 8h
		ret
		xchg ebx, ebx
La2550:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 10h
		ret
		xchg ebx, ebx
La255c:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 8h
		mov ah, dh
		ret
		org	1f68h
La2568:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		ror eax, 18h
		xchg ax, bx
		ror ebx, 8h
		ret
		nop
La2578:
		mov eax, edx
		mov ah, dl
		mov ebx, edx
		ror eax, 18h
		mov bx, ax
		ror ebx, 8h
		ret
		org	1f88h
La2588:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov bl, dh
		ror eax, 10h
		ror ebx, 8h
		ret
		nop
La2598:
		mov eax, edx
		mov ah, dl
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		ror eax, 10h
		ret
		nop
La25a8:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		mov bx, ax
		mov al, dl
		ror ebx, 8h
		ret
		org	1fb8h
La25b8:
		mov eax, edx
		mov ebx, edx
		ror eax, 18h
		mov bx, ax
		ror ebx, 8h
		ret
		xchg ebx, ebx
La25c8:
		mov eax, edx
		ror eax, 8h
		mov ax, dx
		mov ebx, eax
		ror ebx, 18h
		ret
		xchg ebx, ebx
La25d8:
		mov eax, edx
		mov ebx, edx
		ror eax, 8h
		mov bx, ax
		mov ah, dh
		ror ebx, 8h
		ret
		org	1fe8h
La25e8:
		mov eax, edx
		mov ah, dl
		mov ebx, eax
		mov bl, dh
		ror ebx, 8h
		ret
		org	1ff4h
La25f4:
		mov eax, edx
		mov al, dh
		mov ah, dl
		mov ebx, eax
		ror ebx, 8h
		ret
		org	2000h
La2600:
		mov eax, edx
		mov ebx, edx
		mov bh, dl
		mov bl, dh
		ror ebx, 8h
		ret
		org	200ch
La260c:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 8h
		mov bl, dl
		ret
		org	2018h
La2618:
		mov eax, edx
		mov al, dh
		mov ah, dl
		ror eax, 8h
		mov ebx, eax
		ret
		org	2024h
La2624:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		mov bl, dl
		ret
		org	2030h
La2630:
		mov eax, edx
		mov al, dh
		ror eax, 10h
		mov ebx, eax
		mov bh, dl
		ret
		org	203ch
La263c:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		xchg ah, bl
		ret
		org	2048h
La2648:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ror ebx, 8h
		mov ah, dl
		ret
		nop
La2658:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 18h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La2668:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La2678:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov ah, dl
		ror ebx, 8h
		ror eax, 18h
		ret
		nop
La2688:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 8h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La2698:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ror eax, 8h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La26a8:
		mov eax, edx
		mov al, dh
		ror eax, 18h
		mov ebx, eax
		mov al, dl
		ror ebx, 10h
		ret
		nop
La26b8:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 18h
		ror ebx, 8h
		ret
		xchg ebx, ebx
		nop
La26c8:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror ebx, 8h
		ret
		xchg ebx, ebx
La26d4:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov ah, dl
		ror ebx, 8h
		ret
		org	20e0h
La26e0:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ror ebx, 8h
		ret
		xchg ebx, ebx
La26ec:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 8h
		ret
		xchg ebx, ebx
La26f8:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		mov al, dl
		ret
		org	2104h
La2704:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		ret
		xchg ebx, ebx
La2710:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 8h
		ror eax, 10h
		ret
		xchg ebx, ebx
		nop
La2720:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		mov ah, dh
		ret
		org	212ch
La272c:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ror ebx, 10h
		mov ah, dl
		ret
		nop
La273c:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 18h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La274c:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La275c:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov ah, dl
		ror ebx, 10h
		ror eax, 18h
		ret
		nop
La276c:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 8h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La277c:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ror eax, 8h
		ror ebx, 10h
		ret
		xchg ebx, ebx
		nop
La278c:
		mov eax, edx
		mov al, dh
		ror eax, 18h
		mov ebx, eax
		mov al, dl
		ror ebx, 18h
		ret
		nop
La279c:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 10h
		ror eax, 18h
		ret
		xchg ebx, ebx
		nop
La27ac:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror ebx, 10h
		ret
		xchg ebx, ebx
La27b8:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		mov ah, dl
		ror ebx, 10h
		ret
		org	21c4h
La27c4:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ror ebx, 10h
		ret
		xchg ebx, ebx
La27d0:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 10h
		ret
		xchg ebx, ebx
La27dc:
		mov eax, edx
		mov al, dh
		ror eax, 10h
		mov ebx, eax
		mov ah, dl
		ret
		org	21e8h
La27e8:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 10h
		ror eax, 8h
		ret
		xchg ebx, ebx
		nop
La27f8:
		mov eax, edx
		mov al, dh
		ror eax, 10h
		mov ebx, eax
		ret
		xchg ebx, ebx
La2804:
		mov eax, edx
		mov al, dh
		ror eax, 10h
		mov ebx, eax
		mov al, dh
		ret
		org	2210h
La2810:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ror ebx, 8h
		xchg ah, bh
		ret
		nop
La2820:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 18h
		ror ebx, 8h
		mov bh, dh
		ret
		nop
La2830:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror eax, 10h
		ror ebx, 8h
		mov bh, dh
		ret
		nop
La2840:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 8h
		xchg ah, bh
		ror eax, 18h
		ret
		nop
La2850:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ror eax, 8h
		ror ebx, 8h
		xchg al, bh
		ret
		nop
La2860:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ror eax, 8h
		ror ebx, 8h
		mov bh, dh
		ret
		nop
La2870:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror eax, 18h
		ror ebx, 8h
		xchg al, bh
		ret
		nop
La2880:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 8h
		mov bh, dh
		ror eax, 18h
		ret
		nop
La2890:
		mov eax, edx
		mov ebx, edx
		xchg ah, bl
		ror ebx, 8h
		mov bh, dh
		ret
		org	229ch
La289c:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 8h
		xchg ah, bh
		ret
		org	22a8h
La28a8:
		mov eax, edx
		mov ebx, edx
		mov bl, dh
		ror ebx, 8h
		mov bh, dh
		ret
		org	22b4h
La28b4:
		mov eax, edx
		mov al, dh
		mov ebx, eax
		ror ebx, 8h
		mov bh, dh
		ret
		org	22c0h
La28c0:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		xchg al, bh
		ret
		org	22cch
La28cc:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ebx, eax
		mov bh, dh
		ret
		org	22d8h
La28d8:
		mov eax, edx
		mov al, dh
		ror eax, 10h
		mov ebx, eax
		mov bl, dh
		ret
		org	22e4h
La28e4:
		mov eax, edx
		mov al, dh
		ror eax, 8h
		mov ah, dh
		mov ebx, eax
		ret
		org	22f0h
La28f0:
		add dword ptr [Ld0af4], edx
		mov ecx, dword ptr [Ld0af4]
		cmp dword ptr [Ld0af0], ecx
		ja short La2940
		mov ebx, dword ptr [Ld0af0]
		add ecx, 0fh
		shr ecx, 4h
		shr ebx, 4h
		cmp ebx, ecx
		je short La2931
		add ebx, dword ptr [Ld0af8]
		add ecx, dword ptr [Ld0af8]
La2923:
		mov byte ptr [ebx], 1h
		inc ebx
		cmp ebx, ecx
		jne short La2923
		sub ecx, dword ptr [Ld0af8]
La2931:
		shl ecx, 4h
		mov dword ptr [Ld0af0], ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La2940:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ah
		ja short La2990
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0904]
		or edx, ebp
		mov ebp, edx
		and edx, 3ffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La29dc
		jmp short La29b5
		jmp short La2990
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La2990:
		mov edx, ebp
		mov ecx, dword ptr [Ld0904]
		and edx, 3ffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La29dc
La29b5:
		shr edx, 0dh
		dec al
		jne short La29c3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La29c3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La29d3
		mov edx, 4h
La29d3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La29b5
La29dc:
		mov ecx, dword ptr [Ld0924]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La2a0d
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0928]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld092c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La2a0d:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0bh
		ja short La2a60
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0900]
		or edx, ebp
		mov ebp, edx
		and edx, 7ffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2aac
		jmp short La2a85
		jmp short La2a60
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La2a60:
		mov edx, ebp
		mov ecx, dword ptr [Ld0900]
		and edx, 7ffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2aac
La2a85:
		shr edx, 0dh
		dec al
		jne short La2a93
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La2a93:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La2aa3
		mov edx, 4h
La2aa3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La2a85
La2aac:
		mov ecx, dword ptr [Ld0914]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La2ae4
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0918]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld091c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La2ae4:
		mov edx, eax
		mov ecx, eax
		ror eax, 10h
		mov dx, ax
		mov eax, ecx
		and eax, 0ffh
		call dword ptr [eax*4+Ld0b00]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, ch
		mov dword ptr [edi], ebx
		and eax, 0ffh
		add edi, dword ptr [Ld0960]
		call dword ptr [eax*4+Ld0b00]
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov dword ptr [edi], ebx
		sub edi, dword ptr [Ld096c]
		dec dword ptr [Ld0968]
		je short La2b50
		dec dword ptr [Ld0964]
		jne near ptr La2940
		jmp near ptr La39c0
		jmp short La2b50
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		nop
La2b50:
		dec dword ptr [Ld0970]
		je short La2b80
		add edi, dword ptr [Ld0988]
La2b5e:
		mov eax, dword ptr [Ld0974]
		mov dword ptr [Ld0968], eax
		dec dword ptr [Ld0964]
		jne near ptr La2940
		jmp near ptr La39c0
		jmp short La2b80
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La2b80:
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La2b91:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La2bc0
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La2bc6
		ja near ptr La3ac0
		push offset La2c13
		jmp near ptr La0d20
		jmp short La2bc0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La2bc0:
		call dword ptr [Ld099c]
La2bc6:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La2c13:
		cmp dword ptr [Ld0970], 0h
		je near ptr La2b91
		pop eax
		jmp near ptr La2b5e
		jmp short La2c30
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La2c30:
		add dword ptr [Ld0af4], edx
		mov ecx, dword ptr [Ld0af4]
		cmp dword ptr [Ld0af0], ecx
		ja short La2c80
		mov ebx, dword ptr [Ld0af0]
		add ecx, 0fh
		shr ecx, 4h
		shr ebx, 4h
		cmp ebx, ecx
		je short La2c71
		add ebx, dword ptr [Ld0af8]
		add ecx, dword ptr [Ld0af8]
La2c63:
		mov byte ptr [ebx], 1h
		inc ebx
		cmp ebx, ecx
		jne short La2c63
		sub ecx, dword ptr [Ld0af8]
La2c71:
		shl ecx, 4h
		mov dword ptr [Ld0af0], ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La2c80:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La2cd0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2d1c
		jmp short La2cf5
		jmp short La2cd0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La2cd0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2d1c
La2cf5:
		shr edx, 0dh
		dec al
		jne short La2d03
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La2d03:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La2d13
		mov edx, 4h
La2d13:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La2cf5
La2d1c:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La2d4d
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La2d4d:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La2da0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2dec
		jmp short La2dc5
		jmp short La2da0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La2da0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2dec
La2dc5:
		shr edx, 0dh
		dec al
		jne short La2dd3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La2dd3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La2de3
		mov edx, 4h
La2de3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La2dc5
La2dec:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La2e24
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La2e24:
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La2e80
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2ecc
		jmp short La2ea5
		jmp short La2e80
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La2e80:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2ecc
La2ea5:
		shr edx, 0dh
		dec al
		jne short La2eb3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La2eb3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La2ec3
		mov edx, 4h
La2ec3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La2ea5
La2ecc:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La2efd
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La2efd:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La2f50
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2f9c
		jmp short La2f75
		jmp short La2f50
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La2f50:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La2f9c
La2f75:
		shr edx, 0dh
		dec al
		jne short La2f83
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La2f83:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La2f93
		mov edx, 4h
La2f93:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La2f75
La2f9c:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La2fd4
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La2fd4:
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La3030
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La307c
		jmp short La3055
		jmp short La3030
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La3030:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La307c
La3055:
		shr edx, 0dh
		dec al
		jne short La3063
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La3063:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3073
		mov edx, 4h
La3073:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La3055
La307c:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La30ad
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La30ad:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La3100
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La314c
		jmp short La3125
		jmp short La3100
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La3100:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La314c
La3125:
		shr edx, 0dh
		dec al
		jne short La3133
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La3133:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3143
		mov edx, 4h
La3143:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La3125
La314c:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La3184
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La3184:
		mov dword ptr [edi], eax
		add edi, dword ptr [Ld0960]
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La31e0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La322c
		jmp short La3205
		jmp short La31e0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La31e0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La322c
La3205:
		shr edx, 0dh
		dec al
		jne short La3213
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La3213:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3223
		mov edx, 4h
La3223:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La3205
La322c:
		mov ecx, dword ptr [Ld0934]
		mov byte ptr [Ld09c0], al
		mov eax, edx
		cmp dword ptr [ecx], edx
		je short La325d
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La325d:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 0ch
		ja short La32b0
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld0908]
		or edx, ebp
		mov ebp, edx
		and edx, 0fffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La32fc
		jmp short La32d5
		jmp short La32b0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La32b0:
		mov edx, ebp
		mov ecx, dword ptr [Ld0908]
		and edx, 0fffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La32fc
La32d5:
		shr edx, 0dh
		dec al
		jne short La32e3
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La32e3:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La32f3
		mov edx, 4h
La32f3:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La32d5
La32fc:
		mov ecx, dword ptr [Ld0934]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La3334
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0938]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld093c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La3334:
		mov dword ptr [edi], eax
		sub edi, dword ptr [Ld096c]
		dec dword ptr [Ld0968]
		je short La3360
		dec dword ptr [Ld0964]
		jne near ptr La2c80
		jmp near ptr La39c0
		jmp short La3360
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La3360:
		dec dword ptr [Ld0970]
		je short La3390
		add edi, dword ptr [Ld0988]
La336e:
		mov eax, dword ptr [Ld0974]
		mov dword ptr [Ld0968], eax
		dec dword ptr [Ld0964]
		jne near ptr La2c80
		jmp near ptr La39c0
		jmp short La3390
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La3390:
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La33a1:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La33d0
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La33d6
		ja near ptr La3ac0
		push offset La3423
		jmp near ptr La0d20
		jmp short La33d0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La33d0:
		call dword ptr [Ld099c]
La33d6:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La3423:
		cmp dword ptr [Ld0970], 0h
		je near ptr La33a1
		pop eax
		jmp near ptr La336e
		jmp short La3440
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La3440:
		mov ecx, dword ptr [Ld0af4]
		add ecx, edx
		mov dword ptr [Ld0af4], ecx
		mov eax, dword ptr [Ld0af0]
		cmp eax, ecx
		ja short La3484
		shr ecx, 4h
		shr eax, 4h
		cmp eax, ecx
		jae short La347b
		add eax, dword ptr [Ld0af8]
		add ecx, dword ptr [Ld0af8]
La346d:
		mov byte ptr [eax], 0h
		inc eax
		cmp eax, ecx
		jne short La346d
		sub ecx, dword ptr [Ld0af8]
La347b:
		shl ecx, 4h
		mov dword ptr [Ld0af0], ecx
La3484:
		mov ecx, dword ptr [Ld0968]
		cmp edx, ecx
		jae short La3490
		mov ecx, edx
La3490:
		lea edi, dword ptr [edi+ecx*4]
		sub dword ptr [Ld0968], ecx
		je short La34b0
		sub edx, ecx
		jne short La3484
		jmp near ptr La39c0
		jmp short La34b0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La34b0:
		dec dword ptr [Ld0970]
		je short La34e0
		add edi, dword ptr [Ld0988]
La34be:
		mov eax, dword ptr [Ld0974]
		mov dword ptr [Ld0968], eax
		sub edx, ecx
		jne short La3484
		jmp near ptr La39c0
		jmp short La34e0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La34e0:
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La34f1:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La3520
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La3526
		ja near ptr La3ac0
		push offset La3573
		jmp near ptr La0d20
		jmp short La3520
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La3520:
		call dword ptr [Ld099c]
La3526:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La3573:
		cmp dword ptr [Ld0970], 0h
		je near ptr La34f1
		pop eax
		jmp near ptr La34be
		jmp short La3590
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La3590:
		add dword ptr [Ld0af4], edx
		mov ecx, dword ptr [Ld0af4]
		cmp dword ptr [Ld0af0], ecx
		ja short La35e0
		mov ebx, dword ptr [Ld0af0]
		add ecx, 0fh
		shr ecx, 4h
		shr ebx, 4h
		cmp ebx, ecx
		je short La35d1
		add ebx, dword ptr [Ld0af8]
		add ecx, dword ptr [Ld0af8]
La35c3:
		mov byte ptr [ebx], 1h
		inc ebx
		cmp ebx, ecx
		jne short La35c3
		sub ecx, dword ptr [Ld0af8]
La35d1:
		shl ecx, 4h
		mov dword ptr [Ld0af0], ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La35e0:
		mov al, ah
		mov ecx, eax
		shl eax, 10h
		mov ax, cx
La35ea:
		mov ecx, dword ptr [Ld0968]
		cmp dword ptr [Ld0964], ecx
		jae short La35fe
		mov ecx, dword ptr [Ld0964]
La35fe:
		mov ebx, dword ptr [Ld0960]
		lea edx, dword ptr [ecx*4+0h]
		sub ebx, edx
		mov edx, ecx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		add edi, ebx
		mov ecx, edx
		rep stosd
		sub edi, dword ptr [Ld0984]
		sub dword ptr [Ld0968], edx
		je short La3640
		sub dword ptr [Ld0964], edx
		jne short La35ea
		jmp near ptr La39c0
		xchg ebx, ebx
La3640:
		dec dword ptr [Ld0970]
		je short La3670
		add edi, dword ptr [Ld0988]
La364e:
		sub dword ptr [Ld0964], edx
		mov ecx, dword ptr [Ld0974]
		mov dword ptr [Ld0968], ecx
		jne short La35ea
		jmp near ptr La39c0
		jmp short La3670
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		nop
La3670:
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La3681:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La36b0
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La36b6
		ja near ptr La3ac0
		push offset La3703
		jmp near ptr La0d20
		jmp short La36b0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La36b0:
		call dword ptr [Ld099c]
La36b6:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La3703:
		cmp dword ptr [Ld0970], 0h
		je near ptr La3681
		pop eax
		jmp near ptr La364e
		jmp short La3720
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La3720:
		push ebp
		mov ebp, esp
		push es
		push ebx
		push edi
		push esi
		push edx
		; mov ax,ds
		db	66h,8ch,0d8h
		; mov es,eax
		db	8eh,0c0h
		cld
		mov esi, dword ptr [ebp+0ch]
		mov dword ptr [Ld09a4], esi
		add esi, 7410h
		mov eax, dword ptr [esi]
		add esi, 4h
		mov word ptr [Ld09d0], ax
		mov edi, offset Ld0910
		mov ecx, 4h
La3752:
		lodsd
		stosd
		mov edx, eax
		lodsd
		stosd
		mov dword ptr [eax], edx
		lodsd
		stosd
		mov dword ptr [eax], edx
		lodsd
		stosd
		mov dword ptr [eax], edx
		dec ecx
		jne short La3752
		mov eax, dword ptr [ebp+0ch]
		add eax, 10h
		mov dword ptr [Ld0900], eax
		add eax, 2000h
		mov dword ptr [Ld0904], eax
		add eax, 1000h
		mov dword ptr [Ld0908], eax
		add eax, 4000h
		mov dword ptr [Ld090c], eax
		mov edi, dword ptr [ebp+10h]
		mov esi, dword ptr [ebp+8h]
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 21h
		mov al, byte ptr [edi]
		and eax, 1h
		xor eax, 1h
		mov dword ptr [Ld09ac], eax
		test byte ptr [edi+1h], 1h
		jne short La381d
		test dword ptr [Ld09ac], 1h
		je short La37e9
		mov dword ptr [Ld0950], offset La2940
		mov dword ptr [Ld0954], offset La2c80
		mov dword ptr [Ld0958], offset La3484
		mov dword ptr [Ld095c], offset La35e0
		jmp short La3811
La37e9:
		mov dword ptr [Ld0950], offset La28f0
		mov dword ptr [Ld0954], offset La2c30
		mov dword ptr [Ld0958], offset La3440
		mov dword ptr [Ld095c], offset La3590
La3811:
		mov dword ptr [Ld09a8], 0h
		jmp short La3885
La381d:
		test dword ptr [Ld09ac], 1h
		je short La3853
		mov dword ptr [Ld0950], offset La0e90
		mov dword ptr [Ld0954], offset La11f0
		mov dword ptr [Ld0958], offset La3484
		mov dword ptr [Ld095c], offset La1a00
		jmp short La387b
La3853:
		mov dword ptr [Ld0950], offset La0e40
		mov dword ptr [Ld0954], offset La11a0
		mov dword ptr [Ld0958], offset La3440
		mov dword ptr [Ld095c], offset La19b0
La387b:
		mov dword ptr [Ld09a8], 1h
La3885:
		test dword ptr [Ld09ac], 1h
		je near ptr La3953
		mov eax, dword ptr [edi+4h]
		mov dword ptr [Ld099c], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0980], eax
		add edi, 0ah
		mov dword ptr [Ld09a0], edi
		nop
		test dword ptr [Ld09ac], 1h
		je near ptr La3ac0
		push eax
La38c1:
		mov edi, dword ptr [Ld09a0]
		mov ax, word ptr [edi]
		; cmp ax,0xfffd
		db	66h,3dh,0fdh,0ffh
		jb short La38f0
		; cmp ax,0xfffe
		db	66h,3dh,0feh,0ffh
		je short La38f6
		ja near ptr La3ac0
		push offset La3943
		jmp near ptr La0d20
		jmp short La38f0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
La38f0:
		call dword ptr [Ld099c]
La38f6:
		add edi, 2h
		movzx eax, word ptr [edi]
		mov dword ptr [Ld0960], eax
		movzx eax, word ptr [edi+2h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld096c], eax
		movzx eax, word ptr [edi+6h]
		mov dword ptr [Ld0984], eax
		movzx eax, word ptr [edi+8h]
		mov dword ptr [Ld0988], eax
		add edi, 0ah
		movzx eax, word ptr [edi+4h]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi]
		add edi, 6h
		mov dword ptr [Ld09a0], edi
		mov edi, eax
La3943:
		cmp dword ptr [Ld0970], 0h
		je near ptr La38c1
		pop eax
		jmp short La39b9
La3953:
		mov eax, dword ptr [edi+8h]
		mov dword ptr [Ld0974], eax
		mov dword ptr [Ld0968], eax
		mov eax, dword ptr [edi+0ch]
		mov dword ptr [Ld0970], eax
		mov eax, dword ptr [edi+10h]
		mov dword ptr [Ld096c], eax
		mov eax, dword ptr [edi+14h]
		mov dword ptr [Ld0984], eax
		mov eax, dword ptr [edi+18h]
		mov dword ptr [Ld0960], eax
		mov eax, dword ptr [edi+1ch]
		mov dword ptr [Ld0988], eax
		mov eax, dword ptr [edi+4h]
		mov dword ptr [edi+20h], 0h
		mov dword ptr [edi+2ch], 0h
		mov dword ptr [edi+30h], 0h
		add edi, 38h
		mov dword ptr [Ld0af8], edi
		xor edi, edi
		mov dword ptr [Ld0af4], edi
		mov dword ptr [Ld0af0], edi
		mov edi, eax
La39b9:
		jmp short La39c0
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La39c0:
		mov al, byte ptr [Ld09c0]
		mov ebx, dword ptr [Ld09d0]
		cmp al, 8h
		ja short La3a10
		mov cl, al
		mov edx, dword ptr [esi]
		dec cl
		add esi, 2h
		shl edx, cl
		mov ecx, dword ptr [Ld090c]
		or edx, ebp
		mov ebp, edx
		and edx, 0ffh
		add al, 10h
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La3a5c
		jmp short La3a35
		jmp short La3a10
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La3a10:
		mov edx, ebp
		mov ecx, dword ptr [Ld090c]
		and edx, 0ffh
		mov ecx, dword ptr [ecx+edx*4]
		shr ebp, cl
		sub al, cl
		shr ecx, 8h
		add ecx, dword ptr [Ld09a4]
		mov edx, dword ptr [ecx]
		cmp bx, dx
		jne short La3a5c
La3a35:
		shr edx, 0dh
		dec al
		jne short La3a43
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov al, 20h
La3a43:
		and edx, 0ffff8h
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3a53
		mov edx, 4h
La3a53:
		add ecx, edx
		mov edx, dword ptr [ecx]
		cmp bx, dx
		je short La3a35
La3a5c:
		mov ecx, dword ptr [Ld0944]
		ror edx, 10h
		mov byte ptr [Ld09c0], al
		mov ax, dx
		ror edx, 10h
		cmp dword ptr [ecx], edx
		je short La3a94
		mov dword ptr [Ld0978], eax
		mov eax, dword ptr [ecx]
		mov ebx, dword ptr [Ld0948]
		mov dword ptr [ecx], edx
		mov ecx, dword ptr [Ld094c]
		mov edx, dword ptr [ebx]
		mov dword ptr [ebx], eax
		mov eax, dword ptr [Ld0978]
		mov dword ptr [ecx], edx
La3a94:
		mov edx, eax
		mov ecx, eax
		and edx, 0fch
		and ecx, 3h
		mov edx, dword ptr [edx+Ld09e0]
		mov dword ptr [Ld0964], edx
		jmp dword ptr [ecx*4+Ld0950]
		jmp short La3ac0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La3ac0:
		test dword ptr [Ld09ac], 1h
		je short La3acf
		pop eax
		jmp short La3ae0
La3acf:
		mov eax, dword ptr [Ld0af0]
		shr eax, 4h
		add eax, dword ptr [Ld0af8]
		mov byte ptr [eax], 0h
La3ae0:
		pop edx
		pop esi
		pop edi
		pop ebx
		pop es
		pop ebp
		ret
		jmp short La3af0
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		nop
La3af0:
		push ebp
		mov ebp, esp
		push ebx
		push esi
		push edi
		push es
		cld
		; mov ax,ds
		db	66h,8ch,0d8h
		; mov es,eax
		db	8eh,0c0h
		mov eax, dword ptr [ebp+0ch]
		mov dword ptr [Ld0f20], eax
		mov eax, dword ptr [ebp+10h]
		mov dword ptr [Ld0f24], eax
		mov eax, dword ptr [ebp+14h]
		mov dword ptr [Ld0f28], eax
		mov eax, dword ptr [ebp+18h]
		mov dword ptr [Ld0f2c], eax
		mov eax, dword ptr [ebp+1ch]
		mov dword ptr [Ld0f30], eax
		mov byte ptr [Ld09c0], 1h
		mov esi, dword ptr [ebp+8h]
		xor ebp, ebp
		dec byte ptr [Ld09c0]
		jne short La3b45
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3b45:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jae near ptr La4312
		dec byte ptr [Ld09c0]
		jne short La3b62
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3b62:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb near ptr La3e35
		dec byte ptr [Ld09c0]
		jne short La3b7f
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3b7f:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb near ptr La3c80
		dec byte ptr [Ld09c0]
		jne short La3b9c
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3b9c:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		mov dword ptr [Ld098c], edi
		call La0600
		mov edx, dword ptr [Ld0f20]
		cmp edx, 0h
		je near ptr La4312
		mov edi, dword ptr [Ld0f30]
		add edx, edi
		cmp dword ptr [Ld0f2c], edx
		jae short La3bdb
		sub edx, dword ptr [Ld0f2c]
		add edx, dword ptr [Ld0f28]
La3bdb:
		mov dword ptr [Ld0afc], edx
		cmp byte ptr [Ld09c0], 9h
		jb short La3bfa
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La3c20
La3bfa:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La3c20:
		mov cl, al
		jmp short La3c61
La3c24:
		mov edx, dword ptr [Ld098c]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La3c5c
La3c33:
		dec byte ptr [Ld09c0]
		jne short La3c47
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3c47:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3c51
		mov eax, 4h
La3c51:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La3c33
La3c5c:
		mov ax, ax
		add cl, al
La3c61:
		mov byte ptr [edi], cl
		inc edi
		cmp dword ptr [Ld0afc], edi
		je near ptr La4312
		cmp dword ptr [Ld0f2c], edi
		jne short La3c24
		mov edi, dword ptr [Ld0f28]
		jmp short La3c24
La3c80:
		dec byte ptr [Ld09c0]
		jne short La3c94
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3c94:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		mov dword ptr [Ld098c], edi
		call La0600
		dec byte ptr [Ld09c0]
		jne short La3cbc
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3cbc:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		add edi, 800h
		mov dword ptr [Ld0990], edi
		call La0600
		mov edx, dword ptr [Ld0f20]
		cmp edx, 0h
		je near ptr La4312
		mov edi, dword ptr [Ld0f30]
		add edx, edi
		cmp dword ptr [Ld0f2c], edx
		jae short La3d01
		sub edx, dword ptr [Ld0f2c]
		add edx, dword ptr [Ld0f28]
La3d01:
		mov dword ptr [Ld0afc], edx
		cmp byte ptr [Ld09c0], 9h
		jb short La3d20
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La3d46
La3d20:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La3d46:
		mov ah, al
		cmp byte ptr [Ld09c0], 9h
		jb short La3d61
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La3d87
La3d61:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La3d87:
		mov cx, ax
		jmp near ptr La3e0c
La3d8f:
		mov edx, dword ptr [Ld098c]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La3dc7
La3d9e:
		dec byte ptr [Ld09c0]
		jne short La3db2
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3db2:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3dbc
		mov eax, 4h
La3dbc:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La3d9e
La3dc7:
		mov ax, ax
		add cl, al
		adc ch, 0h
		mov edx, dword ptr [Ld0990]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La3e07
La3dde:
		dec byte ptr [Ld09c0]
		jne short La3df2
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3df2:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3dfc
		mov eax, 4h
La3dfc:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La3dde
La3e07:
		mov ax, ax
		add ch, al
La3e0c:
		mov word ptr [edi], cx
		add edi, 2h
		cmp dword ptr [Ld0afc], edi
		je near ptr La4312
		cmp dword ptr [Ld0f2c], edi
		jne near ptr La3d8f
		mov edi, dword ptr [Ld0f28]
		jmp near ptr La3d8f
La3e35:
		dec byte ptr [Ld09c0]
		jne short La3e49
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3e49:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb near ptr La4001
		dec byte ptr [Ld09c0]
		jne short La3e66
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3e66:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		mov dword ptr [Ld098c], edi
		call La0600
		dec byte ptr [Ld09c0]
		jne short La3e8e
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3e8e:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		add edi, 800h
		mov dword ptr [Ld0990], edi
		call La0600
		mov edx, dword ptr [Ld0f20]
		cmp edx, 0h
		je near ptr La4312
		mov edi, dword ptr [Ld0f30]
		add edx, edi
		cmp dword ptr [Ld0f2c], edx
		jae short La3ed3
		sub edx, dword ptr [Ld0f2c]
		add edx, dword ptr [Ld0f28]
La3ed3:
		mov dword ptr [Ld0afc], edx
		cmp byte ptr [Ld09c0], 9h
		jb short La3ef2
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La3f18
La3ef2:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La3f18:
		mov ah, al
		cmp byte ptr [Ld09c0], 9h
		jb short La3f33
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La3f59
La3f33:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La3f59:
		mov cx, ax
		jmp short La3fd8
La3f5e:
		mov edx, dword ptr [Ld098c]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La3f96
La3f6d:
		dec byte ptr [Ld09c0]
		jne short La3f81
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3f81:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3f8b
		mov eax, 4h
La3f8b:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La3f6d
La3f96:
		mov ax, ax
		add cl, al
		mov edx, dword ptr [Ld0990]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La3fd3
La3faa:
		dec byte ptr [Ld09c0]
		jne short La3fbe
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La3fbe:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La3fc8
		mov eax, 4h
La3fc8:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La3faa
La3fd3:
		mov ax, ax
		add ch, al
La3fd8:
		mov word ptr [edi], cx
		add edi, 2h
		cmp dword ptr [Ld0afc], edi
		je near ptr La4312
		cmp dword ptr [Ld0f2c], edi
		jne near ptr La3f5e
		mov edi, dword ptr [Ld0f28]
		jmp near ptr La3f5e
La4001:
		dec byte ptr [Ld09c0]
		jne short La4015
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La4015:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		mov dword ptr [Ld098c], edi
		call La0600
		dec byte ptr [Ld09c0]
		jne short La403d
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La403d:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		add edi, 800h
		mov dword ptr [Ld0990], edi
		call La0600
		dec byte ptr [Ld09c0]
		jne short La406b
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La406b:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		add edi, 1000h
		mov dword ptr [Ld0994], edi
		call La0600
		dec byte ptr [Ld09c0]
		jne short La4099
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La4099:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		mov edi, dword ptr [Ld0f24]
		add edi, 1800h
		mov dword ptr [Ld0998], edi
		call La0600
		mov edx, dword ptr [Ld0f20]
		cmp edx, 0h
		je near ptr La4312
		mov edi, dword ptr [Ld0f30]
		add edx, edi
		cmp dword ptr [Ld0f2c], edx
		jae short La40de
		sub edx, dword ptr [Ld0f2c]
		add edx, dword ptr [Ld0f28]
La40de:
		mov dword ptr [Ld0afc], edx
		cmp byte ptr [Ld09c0], 9h
		jb short La40fd
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La4123
La40fd:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La4123:
		mov ah, al
		cmp byte ptr [Ld09c0], 9h
		jb short La413e
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La4164
La413e:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La4164:
		shl eax, 10h
		cmp byte ptr [Ld09c0], 9h
		jb short La4180
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La41a6
La4180:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La41a6:
		mov ah, al
		cmp byte ptr [Ld09c0], 9h
		jb short La41c1
		mov ebx, ebp
		sub byte ptr [Ld09c0], 8h
		shr ebp, 8h
		mov al, bl
		jmp short La41e7
La41c1:
		mov cl, byte ptr [Ld09c0]
		mov ebx, ebp
		add byte ptr [Ld09c0], 18h
		mov al, bl
		mov ebx, dword ptr [esi]
		dec cl
		mov ebp, ebx
		shl ebx, cl
		sub cl, 9h
		or al, bl
		xor cl, 0ffh
		add esi, 4h
		shr ebp, cl
La41e7:
		mov ecx, eax
		jmp near ptr La42ee
La41ee:
		mov edx, dword ptr [Ld098c]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La4226
La41fd:
		dec byte ptr [Ld09c0]
		jne short La4211
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La4211:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La421b
		mov eax, 4h
La421b:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La41fd
La4226:
		mov ax, ax
		add cl, al
		adc ch, 0h
		mov edx, dword ptr [Ld0990]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La4266
La423d:
		dec byte ptr [Ld09c0]
		jne short La4251
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La4251:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La425b
		mov eax, 4h
La425b:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La423d
La4266:
		mov ax, ax
		add ch, al
		ror ecx, 10h
		mov edx, dword ptr [Ld0994]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La42a6
La427d:
		dec byte ptr [Ld09c0]
		jne short La4291
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La4291:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La429b
		mov eax, 4h
La429b:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La427d
La42a6:
		mov ax, ax
		add cl, al
		adc ch, 0h
		mov edx, dword ptr [Ld0998]
		mov eax, dword ptr [edx]
		test eax, 80000000h
		jne short La42e6
La42bd:
		dec byte ptr [Ld09c0]
		jne short La42d1
		mov ebp, dword ptr [esi]
		add esi, 4h
		mov byte ptr [Ld09c0], 20h
La42d1:
		; shr ebp,0x1
		db	0c1h,0edh,1h
		jb short La42db
		mov eax, 4h
La42db:
		add edx, eax
		mov eax, dword ptr [edx]
		test eax, 80000000h
		je short La42bd
La42e6:
		mov ax, ax
		add ch, al
		ror ecx, 10h
La42ee:
		mov dword ptr [edi], ecx
		add edi, 4h
		cmp dword ptr [Ld0afc], edi
		je short La4312
		cmp dword ptr [Ld0f2c], edi
		jne near ptr La41ee
		mov edi, dword ptr [Ld0f28]
		jmp near ptr La41ee
La4312:
		pop es
		pop edi
		pop esi
		pop ebx
		pop ebp
		ret
		jmp short La4320
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
La4320:
		push ebp
		mov ebp, esp
		push edx
		push ecx
		mov eax, dword ptr [ebp+8h]
		mov ecx, dword ptr [ebp+0ch]
		mul ecx
		shr eax, 8h
		add eax, 20h
		pop ecx
		pop edx
		pop ebp
		ret
		jmp short La4340
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		nop
La4340:
		push ebp
		mov ebp, esp
		push esi
		push edi
		push ebx
		push ecx
		push edx
		cld
		mov esi, dword ptr [ebp+8h]
		mov edx, dword ptr [ebp+0ch]
		add esi, 20h
		cmp byte ptr [esi], 0h
		jne near ptr La4445
		mov edi, dword ptr [esi+14h]
		cmp byte ptr [esi+1h], 0h
		jne near ptr La43fd
		cmp byte ptr [esi+2h], 0h
		jne short La4375
		lea edi, dword ptr [esi+18h]
		mov byte ptr [esi+2h], 1h
La4375:
		mov ebx, dword ptr [esi+0ch]
		mov ecx, dword ptr [esi+10h]
		cmp dword ptr [esi+8h], ecx
		jbe near ptr La4442
		cmp byte ptr [edi], 0h
		jne short La43ab
La4389:
		cmp byte ptr [edi], 0h
		jne short La43a8
		inc edi
		add ebx, 40h
La4392:
		cmp dword ptr [esi+4h], ebx
		ja short La4389
		add ecx, 4h
		cmp dword ptr [esi+8h], ecx
		jbe near ptr La4442
		sub ebx, dword ptr [esi+4h]
		jmp short La4392
La43a8:
		mov dword ptr [esi+10h], ecx
La43ab:
		mov dword ptr [edx], ebx
		mov dword ptr [edx+4h], ecx
		mov dword ptr [edx+0ch], 4h
		mov dword ptr [edx+8h], 0h
La43be:
		lea eax, dword ptr [ebx+40h]
		cmp dword ptr [esi+4h], eax
		jbe short La43d7
		inc edi
		mov ebx, eax
		add dword ptr [edx+8h], 40h
		cmp byte ptr [edi], 0h
		jne short La43be
		mov dword ptr [esi+0ch], ebx
		jmp short La43f3
La43d7:
		sub eax, dword ptr [esi+4h]
		mov dword ptr [esi+0ch], eax
		cmp eax, 0h
		je short La43e6
		mov byte ptr [esi+1h], 1h
La43e6:
		sub eax, 40h
		neg eax
		add dword ptr [edx+8h], eax
		add dword ptr [esi+10h], 4h
		inc edi
La43f3:
		mov eax, 1h
		mov dword ptr [esi+14h], edi
		jmp short La444a
La43fd:
		mov eax, dword ptr [esi+10h]
		cmp dword ptr [esi+8h], eax
		jbe short La4442
		mov dword ptr [edx+4h], eax
		mov dword ptr [edx], 0h
		mov ebx, dword ptr [esi+0ch]
		cmp dword ptr [esi+4h], ebx
		jbe short La4425
		mov byte ptr [esi+1h], 0h
		mov dword ptr [edx+8h], ebx
		cmp word ptr [edi], 0h
		je short La4434
		jmp short La43be
La4425:
		mov ecx, dword ptr [esi+4h]
		mov dword ptr [edx+8h], ecx
		sub ebx, ecx
		mov dword ptr [esi+0ch], ebx
		add dword ptr [esi+10h], 4h
La4434:
		mov dword ptr [edx+0ch], 4h
		mov eax, 1h
		jmp short La444a
La4442:
		mov byte ptr [esi], 1h
La4445:
		mov eax, 0h
La444a:
		pop edx
		pop ecx
		pop ebx
		pop edi
		pop esi
		pop ebp
		ret
		jmp short La4460
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		xchg ebx, ebx
		xchg ecx, ecx
		nop
La4460:
		push ebp
		mov ebp, esp
		push edi
		push esi
		push ebx
		push edx
		push es
		cld
		mov edi, dword ptr [ebp+0ch]
		xor ebx, ebx
		mov esi, dword ptr [ebp+8h]
		lea eax, dword ptr [esi+7410h]
		mov cx, word ptr [eax]
		add eax, 4h
		mov word ptr [Ld09d0], cx
		mov cl, byte ptr [edi]
		mov ch, cl
		mov word ptr [eax+12h], cx
		mov word ptr [eax+22h], cx
		mov ecx, dword ptr [esi+4h]
		add esi, dword ptr [esi]
		add esi, 7468h
		shr ecx, 2h
		jecxz La44bb
La44a0:
		lodsd
		cmp word ptr [Ld09d0], ax
		je short La44b8
		mov bl, al
		mov al, byte ptr [edi+ebx*1]
		mov bl, ah
		mov ah, byte ptr [edi+ebx*1]
		mov word ptr [esi-2h], ax
La44b8:
		dec ecx
		jne short La44a0
La44bb:
		mov esi, dword ptr [ebp+8h]
		mov eax, dword ptr [esi]
		add eax, dword ptr [esi+4h]
		mov ecx, dword ptr [esi+8h]
		add esi, eax
		add esi, 7468h
		shr ecx, 2h
		jecxz La44ee
La44d3:
		lodsd
		cmp word ptr [Ld09d0], ax
		je short La44eb
		mov bl, al
		mov al, byte ptr [edi+ebx*1]
		mov bl, ah
		mov ah, byte ptr [edi+ebx*1]
		mov word ptr [esi-2h], ax
La44eb:
		dec ecx
		jne short La44d3
La44ee:
		mov esi, dword ptr [ebp+8h]
		mov eax, dword ptr [esi]
		add eax, dword ptr [esi+4h]
		add eax, dword ptr [esi+8h]
		mov ecx, dword ptr [esi+0ch]
		add esi, eax
		add esi, 7468h
		shr ecx, 2h
		jecxz La4528
La4509:
		lodsd
		mov edx, eax
		cmp word ptr [Ld09d0], ax
		je short La4525
		and edx, 3h
		cmp edx, 3h
		jne short La4525
		mov bl, ah
		mov ah, byte ptr [edi+ebx*1]
		mov byte ptr [esi-1h], ah
La4525:
		dec ecx
		jne short La4509
La4528:
		pop es
		pop edx
		pop ebx
		pop esi
		pop edi
		pop ebp
		ret
		or eax, 530a0d0ah
		insd
		popa
		; arpl WORD PTR [ebx+0x65],ebp
		db	63h,6bh,65h
		; jb 0xa455b
		db	72h,20h
		push esi
		; imul esp,DWORD PTR [ebp+eiz*2+0x6f],0x63655420
		db	69h,64h,65h,6fh,20h,54h,65h,63h
		push 6f6c6f6eh
		; addr16 jns 0xa457a
		db	67h,79h,2eh
		or eax, 706f430ah
		jns short La3943+0c82h
		imul esp, dword ptr [edi+68h], 43282074h
		; sub DWORD PTR [eax],esp
		db	29h
La455b	label	byte
		db	20h
		xor dword ptr [ecx], edi
		cmp dword ptr [ebp*1+52203639h], esi
		inc ecx
		inc esp
		and byte ptr [edi+61h], al
		insd
		and byte ptr gs:[edi+ebp*2+6fh], dl
		insb
		; jae 0xa459f
		db	73h,2ch
		and byte ptr [ecx+6eh], cl
		; arpl WORD PTR [esi],ebp
		db	63h,2eh
		or eax, 6972570ah
		je short La3943+0cb0h
		; outs dx,BYTE PTR gs:[esi]
		db	65h,6eh
		and byte ptr [edx+79h], ah
		and byte ptr [edx+65h], cl
		; data16 data16 and BYTE PTR [edx+0x6f],dl
		db	66h,66h,20h,52h,6fh
		; bound esp,QWORD PTR [ebp+0x72]
		db	62h,65h,72h
		je short La3943+0cc1h
		; cs or eax,0xeb0a0d0a
		db	2eh,0dh,0ah,0dh,0ah,0ebh
		or byte ptr [edi-78367825h], al
		; .byte 0xdb
		db	0dbh
		; xchg ecx,ecx
		db	87h
La459f	label	byte
		db	0c9h
SMKCODE		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Ld0900	label	byte
		db	0h,0h,0h,0h
Ld0904	label	byte
		db	0h,0h,0h,0h
Ld0908	label	byte
		db	0h,0h,0h,0h
Ld090c	label	byte
		db	0h,0h,0h,0h
Ld0910	label	byte
		db	0h,0h,0h,0h
Ld0914	label	byte
		db	0h,0h,0h,0h
Ld0918	label	byte
		db	0h,0h,0h,0h
Ld091c	label	byte
		db	0h,0h,0h,0h
Ld0920	label	byte
		db	0h,0h,0h,0h
Ld0924	label	byte
		db	0h,0h,0h,0h
Ld0928	label	byte
		db	0h,0h,0h,0h
Ld092c	label	byte
		db	0h,0h,0h,0h
Ld0930	label	byte
		db	0h,0h,0h,0h
Ld0934	label	byte
		db	0h,0h,0h,0h
Ld0938	label	byte
		db	0h,0h,0h,0h
Ld093c	label	byte
		db	0h,0h,0h,0h
Ld0940	label	byte
		db	0h,0h,0h,0h
Ld0944	label	byte
		db	0h,0h,0h,0h
Ld0948	label	byte
		db	0h,0h,0h,0h
Ld094c	label	byte
		db	0h,0h,0h,0h
Ld0950	label	byte
		db	0h,0h,0h,0h
Ld0954	label	byte
		db	0h,0h,0h,0h
Ld0958	label	byte
		db	0h,0h,0h,0h
Ld095c	label	byte
		db	0h,0h,0h,0h
Ld0960	label	byte
		db	0h,0h,0h,0h
Ld0964	label	byte
		db	0h,0h,0h,0h
Ld0968	label	byte
		db	0h,0h,0h,0h
Ld096c	label	byte
		db	0h,0h,0h,0h
Ld0970	label	byte
		db	0h,0h,0h,0h
Ld0974	label	byte
		db	0h,0h,0h,0h
Ld0978	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h
Ld0980	label	byte
		db	0h,0h,0h,0h
Ld0984	label	byte
		db	0h,0h,0h,0h
Ld0988	label	byte
		db	0h,0h,0h,0h
Ld098c	label	byte
		db	0h,0h,0h,0h
Ld0990	label	byte
		db	0h,0h,0h,0h
Ld0994	label	byte
		db	0h,0h,0h,0h
Ld0998	label	byte
		db	0h,0h,0h,0h
Ld099c	label	byte
		db	0h,0h,0h,0h
Ld09a0	label	byte
		db	0h,0h,0h,0h
Ld09a4	label	byte
		db	0h,0h,0h,0h
Ld09a8	label	byte
		db	0h,0h,0h,0h
Ld09ac	label	byte
		db	0h,0h,0h,0h
Ld09b0	label	byte
		db	0h,0h,0h,0h
Ld09b4	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld09c0	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld09d0	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld09e0	label	byte
		db	1h,0h,0h,0h,2h,0h,0h,0h,3h,0h,0h,0h,4h,0h,0h,0h
		db	5h,0h,0h,0h,6h,0h,0h,0h,7h,0h,0h,0h,8h,0h,0h,0h
		db	9h,0h,0h,0h,0ah,0h,0h,0h,0bh,0h,0h,0h,0ch,0h,0h,0h
		db	0dh,0h,0h,0h,0eh,0h,0h,0h,0fh,0h,0h,0h,10h,0h,0h,0h
		db	11h,0h,0h,0h,12h,0h,0h,0h,13h,0h,0h,0h,14h,0h,0h,0h
		db	15h,0h,0h,0h,16h,0h,0h,0h,17h,0h,0h,0h,18h,0h,0h,0h
		db	19h,0h,0h,0h,1ah,0h,0h,0h,1bh,0h,0h,0h,1ch,0h,0h,0h
		db	1dh,0h,0h,0h,1eh,0h,0h,0h,1fh,0h,0h,0h,20h,0h,0h,0h
		db	21h,0h,0h,0h,22h,0h,0h,0h,23h,0h,0h,0h,24h,0h,0h,0h
		db	25h,0h,0h,0h,26h,0h,0h,0h,27h,0h,0h,0h,28h,0h,0h,0h
		db	29h,0h,0h,0h,2ah,0h,0h,0h,2bh,0h,0h,0h,2ch,0h,0h,0h
		db	2dh,0h,0h,0h,2eh,0h,0h,0h,2fh,0h,0h,0h,30h,0h,0h,0h
		db	31h,0h,0h,0h,32h,0h,0h,0h,33h,0h,0h,0h,34h,0h,0h,0h
		db	35h,0h,0h,0h,36h,0h,0h,0h,37h,0h,0h,0h,38h,0h,0h,0h
		db	39h,0h,0h,0h,3ah,0h,0h,0h,3bh,0h,0h,0h,80h,0h,0h,0h
		db	0h,1h,0h,0h,0h,2h,0h,0h,0h,4h,0h,0h,0h,8h,0h,0h
Ld0ae0	label	byte
		db	0h,0h
Ld0ae2	label	byte
		db	0h,0h
Ld0ae4	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld0af0	label	byte
		db	0h,0h,0h,0h
Ld0af4	label	byte
		db	0h,0h,0h,0h
Ld0af8	label	byte
		db	0h,0h,0h,0h
Ld0afc	label	byte
		db	0h,0h,0h,0h
Ld0b00	label	byte
		dd	offset La1b60
		dd	offset La1b6c
		dd	offset La1b78
		dd	offset La1b84
		dd	offset La1b90
		dd	offset La1ba0
		dd	offset La1bb0
		dd	offset La1bc0
		dd	offset La1bd0
		dd	offset La1bdc
		dd	offset La1be8
		dd	offset La1bf4
		dd	offset La1c00
		dd	offset La1c10
		dd	offset La1c20
		dd	offset La1c30
		dd	offset La1c40
		dd	offset La1c4c
		dd	offset La1c58
		dd	offset La1c68
		dd	offset La1c74
		dd	offset La1c84
		dd	offset La1c94
		dd	offset La1ca4
		dd	offset La1cb4
		dd	offset La1cc0
		dd	offset La1ccc
		dd	offset La1cd8
		dd	offset La1ce4
		dd	offset La1cf4
		dd	offset La1d04
		dd	offset La1d14
		dd	offset La1d24
		dd	offset La1d30
		dd	offset La1d40
		dd	offset La1d4c
		dd	offset La1d58
		dd	offset La1d68
		dd	offset La1d78
		dd	offset La1d88
		dd	offset La1d98
		dd	offset La1da4
		dd	offset La1db0
		dd	offset La1dbc
		dd	offset La1dc8
		dd	offset La1dd8
		dd	offset La1de8
		dd	offset La1df8
		dd	offset La1e08
		dd	offset La1e14
		dd	offset La1e20
		dd	offset La1e2c
		dd	offset La1e38
		dd	offset La1e48
		dd	offset La1e58
		dd	offset La1e68
		dd	offset La1e78
		dd	offset La1e84
		dd	offset La1e90
		dd	offset La1e9c
		dd	offset La1ea8
		dd	offset La1eb8
		dd	offset La1ec8
		dd	offset La1ed8
		dd	offset La1ee8
		dd	offset La1ef8
		dd	offset La1f08
		dd	offset La1f18
		dd	offset La1f28
		dd	offset La1f34
		dd	offset La1f40
		dd	offset La1f50
		dd	offset La1f5c
		dd	offset La1f68
		dd	offset La1f74
		dd	offset La1f80
		dd	offset La1f8c
		dd	offset La1f9c
		dd	offset La1fac
		dd	offset La1fbc
		dd	offset La1fcc
		dd	offset La1fdc
		dd	offset La1fec
		dd	offset La1ffc
		dd	offset La200c
		dd	offset La2018
		dd	offset La2020
		dd	offset La202c
		dd	offset La2038
		dd	offset La2044
		dd	offset La2050
		dd	offset La2058
		dd	offset La2064
		dd	offset La2074
		dd	offset La2084
		dd	offset La2094
		dd	offset La20a4
		dd	offset La20b4
		dd	offset La20c4
		dd	offset La20d4
		dd	offset La20e4
		dd	offset La20f4
		dd	offset La2100
		dd	offset La210c
		dd	offset La211c
		dd	offset La212c
		dd	offset La2138
		dd	offset La2144
		dd	offset La2154
		dd	offset La2164
		dd	offset La2174
		dd	offset La2184
		dd	offset La2194
		dd	offset La21a4
		dd	offset La21b4
		dd	offset La21c4
		dd	offset La21d4
		dd	offset La21e0
		dd	offset La21ec
		dd	offset La21fc
		dd	offset La2208
		dd	offset La2214
		dd	offset La2220
		dd	offset La222c
		dd	offset La2238
		dd	offset La2248
		dd	offset La2258
		dd	offset La2268
		dd	offset La2278
		dd	offset La2284
		dd	offset La2290
		dd	offset La229c
		dd	offset La22a8
		dd	offset La22b4
		dd	offset La22c0
		dd	offset La22d0
		dd	offset La22dc
		dd	offset La22e4
		dd	offset La22f0
		dd	offset La22f8
		dd	offset La2300
		dd	offset La230c
		dd	offset La2318
		dd	offset La2324
		dd	offset La2330
		dd	offset La233c
		dd	offset La234c
		dd	offset La2358
		dd	offset La2364
		dd	offset La2374
		dd	offset La2380
		dd	offset La238c
		dd	offset La239c
		dd	offset La23a8
		dd	offset La23b4
		dd	offset La23c0
		dd	offset La23cc
		dd	offset La23d8
		dd	offset La23e8
		dd	offset La23f4
		dd	offset La2400
		dd	offset La240c
		dd	offset La2418
		dd	offset La2424
		dd	offset La2430
		dd	offset La243c
		dd	offset La2444
		dd	offset La2450
		dd	offset La245c
		dd	offset La2464
		dd	offset La2470
		dd	offset La2478
		dd	offset La2480
		dd	offset La248c
		dd	offset La2498
		dd	offset La24a4
		dd	offset La24b0
		dd	offset La24bc
		dd	offset La24c8
		dd	offset La24d4
		dd	offset La24e0
		dd	offset La24ec
		dd	offset La24f8
		dd	offset La2508
		dd	offset La2514
		dd	offset La251c
		dd	offset La2528
		dd	offset La2530
		dd	offset La2538
		dd	offset La2544
		dd	offset La2550
		dd	offset La255c
		dd	offset La2568
		dd	offset La2578
		dd	offset La2588
		dd	offset La2598
		dd	offset La25a8
		dd	offset La25b8
		dd	offset La25c8
		dd	offset La25d8
		dd	offset La25e8
		dd	offset La25f4
		dd	offset La2600
		dd	offset La260c
		dd	offset La2618
		dd	offset La2624
		dd	offset La2630
		dd	offset La263c
		dd	offset La2648
		dd	offset La2658
		dd	offset La2668
		dd	offset La2678
		dd	offset La2688
		dd	offset La2698
		dd	offset La26a8
		dd	offset La26b8
		dd	offset La26c8
		dd	offset La26d4
		dd	offset La26e0
		dd	offset La26ec
		dd	offset La26f8
		dd	offset La2704
		dd	offset La2710
		dd	offset La2720
		dd	offset La272c
		dd	offset La273c
		dd	offset La274c
		dd	offset La275c
		dd	offset La276c
		dd	offset La277c
		dd	offset La278c
		dd	offset La279c
		dd	offset La27ac
		dd	offset La27b8
		dd	offset La27c4
		dd	offset La27d0
		dd	offset La27dc
		dd	offset La27e8
		dd	offset La27f8
		dd	offset La2804
		dd	offset La2810
		dd	offset La2820
		dd	offset La2830
		dd	offset La2840
		dd	offset La2850
		dd	offset La2860
		dd	offset La2870
		dd	offset La2880
		dd	offset La2890
		dd	offset La289c
		dd	offset La28a8
		dd	offset La28b4
		dd	offset La28c0
		dd	offset La28cc
		dd	offset La28d8
		dd	offset La28e4
Ld0f00	label	byte
		db	0h,0h,0h,0h
Ld0f04	label	byte
		db	0h,0h,0h,0h
Ld0f08	label	byte
		db	0h,0h,0h,0h
Ld0f0c	label	byte
		db	0h,0h,0h,0h
Ld0f10	label	byte
		db	0h,0h,0h,0h
Ld0f14	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld0f20	label	byte
		db	0h,0h,0h,0h
Ld0f24	label	byte
		db	0h,0h,0h,0h
Ld0f28	label	byte
		db	0h,0h,0h,0h
Ld0f2c	label	byte
		db	0h,0h,0h,0h
Ld0f30	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
_DATA		ends
		end
