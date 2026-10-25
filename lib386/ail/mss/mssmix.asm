; mssmix.asm: MSS 3.6B's assembly called from its implementation: the
; mixer, _TEXT at 0x9a679 (12851 bytes), _DATA at 0xd7158 (228 bytes) in
; LBA2.DOS, written from it for MASM 6.11d.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		extrn	L11fa8c:byte
_DATA		ends
DGROUP		group	_DATA
		public	L9a67c
		public	L9a87c
		public	L9aabc
		public	L9aacd
		public	L9aad9
		public	L9aaf8
		public	L9ab0c
		public	L9ab2b
		public	L9ab3f
		public	L9ab5c
		public	L9ab6e
		public	L9ab8b
		public	L9ab9d
		public	L9abb1
		public	L9abc0
		public	L9abd6
		public	L9abe7
		public	L9ac08
		public	L9ac1e
		public	L9ac3f
		public	L9ac55
		public	L9ac7a
		public	L9ac94
		public	L9acb9
		public	L9acd3
		public	L9acf6
		public	L9ad0e
		public	L9ad31
		public	L9ad49
		public	L9ad70
		public	L9ad8c
		public	L9adb3
		public	L9adcf
		public	L9adfc
		public	L9ae24
		public	L9ae7d
		public	L9aecb
		public	L9af24
		public	L9af72
		public	L9afc9
		public	L9b015
		public	L9b06c
		public	L9b0b8
		public	L9b0e8
		public	L9b113
		public	L9b145
		public	L9b172
		public	L9b1cd
		public	L9b21d
		public	L9b278
		public	L9b2c8
		public	L9b327
		public	L9b37b
		public	L9b3da
		public	L9b42e
		public	L9b48b
		public	L9b4dd
		public	L9b53a
		public	L9b58c
		public	L9b5ed
		public	L9b643
		public	L9b6a4
		public	L9b6fa
		public	L9b716
		public	L9b73c
		public	L9b764
		public	L9b796
		public	L9b7b8
		public	L9b7ee
		public	L9b81c
		public	L9b85e
		public	L9b886
		public	L9b8ba
		public	L9b8e9
		public	L9b921
		public	L9b95c
		public	L9b9a0
		public	L9b9c1
		public	L9b9ec
		public	L9ba19
		public	L9ba50
		public	L9ba77
		public	L9bab2
		public	L9bae5
		public	L9bb2c
		public	L9bb5f
		public	L9bb9e
		public	L9bbd8
		public	L9bc1b
		public	L9bc24
		public	L9bc61
		public	L9bcb0
		public	L9bccd
		public	L9bcf4
		public	L9bd1c
		public	L9bd4e
		public	L9bd7c
		public	L9bdb6
		public	L9bdd8
		public	L9be04
		public	L9be31
		public	L9be68
		public	L9be86
		public	L9beb3
		public	L9bedc
		public	L9bf14
		public	L9bf4d
		public	L9bf92
		public	L9bfc0
		public	L9bff4
		public	L9c02e
		public	L9c06e
		public	L9c096
		public	L9c0ca
		public	L9c0f9
		public	L9c131
		public	L9c16c
		public	L9c1b0
		public	L9c1e3
		public	L9c222
		public	L9c25c
		public	L9c29f
		public	L9c2e5
		public	L9c334
		public	L9c362
		public	L9c39c
		public	L9c3d5
		public	L9c41a
		public	L9c448
		public	L9c47c
		public	L9c4b6
		public	L9c4f6
		public	L9c606
		public	L9c720
		public	L9c83c
		public	L9c962
		public	L9ca72
		public	L9cb9c
		public	L9ccb8
		public	L9cdee
		public	L9cf32
		public	L9cffc
		public	L9d085
		public	L9d1d0
		public	L9d332
		public	L9d49e
		public	L9d61a
		public	L9d778
		public	L9d80b
		public	L9d87d
		public	Ld7158
		public	Ld7160
		public	Ld7164
		public	Ld7168
		public	Ld716c
		public	Ld7170
		public	Ld7174
		public	Ld7178
		public	Ld722a
		public	Ld723a
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	_AIL_vmm_lock_range:near
		extrn	__InitFiles_:near
		org	3h
L9a67c:
		; mov esp,0xcd0009aa
		dd	offset L9aabc
		; int 0xaa
		dd	offset L9aacd
		; fldcw WORD PTR [edx-0x5507fff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; fldcw WORD PTR [edx-0x5507fff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; fldcw WORD PTR [edx-0x5507fff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; fldcw WORD PTR [edx-0x5507fff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; fldcw WORD PTR [edx-0x5507fff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; fldcw WORD PTR [edx-0x5507fff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; fldcw WORD PTR [edx-0x5507fff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; fldcw WORD PTR [edx-0x5507fff7]
		dd	offset L9aad9
		; clc
		dd	offset L9aaf8
		; or al,0xab
		dd	offset L9ab0c
		; sub ebp,DWORD PTR [ebx+0x9]
		dd	offset L9ab2b
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [edi],bh
		db	0h,0h
		add byte ptr [eax], al
		; add BYTE PTR [edi],bh
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		db	0h
		; aas
		dd	offset L9ab3f
		; pop esp
		dd	offset L9ab5c
		; outs dx,BYTE PTR ds:[esi]
		dd	offset L9ab6e
		; mov ebp,DWORD PTR [ebx+0x9]
		dd	offset L9ab8b
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [ebp-0x4efff655],bl
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; add BYTE PTR [ebp-0x4efff655],bl
		db	0h
		dd	offset L9ab9d
		; mov cl,0xab
		dd	offset L9abb1
		; shr BYTE PTR [ebx-0x5429fff7],0x9
		db	0h,0h,0h,0h,0h,0h,0h
		db	0h
		; shr BYTE PTR [ebx-0x5429fff7],0x9
		dd	offset L9abc0
		; (bad)
		dd	offset L9abd6
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		; out 0xab,eax
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; out 0xab,eax
		dd	offset L9abe7
		; or BYTE PTR [ecx+ecx*1+0x9ac1e00],ch
		dd	offset L9ac08
		; push ds
		dd	offset L9ac1e
		; aas
		dd	offset L9ac3f
		; push ebp
		dd	offset L9ac55
		; jp 0x9a6fe
		dd	offset L9ac7a
		; xchg esp,eax
		dd	offset L9ac94
		; mov ecx,0xd30009ac
		dd	offset L9acb9
		; shr DWORD PTR [ecx+ecx*1+0x9acf600],cl
		dd	offset L9acd3
		; imul BYTE PTR [ecx+ecx*1+0x9ad0e00]
		dd	offset L9acf6
		; push cs
		dd	offset L9ad0e
		; xor DWORD PTR [ebp-0x52b6fff7],ebp
		dd	offset L9ad31
		; dec ecx
		dd	offset L9ad49
		; jo 0x9a71f
		dd	offset L9ad70
		; mov WORD PTR [ebp-0x524cfff7],gs
		dd	offset L9ad8c
		; mov bl,0xad
		dd	offset L9adb3
		; iret
		dd	offset L9adcf
		; cld
		dd	offset L9adfc
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h
L9a78d	label	byte
		db	0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		; and al,0xae
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; and al,0xae
		dd	offset L9ae24
		; jge 0x9a770
		dd	offset L9ae7d
		; retf
		dd	offset L9aecb
		; and al,0xaf
		dd	offset L9af24
		; jb 0x9a78d
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a78d
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a78d
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; jb 0x9a78d
		dd	offset L9af72
		; leave
		dd	offset L9afc9
		; adc eax,0x6c0009b0
		dd	offset L9b015
		; ins BYTE PTR es:[edi],dx
		dd	offset L9b06c
		; mov eax,0xe80009b0
		db	0h,0h,0h
L9a7ef	label	byte
		db	0h,0h
		add byte ptr [eax], al
		; add BYTE PTR [eax-0x17fff650],bh
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; add BYTE PTR [eax-0x17fff650],bh
		db	0h
		dd	offset L9b0b8
		; call 0x9b1b5
		dd	offset L9b0e8
		; adc esi,DWORD PTR [ecx-0x4ebafff7]
		db	0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		; adc esi,DWORD PTR [ecx-0x4ebafff7]
		dd	offset L9b113
		; inc ebp
		dd	offset L9b145
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		; jb 0x9a7ef
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; jb 0x9a7ef
		dd	offset L9b172
		; int 0xb1
		dd	offset L9b1cd
		; sbb eax,0x780009b2
		dd	offset L9b21d
		; js 0x9a7fc
		dd	offset L9b278
		; enter 0x9b2,0x0
		dd	offset L9b2c8
		; daa
		dd	offset L9b327
		; jnp 0x9a809
		dd	offset L9b37b
		; fidiv DWORD PTR [ebx-0x4bd1fff7]
		dd	offset L9b3da
		; cs mov ah,0x9
		dd	offset L9b42e
		; mov esi,DWORD PTR [ecx+ecx*1+0x9b4dd00]
		dd	offset L9b48b
		; fnsave [ecx+ecx*1+0x9b53a00]
		dd	offset L9b4dd
		; cmp dh,BYTE PTR [ebp-0x4a73fff7]
		dd	offset L9b53a
		; mov WORD PTR [ebp-0x4a12fff7],?
		dd	offset L9b58c
		; in eax,dx
		dd	offset L9b5ed
		; inc ebx
		dd	offset L9b643
		; movs BYTE PTR es:[edi],BYTE PTR ds:[esi]
		dd	offset L9b6a4
L9a87c:
		; cli
		dd	offset L9b6fa
		; push ss
		dd	offset L9b716
		; cmp al,0xb7
		dd	offset L9b73c
		; fs mov bh,0x9
		dd	offset L9b764
		; xchg esi,eax
		dd	offset L9b796
		; mov eax,0xee0009b7
		dd	offset L9b7b8
		; out dx,al
		dd	offset L9b7ee
		; sbb al,0xb8
		dd	offset L9b81c
		add byte ptr [eax], al
		add byte ptr [eax], al
		; pop esi
		dd	offset L9b85e
		add byte ptr [eax], al
		add byte ptr [eax], al
		; xchg BYTE PTR [eax-0x4745fff7],bh
		dd	offset L9b886
		; mov edx,0xe90009b8
		dd	offset L9b8ba
		; jmp 0x2109b26d
		dd	offset L9b8e9
		; and DWORD PTR [ecx-0x46a3fff7],edi
		dd	offset L9b921
		; pop esp
		dd	offset L9b95c
		; mov al,ds:0xc10009b9
		dd	offset L9b9a0
		; sar DWORD PTR [ecx-0x4613fff7],0x9
		dd	offset L9b9c1
		; in al,dx
		dd	offset L9b9ec
		; sbb DWORD PTR [edx-0x45affff7],edi
		dd	offset L9ba19
		; push eax
		dd	offset L9ba50
		; ja 0x9a88c
		dd	offset L9ba77
		; mov dl,0xba
		dd	offset L9bab2
		; in eax,0xba
		dd	offset L9bae5
		add byte ptr [eax], al
		add byte ptr [eax], al
		; sub al,0xbb
		dd	offset L9bb2c
		add byte ptr [eax], al
		add byte ptr [eax], al
		; pop edi
		dd	offset L9bb5f
		; sahf
		dd	offset L9bb9e
		; fdivr DWORD PTR [ebx-0x43e4fff7]
		dd	offset L9bbd8
		; sbb edi,DWORD PTR [ecx+ecx*1+0x9bc6100]
		dd	offset L9bc1b
		; popa
		dd	offset L9bc61
		; mov al,0xbc
		dd	offset L9bcb0
		; int 0xbc
		dd	offset L9bccd
		; hlt
		dd	offset L9bcf4
		; sbb al,0xbd
		dd	offset L9bd1c
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [esi-0x43],cl
		db	0h,0h,0h
		add byte ptr [eax], al
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [esi-0x43],cl
		db	0h,0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; dec esi
		dd	offset L9bd4e
		add byte ptr [eax], al
		add byte ptr [eax], al
		; jl 0x9a8e7
		dd	offset L9bd7c
		; mov dh,0xbd
		db	0h,0h
		add byte ptr [eax], al
		; mov dh,0xbd
		db	0h,0h
		add byte ptr [eax], al
		; mov dh,0xbd
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; mov dh,0xbd
		dd	offset L9bdb6
		; fdivr DWORD PTR [ebp-0x41fbfff7]
		dd	offset L9bdd8
		; add al,0xbe
		dd	offset L9be04
		; xor DWORD PTR [esi-0x4197fff7],edi
		dd	offset L9be31
		; push 0x860009be
		dd	offset L9be68
		; xchg BYTE PTR [esi-0x414cfff7],bh
		dd	offset L9be86
		; mov bl,0xbe
		dd	offset L9beb3
		; fdivr QWORD PTR [esi+0x9]
		dd	offset L9bedc
		add byte ptr [eax], al
		add byte ptr [eax], al
		; adc al,0xbf
		dd	offset L9bf14
		add byte ptr [eax], al
		add byte ptr [eax], al
		; dec ebp
		dd	offset L9bf4d
		; xchg edx,eax
		dd	offset L9bf92
		; sar BYTE PTR [edi-0x400bfff7],0x9
		dd	offset L9bfc0
		; hlt
		dd	offset L9bff4
		; ror BYTE PTR cs:[ecx],0x0
		dd	offset L9c02e
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [esi-0x40],ch
		db	0h,0h,0h
		add byte ptr [eax], al
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [esi-0x40],ch
		db	0h,0h,0h
		add byte ptr [eax], al
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [esi-0x40],ch
		db	0h,0h,0h
		add byte ptr [eax], al
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [esi-0x40],ch
		db	0h,0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; outs dx,BYTE PTR ds:[esi]
		dd	offset L9c06e
		add byte ptr [eax], al
		add byte ptr [eax], al
		; xchg esi,eax
		dd	offset L9c096
		; retf 0x9c0
		dd	offset L9c0ca
		; stc
		dd	offset L9c0f9
		; xor ecx,eax
		dd	offset L9c131
		; ins BYTE PTR es:[edi],dx
		dd	offset L9c16c
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		; mov al,0xc1
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; mov al,0xc1
		dd	offset L9c1b0
		add byte ptr [eax], al
		add byte ptr [eax], al
		; jecxz 0x9a9ab
		dd	offset L9c1e3
		; and al,dl
		dd	offset L9c222
		; pop esp
		dd	offset L9c25c
		; lahf
		dd	offset L9c29f
		; in eax,0xc2
		dd	offset L9c2e5
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		; xor al,0xc3
		db	0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; xor al,0xc3
		dd	offset L9c334
		add byte ptr [eax], al
		add byte ptr [eax], al
		; (bad)
		dd	offset L9c362
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [ebx+eax*8+0x9],bl
		db	0h,0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [ebx+eax*8+0x9],bl
		db	0h,0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [ebx+eax*8+0x9],bl
		db	0h,0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		db	0h
		add byte ptr [eax], al
		; add BYTE PTR [ebx+eax*8+0x9],bl
		db	0h,0h,0h,0h,0h,0h,0h
		add byte ptr [eax], al
		add byte ptr [eax], al
		add byte ptr [eax], al
		; pushf
		dd	offset L9c39c
		add byte ptr [eax], al
		add byte ptr [eax], al
		; aad 0xc3
		dd	offset L9c3d5
		; sbb al,ah
		dd	offset L9c41a
		; dec eax
		dd	offset L9c448
		; jl 0x9aa3a
		dd	offset L9c47c
		; mov dh,0xc4
		dd	offset L9c4b6
		; test ah,0x9
		dd	offset L9c4f6
		; push es
		dd	offset L9c606
		; and bh,al
		dd	offset L9c720
		; cmp al,0xc8
		dd	offset L9c83c
		; (bad)
		dd	offset L9c962
		; jb 0x9aa5c
		dd	offset L9ca72
		; pushf
		dd	offset L9cb9c
		; mov eax,0x9cc
		dd	offset L9ccb8
		add byte ptr [eax], al
		add byte ptr [eax], al
		; out dx,al
		dd	offset L9cdee
		add byte ptr [eax], al
		add byte ptr [eax], al
		; xor cl,bh
		dd	offset L9cf32
		; test eax,edx
		dd	offset L9d085
		; rcl cl,1
		dd	offset L9d1d0
		; xor dl,bl
		dd	offset L9d332
		; sahf
		dd	offset L9d49e
L9aabc:
		mov eax, dword ptr [esi]
		add esi, 4h
		xor eax, 8000h
		mov byte ptr [edi], ah
		inc edi
		dec ecx
		jne short L9aabc
		ret
		org	454h
L9aacd:
		mov eax, dword ptr [esi]
		add esi, 4h
		mov byte ptr [edi], ah
		inc edi
		dec ecx
		jne short L9aacd
		ret
		org	460h
L9aad9:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov dl, ah
		mov word ptr [edi], dx
		add edi, 2h
		dec ecx
		jne short L9aad9
		ret
		org	47fh
L9aaf8:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov dl, ah
		mov word ptr [edi], dx
		add edi, 2h
		dec ecx
		jne short L9aaf8
		ret
		org	493h
L9ab0c:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov al, dh
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9ab0c
		ret
		org	4b2h
L9ab2b:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov al, dh
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9ab2b
		ret
		org	4c6h
L9ab3f:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov byte ptr [edi], ah
		mov byte ptr [ebx], dh
		inc edi
		inc ebx
		dec ecx
		jne short L9ab3f
		ret
		org	4e3h
L9ab5c:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov byte ptr [edi], ah
		mov byte ptr [ebx], dh
		inc edi
		inc ebx
		dec ecx
		jne short L9ab5c
		ret
		org	4f5h
L9ab6e:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov byte ptr [edi], dh
		mov byte ptr [ebx], ah
		inc edi
		inc ebx
		dec ecx
		jne short L9ab6e
		ret
		org	512h
L9ab8b:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov byte ptr [edi], dh
		mov byte ptr [ebx], ah
		inc edi
		inc ebx
		dec ecx
		jne short L9ab8b
		ret
		org	524h
L9ab9d:
		mov eax, dword ptr [esi]
		add esi, 4h
		xor eax, 8000h
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9ab9d
		ret
		org	538h
L9abb1:
		mov eax, dword ptr [esi]
		add esi, 4h
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9abb1
		ret
		org	547h
L9abc0:
		mov eax, dword ptr [esi]
		add esi, 4h
		xor eax, 8000h
		xchg al, ah
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9abc0
		ret
		org	55dh
L9abd6:
		mov eax, dword ptr [esi]
		add esi, 4h
		xchg al, ah
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9abd6
		ret
		org	56eh
L9abe7:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9abe7
		ret
		org	58fh
L9ac08:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9ac08
		ret
		org	5a5h
L9ac1e:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9ac1e
		ret
		org	5c6h
L9ac3f:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9ac3f
		ret
		org	5dch
L9ac55:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9ac55
		ret
		org	601h
L9ac7a:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9ac7a
		ret
		org	61bh
L9ac94:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9ac94
		ret
		org	640h
L9acb9:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9acb9
		ret
		org	65ah
L9acd3:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9acd3
		ret
		org	67dh
L9acf6:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9acf6
		ret
		org	695h
L9ad0e:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9ad0e
		ret
		org	6b8h
L9ad31:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9ad31
		ret
		org	6d0h
L9ad49:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9ad49
		ret
		org	6f7h
L9ad70:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9ad70
		ret
		org	713h
L9ad8c:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9ad8c
		ret
		org	73ah
L9adb3:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9adb3
		ret
		org	756h
L9adcf:
		mov eax, dword ptr [esi]
		add esi, 4h
		cmp eax, 7fffh
		jg short L9adee
		cmp eax, 0ffff8000h
		jl short L9adf5
L9ade2:
		xor eax, 8000h
		mov byte ptr [edi], ah
		inc edi
		dec ecx
		jne short L9adcf
		ret
L9adee:
		mov eax, 7fffh
		jmp short L9ade2
L9adf5:
		mov eax, 0ffff8000h
		jmp short L9ade2
		org	783h
L9adfc:
		mov eax, dword ptr [esi]
		add esi, 4h
		cmp eax, 7fffh
		jg short L9ae16
		cmp eax, 0ffff8000h
		jl short L9ae1d
L9ae0f:
		mov byte ptr [edi], ah
		inc edi
		dec ecx
		jne short L9adfc
		ret
L9ae16:
		mov eax, 7fffh
		jmp short L9ae0f
L9ae1d:
		mov eax, 0ffff8000h
		jmp short L9ae0f
		org	7abh
L9ae24:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9ae61
		cmp eax, 0ffff8000h
		jl short L9ae68
L9ae3a:
		cmp edx, 7fffh
		jg short L9ae6f
		cmp edx, 0ffff8000h
		jl short L9ae76
L9ae4a:
		xor eax, 8000h
		xor edx, 8000h
		mov dl, ah
		mov word ptr [edi], dx
		add edi, 2h
		dec ecx
		jne short L9ae24
		ret
L9ae61:
		mov eax, 7fffh
		jmp short L9ae3a
L9ae68:
		mov eax, 0ffff8000h
		jmp short L9ae3a
L9ae6f:
		mov edx, 7fffh
		jmp short L9ae4a
L9ae76:
		mov edx, 0ffff8000h
		jmp short L9ae4a
		org	804h
L9ae7d:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9aeaf
		cmp eax, 0ffff8000h
		jl short L9aeb6
L9ae93:
		cmp edx, 7fffh
		jg short L9aebd
		cmp edx, 0ffff8000h
		jl short L9aec4
L9aea3:
		mov dl, ah
		mov word ptr [edi], dx
		add edi, 2h
		dec ecx
		jne short L9ae7d
		ret
L9aeaf:
		mov eax, 7fffh
		jmp short L9ae93
L9aeb6:
		mov eax, 0ffff8000h
		jmp short L9ae93
L9aebd:
		mov edx, 7fffh
		jmp short L9aea3
L9aec4:
		mov edx, 0ffff8000h
		jmp short L9aea3
		org	852h
L9aecb:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9af08
		cmp eax, 0ffff8000h
		jl short L9af0f
L9aee1:
		cmp edx, 7fffh
		jg short L9af16
		cmp edx, 0ffff8000h
		jl short L9af1d
L9aef1:
		xor eax, 8000h
		xor edx, 8000h
		mov al, dh
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9aecb
		ret
L9af08:
		mov eax, 7fffh
		jmp short L9aee1
L9af0f:
		mov eax, 0ffff8000h
		jmp short L9aee1
L9af16:
		mov edx, 7fffh
		jmp short L9aef1
L9af1d:
		mov edx, 0ffff8000h
		jmp short L9aef1
		org	8abh
L9af24:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9af56
		cmp eax, 0ffff8000h
		jl short L9af5d
L9af3a:
		cmp edx, 7fffh
		jg short L9af64
		cmp edx, 0ffff8000h
		jl short L9af6b
L9af4a:
		mov al, dh
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9af24
		ret
L9af56:
		mov eax, 7fffh
		jmp short L9af3a
L9af5d:
		mov eax, 0ffff8000h
		jmp short L9af3a
L9af64:
		mov edx, 7fffh
		jmp short L9af4a
L9af6b:
		mov edx, 0ffff8000h
		jmp short L9af4a
		org	8f9h
L9af72:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9afad
		cmp eax, 0ffff8000h
		jl short L9afb4
L9af88:
		cmp edx, 7fffh
		jg short L9afbb
		cmp edx, 0ffff8000h
		jl short L9afc2
L9af98:
		xor eax, 8000h
		xor edx, 8000h
		mov byte ptr [edi], ah
		mov byte ptr [ebx], dh
		inc edi
		inc ebx
		dec ecx
		jne short L9af72
		ret
L9afad:
		mov eax, 7fffh
		jmp short L9af88
L9afb4:
		mov eax, 0ffff8000h
		jmp short L9af88
L9afbb:
		mov edx, 7fffh
		jmp short L9af98
L9afc2:
		mov edx, 0ffff8000h
		jmp short L9af98
		org	950h
L9afc9:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9aff9
		cmp eax, 0ffff8000h
		jl short L9b000
L9afdf:
		cmp edx, 7fffh
		jg short L9b007
		cmp edx, 0ffff8000h
		jl short L9b00e
L9afef:
		mov byte ptr [edi], ah
		mov byte ptr [ebx], dh
		inc edi
		inc ebx
		dec ecx
		jne short L9afc9
		ret
L9aff9:
		mov eax, 7fffh
		jmp short L9afdf
L9b000:
		mov eax, 0ffff8000h
		jmp short L9afdf
L9b007:
		mov edx, 7fffh
		jmp short L9afef
L9b00e:
		mov edx, 0ffff8000h
		jmp short L9afef
		org	99ch
L9b015:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b050
		cmp eax, 0ffff8000h
		jl short L9b057
L9b02b:
		cmp edx, 7fffh
		jg short L9b05e
		cmp edx, 0ffff8000h
		jl short L9b065
L9b03b:
		xor eax, 8000h
		xor edx, 8000h
		mov byte ptr [edi], dh
		mov byte ptr [ebx], ah
		inc edi
		inc ebx
		dec ecx
		jne short L9b015
		ret
L9b050:
		mov eax, 7fffh
		jmp short L9b02b
L9b057:
		mov eax, 0ffff8000h
		jmp short L9b02b
L9b05e:
		mov edx, 7fffh
		jmp short L9b03b
L9b065:
		mov edx, 0ffff8000h
		jmp short L9b03b
		org	9f3h
L9b06c:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b09c
		cmp eax, 0ffff8000h
		jl short L9b0a3
L9b082:
		cmp edx, 7fffh
		jg short L9b0aa
		cmp edx, 0ffff8000h
		jl short L9b0b1
L9b092:
		mov byte ptr [edi], dh
		mov byte ptr [ebx], ah
		inc edi
		inc ebx
		dec ecx
		jne short L9b06c
		ret
L9b09c:
		mov eax, 7fffh
		jmp short L9b082
L9b0a3:
		mov eax, 0ffff8000h
		jmp short L9b082
L9b0aa:
		mov edx, 7fffh
		jmp short L9b092
L9b0b1:
		mov edx, 0ffff8000h
		jmp short L9b092
		org	0a3fh
L9b0b8:
		mov eax, dword ptr [esi]
		add esi, 4h
		cmp eax, 7fffh
		jg short L9b0da
		cmp eax, 0ffff8000h
		jl short L9b0e1
L9b0cb:
		xor eax, 8000h
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9b0b8
		ret
L9b0da:
		mov eax, 7fffh
		jmp short L9b0cb
L9b0e1:
		mov eax, 0ffff8000h
		jmp short L9b0cb
		org	0a6fh
L9b0e8:
		mov eax, dword ptr [esi]
		add esi, 4h
		cmp eax, 7fffh
		jg short L9b105
		cmp eax, 0ffff8000h
		jl short L9b10c
L9b0fb:
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9b0e8
		ret
L9b105:
		mov eax, 7fffh
		jmp short L9b0fb
L9b10c:
		mov eax, 0ffff8000h
		jmp short L9b0fb
		org	0a9ah
L9b113:
		mov eax, dword ptr [esi]
		add esi, 4h
		cmp eax, 7fffh
		jg short L9b137
		cmp eax, 0ffff8000h
		jl short L9b13e
L9b126:
		xor eax, 8000h
		xchg al, ah
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9b113
		ret
L9b137:
		mov eax, 7fffh
		jmp short L9b126
L9b13e:
		mov eax, 0ffff8000h
		jmp short L9b126
		org	0acch
L9b145:
		mov eax, dword ptr [esi]
		add esi, 4h
		cmp eax, 7fffh
		jg short L9b164
		cmp eax, 0ffff8000h
		jl short L9b16b
L9b158:
		xchg al, ah
		mov word ptr [edi], ax
		add edi, 2h
		dec ecx
		jne short L9b145
		ret
L9b164:
		mov eax, 7fffh
		jmp short L9b158
L9b16b:
		mov eax, 0ffff8000h
		jmp short L9b158
		org	0af9h
L9b172:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b1b1
		cmp eax, 0ffff8000h
		jl short L9b1b8
L9b188:
		cmp edx, 7fffh
		jg short L9b1bf
		cmp edx, 0ffff8000h
		jl short L9b1c6
L9b198:
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9b172
		ret
L9b1b1:
		mov eax, 7fffh
		jmp short L9b188
L9b1b8:
		mov eax, 0ffff8000h
		jmp short L9b188
L9b1bf:
		mov edx, 7fffh
		jmp short L9b198
L9b1c6:
		mov edx, 0ffff8000h
		jmp short L9b198
		org	0b54h
L9b1cd:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b201
		cmp eax, 0ffff8000h
		jl short L9b208
L9b1e3:
		cmp edx, 7fffh
		jg short L9b20f
		cmp edx, 0ffff8000h
		jl short L9b216
L9b1f3:
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9b1cd
		ret
L9b201:
		mov eax, 7fffh
		jmp short L9b1e3
L9b208:
		mov eax, 0ffff8000h
		jmp short L9b1e3
L9b20f:
		mov edx, 7fffh
		jmp short L9b1f3
L9b216:
		mov edx, 0ffff8000h
		jmp short L9b1f3
		org	0ba4h
L9b21d:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b25c
		cmp eax, 0ffff8000h
		jl short L9b263
L9b233:
		cmp edx, 7fffh
		jg short L9b26a
		cmp edx, 0ffff8000h
		jl short L9b271
L9b243:
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9b21d
		ret
L9b25c:
		mov eax, 7fffh
		jmp short L9b233
L9b263:
		mov eax, 0ffff8000h
		jmp short L9b233
L9b26a:
		mov edx, 7fffh
		jmp short L9b243
L9b271:
		mov edx, 0ffff8000h
		jmp short L9b243
		org	0bffh
L9b278:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b2ac
		cmp eax, 0ffff8000h
		jl short L9b2b3
L9b28e:
		cmp edx, 7fffh
		jg short L9b2ba
		cmp edx, 0ffff8000h
		jl short L9b2c1
L9b29e:
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9b278
		ret
L9b2ac:
		mov eax, 7fffh
		jmp short L9b28e
L9b2b3:
		mov eax, 0ffff8000h
		jmp short L9b28e
L9b2ba:
		mov edx, 7fffh
		jmp short L9b29e
L9b2c1:
		mov edx, 0ffff8000h
		jmp short L9b29e
		org	0c4fh
L9b2c8:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b30b
		cmp eax, 0ffff8000h
		jl short L9b312
L9b2de:
		cmp edx, 7fffh
		jg short L9b319
		cmp edx, 0ffff8000h
		jl short L9b320
L9b2ee:
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9b2c8
		ret
L9b30b:
		mov eax, 7fffh
		jmp short L9b2de
L9b312:
		mov eax, 0ffff8000h
		jmp short L9b2de
L9b319:
		mov edx, 7fffh
		jmp short L9b2ee
L9b320:
		mov edx, 0ffff8000h
		jmp short L9b2ee
		org	0caeh
L9b327:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b35f
		cmp eax, 0ffff8000h
		jl short L9b366
L9b33d:
		cmp edx, 7fffh
		jg short L9b36d
		cmp edx, 0ffff8000h
		jl short L9b374
L9b34d:
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [edi+2h], dx
		add edi, 4h
		dec ecx
		jne short L9b327
		ret
L9b35f:
		mov eax, 7fffh
		jmp short L9b33d
L9b366:
		mov eax, 0ffff8000h
		jmp short L9b33d
L9b36d:
		mov edx, 7fffh
		jmp short L9b34d
L9b374:
		mov edx, 0ffff8000h
		jmp short L9b34d
		org	0d02h
L9b37b:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b3be
		cmp eax, 0ffff8000h
		jl short L9b3c5
L9b391:
		cmp edx, 7fffh
		jg short L9b3cc
		cmp edx, 0ffff8000h
		jl short L9b3d3
L9b3a1:
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9b37b
		ret
L9b3be:
		mov eax, 7fffh
		jmp short L9b391
L9b3c5:
		mov eax, 0ffff8000h
		jmp short L9b391
L9b3cc:
		mov edx, 7fffh
		jmp short L9b3a1
L9b3d3:
		mov edx, 0ffff8000h
		jmp short L9b3a1
		org	0d61h
L9b3da:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b412
		cmp eax, 0ffff8000h
		jl short L9b419
L9b3f0:
		cmp edx, 7fffh
		jg short L9b420
		cmp edx, 0ffff8000h
		jl short L9b427
L9b400:
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [edi+2h], ax
		add edi, 4h
		dec ecx
		jne short L9b3da
		ret
L9b412:
		mov eax, 7fffh
		jmp short L9b3f0
L9b419:
		mov eax, 0ffff8000h
		jmp short L9b3f0
L9b420:
		mov edx, 7fffh
		jmp short L9b400
L9b427:
		mov edx, 0ffff8000h
		jmp short L9b400
		org	0db5h
L9b42e:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b46f
		cmp eax, 0ffff8000h
		jl short L9b476
L9b444:
		cmp edx, 7fffh
		jg short L9b47d
		cmp edx, 0ffff8000h
		jl short L9b484
L9b454:
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b42e
		ret
L9b46f:
		mov eax, 7fffh
		jmp short L9b444
L9b476:
		mov eax, 0ffff8000h
		jmp short L9b444
L9b47d:
		mov edx, 7fffh
		jmp short L9b454
L9b484:
		mov edx, 0ffff8000h
		jmp short L9b454
		org	0e12h
L9b48b:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b4c1
		cmp eax, 0ffff8000h
		jl short L9b4c8
L9b4a1:
		cmp edx, 7fffh
		jg short L9b4cf
		cmp edx, 0ffff8000h
		jl short L9b4d6
L9b4b1:
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b48b
		ret
L9b4c1:
		mov eax, 7fffh
		jmp short L9b4a1
L9b4c8:
		mov eax, 0ffff8000h
		jmp short L9b4a1
L9b4cf:
		mov edx, 7fffh
		jmp short L9b4b1
L9b4d6:
		mov edx, 0ffff8000h
		jmp short L9b4b1
		org	0e64h
L9b4dd:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b51e
		cmp eax, 0ffff8000h
		jl short L9b525
L9b4f3:
		cmp edx, 7fffh
		jg short L9b52c
		cmp edx, 0ffff8000h
		jl short L9b533
L9b503:
		xor eax, 8000h
		xor edx, 8000h
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b4dd
		ret
L9b51e:
		mov eax, 7fffh
		jmp short L9b4f3
L9b525:
		mov eax, 0ffff8000h
		jmp short L9b4f3
L9b52c:
		mov edx, 7fffh
		jmp short L9b503
L9b533:
		mov edx, 0ffff8000h
		jmp short L9b503
		org	0ec1h
L9b53a:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b570
		cmp eax, 0ffff8000h
		jl short L9b577
L9b550:
		cmp edx, 7fffh
		jg short L9b57e
		cmp edx, 0ffff8000h
		jl short L9b585
L9b560:
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b53a
		ret
L9b570:
		mov eax, 7fffh
		jmp short L9b550
L9b577:
		mov eax, 0ffff8000h
		jmp short L9b550
L9b57e:
		mov edx, 7fffh
		jmp short L9b560
L9b585:
		mov edx, 0ffff8000h
		jmp short L9b560
		org	0f13h
L9b58c:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b5d1
		cmp eax, 0ffff8000h
		jl short L9b5d8
L9b5a2:
		cmp edx, 7fffh
		jg short L9b5df
		cmp edx, 0ffff8000h
		jl short L9b5e6
L9b5b2:
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b58c
		ret
L9b5d1:
		mov eax, 7fffh
		jmp short L9b5a2
L9b5d8:
		mov eax, 0ffff8000h
		jmp short L9b5a2
L9b5df:
		mov edx, 7fffh
		jmp short L9b5b2
L9b5e6:
		mov edx, 0ffff8000h
		jmp short L9b5b2
		org	0f74h
L9b5ed:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b627
		cmp eax, 0ffff8000h
		jl short L9b62e
L9b603:
		cmp edx, 7fffh
		jg short L9b635
		cmp edx, 0ffff8000h
		jl short L9b63c
L9b613:
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], ax
		mov word ptr [ebx], dx
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b5ed
		ret
L9b627:
		mov eax, 7fffh
		jmp short L9b603
L9b62e:
		mov eax, 0ffff8000h
		jmp short L9b603
L9b635:
		mov edx, 7fffh
		jmp short L9b613
L9b63c:
		mov edx, 0ffff8000h
		jmp short L9b613
		org	0fcah
L9b643:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b688
		cmp eax, 0ffff8000h
		jl short L9b68f
L9b659:
		cmp edx, 7fffh
		jg short L9b696
		cmp edx, 0ffff8000h
		jl short L9b69d
L9b669:
		xor eax, 8000h
		xor edx, 8000h
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b643
		ret
L9b688:
		mov eax, 7fffh
		jmp short L9b659
L9b68f:
		mov eax, 0ffff8000h
		jmp short L9b659
L9b696:
		mov edx, 7fffh
		jmp short L9b669
L9b69d:
		mov edx, 0ffff8000h
		jmp short L9b669
		org	102bh
L9b6a4:
		mov eax, dword ptr [esi]
		mov edx, dword ptr [esi+4h]
		add esi, 8h
		cmp eax, 7fffh
		jg short L9b6de
		cmp eax, 0ffff8000h
		jl short L9b6e5
L9b6ba:
		cmp edx, 7fffh
		jg short L9b6ec
		cmp edx, 0ffff8000h
		jl short L9b6f3
L9b6ca:
		xchg al, ah
		xchg dl, dh
		mov word ptr [edi], dx
		mov word ptr [ebx], ax
		add edi, 2h
		add ebx, 2h
		dec ecx
		jne short L9b6a4
		ret
L9b6de:
		mov eax, 7fffh
		jmp short L9b6ba
L9b6e5:
		mov eax, 0ffff8000h
		jmp short L9b6ba
L9b6ec:
		mov edx, 7fffh
		jmp short L9b6ca
L9b6f3:
		mov edx, 0ffff8000h
		jmp short L9b6ca
		org	1081h
L9b6fa:
		cmp esi, dword ptr [Ld7160]
		jae short L9b715
		movsx eax, word ptr [esi]
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9b6fa
L9b715:
		ret
		org	109dh
L9b716:
		cmp esi, dword ptr [Ld7160]
		jae short L9b73b
		movsx eax, word ptr [esi]
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9b716
L9b73b:
		ret
		org	10c3h
L9b73c:
		cmp esi, dword ptr [Ld7160]
		jae short L9b763
		movsx eax, word ptr [esi]
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b73c
L9b763:
		ret
		org	10ebh
L9b764:
		cmp esi, dword ptr [Ld7160]
		jae short L9b795
		movsx eax, word ptr [esi]
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b764
L9b795:
		ret
		org	111dh
L9b796:
		cmp esi, dword ptr [Ld7160]
		jae short L9b7b7
		movsx eax, word ptr [esi]
		imul eax, dword ptr [edx]
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9b796
L9b7b7:
		ret
		org	113fh
L9b7b8:
		cmp esi, dword ptr [Ld7160]
		jae short L9b7ed
		movsx eax, word ptr [esi]
		mov ebx, eax
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9b7b8
L9b7ed:
		ret
		org	1175h
L9b7ee:
		cmp esi, dword ptr [Ld7160]
		jae short L9b81b
		movsx eax, word ptr [esi]
		imul eax, dword ptr [edx]
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b7ee
L9b81b:
		ret
		org	11a3h
L9b81c:
		cmp esi, dword ptr [Ld7160]
		jae short L9b85d
		movsx eax, word ptr [esi]
		mov ebx, eax
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b81c
L9b85d:
		ret
		org	11e5h
L9b85e:
		cmp esi, dword ptr [Ld7160]
		jae short L9b885
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9b85e
L9b885:
		ret
		org	120dh
L9b886:
		cmp esi, dword ptr [Ld7160]
		jae short L9b8b9
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b886
L9b8b9:
		ret
		org	1241h
L9b8ba:
		cmp esi, dword ptr [Ld7160]
		jae short L9b8e8
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9b8ba
L9b8e8:
		ret
		org	1270h
L9b8e9:
		cmp esi, dword ptr [Ld7160]
		jae short L9b920
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9b8e9
L9b920:
		ret
		org	12a8h
L9b921:
		cmp esi, dword ptr [Ld7160]
		jae short L9b95b
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b921
L9b95b:
		ret
		org	12e3h
L9b95c:
		cmp esi, dword ptr [Ld7160]
		jae short L9b99f
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b95c
L9b99f:
		ret
		org	1327h
L9b9a0:
		cmp esi, dword ptr [Ld7160]
		jae short L9b9c0
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9b9a0
L9b9c0:
		ret
		org	1348h
L9b9c1:
		cmp esi, dword ptr [Ld7160]
		jae short L9b9eb
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9b9c1
L9b9eb:
		ret
		org	1373h
L9b9ec:
		cmp esi, dword ptr [Ld7160]
		jae short L9ba18
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9b9ec
L9ba18:
		ret
		org	13a0h
L9ba19:
		cmp esi, dword ptr [Ld7160]
		jae short L9ba4f
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9ba19
L9ba4f:
		ret
		org	13d7h
L9ba50:
		cmp esi, dword ptr [Ld7160]
		jae short L9ba76
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		imul eax, dword ptr [edx]
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9ba50
L9ba76:
		ret
		org	13feh
L9ba77:
		cmp esi, dword ptr [Ld7160]
		jae short L9bab1
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		mov ebx, eax
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9ba77
L9bab1:
		ret
		org	1439h
L9bab2:
		cmp esi, dword ptr [Ld7160]
		jae short L9bae4
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		imul eax, dword ptr [edx]
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bab2
L9bae4:
		ret
		org	146ch
L9bae5:
		cmp esi, dword ptr [Ld7160]
		jae short L9bb2b
		movsx eax, word ptr [esi]
		xor eax, 0ffff8000h
		mov ebx, eax
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bae5
L9bb2b:
		ret
		org	14b3h
L9bb2c:
		cmp esi, dword ptr [Ld7160]
		jae short L9bb5e
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9bb2c
L9bb5e:
		ret
		org	14e6h
L9bb5f:
		cmp esi, dword ptr [Ld7160]
		jae short L9bb9d
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bb5f
L9bb9d:
		ret
		org	1525h
L9bb9e:
		cmp esi, dword ptr [Ld7160]
		jae short L9bbd7
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9bb9e
L9bbd7:
		ret
		org	155fh
L9bbd8:
		cmp esi, dword ptr [Ld7160]
		jae short L9bc1a
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9bbd8
L9bc1a:
		ret
		org	15a2h
L9bc1b:
		cmp esi, dword ptr [Ld7160]
		jae short L9bc60
		; movsx eax,WORD PTR [esi]
		db	0fh
L9bc24	label	byte
		db	0bfh,6h
		movsx ebx, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bc1b
L9bc60:
		ret
		org	15e8h
L9bc61:
		cmp esi, dword ptr [Ld7160]
		jae short L9bcaf
		movsx eax, word ptr [esi]
		movsx ebx, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bc61
L9bcaf:
		ret
		org	1637h
L9bcb0:
		cmp esi, dword ptr [Ld7160]
		jae short L9bccc
		movsx eax, byte ptr [esi]
		shl eax, 8h
		add dword ptr [edi], eax
		add edi, 4h
		inc esi
		cmp edi, dword ptr [Ld7168]
		jb short L9bcb0
L9bccc:
		ret
		org	1654h
L9bccd:
		cmp esi, dword ptr [Ld7160]
		jae short L9bcf3
		movsx eax, byte ptr [esi]
		shl eax, 8h
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		inc esi
		cmp edi, dword ptr [Ld7168]
		jb short L9bccd
L9bcf3:
		ret
		org	167bh
L9bcf4:
		cmp esi, dword ptr [Ld7160]
		jae short L9bd1b
		movsx eax, byte ptr [esi]
		shl eax, 8h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		adc esi, dword ptr [Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bcf4
L9bd1b:
		ret
		org	16a3h
L9bd1c:
		cmp esi, dword ptr [Ld7160]
		jae short L9bd4d
		movsx eax, byte ptr [esi]
		shl eax, 8h
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		adc esi, dword ptr [Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bd1c
L9bd4d:
		ret
		org	16d5h
L9bd4e:
		cmp esi, dword ptr [Ld7160]
		jae short L9bd7b
		movsx eax, byte ptr [esi]
		movsx ebx, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9bd4e
L9bd7b:
		ret
		org	1703h
L9bd7c:
		cmp esi, dword ptr [Ld7160]
		jae short L9bdb5
		movsx eax, byte ptr [esi]
		movsx ebx, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bd7c
L9bdb5:
		ret
		org	173dh
L9bdb6:
		cmp esi, dword ptr [Ld7160]
		jae short L9bdd7
		movsx eax, byte ptr [esi]
		shl eax, 8h
		xor eax, 0ffff8000h
		add dword ptr [edi], eax
		add edi, 4h
		inc esi
		cmp edi, dword ptr [Ld7168]
		jb short L9bdb6
L9bdd7:
		ret
		org	175fh
L9bdd8:
		cmp esi, dword ptr [Ld7160]
		jae short L9be03
		movsx eax, byte ptr [esi]
		shl eax, 8h
		xor eax, 0ffff8000h
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		inc esi
		cmp edi, dword ptr [Ld7168]
		jb short L9bdd8
L9be03:
		ret
		org	178bh
L9be04:
		cmp esi, dword ptr [Ld7160]
		jae short L9be30
		movsx eax, byte ptr [esi]
		shl eax, 8h
		xor eax, 0ffff8000h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		adc esi, dword ptr [Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9be04
L9be30:
		ret
		org	17b8h
L9be31:
		cmp esi, dword ptr [Ld7160]
		jae short L9be67
		movsx eax, byte ptr [esi]
		shl eax, 8h
		xor eax, 0ffff8000h
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		adc esi, dword ptr [Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9be31
L9be67:
		ret
		org	17efh
L9be68:
		cmp esi, dword ptr [Ld7160]
		jae short L9be85
		xor eax, eax
		mov al, byte ptr [esi]
		mov eax, dword ptr [edx+eax*4]
		add dword ptr [edi], eax
		add edi, 4h
		inc esi
		cmp edi, dword ptr [Ld7168]
		jb short L9be68
L9be85:
		ret
		org	180dh
L9be86:
		cmp esi, dword ptr [Ld7160]
		jae short L9beb2
		xor eax, eax
		mov al, byte ptr [esi]
		mov ebx, dword ptr [edx+eax*4+400h]
		mov eax, dword ptr [edx+eax*4]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		inc esi
		cmp edi, dword ptr [Ld7168]
		jb short L9be86
L9beb2:
		ret
		org	183ah
L9beb3:
		cmp esi, dword ptr [Ld7160]
		jae short L9bedb
		xor eax, eax
		mov al, byte ptr [esi]
		mov eax, dword ptr [edx+eax*4]
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		adc esi, dword ptr [Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9beb3
L9bedb:
		ret
		org	1863h
L9bedc:
		cmp esi, dword ptr [Ld7160]
		jae short L9bf13
		xor eax, eax
		mov al, byte ptr [esi]
		mov ebx, dword ptr [edx+eax*4+400h]
		mov eax, dword ptr [edx+eax*4]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		adc esi, dword ptr [Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bedc
L9bf13:
		ret
		org	189bh
L9bf14:
		cmp esi, dword ptr [Ld7160]
		jae short L9bf4c
		movsx eax, byte ptr [esi]
		movsx ebx, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9bf14
L9bf4c:
		ret
		org	18d4h
L9bf4d:
		cmp esi, dword ptr [Ld7160]
		jae short L9bf91
		movsx eax, byte ptr [esi]
		movsx ebx, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bf4d
L9bf91:
		ret
		org	1919h
L9bf92:
		cmp esi, dword ptr [Ld7160]
		jae short L9bfbf
		xor eax, eax
		xor ebx, ebx
		mov al, byte ptr [esi]
		mov bl, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, ebx
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9bf92
L9bfbf:
		ret
		org	1947h
L9bfc0:
		cmp esi, dword ptr [Ld7160]
		jae short L9bff3
		xor eax, eax
		xor ebx, ebx
		mov al, byte ptr [esi]
		mov bl, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9bfc0
L9bff3:
		ret
		org	197bh
L9bff4:
		cmp esi, dword ptr [Ld7160]
		jae short L9c02d
		xor eax, eax
		xor ebx, ebx
		mov al, byte ptr [esi]
		mov bl, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, ebx
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9bff4
L9c02d:
		ret
		org	19b5h
L9c02e:
		cmp esi, dword ptr [Ld7160]
		jae short L9c06d
		xor eax, eax
		xor ebx, ebx
		mov al, byte ptr [esi]
		mov bl, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c02e
L9c06d:
		ret
		org	19f5h
L9c06e:
		cmp esi, dword ptr [Ld7160]
		jae short L9c095
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9c06e
L9c095:
		ret
		org	1a1dh
L9c096:
		cmp esi, dword ptr [Ld7160]
		jae short L9c0c9
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c096
L9c0c9:
		ret
		org	1a51h
L9c0ca:
		cmp esi, dword ptr [Ld7160]
		jae short L9c0f8
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9c0ca
L9c0f8:
		ret
		org	1a80h
L9c0f9:
		cmp esi, dword ptr [Ld7160]
		jae short L9c130
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9c0f9
L9c130:
		ret
		org	1ab8h
L9c131:
		cmp esi, dword ptr [Ld7160]
		jae short L9c16b
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c131
L9c16b:
		ret
		org	1af3h
L9c16c:
		cmp esi, dword ptr [Ld7160]
		jae short L9c1af
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c16c
L9c1af:
		ret
		org	1b37h
L9c1b0:
		cmp esi, dword ptr [Ld7160]
		jae short L9c1e2
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9c1b0
L9c1e2:
		ret
		org	1b6ah
L9c1e3:
		cmp esi, dword ptr [Ld7160]
		jae short L9c221
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c1e3
L9c221:
		ret
		org	1ba9h
L9c222:
		cmp esi, dword ptr [Ld7160]
		jae short L9c25b
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9c222
L9c25b:
		ret
		org	1be3h
L9c25c:
		cmp esi, dword ptr [Ld7160]
		jae short L9c29e
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9c25c
L9c29e:
		ret
		org	1c26h
L9c29f:
		cmp esi, dword ptr [Ld7160]
		jae short L9c2e4
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c29f
L9c2e4:
		ret
		org	1c6ch
L9c2e5:
		cmp esi, dword ptr [Ld7160]
		jae short L9c333
		movsx ebx, word ptr [esi]
		movsx eax, word ptr [esi+2h]
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c2e5
L9c333:
		ret
		org	1cbbh
L9c334:
		cmp esi, dword ptr [Ld7160]
		jae short L9c361
		movsx ebx, byte ptr [esi]
		movsx eax, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9c334
L9c361:
		ret
		org	1ce9h
L9c362:
		cmp esi, dword ptr [Ld7160]
		jae short L9c39b
		movsx ebx, byte ptr [esi]
		movsx eax, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c362
L9c39b:
		ret
		org	1d23h
L9c39c:
		cmp esi, dword ptr [Ld7160]
		jae short L9c3d4
		movsx ebx, byte ptr [esi]
		movsx eax, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9c39c
L9c3d4:
		ret
		org	1d5ch
L9c3d5:
		cmp esi, dword ptr [Ld7160]
		jae short L9c419
		movsx ebx, byte ptr [esi]
		movsx eax, byte ptr [esi+1h]
		shl eax, 8h
		shl ebx, 8h
		xor eax, 0ffff8000h
		xor ebx, 0ffff8000h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c3d5
L9c419:
		ret
		org	1da1h
L9c41a:
		cmp esi, dword ptr [Ld7160]
		jae short L9c447
		xor eax, eax
		xor ebx, ebx
		mov bl, byte ptr [esi]
		mov al, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, ebx
		add dword ptr [edi], eax
		add edi, 4h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9c41a
L9c447:
		ret
		org	1dcfh
L9c448:
		cmp esi, dword ptr [Ld7160]
		jae short L9c47b
		xor eax, eax
		xor ebx, ebx
		mov bl, byte ptr [esi]
		mov al, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add esi, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9c448
L9c47b:
		ret
		org	1e03h
L9c47c:
		cmp esi, dword ptr [Ld7160]
		jae short L9c4b5
		xor eax, eax
		xor ebx, ebx
		mov bl, byte ptr [esi]
		mov al, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, ebx
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c47c
L9c4b5:
		ret
		org	1e3dh
L9c4b6:
		cmp esi, dword ptr [Ld7160]
		jae short L9c4f5
		xor eax, eax
		xor ebx, ebx
		mov bl, byte ptr [esi]
		mov al, byte ptr [esi+1h]
		mov eax, dword ptr [edx+eax*4]
		mov ebx, dword ptr [edx+ebx*4+400h]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add esi, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c4b6
L9c4f5:
		ret
		org	1e7dh
L9c4f6:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9c5cd
L9c501:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9c5eb
		test eax, eax
		jne short L9c53c
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9c5cd
L9c53c:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9c560:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9c572
		mov esi, edx
L9c572:
		shr edx, 1
		test al, 2h
		je short L9c57a
		add esi, edx
L9c57a:
		shr edx, 1
		test al, 1h
		je short L9c582
		add esi, edx
L9c582:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9c58c
		neg esi
L9c58c:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9c5f0
		cmp ebp, 0ffff8000h
		jl short L9c5f7
L9c5a6:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9c602
		cmp bl, 58h
		jg short L9c5fe
L9c5be:
		dec ecx
		jne short L9c560
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9c5cd:
		cmp ebp, 10h
		jae near ptr L9c501
		movsx eax, word ptr [ebp+esi*1+0ch]
		add dword ptr [edi], eax
		add edi, 4h
		add ebp, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9c5cd
L9c5eb:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9c5f0:
		mov ebp, 7fffh
		jmp short L9c5a6
L9c5f7:
		mov ebp, 0ffff8000h
		jmp short L9c5a6
L9c5fe:
		mov bl, 58h
		jmp short L9c5be
L9c602:
		xor ebx, ebx
		jmp short L9c5be
		org	1f8dh
L9c606:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9c6dd
L9c611:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9c705
		test eax, eax
		jne short L9c64c
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9c6dd
L9c64c:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9c670:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9c682
		mov esi, edx
L9c682:
		shr edx, 1
		test al, 2h
		je short L9c68a
		add esi, edx
L9c68a:
		shr edx, 1
		test al, 1h
		je short L9c692
		add esi, edx
L9c692:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9c69c
		neg esi
L9c69c:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9c70a
		cmp ebp, 0ffff8000h
		jl short L9c711
L9c6b6:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9c71c
		cmp bl, 58h
		jg short L9c718
L9c6ce:
		dec ecx
		jne short L9c670
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9c6dd:
		cmp ebp, 10h
		jae near ptr L9c611
		movsx eax, word ptr [ebp+esi*1+0ch]
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ebp, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9c6dd
L9c705:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9c70a:
		mov ebp, 7fffh
		jmp short L9c6b6
L9c711:
		mov ebp, 0ffff8000h
		jmp short L9c6b6
L9c718:
		mov bl, 58h
		jmp short L9c6ce
L9c71c:
		xor ebx, ebx
		jmp short L9c6ce
		org	20a7h
L9c720:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9c7f7
L9c72b:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9c821
		test eax, eax
		jne short L9c766
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9c7f7
L9c766:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9c78a:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9c79c
		mov esi, edx
L9c79c:
		shr edx, 1
		test al, 2h
		je short L9c7a4
		add esi, edx
L9c7a4:
		shr edx, 1
		test al, 1h
		je short L9c7ac
		add esi, edx
L9c7ac:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9c7b6
		neg esi
L9c7b6:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9c826
		cmp ebp, 0ffff8000h
		jl short L9c82d
L9c7d0:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9c838
		cmp bl, 58h
		jg short L9c834
L9c7e8:
		dec ecx
		jne short L9c78a
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9c7f7:
		cmp ebp, 10h
		jae near ptr L9c72b
		movsx eax, word ptr [ebp+esi*1+0ch]
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add ebp, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c7f7
L9c821:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9c826:
		mov ebp, 7fffh
		jmp short L9c7d0
L9c82d:
		mov ebp, 0ffff8000h
		jmp short L9c7d0
L9c834:
		mov bl, 58h
		jmp short L9c7e8
L9c838:
		xor ebx, ebx
		jmp short L9c7e8
		org	21c3h
L9c83c:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9c913
L9c847:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9c947
		test eax, eax
		jne short L9c882
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9c913
L9c882:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9c8a6:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9c8b8
		mov esi, edx
L9c8b8:
		shr edx, 1
		test al, 2h
		je short L9c8c0
		add esi, edx
L9c8c0:
		shr edx, 1
		test al, 1h
		je short L9c8c8
		add esi, edx
L9c8c8:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9c8d2
		neg esi
L9c8d2:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9c94c
		cmp ebp, 0ffff8000h
		jl short L9c953
L9c8ec:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9c95e
		cmp bl, 58h
		jg short L9c95a
L9c904:
		dec ecx
		jne short L9c8a6
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9c913:
		cmp ebp, 10h
		jae near ptr L9c847
		movsx eax, word ptr [ebp+esi*1+0ch]
		mov ebx, eax
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add ebp, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9c913
L9c947:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9c94c:
		mov ebp, 7fffh
		jmp short L9c8ec
L9c953:
		mov ebp, 0ffff8000h
		jmp short L9c8ec
L9c95a:
		mov bl, 58h
		jmp short L9c904
L9c95e:
		xor ebx, ebx
		jmp short L9c904
		org	22e9h
L9c962:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9ca39
L9c96d:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9ca57
		test eax, eax
		jne short L9c9a8
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9ca39
L9c9a8:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9c9cc:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9c9de
		mov esi, edx
L9c9de:
		shr edx, 1
		test al, 2h
		je short L9c9e6
		add esi, edx
L9c9e6:
		shr edx, 1
		test al, 1h
		je short L9c9ee
		add esi, edx
L9c9ee:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9c9f8
		neg esi
L9c9f8:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9ca5c
		cmp ebp, 0ffff8000h
		jl short L9ca63
L9ca12:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9ca6e
		cmp bl, 58h
		jg short L9ca6a
L9ca2a:
		dec ecx
		jne short L9c9cc
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9ca39:
		cmp ebp, 10h
		jae near ptr L9c96d
		movsx eax, word ptr [ebp+esi*1+0ch]
		add dword ptr [edi], eax
		add edi, 4h
		add ebp, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9ca39
L9ca57:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9ca5c:
		mov ebp, 7fffh
		jmp short L9ca12
L9ca63:
		mov ebp, 0ffff8000h
		jmp short L9ca12
L9ca6a:
		mov bl, 58h
		jmp short L9ca2a
L9ca6e:
		xor ebx, ebx
		jmp short L9ca2a
		org	23f9h
L9ca72:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9cb49
L9ca7d:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9cb81
		test eax, eax
		jne short L9cab8
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9cb49
L9cab8:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9cadc:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9caee
		mov esi, edx
L9caee:
		shr edx, 1
		test al, 2h
		je short L9caf6
		add esi, edx
L9caf6:
		shr edx, 1
		test al, 1h
		je short L9cafe
		add esi, edx
L9cafe:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9cb08
		neg esi
L9cb08:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9cb86
		cmp ebp, 0ffff8000h
		jl short L9cb8d
L9cb22:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9cb98
		cmp bl, 58h
		jg short L9cb94
L9cb3a:
		dec ecx
		jne short L9cadc
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9cb49:
		cmp ebp, 10h
		jae near ptr L9ca7d
		movsx eax, word ptr [ebp+esi*1+0ch]
		mov ebx, eax
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ebp, 2h
		cmp edi, dword ptr [Ld7168]
		jb short L9cb49
L9cb81:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9cb86:
		mov ebp, 7fffh
		jmp short L9cb22
L9cb8d:
		mov ebp, 0ffff8000h
		jmp short L9cb22
L9cb94:
		mov bl, 58h
		jmp short L9cb3a
L9cb98:
		xor ebx, ebx
		jmp short L9cb3a
		org	2523h
L9cb9c:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9cc73
L9cba7:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9cc9d
		test eax, eax
		jne short L9cbe2
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9cc73
L9cbe2:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9cc06:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9cc18
		mov esi, edx
L9cc18:
		shr edx, 1
		test al, 2h
		je short L9cc20
		add esi, edx
L9cc20:
		shr edx, 1
		test al, 1h
		je short L9cc28
		add esi, edx
L9cc28:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9cc32
		neg esi
L9cc32:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9cca2
		cmp ebp, 0ffff8000h
		jl short L9cca9
L9cc4c:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9ccb4
		cmp bl, 58h
		jg short L9ccb0
L9cc64:
		dec ecx
		jne short L9cc06
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9cc73:
		cmp ebp, 10h
		jae near ptr L9cba7
		movsx eax, word ptr [ebp+esi*1+0ch]
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add ebp, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9cc73
L9cc9d:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9cca2:
		mov ebp, 7fffh
		jmp short L9cc4c
L9cca9:
		mov ebp, 0ffff8000h
		jmp short L9cc4c
L9ccb0:
		mov bl, 58h
		jmp short L9cc64
L9ccb4:
		xor ebx, ebx
		jmp short L9cc64
		org	263fh
L9ccb8:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9cd8f
L9ccc3:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9cdd3
		test eax, eax
		jne short L9ccfe
		push edi
		mov eax, dword ptr [ebx]
		mov word ptr [esi+1ah], ax
		shr eax, 10h
		mov byte ptr [esi+1ch], al
		mov eax, dword ptr [esi]
		add ebx, 4h
		sub eax, 4h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 2h
		pop edi
		jmp near ptr L9cd8f
L9ccfe:
		push edi
		push ecx
		sub eax, 4h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+0eh]
		mov bl, byte ptr [edi+10h]
L9cd22:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9cd34
		mov esi, edx
L9cd34:
		shr edx, 1
		test al, 2h
		je short L9cd3c
		add esi, edx
L9cd3c:
		shr edx, 1
		test al, 1h
		je short L9cd44
		add esi, edx
L9cd44:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9cd4e
		neg esi
L9cd4e:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9cdd8
		cmp ebp, 0ffff8000h
		jl short L9cddf
L9cd68:
		mov word ptr [edi], bp
		add edi, 2h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9cdea
		cmp bl, 58h
		jg short L9cde6
L9cd80:
		dec ecx
		jne short L9cd22
		mov byte ptr [edi], bl
		lea esi, dword ptr [edi-1ch]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 10h
L9cd8f:
		cmp ebp, 10h
		jae near ptr L9ccc3
		movsx eax, word ptr [ebp+esi*1+0ch]
		mov ebx, eax
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add ebp, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9cd8f
L9cdd3:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9cdd8:
		mov ebp, 7fffh
		jmp short L9cd68
L9cddf:
		mov ebp, 0ffff8000h
		jmp short L9cd68
L9cde6:
		mov bl, 58h
		jmp short L9cd80
L9cdea:
		xor ebx, ebx
		jmp short L9cd80
		org	2775h
L9cdee:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9ceec
L9cdf9:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9cf17
		test eax, eax
		jne short L9ce48
		push edi
		mov eax, dword ptr [ebx]
		mov edi, dword ptr [ebx+4h]
		mov word ptr [esi+28h], ax
		shr eax, 10h
		mov word ptr [esi+2ah], di
		shr edi, 10h
		mov byte ptr [esi+2ch], al
		and edi, 0ffh
		mov word ptr [esi+2eh], di
		mov eax, dword ptr [esi]
		add ebx, 8h
		sub eax, 8h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 4h
		pop edi
		jmp near ptr L9ceec
L9ce48:
		push edi
		push ecx
		sub eax, 8h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
L9ce55:
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+1ch]
		mov bl, byte ptr [edi+20h]
L9ce6c:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9ce7e
		mov esi, edx
L9ce7e:
		shr edx, 1
		test al, 2h
		je short L9ce86
		add esi, edx
L9ce86:
		shr edx, 1
		test al, 1h
		je short L9ce8e
		add esi, edx
L9ce8e:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9ce98
		neg esi
L9ce98:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9cf1c
		cmp ebp, 0ffff8000h
		jl short L9cf23
L9ceb2:
		mov word ptr [edi], bp
		add edi, 4h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9cf2e
		cmp bl, 58h
		jg short L9cf2a
L9ceca:
		dec ecx
		jne short L9ce6c
		mov byte ptr [edi], bl
		sub edi, 1eh
		test edi, 2h
		mov ebx, dword ptr [esp+10h]
		jne near ptr L9ce55
		lea esi, dword ptr [edi-10h]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 20h
L9ceec:
		cmp ebp, 20h
		jae near ptr L9cdf9
		movsx eax, word ptr [ebp+esi*1+0ch]
		movsx ebx, word ptr [ebp+esi*1+0eh]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ebp, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9ceec
L9cf17:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9cf1c:
		mov ebp, 7fffh
		jmp short L9ceb2
L9cf23:
		mov ebp, 0ffff8000h
		jmp short L9ceb2
L9cf2a:
		mov bl, 58h
		jmp short L9ceca
L9cf2e:
		xor ebx, ebx
		jmp short L9ceca
		org	28b9h
L9cf32:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9d030
L9cf3d:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9d067
		test eax, eax
		jne short L9cf8c
		push edi
		mov eax, dword ptr [ebx]
		mov edi, dword ptr [ebx+4h]
		mov word ptr [esi+28h], ax
		shr eax, 10h
		mov word ptr [esi+2ah], di
		shr edi, 10h
		mov byte ptr [esi+2ch], al
		and edi, 0ffh
		mov word ptr [esi+2eh], di
		mov eax, dword ptr [esi]
		add ebx, 8h
		sub eax, 8h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 4h
		pop edi
		jmp near ptr L9d030
L9cf8c:
		push edi
		push ecx
		sub eax, 8h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
L9cf99:
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+1ch]
		mov bl, byte ptr [edi+20h]
L9cfb0:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9cfc2
		mov esi, edx
L9cfc2:
		shr edx, 1
		test al, 2h
		je short L9cfca
		add esi, edx
L9cfca:
		shr edx, 1
		test al, 1h
		je short L9cfd2
		add esi, edx
L9cfd2:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9cfdc
		neg esi
L9cfdc:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9d06c
		cmp ebp, 0ffff8000h
		jl short L9d073
L9cff6:
		mov word ptr [edi], bp
		add edi, 4h
		org	2983h
L9cffc:
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9d081
		cmp bl, 58h
		jg short L9d07d
L9d00e:
		dec ecx
		jne short L9cfb0
		mov byte ptr [edi], bl
		sub edi, 1eh
		test edi, 2h
		mov ebx, dword ptr [esp+10h]
		jne near ptr L9cf99
		lea esi, dword ptr [edi-10h]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 20h
L9d030:
		cmp ebp, 20h
		jae near ptr L9cf3d
		movsx eax, word ptr [ebp+esi*1+0ch]
		movsx ebx, word ptr [ebp+esi*1+0eh]
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add ebp, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9d030
L9d067:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9d06c:
		mov ebp, 7fffh
		jmp short L9cff6
L9d073:
		mov ebp, 0ffff8000h
		jmp near ptr L9cff6
L9d07d:
		mov bl, 58h
		jmp short L9d00e
L9d081:
		xor ebx, ebx
		jmp short L9d00e
		org	2a0ch
L9d085:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9d183
L9d090:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9d1b5
		test eax, eax
		jne short L9d0df
		push edi
		mov eax, dword ptr [ebx]
		mov edi, dword ptr [ebx+4h]
		mov word ptr [esi+28h], ax
		shr eax, 10h
		mov word ptr [esi+2ah], di
		shr edi, 10h
		mov byte ptr [esi+2ch], al
		and edi, 0ffh
		mov word ptr [esi+2eh], di
		mov eax, dword ptr [esi]
		add ebx, 8h
		sub eax, 8h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 4h
		pop edi
		jmp near ptr L9d183
L9d0df:
		push edi
		push ecx
		sub eax, 8h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
L9d0ec:
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+1ch]
		mov bl, byte ptr [edi+20h]
L9d103:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9d115
		mov esi, edx
L9d115:
		shr edx, 1
		test al, 2h
		je short L9d11d
		add esi, edx
L9d11d:
		shr edx, 1
		test al, 1h
		je short L9d125
		add esi, edx
L9d125:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9d12f
		neg esi
L9d12f:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg short L9d1ba
		cmp ebp, 0ffff8000h
		jl short L9d1c1
L9d149:
		mov word ptr [edi], bp
		add edi, 4h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9d1cc
		cmp bl, 58h
		jg short L9d1c8
L9d161:
		dec ecx
		jne short L9d103
		mov byte ptr [edi], bl
		sub edi, 1eh
		test edi, 2h
		mov ebx, dword ptr [esp+10h]
		jne near ptr L9d0ec
		lea esi, dword ptr [edi-10h]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 20h
L9d183:
		cmp ebp, 20h
		jae near ptr L9d090
		movsx eax, word ptr [ebp+esi*1+0ch]
		movsx ebx, word ptr [ebp+esi*1+0eh]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ebp, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9d183
L9d1b5:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9d1ba:
		mov ebp, 7fffh
		jmp short L9d149
L9d1c1:
		mov ebp, 0ffff8000h
		jmp short L9d149
L9d1c8:
		mov bl, 58h
		jmp short L9d161
L9d1cc:
		xor ebx, ebx
		jmp short L9d161
		org	2b57h
L9d1d0:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9d2d6
L9d1db:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9d311
		test eax, eax
		jne short L9d22a
		push edi
		mov eax, dword ptr [ebx]
		mov edi, dword ptr [ebx+4h]
		mov word ptr [esi+28h], ax
		shr eax, 10h
		mov word ptr [esi+2ah], di
		shr edi, 10h
		mov byte ptr [esi+2ch], al
		and edi, 0ffh
		mov word ptr [esi+2eh], di
		mov eax, dword ptr [esi]
		add ebx, 8h
		sub eax, 8h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 4h
		pop edi
		jmp near ptr L9d2d6
L9d22a:
		push edi
		push ecx
		sub eax, 8h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
L9d237:
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+1ch]
		mov bl, byte ptr [edi+20h]
L9d24e:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9d260
		mov esi, edx
L9d260:
		shr edx, 1
		test al, 2h
		je short L9d268
		add esi, edx
L9d268:
		shr edx, 1
		test al, 1h
		je short L9d270
		add esi, edx
L9d270:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9d27a
		neg esi
L9d27a:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg near ptr L9d316
		cmp ebp, 0ffff8000h
		jl near ptr L9d320
L9d29c:
		mov word ptr [edi], bp
		add edi, 4h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl short L9d32e
		cmp bl, 58h
		jg short L9d32a
L9d2b4:
		dec ecx
		jne short L9d24e
		mov byte ptr [edi], bl
		sub edi, 1eh
		test edi, 2h
		mov ebx, dword ptr [esp+10h]
		jne near ptr L9d237
		lea esi, dword ptr [edi-10h]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 20h
L9d2d6:
		cmp ebp, 20h
		jae near ptr L9d1db
		movsx eax, word ptr [ebp+esi*1+0ch]
		movsx ebx, word ptr [ebp+esi*1+0eh]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ebp, 4h
		cmp edi, dword ptr [Ld7168]
		jb short L9d2d6
L9d311:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9d316:
		mov ebp, 7fffh
		jmp near ptr L9d29c
L9d320:
		mov ebp, 0ffff8000h
		jmp near ptr L9d29c
L9d32a:
		mov bl, 58h
		jmp short L9d2b4
L9d32e:
		xor ebx, ebx
		jmp short L9d2b4
		org	2cb9h
L9d332:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9d43c
L9d33d:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9d47a
		test eax, eax
		jne short L9d38c
		push edi
		mov eax, dword ptr [ebx]
		mov edi, dword ptr [ebx+4h]
		mov word ptr [esi+28h], ax
		shr eax, 10h
		mov word ptr [esi+2ah], di
		shr edi, 10h
		mov byte ptr [esi+2ch], al
		and edi, 0ffh
		mov word ptr [esi+2eh], di
		mov eax, dword ptr [esi]
		add ebx, 8h
		sub eax, 8h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 4h
		pop edi
		jmp near ptr L9d43c
L9d38c:
		push edi
		push ecx
		sub eax, 8h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
L9d399:
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+1ch]
		mov bl, byte ptr [edi+20h]
L9d3b0:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9d3c2
		mov esi, edx
L9d3c2:
		shr edx, 1
		test al, 2h
		je short L9d3ca
		add esi, edx
L9d3ca:
		shr edx, 1
		test al, 1h
		je short L9d3d2
		add esi, edx
L9d3d2:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9d3dc
		neg esi
L9d3dc:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg near ptr L9d47f
		cmp ebp, 0ffff8000h
		jl near ptr L9d489
L9d3fe:
		mov word ptr [edi], bp
		add edi, 4h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl near ptr L9d497
		cmp bl, 58h
		jg short L9d493
L9d41a:
		dec ecx
		jne short L9d3b0
		mov byte ptr [edi], bl
		sub edi, 1eh
		test edi, 2h
		mov ebx, dword ptr [esp+10h]
		jne near ptr L9d399
		lea esi, dword ptr [edi-10h]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 20h
L9d43c:
		cmp ebp, 20h
		jae near ptr L9d33d
		movsx eax, word ptr [ebp+esi*1+0ch]
		movsx ebx, word ptr [ebp+esi*1+0eh]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		add eax, ebx
		sar eax, 7h
		add dword ptr [edi], eax
		add edi, 4h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add ebp, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9d43c
L9d47a:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9d47f:
		mov ebp, 7fffh
		jmp near ptr L9d3fe
L9d489:
		mov ebp, 0ffff8000h
		jmp near ptr L9d3fe
L9d493:
		mov bl, 58h
		jmp short L9d41a
L9d497:
		xor ebx, ebx
		jmp near ptr L9d41a
		org	2e25h
L9d49e:
		push esi
		mov esi, ebx
		mov ebp, dword ptr [ebx+8h]
		jmp near ptr L9d5ac
L9d4a9:
		mov ebx, dword ptr [esp]
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [Ld7160]
		jae near ptr L9d5f3
		test eax, eax
		jne short L9d4f8
		push edi
		mov eax, dword ptr [ebx]
		mov edi, dword ptr [ebx+4h]
		mov word ptr [esi+28h], ax
		shr eax, 10h
		mov word ptr [esi+2ah], di
		shr edi, 10h
		mov byte ptr [esi+2ch], al
		and edi, 0ffh
		mov word ptr [esi+2eh], di
		mov eax, dword ptr [esi]
		add ebx, 8h
		sub eax, 8h
		mov dword ptr [esi+4h], eax
		mov dword ptr [esp+4h], ebx
		sub ebp, 4h
		pop edi
		jmp near ptr L9d5ac
L9d4f8:
		push edi
		push ecx
		sub eax, 8h
		lea edi, dword ptr [esi+0ch]
		mov dword ptr [esi+4h], eax
		push ebp
		push edx
L9d505:
		mov eax, dword ptr [ebx]
		add ebx, 4h
		mov ecx, 8h
		mov dword ptr [esp+10h], ebx
		xor ebx, ebx
		movsx ebp, word ptr [edi+1ch]
		mov bl, byte ptr [edi+20h]
L9d51c:
		xor esi, esi
		xor edx, edx
		mov dx, word ptr [ebx*2+Ld7178]
		test al, 4h
		je short L9d52e
		mov esi, edx
L9d52e:
		shr edx, 1
		test al, 2h
		je short L9d536
		add esi, edx
L9d536:
		shr edx, 1
		test al, 1h
		je short L9d53e
		add esi, edx
L9d53e:
		shr edx, 1
		add esi, edx
		test al, 8h
		je short L9d548
		neg esi
L9d548:
		add ebp, esi
		mov esi, eax
		shr eax, 4h
		and esi, 0fh
		cmp ebp, 7fffh
		jg near ptr L9d5f8
		cmp ebp, 0ffff8000h
		jl near ptr L9d602
L9d56a:
		mov word ptr [edi], bp
		add edi, 4h
		movsx esi, byte ptr [esi+Ld722a]
		add ebx, esi
		test ebx, ebx
		jl near ptr L9d613
		cmp bl, 58h
		jg near ptr L9d60c
L9d58a:
		dec ecx
		jne short L9d51c
		mov byte ptr [edi], bl
		sub edi, 1eh
		test edi, 2h
		mov ebx, dword ptr [esp+10h]
		jne near ptr L9d505
		lea esi, dword ptr [edi-10h]
		pop edx
		pop ebp
		pop ecx
		pop edi
		sub ebp, 20h
L9d5ac:
		cmp ebp, 20h
		jae near ptr L9d4a9
		movsx eax, word ptr [ebp+esi*1+0ch]
		movsx ebx, word ptr [ebp+esi*1+0eh]
		imul eax, dword ptr [edx]
		imul ebx, dword ptr [edx+400h]
		sar eax, 7h
		sar ebx, 7h
		add eax, dword ptr [edi]
		add ebx, dword ptr [edi+4h]
		mov dword ptr [edi], eax
		mov dword ptr [edi+4h], ebx
		add edi, 8h
		add ecx, dword ptr [Ld716c]
		sbb eax, eax
		add ebp, dword ptr [eax*4+Ld7174]
		cmp edi, dword ptr [Ld7168]
		jb short L9d5ac
L9d5f3:
		mov dword ptr [esi+8h], ebp
		pop esi
		ret
L9d5f8:
		mov ebp, 7fffh
		jmp near ptr L9d56a
L9d602:
		mov ebp, 0ffff8000h
		jmp near ptr L9d56a
L9d60c:
		mov bl, 58h
		jmp near ptr L9d58a
L9d613:
		xor ebx, ebx
		jmp near ptr L9d58a
		org	2fa1h
L9d61a:
		push ebp
		mov ebp, esp
		push ebx
		push esi
		push edi
		push ds
		push es
		mov ecx, dword ptr [ebp+8h]
		mov edi, dword ptr [ecx+4h]
		xor eax, eax
		test dword ptr [edi+1ch], 2h
		je short L9d636
		or eax, 1h
L9d636:
		test dword ptr [ecx+44h], 2h
		je short L9d64e
		or eax, 8h
		test dword ptr [ecx+48h], 2h
		je short L9d64e
		or eax, 40h
L9d64e:
		test dword ptr [ecx+44h], 5h
		jne short L9d65c
		or eax, 20h
		jmp short L9d66a
L9d65c:
		test dword ptr [ecx+44h], 4h
		je short L9d66a
		or eax, 80h
L9d66a:
		test eax, 8h
		je short L9d678
		test eax, 1h
		je short L9d68a
L9d678:
		cmp dword ptr [ecx+50h], 7fh
		jne short L9d68a
		cmp dword ptr [edi+6ch], 7fh
		jne short L9d68a
		cmp dword ptr [ecx+54h], 40h
		je short L9d694
L9d68a:
		or eax, 4h
		test eax, 20h
		jne short L9d69d
L9d694:
		test dword ptr [ecx+48h], 1h
		jne short L9d6a0
L9d69d:
		or eax, 10h
L9d6a0:
		mov dword ptr [Ld7158], eax
		xor eax, eax
		mov edx, dword ptr [ecx+4ch]
		cmp edx, eax
		jg short L9d6b3
		mov edx, 1h
L9d6b3:
		mov ebx, dword ptr [edi+18h]
		shl ebx, 10h
		div ebx
		mov edx, eax
		sub edx, 10000h
		jg short L9d6c7
		neg edx
L9d6c7:
		cmp edx, dword ptr [L11fa8c]
		jbe short L9d711
		mov ebx, eax
		shr ebx, 10h
		shl eax, 10h
		mov dword ptr [Ld716c], eax
		mov eax, ebx
		inc ebx
		test dword ptr [Ld7158], 8h
		je short L9d6ef
		shl eax, 1
		shl ebx, 1
L9d6ef:
		test dword ptr [Ld7158], 20h
		jne short L9d6ff
		shl eax, 1
		shl ebx, 1
L9d6ff:
		mov dword ptr [Ld7170], ebx
		mov dword ptr [Ld7174], eax
		or dword ptr [Ld7158], 2h
L9d711:
		mov ebx, dword ptr [edi+50h]
		mov eax, dword ptr [edi+54h]
		mov dword ptr [Ld7164], eax
		add ebx, eax
		mov dword ptr [Ld7168], ebx
		mov edi, eax
		add edi, dword ptr [ebp+10h]
		mov ebx, dword ptr [ecx+2ch]
		mov esi, dword ptr [ecx+ebx*4+0ch]
		add esi, dword ptr [ecx+ebx*4+1ch]
		mov eax, esi
		add eax, dword ptr [ebp+0ch]
		mov dword ptr [Ld7160], eax
		mov eax, dword ptr [Ld7158]
		lea edx, dword ptr [ecx+58h]
		lea ebx, dword ptr [ecx+8a8h]
		mov ecx, 80000000h
		push ebp
		call dword ptr cs:[eax*4+L9a87c]
		pop ebp
		mov ecx, dword ptr [ebp+8h]
		mov ebx, dword ptr [ecx+2ch]
		sub esi, dword ptr [ecx+ebx*4+0ch]
		mov dword ptr [ecx+ebx*4+1ch], esi
		mov eax, edi
		sub eax, dword ptr [Ld7164]
		pop es
		pop ds
		pop edi
		pop esi
		pop ebx
		leave
		ret
		org	30ffh
L9d778:
		push ebp
		mov ebp, esp
		push ebx
		push esi
		push edi
		push ds
		push es
		mov ebx, dword ptr [ebp+8h]
		mov eax, dword ptr [ebx+20h]
		and eax, 0fh
		cmp dword ptr [ebx+1ch], 2h
		je short L9d795
		cmp dword ptr [ebx+1ch], 3h
		jne short L9d798
L9d795:
		or eax, 10h
L9d798:
		cmp dword ptr [ebx+1ch], 1h
		je short L9d7a4
		cmp dword ptr [ebx+1ch], 3h
		jne short L9d7a7
L9d7a4:
		or eax, 20h
L9d7a7:
		cmp dword ptr [ebx+68h], 1h
		jbe short L9d7b0
		or eax, 40h
L9d7b0:
		mov dword ptr [Ld7158], eax
		mov esi, dword ptr [ebx+54h]
		mov ecx, dword ptr [ebx+4ch]
		test dword ptr [ebx+20h], 20h
		jne short L9d7de
		mov eax, dword ptr [ebp+0ch]
		mov edi, dword ptr [ebx+eax*4+30h]
		test dword ptr [ebx+20h], 8h
		je short L9d7f7
		mov eax, dword ptr [ebx+14h]
		shr eax, 1
		lea ebx, dword ptr [eax+edi*1]
		jmp short L9d7f7
L9d7de:
		or dword ptr [Ld7158], 8h
		mov eax, dword ptr [ebx+14h]
		mov edi, dword ptr [ebx+30h]
		lea ebx, dword ptr [eax+edi*1]
		shr eax, 1
		mul dword ptr [ebp+0ch]
		add edi, eax
		add ebx, eax
L9d7f7:
		mov eax, dword ptr [Ld7158]
		call dword ptr cs:[eax*4+L9a67c]
		pop es
		pop ds
		pop edi
		pop esi
		pop ebx
		leave
		ret
		org	3192h
L9d80b:
		push ebp
		mov ebp, esp
		push ebx
		push esi
		push edi
		push ds
		push es
		cld
		push ds
		pop es
		mov ebx, dword ptr [ebp+8h]
		mov edi, dword ptr [ebx+54h]
		mov ecx, dword ptr [ebx+50h]
		mov eax, 0h
		push ecx
		and ecx, 3h
		rep stosb
		pop ecx
		shr ecx, 2h
		rep stosd
		pop es
		pop ds
		pop edi
		pop esi
		pop ebx
		leave
		ret
		or eax, 4d0a0d0ah
		; imul ebp,DWORD PTR [ebp+eiz*2+0x73],0x756f5320
		db	69h,6ch,65h,73h,20h,53h,6fh,75h
		outsb
		and byte ptr fs:[ebx+79h], dl
		; jae 0x9d8bf
		db	73h,74h
		; gs ins DWORD PTR es:[edi],dx
		db	65h,6dh
		or eax, 706f430ah
		; jns 0x9d8c6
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
		; jae 0x9d8a0
		db	73h,2ch
		and byte ptr [ecx+6eh], cl
		; arpl WORD PTR [esi],ebp
		db	63h,2eh
		; or eax,0x530a0d0a
		db	0dh,0ah,0dh,0ah
L9d87d	label	byte
		db	53h
		push esi
		push edi
		push ds
		push es
		push offset Ld723a
		push offset Ld7158
		call _AIL_vmm_lock_range
		add esp, 8h
		push offset L9d87d
		push offset L9a67c
		call _AIL_vmm_lock_range
		add esp, 8h
		pop es
		pop ds
		pop edi
		pop esi
		pop ebx
		ret
_TEXT		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Ld7158	label	byte
		db	0h,0h,0h,0h,0h,0h,0h,0h
Ld7160	label	byte
		db	0h,0h,0h,0h
Ld7164	label	byte
		db	0h,0h,0h,0h
Ld7168	label	byte
		db	0h,0h,0h,0h
Ld716c	label	byte
		db	0h,0h,0h,0h
Ld7170	label	byte
		db	0h,0h,0h,0h
Ld7174	label	byte
		db	0h,0h,0h,0h
Ld7178	label	byte
		db	7h,0h,8h,0h,9h,0h,0ah,0h,0bh,0h,0ch,0h,0dh,0h,0eh,0h
		db	10h,0h,11h,0h,13h,0h,15h,0h,17h,0h,19h,0h,1ch,0h,1fh,0h
		db	22h,0h,25h,0h,29h,0h,2dh,0h,32h,0h,37h,0h,3ch,0h,42h,0h
		db	49h,0h,50h,0h,58h,0h,61h,0h,6bh,0h,76h,0h,82h,0h,8fh,0h
		db	9dh,0h,0adh,0h,0beh,0h,0d1h,0h,0e6h,0h,0fdh,0h,17h,1h,33h,1h
		db	51h,1h,73h,1h,98h,1h,0c1h,1h,0eeh,1h,20h,2h,56h,2h,92h,2h
		db	0d4h,2h,1ch,3h,6ch,3h,0c3h,3h,24h,4h,8eh,4h,2h,5h,83h,5h
		db	10h,6h,0abh,6h,56h,7h,12h,8h,0e0h,8h,0c3h,9h,0bdh,0ah,0d0h,0bh
		db	0ffh,0ch,4ch,0eh,0bah,0fh,4ch,11h,7h,13h,0eeh,14h,6h,17h,54h,19h
		db	0dch,1bh,0a5h,1eh,0b6h,21h,15h,25h,0cah,28h,0dfh,2ch,5bh,31h,4bh,36h
		db	0b9h,3bh,0b2h,41h,44h,48h,7eh,4fh,71h,57h,2fh,60h,0ceh,69h,62h,74h
		db	0ffh,7fh
Ld722a	label	byte
		db	0ffh,0ffh,0ffh,0ffh,2h,4h,6h,8h,0ffh,0ffh,0ffh,0ffh,2h,4h,6h,8h
Ld723a	label	byte
		db	0h,0h
_DATA		ends
		end
