; mssimpl.asm: MSS 3.6B's implementation, the AIL_API_ functions, _TEXT
; at 0x8d25c (39294 bytes), CONST at 0xc3490 (1492 bytes), _DATA at
; 0xd1b8c (216 bytes), _BSS at 0x11fc40 (620 bytes) in LBA2.DOS, written
; from it for WASM.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
CONST		segment	byte public use32 'DATA'
CONST		ends
_BSS		segment	byte public use32 'BSS'
_BSS		ends
_DATA		segment	byte public use32 'DATA'
		extrn	L11fa74:byte
		extrn	L11fa78:byte
		extrn	L11fa7c:byte
		extrn	L11fa80:byte
		extrn	L11fa84:byte
		extrn	L11fa88:byte
		extrn	L11fa8c:byte
		extrn	L11fa90:byte
		extrn	L11fa94:byte
		extrn	L11fa98:byte
		extrn	L11fa9c:byte
		extrn	L11faa0:byte
		extrn	L11faa4:byte
		extrn	L11faa8:byte
		extrn	L11faac:byte
		extrn	L11fab0:byte
		extrn	L11fab4:byte
		extrn	L11fab8:byte
		extrn	L11fabc:byte
		extrn	L11fac0:byte
		extrn	L11fac4:byte
		extrn	Lcf9a4:byte
		extrn	Lcf9a8:byte
		extrn	Lcf9ac:byte
		extrn	Lcf9d8:byte
		extrn	Ld1b0c:byte
		extrn	_AIL_error:byte
_DATA		ends
DGROUP		group	_DATA, CONST, _BSS
		public	L11fc40
		public	L11fc44
		public	L11fc48
		public	L11fc4a
		public	L11fc50
		public	L11fc54
		public	L11fc58
		public	L11fc5c
		public	L11fc60
		public	L11fc64
		public	L11fc68
		public	L11fc6c
		public	L11fc70
		public	L11fc74
		public	L11fc78
		public	L11fc7c
		public	L11fc80
		public	L11fc84
		public	L11fc88
		public	L11fc8c
		public	L11fc90
		public	L11fc94
		public	L11fc98
		public	L11fe98
		public	L11fe9c
		public	L11fea0
		public	L11fea4
		public	L11fea8
		public	L8d260
		public	L8d4c0
		public	L8d4e0
		public	L8d4fd
		public	L8d504
		public	L8d50b
		public	L8d512
		public	L8d517
		public	L8dd60
		public	L8e3a0
		public	L8e440
		public	L8e550
		public	L8e560
		public	L8e613
		public	L8e635
		public	L8e657
		public	L8e679
		public	L8e9c0
		public	L8ebd0
		public	L8eea0
		public	L8efe0
		public	L8f010
		public	L8f060
		public	L8f120
		public	L8f470
		public	L8f4b0
		public	L8f610
		public	L8f630
		public	L8f658
		public	L8f683
		public	L8f691
		public	L8f6fa
		public	L8f731
		public	L8f748
		public	L8f772
		public	L8f80c
		public	L8f8a7
		public	L8f8d0
		public	L8f910
		public	L8f920
		public	L8f950
		public	L90ac0
		public	L90fb0
		public	L91680
		public	L916e0
		public	L917c0
		public	L91f80
		public	L91fc0
		public	L91fe0
		public	L920a0
		public	L922e0
		public	L92380
		public	L92440
		public	L928b0
		public	L92a80
		public	L92c40
		public	L92d90
		public	L92dd0
		public	L92e00
		public	L92ed0
		public	L93050
		public	L930a0
		public	L93100
		public	L93220
		public	L93420
		public	L936c0
		public	L93ae0
		public	L93b10
		public	L93c20
		public	L93c90
		public	L93cc0
		public	L93e80
		public	L94330
		public	L943a0
		public	L94440
		public	L944c0
		public	L94540
		public	L94560
		public	L946c0
		public	L947c0
		public	L94820
		public	L94870
		public	L94980
		public	L94ad0
		public	L94c00
		public	L94c30
		public	L94cb0
		public	L94d10
		public	L94d80
		public	L94db0
		public	L94e70
		public	L94eb0
		public	L952e0
		public	L95490
		public	L95750
		public	L95860
		public	L958a0
		public	L958e0
		public	L95950
		public	L96080
		public	L966c0
		public	L969f0
		public	L96a20
		public	L96a80
		public	L96b80
		public	Lc3490
		public	Lc34bc
		public	Lc34e4
		public	Lc34ec
		public	Lc3504
		public	Lc3528
		public	Lc3548
		public	Lc356c
		public	Lc3594
		public	Lc359c
		public	Lc35b4
		public	Lc35cc
		public	Lc35d4
		public	Lc35f4
		public	Lc360c
		public	Lc3614
		public	Lc361c
		public	Lc3628
		public	Lc3630
		public	Lc3658
		public	Lc3678
		public	Lc36a0
		public	Lc36c0
		public	Lc36c8
		public	Lc36d0
		public	Lc36d8
		public	Lc36f8
		public	Lc3720
		public	Lc3728
		public	Lc3740
		public	Lc3760
		public	Lc378c
		public	Lc37b4
		public	Lc37bc
		public	Lc37d4
		public	Lc37ec
		public	Lc37f4
		public	Lc3814
		public	Lc3828
		public	Lc3844
		public	Lc3848
		public	Lc3850
		public	Lc386c
		public	Lc38a0
		public	Lc38b8
		public	Lc38c0
		public	Lc38c8
		public	Lc38d0
		public	Lc38e4
		public	Lc3910
		public	Lc393c
		public	Lc394c
		public	Lc3958
		public	Lc3960
		public	Lc3968
		public	Lc3970
		public	Lc3984
		public	Lc39a0
		public	Lc39c0
		public	Lc39d0
		public	Lc39e0
		public	Lc39e8
		public	Lc39fc
		public	Lc3a20
		public	Lc3a3c
		public	Lc3a4c
		public	Ld1b8c
		public	Ld1b90
		public	Ld1b94
		public	Ld1b98
		public	Ld1c18
		public	Ld1c1c
		public	Ld1c20
		public	Ld1c2a
		public	Ld1c2b
		public	Ld1c2c
		public	Ld1c30
		public	Ld1c34
		public	Ld1c38
		public	Ld1c44
		public	Ld1c48
		public	Ld1c4c
		public	Ld1c50
		public	Ld1c54
		public	Ld1c58
		public	Ld1c5c
		public	Ld1c60
		public	_AIL_API_MDI_driver_type
		public	_AIL_API_XMIDI_master_volume
		public	_AIL_API_active_sample_count
		public	_AIL_API_active_sequence_count
		public	_AIL_API_allocate_file_sample
		public	_AIL_API_allocate_sample_handle
		public	_AIL_API_allocate_sequence_handle
		public	_AIL_API_branch_index
		public	_AIL_API_channel_notes
		public	_AIL_API_close_stream
		public	_AIL_API_controller_value
		public	_AIL_API_create_wave_synthesizer
		public	_AIL_API_destroy_wave_synthesizer
		public	_AIL_API_digital_configuration
		public	_AIL_API_digital_master_volume
		public	_AIL_API_end_sample
		public	_AIL_API_end_sequence
		public	_AIL_API_init_sample
		public	_AIL_API_init_sequence
		public	_AIL_API_install_DIG_INI
		public	_AIL_API_install_DIG_driver_file
		public	_AIL_API_install_DIG_driver_image
		public	_AIL_API_install_MDI_INI
		public	_AIL_API_install_MDI_driver_file
		public	_AIL_API_install_MDI_driver_image
		public	_AIL_API_install_timbre
		public	_AIL_API_load_sample_buffer
		public	_AIL_API_lock_channel
		public	_AIL_API_map_sequence_channel
		public	_AIL_API_open_stream
		public	_AIL_API_pause_stream
		public	_AIL_API_protect_timbre
		public	_AIL_API_quick_copy
		public	_AIL_API_quick_halt
		public	_AIL_API_quick_load
		public	_AIL_API_quick_load_and_play
		public	_AIL_API_quick_play
		public	_AIL_API_quick_set_speed
		public	_AIL_API_quick_set_volume
		public	_AIL_API_quick_shutdown
		public	_AIL_API_quick_status
		public	_AIL_API_quick_unload
		public	_AIL_API_redbook_close
		public	_AIL_API_redbook_eject
		public	_AIL_API_redbook_id
		public	_AIL_API_redbook_open
		public	_AIL_API_redbook_open_drive
		public	_AIL_API_redbook_pause
		public	_AIL_API_redbook_play
		public	_AIL_API_redbook_position
		public	_AIL_API_redbook_resume
		public	_AIL_API_redbook_retract
		public	_AIL_API_redbook_set_volume
		public	_AIL_API_redbook_status
		public	_AIL_API_redbook_stop
		public	_AIL_API_redbook_track
		public	_AIL_API_redbook_track_info
		public	_AIL_API_redbook_tracks
		public	_AIL_API_redbook_volume
		public	_AIL_API_register_EOB_callback
		public	_AIL_API_register_EOF_callback
		public	_AIL_API_register_EOS_callback
		public	_AIL_API_register_ICA_array
		public	_AIL_API_register_SOB_callback
		public	_AIL_API_register_beat_callback
		public	_AIL_API_register_event_callback
		public	_AIL_API_register_prefix_callback
		public	_AIL_API_register_sequence_callback
		public	_AIL_API_register_stream_callback
		public	_AIL_API_register_timbre_callback
		public	_AIL_API_register_trigger_callback
		public	_AIL_API_release_channel
		public	_AIL_API_release_sample_handle
		public	_AIL_API_release_sequence_handle
		public	_AIL_API_resume_sample
		public	_AIL_API_resume_sequence
		public	_AIL_API_sample_buffer_info
		public	_AIL_API_sample_buffer_ready
		public	_AIL_API_sample_loop_count
		public	_AIL_API_sample_pan
		public	_AIL_API_sample_playback_rate
		public	_AIL_API_sample_position
		public	_AIL_API_sample_status
		public	_AIL_API_sample_user_data
		public	_AIL_API_sample_volume
		public	_AIL_API_send_channel_voice_message
		public	_AIL_API_send_sysex_message
		public	_AIL_API_sequence_loop_count
		public	_AIL_API_sequence_position
		public	_AIL_API_sequence_status
		public	_AIL_API_sequence_tempo
		public	_AIL_API_sequence_user_data
		public	_AIL_API_sequence_volume
		public	_AIL_API_service_stream
		public	_AIL_API_set_GTL_filename_prefix
		public	_AIL_API_set_XMIDI_master_volume
		public	_AIL_API_set_digital_master_volume
		public	_AIL_API_set_sample_address
		public	_AIL_API_set_sample_adpcm_block_size
		public	_AIL_API_set_sample_file
		public	_AIL_API_set_sample_loop_block
		public	_AIL_API_set_sample_loop_count
		public	_AIL_API_set_sample_pan
		public	_AIL_API_set_sample_playback_rate
		public	_AIL_API_set_sample_position
		public	_AIL_API_set_sample_type
		public	_AIL_API_set_sample_user_data
		public	_AIL_API_set_sample_volume
		public	_AIL_API_set_sequence_loop_count
		public	_AIL_API_set_sequence_tempo
		public	_AIL_API_set_sequence_user_data
		public	_AIL_API_set_sequence_volume
		public	_AIL_API_set_stream_loop_count
		public	_AIL_API_set_stream_pan
		public	_AIL_API_set_stream_playback_rate
		public	_AIL_API_set_stream_position
		public	_AIL_API_set_stream_user_data
		public	_AIL_API_set_stream_volume
		public	_AIL_API_start_sample
		public	_AIL_API_start_sequence
		public	_AIL_API_start_stream
		public	_AIL_API_stop_sample
		public	_AIL_API_stop_sequence
		public	_AIL_API_stream_info
		public	_AIL_API_stream_loop_count
		public	_AIL_API_stream_pan
		public	_AIL_API_stream_playback_rate
		public	_AIL_API_stream_position
		public	_AIL_API_stream_status
		public	_AIL_API_stream_user_data
		public	_AIL_API_stream_volume
		public	_AIL_API_timbre_status
		public	_AIL_API_true_sequence_channel
		public	_AIL_API_uninstall_DIG_driver
		public	_AIL_API_uninstall_MDI_driver
		public	_AIL_API_unprotect_timbre
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	L6fff0:near
		extrn	L702e0:near
		extrn	L70320:near
		extrn	L703b0:near
		extrn	L703e0:near
		extrn	L71db0:near
		extrn	L79210:near
		extrn	L79400:near
		extrn	L79410:near
		extrn	L79760:near
		extrn	L79770:near
		extrn	L8ccdb:near
		extrn	L8cd51:near
		extrn	L8cdd5:near
		extrn	L8cdf9:near
		extrn	L8ce05:near
		extrn	L9d61a:near
		extrn	L9d778:near
		extrn	L9d80b:near
		extrn	L9d87d:near
		extrn	_AIL_API_read_INI:near
		extrn	_AIL_allocate_sample_handle:near
		extrn	_AIL_allocate_sequence_handle:near
		extrn	_AIL_branch_index:near
		extrn	_AIL_call_driver:near
		extrn	_AIL_close_stream:near
		extrn	_AIL_delay:near
		extrn	_AIL_end_sample:near
		extrn	_AIL_end_sequence:near
		extrn	_AIL_get_IO_environment:near
		extrn	_AIL_init_sample:near
		extrn	_AIL_init_sequence:near
		extrn	_AIL_install_DIG_INI:near
		extrn	_AIL_install_DIG_driver_file:near
		extrn	_AIL_install_MDI_INI:near
		extrn	_AIL_install_MDI_driver_file:near
		extrn	_AIL_install_driver:near
		extrn	_AIL_load_sample_buffer:near
		extrn	_AIL_lock_channel:near
		extrn	_AIL_map_sequence_channel:near
		extrn	_AIL_minimum_sample_buffer_size:near
		extrn	_AIL_quick_halt:near
		extrn	_AIL_quick_load:near
		extrn	_AIL_quick_play:near
		extrn	_AIL_quick_status:near
		extrn	_AIL_redbook_play:near
		extrn	_AIL_redbook_position:near
		extrn	_AIL_redbook_status:near
		extrn	_AIL_redbook_track_info:near
		extrn	_AIL_redbook_tracks:near
		extrn	_AIL_redbook_volume:near
		extrn	_AIL_register_EOB_callback:near
		extrn	_AIL_register_EOS_callback:near
		extrn	_AIL_register_event_callback:near
		extrn	_AIL_register_sequence_callback:near
		extrn	_AIL_register_timbre_callback:near
		extrn	_AIL_register_timer:near
		extrn	_AIL_release_channel:near
		extrn	_AIL_release_sample_handle:near
		extrn	_AIL_release_sequence_handle:near
		extrn	_AIL_release_timer_handle:near
		extrn	_AIL_restore_USE16_ISR:near
		extrn	_AIL_resume_sample:near
		extrn	_AIL_sample_buffer_info:near
		extrn	_AIL_sample_buffer_ready:near
		extrn	_AIL_sample_loop_count:near
		extrn	_AIL_sample_pan:near
		extrn	_AIL_sample_playback_rate:near
		extrn	_AIL_sample_position:near
		extrn	_AIL_sample_status:near
		extrn	_AIL_sample_user_data:near
		extrn	_AIL_sample_volume:near
		extrn	_AIL_sequence_position:near
		extrn	_AIL_sequence_status:near
		extrn	_AIL_sequence_user_data:near
		extrn	_AIL_set_preference:near
		extrn	_AIL_set_sample_address:near
		extrn	_AIL_set_sample_adpcm_block_size:near
		extrn	_AIL_set_sample_file:near
		extrn	_AIL_set_sample_loop_count:near
		extrn	_AIL_set_sample_pan:near
		extrn	_AIL_set_sample_playback_rate:near
		extrn	_AIL_set_sample_position:near
		extrn	_AIL_set_sample_type:near
		extrn	_AIL_set_sample_user_data:near
		extrn	_AIL_set_sample_volume:near
		extrn	_AIL_set_sequence_loop_count:near
		extrn	_AIL_set_sequence_tempo:near
		extrn	_AIL_set_sequence_user_data:near
		extrn	_AIL_set_sequence_volume:near
		extrn	_AIL_set_stream_position:near
		extrn	_AIL_set_timer_frequency:near
		extrn	_AIL_set_timer_user:near
		extrn	_AIL_shutdown:near
		extrn	_AIL_start_sample:near
		extrn	_AIL_start_sequence:near
		extrn	_AIL_start_stream:near
		extrn	_AIL_start_timer:near
		extrn	_AIL_stop_sample:near
		extrn	_AIL_stop_sequence:near
		extrn	_AIL_stream_status:near
		extrn	_AIL_uninstall_driver:near
		extrn	_AIL_vmm_lock:near
		extrn	_AIL_vmm_lock_range:near
		extrn	_AIL_vmm_unlock:near
		extrn	_AIL_vmm_unlock_range:near
		org	1144h
L8e3a0:
		push ebx
		push esi
		push edi
		push ebp
		mov ebx, dword ptr [esp+14h]
		mov edx, dword ptr [ebx+58h]
		test edx, edx
		je short L8e3f6
		je short L8e3cd
		push 0h
		push 0h
		push 402h
		mov esi, dword ptr [ebx+4h]
		push esi
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [ebx+58h], 0h
L8e3cd:
		push ebx
		call L9d80b
		add esp, 4h
		push 0h
		push ebx
		call L9d778
		add esp, 8h
		push 1h
		push ebx
		call L9d778
		add esp, 8h
		push 0ah
		call _AIL_delay
		add esp, 4h
L8e3f6:
		mov edi, dword ptr [ebx+10h]
		push edi
		call _AIL_release_timer_handle
		add esp, 4h
		mov ebp, dword ptr [ebx+28h]
		push ebp
		mov eax, dword ptr [ebx+24h]
		push eax
		mov edx, dword ptr [ebx+2ch]
		push edx
		call L702e0
		add esp, 0ch
		mov ecx, dword ptr [ebx+60h]
		push ecx
		call L703b0
		add esp, 4h
		mov esi, dword ptr [ebx+54h]
		push esi
		call L703b0
		add esp, 4h
		push ebx
		call L703b0
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9e4h
_AIL_API_install_DIG_driver_image:
		push ebx
		push esi
		mov edx, dword ptr [esp+10h]
		push edx
		mov ebx, dword ptr [esp+10h]
		push ebx
		call _AIL_install_driver
		mov ebx, eax
		add esp, 8h
		test eax, eax
		je short L8dc79
		mov ecx, dword ptr [esp+14h]
		push ecx
		push eax
		call L8dd60
		add esp, 8h
		mov esi, eax
		test eax, eax
		jne short L8dc77
		push ebx
		call _AIL_uninstall_driver
		add esp, 4h
L8dc77:
		mov eax, esi
L8dc79:
		pop esi
		pop ebx
		ret
		org	914h
_AIL_API_active_sample_count:
		push ebx
		push esi
		mov ecx, dword ptr [esp+0ch]
		mov edx, dword ptr [ecx+64h]
		xor ebx, ebx
		xor eax, eax
		test edx, edx
		jle short L8db99
		mov edx, dword ptr [ecx+60h]
L8db84:
		cmp dword ptr [edx+8h], 4h
		jne short L8db8b
		inc ebx
L8db8b:
		inc eax
		mov esi, dword ptr [ecx+64h]
		add edx, 8d8h
		cmp eax, esi
		jl short L8db84
L8db99:
		mov eax, ebx
		pop esi
		pop ebx
		ret
		org	944h
_AIL_API_uninstall_DIG_driver:
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [eax+4h]
		push edx
		call _AIL_uninstall_driver
		add esp, 4h
		ret
		org	884h
_AIL_API_release_sample_handle:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8daef
		mov dword ptr [eax+8h], 1h
L8daef:
		ret
		org	2a8h
L8d504:
		mov ebx, 2h
		jmp short L8d517
		org	2afh
L8d50b:
		mov ebx, 4h
		jmp short L8d517
		org	334h
_AIL_API_digital_master_volume:
		mov eax, dword ptr [esp+4h]
		mov eax, dword ptr [eax+6ch]
		ret
		org	344h
_AIL_API_set_digital_master_volume:
		push ebx
		push esi
		push edi
		mov edi, dword ptr [esp+10h]
		mov eax, dword ptr [esp+14h]
		mov edx, dword ptr [edi+64h]
		xor ebx, ebx
		mov dword ptr [edi+6ch], eax
		test edx, edx
		jle short L8d5db
		xor esi, esi
L8d5b9:
		mov eax, dword ptr [edi+60h]
		add eax, esi
		cmp dword ptr [eax+8h], 1h
		je short L8d5cd
		push eax
		call L8ebd0
		add esp, 4h
L8d5cd:
		inc ebx
		mov ecx, dword ptr [edi+64h]
		add esi, 8d8h
		cmp ebx, ecx
		jl short L8d5b9
L8d5db:
		pop edi
		pop esi
		pop ebx
		ret
		org	0c4h
_AIL_API_sample_buffer_info:
		push ebx
		mov eax, dword ptr [esp+8h]
		mov ebx, dword ptr [esp+0ch]
		mov ecx, dword ptr [esp+14h]
		test ebx, ebx
		je short L8d336
		mov edx, dword ptr [eax+1ch]
		mov dword ptr [ebx], edx
L8d336:
		test ecx, ecx
		je short L8d33f
		mov edx, dword ptr [eax+20h]
		mov dword ptr [ecx], edx
L8d33f:
		cmp dword ptr [esp+10h], 0h
		je short L8d34f
		mov ebx, dword ptr [esp+10h]
		mov edx, dword ptr [eax+14h]
		mov dword ptr [ebx], edx
L8d34f:
		mov ebx, dword ptr [esp+18h]
		test ebx, ebx
		je short L8d35c
		mov edx, dword ptr [eax+18h]
		mov dword ptr [ebx], edx
L8d35c:
		mov eax, dword ptr [eax+34h]
		pop ebx
		ret
		org	384h
_AIL_API_sample_user_data:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		jne short L8d5eb
		xor eax, eax
		ret
L8d5eb:
		mov eax, dword ptr [esp+8h]
		mov eax, dword ptr [edx+eax*4+868h]
		ret
		org	114h
_AIL_API_digital_configuration:
		push esi
		push edi
		mov eax, dword ptr [esp+0ch]
		mov edx, dword ptr [esp+10h]
		mov edi, dword ptr [esp+18h]
		test edx, edx
		je short L8d387
		mov esi, dword ptr [eax+18h]
		mov dword ptr [edx], esi
L8d387:
		mov edx, dword ptr [esp+14h]
		test edx, edx
		je short L8d394
		mov esi, dword ptr [eax+1ch]
		mov dword ptr [edx], esi
L8d394:
		test edi, edi
		je short L8d3b0
		mov esi, dword ptr [eax+4h]
		mov esi, dword ptr [esi+10h]
		add esi, 0bah
		mov edx, edi
L8d3a6:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8d3a6
L8d3b0:
		pop edi
		pop esi
		ret
		org	3a4h
_AIL_API_set_sample_user_data:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		je short L8d61b
		mov eax, dword ptr [esp+8h]
		shl eax, 2h
		add eax, edx
		mov edx, dword ptr [esp+0ch]
		mov dword ptr [eax+868h], edx
L8d61b:
		ret
		org	164h
_AIL_API_sample_buffer_ready:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		jne short L8d3d0
		mov eax, 0ffffffffh
		pop ebx
		ret
L8d3d0:
		mov edx, dword ptr [eax+30h]
		cmp edx, 0fffffffeh
		jb short L8d400
		jbe short L8d3e1
		cmp edx, 0ffffffffh
		je short L8d3f3
		jmp short L8d400
L8d3e1:
		mov dword ptr [eax+28h], 0h
		mov dword ptr [eax+30h], 0ffffffffh
		xor eax, eax
		pop ebx
		ret
L8d3f3:
		mov edx, dword ptr [eax+2ch]
		mov dword ptr [eax+30h], edx
		mov eax, 1h
		pop ebx
		ret
L8d400:
		mov edx, dword ptr [eax+30h]
		mov ebx, dword ptr [eax+2ch]
		cmp edx, ebx
		jne short L8d411
		mov eax, 0ffffffffh
		pop ebx
		ret
L8d411:
		mov dword ptr [eax+30h], ebx
		mov eax, ebx
		xor al, 1h
		pop ebx
		ret
		org	3c4h
_AIL_API_register_EOS_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8d63b
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+864h]
		mov dword ptr [eax+864h], ebx
		mov eax, edx
L8d63b:
		pop ebx
		ret
		org	1c4h
_AIL_API_load_sample_buffer:
		push ebx
		push esi
		sub esp, 0ch
		mov eax, dword ptr [esp+18h]
		mov ecx, dword ptr [esp+24h]
		test eax, eax
		je near ptr L8d4ba
		test ecx, ecx
		sete bl
		mov edx, ebx
		mov ebx, dword ptr [esp+1ch]
		and edx, 0ffh
		mov dword ptr [eax+ebx*4+1ch], 0h
		mov dword ptr [eax+ebx*4+24h], edx
		mov dword ptr [eax+ebx*4+14h], ecx
		mov edx, dword ptr [esp+20h]
		mov dword ptr [eax+ebx*4+0ch], edx
		mov dword ptr [eax+34h], 0h
		test ecx, ecx
		je short L8d4ba
		cmp dword ptr [eax+8h], 4h
		je short L8d4ba
		mov dword ptr [eax+8h], 4h
		mov ebx, dword ptr [eax+4h]
		mov dword ptr [eax+858h], 2h
		mov ecx, dword ptr [ebx+58h]
		test ecx, ecx
		jne short L8d4ba
		mov ax, word ptr [ebx+1ch]
		mov word ptr [esp+6h], ax
		mov ax, word ptr [ebx+18h]
		push ecx
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 401h
		mov esi, dword ptr [ebx+4h]
		push esi
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [ebx+58h], 1h
L8d4ba:
		add esp, 0ch
		pop esi
		pop ebx
		ret
		org	3e4h
_AIL_API_register_EOB_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8d65b
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+860h]
		mov dword ptr [eax+860h], ebx
		mov eax, edx
L8d65b:
		pop ebx
		ret
		org	404h
_AIL_API_register_SOB_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8d67b
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+85ch]
		mov dword ptr [eax+85ch], ebx
		mov eax, edx
L8d67b:
		pop ebx
		ret
		org	424h
_AIL_API_end_sample:
		push ebx
		push esi
		mov esi, dword ptr [esp+0ch]
		test esi, esi
		je short L8d6c6
		mov edx, dword ptr [esi+8h]
		cmp edx, 1h
		je short L8d6c6
		cmp edx, 2h
		je short L8d6c6
		mov dword ptr [esi+8h], 2h
		mov ecx, dword ptr [esi+860h]
		mov dword ptr [esi+34h], 1h
		test ecx, ecx
		je short L8d6b6
		push esi
		call dword ptr [esi+860h]
L8d6b6:
		cmp dword ptr [esi+864h], 0h
		je short L8d6c6
		push esi
		call dword ptr [esi+864h]
L8d6c6:
		pop esi
		pop ebx
		ret
		org	474h
_AIL_API_resume_sample:
		push ebx
		push esi
		sub esp, 0ch
		mov ebx, dword ptr [esp+18h]
		test ebx, ebx
		je short L8d724
		cmp dword ptr [ebx+8h], 8h
		jne short L8d724
		mov dword ptr [ebx+8h], 4h
		mov ebx, dword ptr [ebx+4h]
		mov ecx, dword ptr [ebx+58h]
		test ecx, ecx
		jne short L8d724
		mov ax, word ptr [ebx+1ch]
		mov word ptr [esp+6h], ax
		mov ax, word ptr [ebx+18h]
		push ecx
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 401h
		mov esi, dword ptr [ebx+4h]
		push esi
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [ebx+58h], 1h
L8d724:
		add esp, 0ch
		pop esi
		pop ebx
		ret
		org	4d4h
_AIL_API_stop_sample:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8d745
		cmp dword ptr [eax+8h], 4h
		jne short L8d745
		mov dword ptr [eax+8h], 8h
L8d745:
		ret
		org	4f4h
_AIL_API_start_sample:
		push ebx
		push edi
		push ebp
		sub esp, 0ch
		mov eax, dword ptr [esp+1ch]
		test eax, eax
		je short L8d7ca
		cmp dword ptr [eax+8h], 1h
		je short L8d7ca
		mov ebx, dword ptr [eax+2ch]
		shl ebx, 2h
		add ebx, eax
		cmp dword ptr [ebx+14h], 0h
		je short L8d7ca
		cmp dword ptr [ebx+0ch], 0h
		je short L8d7ca
		mov dword ptr [ebx+1ch], 0h
		mov dword ptr [eax+858h], 1h
		mov ebx, dword ptr [eax+4h]
		mov dword ptr [eax+8h], 4h
		mov edi, dword ptr [ebx+58h]
		test edi, edi
		jne short L8d7ca
		mov ax, word ptr [ebx+1ch]
		mov word ptr [esp+6h], ax
		mov ax, word ptr [ebx+18h]
		push edi
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 401h
		mov ebp, dword ptr [ebx+4h]
		push ebp
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [ebx+58h], 1h
L8d7ca:
		add esp, 0ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	584h
_AIL_API_set_sample_loop_block:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8d7f6
		mov edx, dword ptr [esp+8h]
		mov dword ptr [eax+3ch], edx
		mov edx, dword ptr [esp+0ch]
		mov dword ptr [eax+40h], edx
L8d7f6:
		ret
		org	5a4h
_AIL_API_set_sample_loop_count:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8d80f
		mov edx, dword ptr [esp+8h]
		mov dword ptr [eax+38h], edx
L8d80f:
		ret
		org	5b4h
_AIL_API_sample_loop_count:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L8d81e
		mov eax, 0ffffffffh
		ret
L8d81e:
		mov eax, dword ptr [eax+38h]
		ret
		org	5d4h
_AIL_API_set_sample_position:
		push ebx
		mov ebx, dword ptr [esp+8h]
		mov ecx, dword ptr [esp+0ch]
		test ebx, ebx
		je short L8d88d
		test byte ptr [ebx+44h], 4h
		je short L8d886
		mov eax, dword ptr [ebx+8a8h]
		mov edx, eax
		sar edx, 1fh
		; sub eax,edx
		db	2bh,0c2h
		sar eax, 1
		add eax, ecx
		xor edx, edx
		div dword ptr [ebx+8a8h]
		mov dword ptr [ebx+8ach], 0h
		mov dl, byte ptr [ebx+44h]
		mov ecx, eax
		test dl, 2h
		je short L8d87c
		mov dword ptr [ebx+8b0h], 20h
		jmp short L8d886
L8d87c:
		mov dword ptr [ebx+8b0h], 10h
L8d886:
		mov eax, dword ptr [ebx+2ch]
		mov dword ptr [ebx+eax*4+1ch], ecx
L8d88d:
		pop ebx
		ret
		org	634h
_AIL_API_sample_position:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		jne short L8d89b
		xor eax, eax
		ret
L8d89b:
		mov eax, dword ptr [edx+2ch]
		mov eax, dword ptr [edx+eax*4+1ch]
		ret
		org	654h
_AIL_API_set_sample_pan:
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [esp+8h]
		test eax, eax
		je short L8d8cd
		cmp edx, dword ptr [eax+54h]
		je short L8d8cd
		push eax
		mov dword ptr [eax+54h], edx
		call L8ebd0
		add esp, 4h
L8d8cd:
		ret
		org	674h
_AIL_API_sample_pan:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L8d8d9
		ret
L8d8d9:
		mov eax, dword ptr [eax+54h]
		ret
		org	684h
_AIL_API_set_sample_volume:
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [esp+8h]
		test eax, eax
		je short L8d8fd
		cmp edx, dword ptr [eax+50h]
		je short L8d8fd
		push eax
		mov dword ptr [eax+50h], edx
		call L8ebd0
		add esp, 4h
L8d8fd:
		ret
		org	6a4h
_AIL_API_sample_volume:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L8d909
		ret
L8d909:
		mov eax, dword ptr [eax+50h]
		ret
		org	6b4h
_AIL_API_set_sample_playback_rate:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8d91f
		mov edx, dword ptr [esp+8h]
		mov dword ptr [eax+4ch], edx
L8d91f:
		ret
		org	6c4h
_AIL_API_sample_playback_rate:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L8d929
		ret
L8d929:
		mov eax, dword ptr [eax+4ch]
		ret
		org	6d4h
_AIL_API_set_sample_type:
		push ebx
		mov eax, dword ptr [esp+8h]
		mov edx, dword ptr [esp+0ch]
		test eax, eax
		je short L8d97e
		cmp edx, dword ptr [eax+44h]
		jne short L8d94b
		mov ebx, dword ptr [esp+10h]
		cmp ebx, dword ptr [eax+48h]
		je short L8d97e
L8d94b:
		mov ebx, dword ptr [esp+10h]
		mov dword ptr [eax+44h], edx
		mov dword ptr [eax+48h], ebx
		test dl, 4h
		je short L8d975
		test dl, 2h
		je short L8d96b
		mov dword ptr [eax+8b0h], 20h
		jmp short L8d975
L8d96b:
		mov dword ptr [eax+8b0h], 10h
L8d975:
		push eax
		call L8ebd0
		add esp, 4h
L8d97e:
		pop ebx
		ret
		org	724h
_AIL_API_set_sample_address:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8d9a4
		mov dword ptr [eax+10h], 0h
		mov edx, dword ptr [esp+8h]
		mov dword ptr [eax+18h], 0h
		mov dword ptr [eax+0ch], edx
		mov edx, dword ptr [esp+0ch]
		mov dword ptr [eax+14h], edx
L8d9a4:
		ret
		org	754h
_AIL_API_set_sample_adpcm_block_size:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8d9c2
		mov edx, dword ptr [esp+8h]
		mov dword ptr [eax+8a8h], edx
L8d9c2:
		ret
		org	774h
_AIL_API_sample_status:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L8d9d9
		ret
L8d9d9:
		mov eax, dword ptr [eax+8h]
		ret
		org	1974h
L8ebd0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 1ch
		mov ecx, dword ptr [esp+30h]
		mov edx, dword ptr [ecx+50h]
		cmp edx, 7fh
		jle short L8ebec
		mov dword ptr [ecx+50h], 7fh
		jmp short L8ebf7
L8ebec:
		test edx, edx
		jge short L8ebf7
		mov dword ptr [ecx+50h], 0h
L8ebf7:
		mov esi, dword ptr [ecx+54h]
		cmp esi, 7fh
		jle short L8ec08
		mov dword ptr [ecx+54h], 7fh
		jmp short L8ec13
L8ec08:
		test esi, esi
		jge short L8ec13
		mov dword ptr [ecx+54h], 0h
L8ec13:
		mov eax, dword ptr [ecx+50h]
		mov dword ptr [esp+18h], eax
		mov eax, dword ptr [ecx+4h]
		mov edx, dword ptr [esp+18h]
		imul edx, dword ptr [eax+6ch]
		mov ebx, 7fh
		mov eax, edx
		sar edx, 1fh
		idiv ebx
		mov edi, dword ptr [ecx+54h]
		mov dword ptr [esp+18h], eax
		test eax, eax
		jge short L8ec42
		xor edx, edx
		mov dword ptr [esp+18h], edx
L8ec42:
		cmp dword ptr [esp+18h], 7fh
		jle short L8ec51
		mov dword ptr [esp+18h], 7fh
L8ec51:
		test byte ptr [ecx+44h], 5h
		je short L8eca0
		mov eax, 7fh
		sub eax, edi
		xor edx, edx
		mov dl, byte ptr [eax+Ld1b0c]
		imul edx, dword ptr [esp+18h]
		mov ebx, 7fh
		mov eax, edx
		sar edx, 1fh
		idiv ebx
		xor edx, edx
		mov dword ptr [ecx+58h], eax
		mov ebx, dword ptr [esp+18h]
		mov dl, byte ptr [edi+Ld1b0c]
		imul edx, ebx
		mov ebx, 7fh
		mov eax, edx
		sar edx, 1fh
		idiv ebx
		mov dword ptr [ecx+458h], eax
		jmp near ptr L8ee95
L8eca0:
		mov ebp, dword ptr [esp+18h]
		test ebp, ebp
		je short L8ecaf
		lea eax, dword ptr [ebp+1h]
		mov dword ptr [esp+18h], eax
L8ecaf:
		mov eax, dword ptr [ecx+4h]
		test byte ptr [eax+1ch], 2h
		jne short L8ecc2
		test byte ptr [ecx+44h], 2h
		je near ptr L8edfa
L8ecc2:
		mov ebx, 7fh
		lea eax, dword ptr [ecx+58h]
		sub ebx, edi
		lea edx, dword ptr [ecx+458h]
		mov bl, byte ptr [ebx+Ld1b0c]
		movzx esi, byte ptr [edi+Ld1b0c]
		mov edi, dword ptr [esp+18h]
		shl edi, 8h
		and ebx, 0ffh
		mov dword ptr [esp+8h], edi
		test byte ptr [ecx+48h], 1h
		je near ptr L8ed9d
		mov ecx, dword ptr [esp+8h]
		mov ebp, dword ptr [esp+18h]
		xor edi, edi
		mov dword ptr [esp+0ch], ecx
		imul ecx, ebp, 0h
L8ed0b:
		mov ebp, ecx
		sar ebp, 7h
		mov dword ptr [esp], ebp
		imul ebp, ebx
		sar ebp, 7h
		mov dword ptr [eax], ebp
		mov ebp, dword ptr [esp]
		imul ebp, esi
		add edx, 4h
		sar ebp, 7h
		add eax, 4h
		mov dword ptr [edx-4h], ebp
		mov ebp, dword ptr [esp+0ch]
		add edi, 100h
		add ecx, ebp
		cmp edi, 8000h
		jl short L8ed0b
		mov ecx, dword ptr [esp+18h]
		shl ecx, 8h
		mov dword ptr [esp+14h], ecx
		mov ecx, dword ptr [esp+18h]
		mov dword ptr [esp+4h], ecx
		mov ebp, dword ptr [esp+4h]
		shl ecx, 11h
		sub ecx, ebp
		mov edi, 0ffff8000h
		shl ecx, 0fh
L8ed65:
		mov ebp, ecx
		sar ebp, 7h
		mov dword ptr [esp], ebp
		imul ebp, ebx
		sar ebp, 7h
		mov dword ptr [eax], ebp
		mov ebp, dword ptr [esp]
		imul ebp, esi
		add edx, 4h
		sar ebp, 7h
		add eax, 4h
		mov dword ptr [edx-4h], ebp
		mov ebp, dword ptr [esp+14h]
		add edi, 100h
		add ecx, ebp
		test edi, edi
		jge near ptr L8ee95
		jmp short L8ed65
L8ed9d:
		mov ecx, dword ptr [esp+8h]
		mov dword ptr [esp+10h], ecx
		mov ecx, dword ptr [esp+18h]
		mov dword ptr [esp+4h], ecx
		mov ebp, dword ptr [esp+4h]
		shl ecx, 11h
		sub ecx, ebp
		mov edi, 0ffff8000h
		shl ecx, 0fh
L8edbe:
		mov ebp, ecx
		sar ebp, 7h
		mov dword ptr [esp], ebp
		imul ebp, ebx
		sar ebp, 7h
		mov dword ptr [eax], ebp
		mov ebp, dword ptr [esp]
		imul ebp, esi
		add edx, 4h
		sar ebp, 7h
		add eax, 4h
		mov dword ptr [edx-4h], ebp
		mov ebp, dword ptr [esp+10h]
		add edi, 100h
		add ecx, ebp
		cmp edi, 8000h
		jge near ptr L8ee95
		jmp short L8edbe
L8edfa:
		mov edx, dword ptr [esp+18h]
		lea eax, dword ptr [ecx+58h]
		mov bl, byte ptr [ecx+48h]
		shl edx, 8h
		test bl, 1h
		je short L8ee65
		mov ebx, dword ptr [esp+18h]
		mov edi, edx
		xor ecx, ecx
		imul edx, ebx, 0h
L8ee17:
		mov ebx, edx
		add eax, 4h
		add ecx, 100h
		sar ebx, 7h
		add edx, edi
		mov dword ptr [eax-4h], ebx
		cmp ecx, 8000h
		jl short L8ee17
		mov ecx, dword ptr [esp+18h]
		mov edx, ecx
		mov ebx, 0ffff8000h
		shl edx, 11h
		mov esi, dword ptr [esp+18h]
		sub edx, ecx
		shl esi, 8h
		shl edx, 0fh
L8ee4c:
		mov ecx, edx
		add eax, 4h
		add ebx, 100h
		sar ecx, 7h
		add edx, esi
		mov dword ptr [eax-4h], ecx
		test ebx, ebx
		jge short L8ee95
		jmp short L8ee4c
L8ee65:
		mov ebx, dword ptr [esp+18h]
		mov edi, edx
		mov edx, ebx
		shl edx, 11h
		sub edx, ebx
		mov ecx, 0ffff8000h
		shl edx, 0fh
L8ee7a:
		mov ebx, edx
		add eax, 4h
		add ecx, 100h
		sar ebx, 7h
		add edx, edi
		mov dword ptr [eax-4h], ebx
		cmp ecx, 8000h
		jl short L8ee7a
L8ee95:
		add esp, 1ch
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1c44h
L8eea0:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov esi, eax
		mov ebx, dword ptr [eax+8h]
		xor ebp, ebp
		xor edi, edi
		mov dword ptr [esp], ebp
		cmp ebx, 4h
		jne near ptr L8efd4
		xor ebx, ebx
L8eec0:
		mov eax, dword ptr [esi+4h]
		cmp ebx, dword ptr [eax+50h]
		jge near ptr L8ef85
		mov eax, dword ptr [esi+2ch]
		shl eax, 2h
		add eax, esi
		mov edx, dword ptr [eax+14h]
		sub edx, dword ptr [eax+1ch]
		cmp dword ptr [esi+38h], 1h
		je short L8eef2
		mov ecx, dword ptr [esi+40h]
		cmp ecx, 0ffffffffh
		je short L8eef2
		cmp ecx, dword ptr [eax+14h]
		jae short L8eef2
		mov edx, ecx
		sub edx, dword ptr [eax+1ch]
L8eef2:
		test edx, edx
		jg near ptr L8ef94
		cmp dword ptr [esi+860h], 0h
		je short L8ef04
		inc edi
L8ef04:
		cmp dword ptr [esi+38h], 1h
		je short L8ef26
		mov eax, dword ptr [esi+3ch]
		push eax
		push esi
		call _AIL_API_set_sample_position
		mov edx, dword ptr [esi+38h]
		add esp, 8h
		test edx, edx
		je short L8eec0
		lea ecx, dword ptr [edx-1h]
		mov dword ptr [esi+38h], ecx
		jmp short L8eec0
L8ef26:
		cmp dword ptr [esi+858h], 2h
		jne short L8ef6a
		mov edx, dword ptr [esi+2ch]
		xor dl, 1h
		lea eax, dword ptr [edx*4+0h]
		add eax, esi
		cmp dword ptr [eax+24h], 0h
		jne short L8ef6a
		cmp dword ptr [eax+14h], 0h
		jne short L8ef53
		mov dword ptr [esi+34h], 1h
		jmp short L8ef85
L8ef53:
		cmp dword ptr [eax+1ch], 0h
		je short L8ef62
		mov dword ptr [esi+34h], 1h
		jmp short L8ef85
L8ef62:
		mov dword ptr [esi+2ch], edx
		jmp near ptr L8eec0
L8ef6a:
		mov dword ptr [esi+8h], 2h
		mov eax, dword ptr [esi+864h]
		mov dword ptr [esi+34h], 1h
		test eax, eax
		je short L8ef85
		inc dword ptr [esp]
L8ef85:
		dec ebp
		cmp ebp, 0ffffffffh
		je short L8efb0
		push esi
		call dword ptr [esi+85ch]
		jmp short L8ef85
L8ef94:
		cmp dword ptr [esi+85ch], 0h
		je short L8ef9e
		inc ebp
L8ef9e:
		push ebx
		push edx
		push esi
		call L9d61a
		add esp, 0ch
		mov ebx, eax
		jmp near ptr L8eec0
L8efb0:
		dec edi
		cmp edi, 0ffffffffh
		je short L8efbf
		push esi
		call dword ptr [esi+860h]
		jmp short L8efb0
L8efbf:
		mov edi, dword ptr [esp]
		dec edi
		mov dword ptr [esp], edi
		cmp edi, 0ffffffffh
		je short L8efd4
		push esi
		call dword ptr [esi+864h]
		jmp short L8efbf
L8efd4:
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	1d84h
L8efe0:
		push ebx
		mov ebx, dword ptr [esp+8h]
		cmp dword ptr [ebx+58h], 0h
		je short L8f007
		push 0h
		push 0h
		push 402h
		mov ecx, dword ptr [ebx+4h]
		push ecx
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [ebx+58h], 0h
L8f007:
		pop ebx
		ret
		org	1db4h
L8f010:
		push ebx
		sub esp, 0ch
		mov ebx, dword ptr [esp+14h]
		mov edx, dword ptr [ebx+58h]
		test edx, edx
		jne short L8f04f
		mov ax, word ptr [ebx+1ch]
		mov word ptr [esp+6h], ax
		mov ax, word ptr [ebx+18h]
		push edx
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 401h
		mov ecx, dword ptr [ebx+4h]
		push ecx
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [ebx+58h], 1h
L8f04f:
		add esp, 0ch
		pop ebx
		ret
		org	1764h
L8e9c0:
		push esi
		push edi
		push ebp
		mov esi, dword ptr [L11fc50]
		cmp dword ptr [Ld1b8c], 0h
		jne near ptr L8ebbd
		mov ebx, 1h
		mov eax, dword ptr [esp+10h]
		mov ecx, dword ptr [L11fa9c]
		mov dword ptr [Ld1b8c], ebx
		mov dword ptr [L11fc54], eax
		test ecx, ecx
		je short L8e9fe
		call L79410
		mov dword ptr [L11fc5c], eax
L8e9fe:
		mov eax, dword ptr [L11fc54]
		mov edi, dword ptr [eax+58h]
		mov esi, dword ptr [L11fc50]
		test edi, edi
		jne short L8ea3b
		cmp dword ptr [L11fa9c], 0h
		je short L8ea28
		mov edx, dword ptr [L11fc5c]
		push edx
		call L79400
		add esp, 4h
L8ea28:
		xor ebx, ebx
		mov esi, dword ptr [L11fc50]
		mov dword ptr [Ld1b8c], ebx
		jmp near ptr L8ebbd
L8ea3b:
		mov ebx, dword ptr [eax+38h]
		movsx ebx, word ptr [ebx]
		mov dword ptr [L11fc58], ebx
		cmp ebx, 0ffffffffh
		je short L8ea51
		cmp ebx, dword ptr [eax+3ch]
		jne short L8ea8a
L8ea51:
		mov ecx, dword ptr [L11fa9c]
		mov dword ptr [L11fc50], esi
		test ecx, ecx
		je short L8ea70
		mov edi, dword ptr [L11fc5c]
		push edi
		call L79400
		add esp, 4h
L8ea70:
		xor ebp, ebp
		mov esi, dword ptr [L11fc50]
		mov dword ptr [Ld1b8c], ebp
		mov dword ptr [L11fc50], esi
		pop ebp
		pop edi
		pop esi
		ret 4h
L8ea8a:
		push eax
		mov dword ptr [eax+3ch], ebx
		call L9d80b
		mov eax, dword ptr [L11fc54]
		xor ebx, ebx
		add esp, 4h
		mov dword ptr [L11fc60], ebx
		mov esi, dword ptr [eax+64h]
		mov eax, dword ptr [eax+60h]
		mov dword ptr [L11fc50], esi
		mov dword ptr [L11fc40], eax
		test esi, esi
		je short L8eaf1
L8eab8:
		mov eax, dword ptr [L11fc40]
		cmp dword ptr [eax+8h], 4h
		jne short L8eace
		inc dword ptr [L11fc60]
		call L8eea0
L8eace:
		mov esi, dword ptr [L11fc50]
		mov ecx, dword ptr [L11fc40]
		dec esi
		add ecx, 8d8h
		mov dword ptr [L11fc50], esi
		mov dword ptr [L11fc40], ecx
		test esi, esi
		jne short L8eab8
L8eaf1:
		mov eax, dword ptr [L11fc54]
		mov ebx, dword ptr [L11fc60]
		mov dword ptr [eax+68h], ebx
		mov ebx, dword ptr [L11fc58]
		xor bl, 1h
		push ebx
		push eax
		call L9d778
		mov eax, dword ptr [L11fc54]
		mov dl, byte ptr [eax+20h]
		add esp, 8h
		test dl, 10h
		je short L8eb51
		push 0h
		push offset L11fc44
		mov bx, word ptr [L11fc58]
		mov edi, dword ptr [eax+4h]
		push 405h
		xor edx, edx
		xor bl, 1h
		push edi
		mov word ptr [L11fc48], dx
		mov word ptr [L11fc4a], bx
		call _AIL_call_driver
		add esp, 10h
L8eb51:
		mov ebx, dword ptr [L11fc54]
		mov ebp, dword ptr [ebx+68h]
		mov esi, dword ptr [L11fc50]
		test ebp, ebp
		je short L8eb6d
		mov dword ptr [ebx+5ch], 0h
		jmp short L8eb97
L8eb6d:
		mov eax, dword ptr [ebx+5ch]
		lea edx, dword ptr [eax+1h]
		mov dword ptr [ebx+5ch], edx
		cmp eax, 2h
		jne short L8eb97
		cmp dword ptr [ebx+58h], 0h
		je short L8eb97
		push ebp
		push ebp
		push 402h
		mov edx, dword ptr [ebx+4h]
		push edx
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [ebx+58h], ebp
L8eb97:
		cmp dword ptr [L11fa9c], 0h
		je short L8ebaf
		mov ecx, dword ptr [L11fc5c]
		push ecx
		call L79400
		add esp, 4h
L8ebaf:
		xor edi, edi
		mov esi, dword ptr [L11fc50]
		mov dword ptr [Ld1b8c], edi
L8ebbd:
		mov dword ptr [L11fc50], esi
		pop ebp
		pop edi
		pop esi
		ret 4h
		org	12f4h
L8e550:
		; adc esp,esi
		dd	offset L8e613
		; xor eax,0x570008e6
		dd	offset L8e635
		; push edi
		dd	offset L8e657
		; jns 0x8e544
		dd	offset L8e679
L8e560:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 24h
		mov esi, dword ptr [esp+38h]
		mov eax, dword ptr [esi+58h]
		mov dword ptr [esp+1ch], eax
		test eax, eax
		je near ptr L8e5f3
		mov ecx, dword ptr [esi+64h]
		xor edx, edx
		test ecx, ecx
		jle short L8e5b2
		xor eax, eax
L8e585:
		mov edi, dword ptr [esi+60h]
		mov ecx, dword ptr [edi+eax*1+8h]
		mov dword ptr [edi+eax*1+8a4h], ecx
		mov edi, dword ptr [esi+60h]
		add edi, eax
		cmp dword ptr [edi+8h], 4h
		jne short L8e5a5
		mov dword ptr [edi+8h], 8h
L8e5a5:
		inc edx
		mov ecx, dword ptr [esi+64h]
		add eax, 8d8h
		cmp edx, ecx
		jl short L8e585
L8e5b2:
		cmp dword ptr [esi+58h], 0h
		je short L8e5d4
		push 0h
		push 0h
		push 402h
		mov ebp, dword ptr [esi+4h]
		push ebp
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [esi+58h], 0h
L8e5d4:
		push esi
		call L9d80b
		add esp, 4h
		push 0h
		push esi
		call L9d778
		add esp, 8h
		push 1h
		push esi
		call L9d778
		add esp, 8h
L8e5f3:
		mov eax, dword ptr [L11fa90]
		mov edx, dword ptr [L11fa94]
		add eax, eax
		or eax, edx
		cmp eax, 3h
		ja near ptr L8e699
		; jmp DWORD PTR cs:[eax*4+0x8e550]
		db	2eh,0ffh,24h,85h
		dd	offset L8e550
L8e613:
		mov eax, 1h
		mov edx, 2h
		xor ebp, ebp
		mov ecx, 3h
		mov dword ptr [esp], ebp
		mov dword ptr [esp+4h], eax
		mov dword ptr [esp+8h], edx
		mov dword ptr [esp+0ch], ecx
		jmp short L8e699
		org	13d9h
L8e635:
		mov eax, 1h
		mov ecx, 3h
		mov edi, 2h
		xor edx, edx
		mov dword ptr [esp], eax
		mov dword ptr [esp+4h], edx
		mov dword ptr [esp+8h], ecx
		mov dword ptr [esp+0ch], edi
		jmp short L8e699
		org	13fbh
L8e657:
		mov edx, 2h
		mov ecx, 3h
		mov ebp, 1h
		xor edi, edi
		mov dword ptr [esp], edx
		mov dword ptr [esp+4h], ecx
		mov dword ptr [esp+8h], edi
		mov dword ptr [esp+0ch], ebp
		jmp short L8e699
		org	141dh
L8e679:
		mov ecx, 3h
		mov edi, 2h
		mov ebp, 1h
		xor eax, eax
		mov dword ptr [esp], ecx
		mov dword ptr [esp+4h], edi
		mov dword ptr [esp+8h], ebp
		mov dword ptr [esp+0ch], eax
L8e699:
		mov edi, dword ptr [esi+8h]
		xor eax, eax
L8e69e:
		mov edx, dword ptr [esp+eax*1]
		cmp byte ptr [edx+edi*1], 0h
		je short L8e6ac
		mov dword ptr [esi+1ch], edx
		jmp short L8e6b4
L8e6ac:
		add eax, 4h
		cmp eax, 10h
		jl short L8e69e
L8e6b4:
		mov edx, dword ptr [esi+1ch]
		lea eax, dword ptr [edx*8+0h]
		mov ecx, dword ptr [esi+8h]
		sub eax, edx
		mov eax, dword ptr [ecx+eax*2+1ah]
		mov dword ptr [esi+20h], eax
		mov eax, dword ptr [L11fa78]
		cmp eax, 1h
		jb short L8e6dd
		jbe short L8e6ff
		cmp eax, 2h
		je short L8e71d
		jmp short L8e73b
L8e6dd:
		test eax, eax
		jne short L8e73b
		mov edx, dword ptr [esi+1ch]
		lea eax, dword ptr [edx*8+0h]
		mov ecx, dword ptr [esi+8h]
		sub eax, edx
		mov ax, word ptr [ecx+eax*2+10h]
		and eax, 0ffffh
		jmp near ptr L8e7cb
L8e6ff:
		mov edx, dword ptr [esi+1ch]
		lea eax, dword ptr [edx*8+0h]
		mov ecx, dword ptr [esi+8h]
		sub eax, edx
		mov ax, word ptr [ecx+eax*2+12h]
		and eax, 0ffffh
		jmp near ptr L8e7cb
L8e71d:
		mov edx, dword ptr [esi+1ch]
		lea eax, dword ptr [edx*8+0h]
		sub eax, edx
		mov ecx, dword ptr [esi+8h]
		add eax, eax
		add ecx, eax
		xor eax, eax
		mov ax, word ptr [ecx+14h]
		jmp near ptr L8e7cb
L8e73b:
		mov edx, dword ptr [esi+1ch]
		lea eax, dword ptr [edx*8+0h]
		sub eax, edx
		mov ecx, dword ptr [esi+8h]
		add eax, eax
		add ecx, eax
		xor eax, eax
		mov ax, word ptr [ecx+10h]
		mov dword ptr [esp], eax
		mov edx, dword ptr [esi+1ch]
		lea eax, dword ptr [edx*8+0h]
		sub eax, edx
		mov ecx, dword ptr [esi+8h]
		add eax, eax
		lea edx, dword ptr [ecx+eax*1]
		xor eax, eax
		mov ax, word ptr [edx+12h]
		mov dword ptr [esp+4h], eax
		mov edx, dword ptr [esi+1ch]
		lea eax, dword ptr [edx*8+0h]
		mov ebp, dword ptr [L11fa78]
		sub eax, edx
		mov ecx, dword ptr [esi+8h]
		add eax, eax
		xor edi, edi
		add ecx, eax
		xor eax, eax
		xor edx, edx
		mov ax, word ptr [ecx+14h]
		mov ecx, 7fffffffh
		mov dword ptr [esp+8h], eax
L8e7a1:
		mov eax, ebp
		sub eax, dword ptr [esp+edx*1]
		test eax, eax
		jge short L8e7ac
		neg eax
L8e7ac:
		cmp eax, ecx
		jg short L8e7bf
		mov eax, ebp
		sub eax, dword ptr [esp+edx*1]
		test eax, eax
		jge short L8e7bb
		neg eax
L8e7bb:
		mov ecx, eax
		mov ebx, edi
L8e7bf:
		inc edi
		add edx, 4h
		cmp edi, 3h
		jl short L8e7a1
		mov eax, dword ptr [esp+ebx*4]
L8e7cb:
		mov dword ptr [esi+18h], eax
		test byte ptr [esi+1ch], 2h
		setne al
		and eax, 0ffh
		inc eax
		mov dword ptr [esi+40h], eax
		test byte ptr [esi+1ch], 1h
		setne al
		mov ecx, dword ptr [L11fa80]
		mov edx, dword ptr [esi+18h]
		imul edx, ecx
		and eax, 0ffh
		inc eax
		mov dword ptr [esi+44h], eax
		mov ecx, 3e8h
		mov eax, edx
		sar edx, 1fh
		idiv ecx
		imul eax, dword ptr [esi+44h]
		mov edx, dword ptr [esi+40h]
		imul eax, edx
		mov edx, dword ptr [esi+1ch]
		mov dword ptr [esi+14h], eax
		lea eax, dword ptr [edx*8+0h]
		sub eax, edx
		mov ebp, dword ptr [esi+8h]
		add eax, eax
		add ebp, eax
		xor eax, eax
		mov ax, word ptr [ebp+16h]
		mov dword ptr [esp+20h], eax
		mov eax, dword ptr [L11fabc]
		movzx ebp, word ptr [ebp+18h]
		test eax, eax
		je short L8e871
		cmp ebp, 800h
		jle short L8e84a
		mov ebp, 800h
L8e84a:
		cmp dword ptr [esp+20h], 800h
		jle short L8e871
		mov esi, offset Lc3490
		mov edi, offset _AIL_error
		mov edx, edi
L8e860:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8e860
		xor eax, eax
		jmp near ptr L8e9b1
L8e871:
		mov ecx, 7fffffffh
		mov edi, 8h
		jmp short L8e89d
L8e87d:
		mov eax, edi
		sub eax, dword ptr [esi+14h]
		test eax, eax
		jge short L8e888
		neg eax
L8e888:
		cmp eax, ecx
		jg short L8e89b
		mov eax, edi
		sub eax, dword ptr [esi+14h]
		test eax, eax
		jge short L8e897
		neg eax
L8e897:
		mov ecx, eax
		mov ebx, edi
L8e89b:
		add edi, edi
L8e89d:
		mov eax, dword ptr [L11fa7c]
		mov edx, eax
		sar edx, 1fh
		; sub eax,edx
		db	2bh,0c2h
		sar eax, 1
		cmp edi, eax
		jle short L8e87d
		mov eax, ebx
		mov dword ptr [esi+14h], ebx
		mov ebx, dword ptr [esp+20h]
		cmp eax, ebx
		jge short L8e8bf
		mov dword ptr [esi+14h], ebx
L8e8bf:
		cmp ebp, dword ptr [esi+14h]
		jge short L8e8c7
		mov dword ptr [esi+14h], ebp
L8e8c7:
		mov edi, dword ptr [L11fabc]
		mov eax, dword ptr [esi+24h]
		test edi, edi
		je short L8e8e4
		shr eax, 0ch
		add eax, 0fffh
		and eax, 0ff000h
		shl eax, 0ch
L8e8e4:
		mov edx, dword ptr [esi+0ch]
		mov dword ptr [edx], eax
		mov ebp, dword ptr [esi+14h]
		mov edx, dword ptr [esi+0ch]
		add eax, ebp
		mov dword ptr [edx+4h], eax
		mov eax, dword ptr [esi+0ch]
		mov edx, dword ptr [eax]
		shr edx, 10h
		mov eax, dword ptr [eax]
		shl edx, 4h
		and eax, 0ffffh
		add edx, eax
		mov eax, dword ptr [esi+0ch]
		mov dword ptr [esi+30h], edx
		mov edx, dword ptr [eax+4h]
		shr edx, 10h
		mov eax, dword ptr [eax+4h]
		shl edx, 4h
		and eax, 0ffffh
		add edx, eax
		mov eax, dword ptr [esp+1ch]
		mov dword ptr [esi+34h], edx
		test eax, eax
		je near ptr L8e9ac
		mov edx, dword ptr [esi+64h]
		xor edi, edi
		test edx, edx
		jle short L8e956
		xor eax, eax
L8e93b:
		mov edx, dword ptr [esi+60h]
		mov ebx, dword ptr [edx+eax*1+8a4h]
		mov dword ptr [edx+eax*1+8h], ebx
		inc edi
		mov ecx, dword ptr [esi+64h]
		add eax, 8d8h
		cmp edi, ecx
		jl short L8e93b
L8e956:
		push esi
		call L9d80b
		add esp, 4h
		push 0h
		push esi
		call L9d778
		add esp, 8h
		push 1h
		push esi
		call L9d778
		mov edi, dword ptr [esi+58h]
		add esp, 8h
		test edi, edi
		jne short L8e9ac
		mov ax, word ptr [esi+1ch]
		mov word ptr [esp+16h], ax
		mov ax, word ptr [esi+18h]
		push edi
		mov word ptr [esp+18h], ax
		lea eax, dword ptr [esp+14h]
		push eax
		push 401h
		mov ebp, dword ptr [esi+4h]
		push ebp
		call _AIL_call_driver
		add esp, 10h
		mov dword ptr [esi+58h], 1h
L8e9ac:
		mov eax, 1h
L8e9b1:
		add esp, 24h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	11e4h
L8e440:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 24h
		mov ebp, dword ptr [esp+38h]
		mov esi, dword ptr [esp+3ch]
		mov ecx, 6h
		mov edi, esp
		rep movsd
		mov eax, dword ptr [ebp+4h]
		mov eax, dword ptr [eax+10h]
		cmp word ptr [eax+10h], 0h
		jbe near ptr L8e4e2
		mov ebx, dword ptr [eax+0ch]
		shr ebx, 10h
		mov eax, dword ptr [eax+0ch]
		shl ebx, 4h
		and eax, 0ffffh
		add ebx, eax
		mov eax, dword ptr [esp-2h]
		sar eax, 10h
		test eax, eax
		jge short L8e48e
		mov ax, word ptr [ebx]
		mov word ptr [esp], ax
L8e48e:
		mov eax, dword ptr [esp]
		sar eax, 10h
		test eax, eax
		jge short L8e4a1
		mov ax, word ptr [ebx+2h]
		mov word ptr [esp+2h], ax
L8e4a1:
		mov eax, dword ptr [esp+2h]
		sar eax, 10h
		test eax, eax
		jge short L8e4b5
		mov ax, word ptr [ebx+4h]
		mov word ptr [esp+4h], ax
L8e4b5:
		mov eax, dword ptr [esp+4h]
		sar eax, 10h
		test eax, eax
		jge short L8e4c9
		mov ax, word ptr [ebx+6h]
		mov word ptr [esp+6h], ax
L8e4c9:
		xor eax, eax
L8e4cb:
		cmp dword ptr [esp+eax*1+8h], 0h
		jge short L8e4da
		mov edx, dword ptr [ebx+eax*1+8h]
		mov dword ptr [esp+eax*1+8h], edx
L8e4da:
		add eax, 4h
		cmp eax, 10h
		jne short L8e4cb
L8e4e2:
		mov esi, dword ptr [ebp+4h]
		mov esi, dword ptr [esi+10h]
		mov ecx, 6h
		lea edi, dword ptr [esi+16h]
		mov esi, esp
		mov ebx, dword ptr [L11fa98]
		rep movsd
		test ebx, ebx
		jne short L8e519
		push ebx
		lea eax, dword ptr [esp+1ch]
		mov ecx, 1h
		push eax
		mov word ptr [esp+26h], cx
		push 304h
		mov esi, dword ptr [ebp+4h]
		push esi
		jmp short L8e533
L8e519:
		push 0h
		lea eax, dword ptr [esp+1ch]
		mov ebx, 3h
		push eax
		mov word ptr [esp+26h], bx
		push 304h
		mov ecx, dword ptr [ebp+4h]
		push ecx
L8e533:
		call _AIL_call_driver
		add esp, 10h
		add esp, 24h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	0b04h
L8dd60:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 40h
		call L8f060
		push 90h
		call L703e0
		mov ebp, eax
		add esp, 4h
		test eax, eax
		jne short L8dd9c
		mov esi, offset Lc34bc
		mov edi, offset _AIL_error
		mov edx, edi
L8dd8b:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8dd8b
		xor eax, eax
		jmp near ptr L8e392
L8dd9c:
		mov ecx, 4h
		mov esi, offset Lc34e4
		mov edi, eax
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, ebp
		mov edx, dword ptr [esp+54h]
		mov dword ptr [eax+4h], edx
		mov ebx, dword ptr [edx+14h]
		mov eax, edx
		test ebx, ebx
		je short L8ddf3
		mov esi, offset Lc34ec
		mov edi, offset _AIL_error
		mov ecx, ebp
		mov edx, edi
L8ddd6:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8ddd6
		push ecx
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8ddf3:
		lea edx, dword ptr [esp+18h]
		push edx
		push ebx
		push 301h
		push eax
		call _AIL_call_driver
		add esp, 10h
		xor eax, eax
		mov ax, word ptr [esp+1eh]
		mov edx, eax
		xor eax, eax
		shl edx, 4h
		mov ax, word ptr [esp+18h]
		add edx, eax
		mov eax, ebp
		mov dword ptr [eax+8h], edx
		xor eax, eax
		mov ax, word ptr [esp+1ch]
		mov edx, eax
		xor eax, eax
		shl edx, 4h
		mov ax, word ptr [esp+1ah]
		add edx, eax
		mov eax, ebp
		mov dword ptr [eax+0ch], edx
		lea eax, dword ptr [edx+8h]
		mov edx, ebp
		mov dword ptr [edx+3ch], 0ffffffffh
		mov dword ptr [edx+6ch], 7fh
		mov dword ptr [edx+38h], eax
		mov edi, offset L11fac4
		mov dword ptr [edx+58h], ebx
		mov ecx, 18h
		mov dword ptr [edx+5ch], ebx
		mov al, 0ffh
		mov dword ptr [edx+68h], ebx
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
		xor ecx, ecx
		mov esi, dword ptr [esp+58h]
		mov dword ptr [esp+38h], ecx
		test esi, esi
		je short L8dec3
		mov ecx, 6h
		mov edi, offset L11fac4
		rep movsd
		mov edi, dword ptr [esp+58h]
		push edi
		mov eax, ebp
		push eax
		call L8e440
		add esp, 8h
		test eax, eax
		je short L8dec3
		mov edx, 1h
		mov ecx, 6h
		mov edi, esp
		mov esi, dword ptr [esp+58h]
		mov dword ptr [esp+38h], edx
		rep movsd
L8dec3:
		cmp dword ptr [esp+38h], 0h
		jne short L8df0c
		mov ecx, dword ptr [ebp+4h]
		push ecx
		call _AIL_get_IO_environment
		mov ebx, eax
		add esp, 4h
		test eax, eax
		je short L8df0c
		mov ecx, 6h
		push eax
		mov edi, offset L11fac4
		mov esi, eax
		push ebp
		rep movsd
		call L8e440
		add esp, 8h
		test eax, eax
		je short L8df0c
		mov esi, 1h
		mov ecx, 6h
		mov edi, esp
		mov dword ptr [esp+38h], esi
		mov esi, ebx
		rep movsd
L8df0c:
		mov edi, dword ptr [esp+38h]
		test edi, edi
		jne near ptr L8dfa7
		cmp dword ptr [L11fab8], 1h
		jne near ptr L8dfa7
		mov dword ptr [esp+34h], edi
		mov dword ptr [esp+3ch], edi
		jmp short L8df93
L8df2f:
		mov edx, dword ptr [eax+0ch]
		mov ebx, dword ptr [eax+0ch]
		shr edx, 10h
		and ebx, 0ffffh
		shl edx, 4h
		mov edi, dword ptr [esp+3ch]
		add ebx, edx
		add ebx, edi
		test esi, esi
		jne short L8df5b
		mov ecx, 6h
		mov edi, offset L11fac4
		mov esi, ebx
		rep movsd
L8df5b:
		push ebx
		push ebp
		call L8e440
		add esp, 8h
		test eax, eax
		je short L8df7f
		mov ecx, 1h
		mov edi, esp
		mov esi, ebx
		mov dword ptr [esp+38h], ecx
		mov ecx, 6h
		rep movsd
		jmp short L8dfa7
L8df7f:
		mov edx, dword ptr [esp+3ch]
		mov ebx, dword ptr [esp+34h]
		add edx, 18h
		inc ebx
		mov dword ptr [esp+3ch], edx
		mov dword ptr [esp+34h], ebx
L8df93:
		mov eax, dword ptr [ebp+4h]
		mov eax, dword ptr [eax+10h]
		xor edx, edx
		mov esi, dword ptr [esp+34h]
		mov dx, word ptr [eax+10h]
		cmp edx, esi
		jg short L8df2f
L8dfa7:
		cmp dword ptr [esp+38h], 0h
		jne short L8dfd7
		mov esi, offset Lc3504
		mov edi, offset _AIL_error
		mov edx, edi
L8dfba:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8dfba
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8dfd7:
		mov ecx, 6h
		mov esi, esp
		mov edi, offset L11fac4
		rep movsd
		cmp dword ptr [L11fabc], 0h
		je short L8dff5
		mov ebx, 2000h
		jmp short L8dffb
L8dff5:
		mov ebx, dword ptr [L11fa7c]
L8dffb:
		lea edx, dword ptr [ebx+0fh]
		mov eax, edx
		sar edx, 1fh
		shl edx, 4h
		; sbb eax,edx
		db	1bh,0c2h
		sar eax, 4h
		mov dword ptr [ebp+2ch], 0h
		mov edi, eax
L8e014:
		lea eax, dword ptr [esp+24h]
		push eax
		lea eax, dword ptr [esp+2ch]
		push eax
		lea eax, dword ptr [esp+34h]
		push eax
		push edi
		call L70320
		add esp, 10h
		test eax, eax
		jne short L8e059
		mov esi, offset Lc3528
		mov edi, offset _AIL_error
		mov edx, edi
L8e03c:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8e03c
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8e059:
		mov eax, dword ptr [ebp+2ch]
		test eax, eax
		je short L8e071
		mov edx, dword ptr [ebp+28h]
		push edx
		mov ecx, dword ptr [ebp+24h]
		push ecx
		push eax
		call L702e0
		add esp, 0ch
L8e071:
		mov eax, dword ptr [esp+2ch]
		mov dword ptr [ebp+2ch], eax
		mov eax, dword ptr [esp+28h]
		mov dword ptr [ebp+24h], eax
		mov eax, dword ptr [esp+24h]
		mov dword ptr [ebp+28h], eax
		mov eax, dword ptr [esp+28h]
		shr eax, 0ch
		mov edx, eax
		add eax, ebx
		dec eax
		and edx, 0f0000h
		and eax, 0f0000h
		cmp edx, eax
		jne near ptr L8e014
		push ebp
		call L8e560
		add esp, 4h
		test eax, eax
		jne short L8e0d9
		mov esi, dword ptr [ebp+28h]
		push esi
		mov edi, dword ptr [ebp+24h]
		push edi
		mov eax, dword ptr [ebp+2ch]
		push eax
		call L702e0
		add esp, 0ch
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8e0d9:
		push 0h
		push 0h
		push 305h
		mov edi, dword ptr [ebp+4h]
		push edi
		call _AIL_call_driver
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [eax+18h], 1h
		mov ebx, dword ptr [ebp+40h]
		imul ebx, dword ptr [ebp+44h]
		mov edx, dword ptr [ebp+14h]
		mov eax, edx
		sar edx, 1fh
		idiv ebx
		mov edx, dword ptr [ebp+14h]
		mov ebx, dword ptr [ebp+44h]
		mov dword ptr [ebp+4ch], eax
		mov eax, edx
		sar edx, 1fh
		idiv ebx
		add esp, 10h
		mov dword ptr [ebp+48h], eax
		shl eax, 2h
		push eax
		mov dword ptr [ebp+50h], eax
		call L703e0
		add esp, 4h
		mov dword ptr [ebp+54h], eax
		test eax, eax
		jne short L8e1a3
		mov esi, offset Lc3548
		mov edi, offset _AIL_error
		mov edx, edi
L8e13e:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8e13e
		mov eax, dword ptr [esp+54h]
		mov esi, dword ptr [eax+1ch]
		cmp esi, 0ffffffffh
		je short L8e15d
		push esi
		call _AIL_restore_USE16_ISR
		add esp, 4h
L8e15d:
		push 0h
		push 0h
		push 306h
		mov eax, dword ptr [ebp+4h]
		push eax
		call _AIL_call_driver
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [eax+18h], 0h
		add esp, 10h
		mov edx, dword ptr [ebp+28h]
		push edx
		mov ebx, dword ptr [ebp+24h]
		push ebx
		mov ecx, dword ptr [ebp+2ch]
		push ecx
		call L702e0
		add esp, 0ch
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8e1a3:
		mov eax, dword ptr [L11fa84]
		mov dword ptr [ebp+64h], eax
		imul eax, eax, 8d8h
		push eax
		call L703e0
		add esp, 4h
		mov dword ptr [ebp+60h], eax
		test eax, eax
		jne near ptr L8e242
		mov esi, offset Lc356c
		mov edi, offset _AIL_error
		mov edx, edi
L8e1d1:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8e1d1
		mov eax, dword ptr [esp+54h]
		mov ecx, dword ptr [eax+1ch]
		cmp ecx, 0ffffffffh
		je short L8e1f0
		push ecx
		call _AIL_restore_USE16_ISR
		add esp, 4h
L8e1f0:
		push 0h
		push 0h
		push 306h
		mov edi, dword ptr [ebp+4h]
		push edi
		call _AIL_call_driver
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [eax+18h], 0h
		add esp, 10h
		mov eax, dword ptr [ebp+28h]
		push eax
		mov edx, dword ptr [ebp+24h]
		push edx
		mov ebx, dword ptr [ebp+2ch]
		push ebx
		call L702e0
		add esp, 0ch
		mov ecx, dword ptr [ebp+54h]
		push ecx
		call L703b0
		add esp, 4h
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8e242:
		xor edx, edx
		mov ebx, dword ptr [ebp+64h]
		mov dword ptr [esp+30h], edx
		test ebx, ebx
		jle short L8e297
L8e24f:
		mov ecx, 4h
		mov edi, dword ptr [ebp+60h]
		mov esi, offset Lc3594
		add edi, edx
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, dword ptr [ebp+60h]
		mov dword ptr [edx+eax*1+8h], 1h
		add edx, 8d8h
		mov eax, dword ptr [ebp+60h]
		mov ebx, dword ptr [esp+30h]
		mov dword ptr [edx+eax*1-8d4h], ebp
		inc ebx
		mov ecx, dword ptr [ebp+64h]
		mov dword ptr [esp+30h], ebx
		cmp ebx, ecx
		jl short L8e24f
L8e297:
		push offset L8e9c0
		call _AIL_register_timer
		add esp, 4h
		mov dword ptr [ebp+10h], eax
		cmp eax, 0ffffffffh
		jne near ptr L8e339
		mov esi, offset Lc359c
		mov edi, offset _AIL_error
		mov edx, edi
L8e2bc:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8e2bc
		mov eax, dword ptr [esp+54h]
		mov ecx, dword ptr [eax+1ch]
		cmp ecx, 0ffffffffh
		je short L8e2db
		push ecx
		call _AIL_restore_USE16_ISR
		add esp, 4h
L8e2db:
		push 0h
		push 0h
		push 306h
		mov edi, dword ptr [ebp+4h]
		push edi
		call _AIL_call_driver
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [eax+18h], 0h
		add esp, 10h
		mov eax, dword ptr [ebp+28h]
		push eax
		mov edx, dword ptr [ebp+24h]
		push edx
		mov ebx, dword ptr [ebp+2ch]
		push ebx
		call L702e0
		add esp, 0ch
		mov ecx, dword ptr [ebp+60h]
		push ecx
		call L703b0
		add esp, 4h
		mov esi, dword ptr [ebp+54h]
		push esi
		call L703b0
		add esp, 4h
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8e339:
		push ebp
		push eax
		call _AIL_set_timer_user
		add esp, 8h
		mov eax, dword ptr [L11fa74]
		push eax
		mov edx, dword ptr [ebp+10h]
		push edx
		call _AIL_set_timer_frequency
		add esp, 8h
		mov ebx, dword ptr [ebp+10h]
		push ebx
		call _AIL_start_timer
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [eax+24h], offset L8e3a0
		add esp, 4h
		mov eax, dword ptr [ebp+4h]
		push ebp
		mov dword ptr [eax+28h], ebp
		call L9d80b
		add esp, 4h
		push 0h
		push ebp
		call L9d778
		add esp, 8h
		push 1h
		push ebp
		call L9d778
		add esp, 8h
		mov eax, ebp
L8e392:
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	0a24h
_AIL_API_install_DIG_driver_file:
		push ebx
		push esi
		push edi
		sub esp, 100h
		mov ebx, dword ptr [esp+110h]
		push 0ffffffffh
		push ebx
		call L6fff0
		add esp, 8h
		mov esi, eax
		test eax, eax
		jne short L8dd06
		cmp byte ptr [Lcf9d8], 0h
		jne short L8dcc7
L8dcaa:
		mov esi, offset Lc35b4
		mov edi, offset _AIL_error
		mov edx, edi
L8dcb6:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8dcb6
		xor eax, eax
		jmp near ptr L8dd52
L8dcc7:
		mov esi, offset Lcf9d8
		mov edi, esp
		mov edx, edi
L8dcd0:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8dcd0
		mov edi, esp
		mov esi, ebx
		cld
		mov ecx, 0ffffffffh
		mov edx, edi
		xor eax, eax
		repne scasb
		dec edi
L8dceb:
		lodsb
		stosb
		test al, 0ffh
		jne short L8dceb
		push 0ffffffffh
		lea eax, dword ptr [esp+4h]
		push eax
		call L6fff0
		add esp, 8h
		mov esi, eax
		test eax, eax
		je short L8dcaa
L8dd06:
		mov edx, dword ptr [esi]
		push edx
		lea eax, dword ptr [esi+4h]
		push eax
		call _AIL_install_driver
		add esp, 8h
		push esi
		mov ebx, eax
		call L703b0
		add esp, 4h
		test ebx, ebx
		jne short L8dd30
		xor eax, eax
		add esp, 100h
		pop edi
		pop esi
		pop ebx
		ret
L8dd30:
		mov ecx, dword ptr [esp+114h]
		push ecx
		push ebx
		call L8dd60
		add esp, 8h
		mov esi, eax
		test eax, eax
		jne short L8dd50
		push ebx
		call _AIL_uninstall_driver
		add esp, 4h
L8dd50:
		mov eax, esi
L8dd52:
		add esp, 100h
		pop edi
		pop esi
		pop ebx
		ret
		org	964h
_AIL_API_install_DIG_INI:
		push esi
		push edi
		sub esp, 118h
		push offset Lc35cc
		lea eax, dword ptr [esp+4h]
		push eax
		call _AIL_API_read_INI
		add esp, 8h
		test eax, eax
		jne short L8dbfb
		mov esi, offset Lc35d4
		mov edi, offset _AIL_error
		mov edx, edi
L8dbea:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8dbea
		mov eax, 1h
		jmp short L8dc30
L8dbfb:
		lea eax, dword ptr [esp+100h]
		push eax
		lea eax, dword ptr [esp+84h]
		push eax
		call _AIL_install_DIG_driver_file
		add esp, 8h
		mov edx, dword ptr [esp+124h]
		mov dword ptr [edx], eax
		test eax, eax
		jne short L8dc2e
		mov eax, 2h
		add esp, 118h
		pop edi
		pop esi
		ret
L8dc2e:
		xor eax, eax
L8dc30:
		add esp, 118h
		pop edi
		pop esi
		ret
		org	894h
_AIL_API_allocate_sample_handle:
		push ebx
		push esi
		push edi
		mov ebx, dword ptr [esp+10h]
		call L79770
		mov edx, dword ptr [ebx+64h]
		xor eax, eax
		test edx, edx
		jle short L8db1c
		mov edx, dword ptr [ebx+60h]
L8db08:
		cmp dword ptr [edx+8h], 1h
		je short L8db1c
		inc eax
		mov ecx, dword ptr [ebx+64h]
		add edx, 8d8h
		cmp eax, ecx
		jl short L8db08
L8db1c:
		cmp eax, dword ptr [ebx+64h]
		jne short L8db42
		mov esi, offset Lc35f4
		mov edi, offset _AIL_error
		mov edx, edi
L8db2d:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8db2d
		call L79760
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
L8db42:
		imul eax, eax, 8d8h
		mov ebx, dword ptr [ebx+60h]
		add ebx, eax
		push ebx
		call _AIL_init_sample
		add esp, 4h
		call L79760
		mov eax, ebx
		pop edi
		pop esi
		pop ebx
		ret
		org	784h
_AIL_API_init_sample:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je near ptr L8dadb
		mov dword ptr [eax+8h], 2h
		mov dword ptr [eax+0ch], 0h
		mov dword ptr [eax+14h], 0h
		mov dword ptr [eax+1ch], 0h
		mov dword ptr [eax+24h], 0h
		mov dword ptr [eax+10h], 0h
		mov dword ptr [eax+18h], 0h
		mov dword ptr [eax+20h], 0h
		mov dword ptr [eax+28h], 1h
		mov dword ptr [eax+2ch], 0h
		mov dword ptr [eax+30h], 0fffffffeh
		mov dword ptr [eax+34h], 1h
		mov dword ptr [eax+38h], 1h
		mov dword ptr [eax+3ch], 0h
		mov dword ptr [eax+40h], 0ffffffffh
		mov dword ptr [eax+44h], 0h
		mov dword ptr [eax+48h], 0h
		mov dword ptr [eax+4ch], 2b11h
		mov dword ptr [eax+8a8h], 100h
		mov edx, dword ptr [L11fa88]
		mov dword ptr [eax+8ach], 0h
		mov dword ptr [eax+50h], edx
		mov edx, dword ptr [eax+4h]
		mov dword ptr [eax+8b0h], 10h
		test byte ptr [edx+1ch], 2h
		je short L8daa3
		mov dword ptr [eax+54h], 40h
		jmp short L8daaa
L8daa3:
		mov dword ptr [eax+54h], 0h
L8daaa:
		mov dword ptr [eax+85ch], 0h
		mov dword ptr [eax+860h], 0h
		mov dword ptr [eax+864h], 0h
		push eax
		mov dword ptr [eax+858h], 1h
		call L8ebd0
		add esp, 4h
L8dadb:
		ret
		org	264h
L8d4c0:
		; add al,0xd5
		dd	offset L8d504
		; or edx,ebp
		dd	offset L8d50b
		; or edx,ebp
		dd	offset L8d50b
		; adc dl,ch
		dd	offset L8d512
		; pop ss
		dd	offset L8d517
		; std
		dd	offset L8d4fd
		; pop ss
		dd	offset L8d517
		; add al,0xd5
		dd	offset L8d504
L8d4e0:
		push ebx
		push esi
		push edi
		push ebp
		mov ecx, dword ptr [esp+14h]
		mov esi, dword ptr [esp+18h]
		mov eax, dword ptr [esp+1ch]
		cmp eax, 7h
		ja short L8d517
		; jmp DWORD PTR cs:[eax*4+0x8d4c0]
		db	2eh,0ffh,24h,85h
		dd	offset L8d4c0
L8d4fd:
		mov ebx, 1h
		jmp short L8d517
		org	2b6h
L8d512:
		mov ebx, 8h
L8d517:
		mov edx, dword ptr [ecx+40h]
		imul edx, dword ptr [ecx+44h]
		lea edi, dword ptr [edx*2+0h]
		mov edx, dword ptr [ecx+14h]
		imul edx, ebx
		mov eax, edx
		sar edx, 1fh
		idiv edi
		imul eax, esi
		mov edx, eax
		mov ebp, dword ptr [ecx+18h]
		sar edx, 1fh
		idiv ebp
		mov edx, dword ptr [L11fa8c]
		imul edx, eax
		mov ebx, eax
		mov eax, edx
		sar edx, 1fh
		shl edx, 0fh
		; sbb eax,edx
		db	1bh,0c2h
		sar eax, 0fh
		add ebx, eax
		cmp esi, ebp
		je short L8d572
		lea eax, dword ptr [esi*2+0h]
		cmp eax, ebp
		je short L8d572
		shl esi, 2h
		cmp esi, ebp
		je short L8d572
		add ebx, 4h
L8d572:
		add ebx, 0ffh
		xor bl, bl
		mov eax, ebx
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	4h
L8d260:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1b90], 0h
		je near ptr L8d314
		push offset L8d260
		push offset L8f060
		call _AIL_vmm_unlock_range
		add esp, 8h
		push 80h
		push offset Ld1b0c
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset Ld1b8c
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc54
		call _AIL_vmm_unlock
		add esp, 8h
		push 0ch
		push offset L11fc44
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc5c
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc60
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc50
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc58
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc40
		xor ebx, ebx
		call _AIL_vmm_unlock
		add esp, 8h
		mov dword ptr [Ld1b90], ebx
L8d314:
		pop edx
		pop ecx
		pop ebx
		ret
		org	1e04h
L8f060:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1b90], 0h
		jne near ptr L8f11c
		push offset L8d260
		push offset L8f060
		call _AIL_vmm_lock_range
		add esp, 8h
		push 80h
		push offset Ld1b0c
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Ld1b8c
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc54
		call _AIL_vmm_lock
		add esp, 8h
		push 0ch
		push offset L11fc44
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc5c
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc60
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc50
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc58
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc40
		call _AIL_vmm_lock
		add esp, 8h
		mov ebx, 1h
		call L9d87d
		mov dword ptr [Ld1b90], ebx
L8f11c:
		pop edx
		pop ecx
		pop ebx
		ret
		org	26c4h
L8f920:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1b94], 0h
		jne short L8f949
		push offset L8f120
		push offset L8f920
		mov ebx, 1h
		call _AIL_vmm_lock_range
		add esp, 8h
		mov dword ptr [Ld1b94], ebx
L8f949:
		pop edx
		pop ecx
		pop ebx
		ret
		org	23d4h
L8f630:
		; xor esi,0x8
		dd	offset L8f683
		; xchg ecx,eax
		dd	offset L8f691
		; cmps DWORD PTR ds:[esi],DWORD PTR es:[edi]
		dd	offset L8f8a7
		; cmps DWORD PTR ds:[esi],DWORD PTR es:[edi]
		dd	offset L8f8a7
		; cli
		dd	offset L8f6fa
		; cmps DWORD PTR ds:[esi],DWORD PTR es:[edi]
		dd	offset L8f8a7
		; xor edi,esi
		dd	offset L8f731
		; dec eax
		dd	offset L8f748
		; jb 0x8f649
		dd	offset L8f772
		; or al,0xf8
		dd	offset L8f80c
L8f658:
		push ebx
		push esi
		push edi
		push ebp
		mov ebx, dword ptr [esp+14h]
		mov ebp, dword ptr [esp+18h]
		xor edi, edi
L8f666:
		mov esi, dword ptr [ebx+88ch]
		mov al, byte ptr [esi]
		cmp al, 9h
		ja near ptr L8f8a7
		and eax, 0ffh
		; jmp DWORD PTR cs:[eax*4+0x8f630]
		db	2eh,0ffh,24h,85h
		dd	offset L8f630
L8f683:
		push ebx
		call L8f8d0
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2435h
L8f691:
		cmp dword ptr [ebx+89ch], 0h
		je near ptr L8f8a7
		push esi
		call L8f910
		add esp, 4h
		sub eax, 2h
		push eax
		lea eax, dword ptr [esi+6h]
		push eax
		push ebx
		call _AIL_set_sample_address
		xor eax, eax
		mov edi, 100h
		mov al, byte ptr [esi+4h]
		xor edx, edx
		sub edi, eax
		mov eax, 0f4240h
		div edi
		add esp, 0ch
		push eax
		push ebx
		call _AIL_set_sample_playback_rate
		add esp, 8h
		push 0h
		push 0h
		push ebx
		call _AIL_set_sample_type
		add esp, 0ch
		test ebp, ebp
		je near ptr L8f8a2
		push ebx
		call _AIL_start_sample
		add esp, 4h
		jmp near ptr L8f8a2
		org	249eh
L8f6fa:
		mov ecx, dword ptr [ebx+898h]
		cmp ecx, 0ffffffffh
		je near ptr L8f8a7
		mov eax, dword ptr [esi+2h]
		sar eax, 10h
		cmp eax, ecx
		jne short L8f722
		mov dword ptr [ebx+89ch], 1h
		jmp near ptr L8f8a7
L8f722:
		mov dword ptr [ebx+89ch], 0h
		jmp near ptr L8f8a7
		org	24d5h
L8f731:
		xor eax, eax
		mov dword ptr [ebx+890h], esi
		mov ax, word ptr [esi+4h]
		mov dword ptr [ebx+894h], eax
		jmp near ptr L8f8a7
		org	24ech
L8f748:
		mov edx, dword ptr [ebx+894h]
		cmp edx, 0ffffh
		je short L8f767
		mov eax, edx
		dec edx
		mov dword ptr [ebx+894h], edx
		test eax, eax
		je near ptr L8f8a7
L8f767:
		mov esi, dword ptr [ebx+890h]
		jmp near ptr L8f8a7
		org	2516h
L8f772:
		cmp dword ptr [ebx+89ch], 0h
		je near ptr L8f8a7
		cmp byte ptr [esi+7h], 0h
		je short L8f7a5
		push 0h
		push 2h
		push ebx
		call _AIL_set_sample_type
		xor eax, eax
		mov edi, 10000h
		mov ax, word ptr [esi+4h]
		xor edx, edx
		sub edi, eax
		mov eax, 7a12000h
		jmp short L8f7c3
L8f7a5:
		push 0h
		push 0h
		push ebx
		call _AIL_set_sample_type
		xor eax, eax
		mov edi, 10000h
		mov ax, word ptr [esi+4h]
		xor edx, edx
		sub edi, eax
		mov eax, 0f424000h
L8f7c3:
		div edi
		add esp, 0ch
		push eax
		push ebx
		call _AIL_set_sample_playback_rate
		add esp, 8h
		mov eax, dword ptr [esi]
		shr eax, 8h
		add esi, eax
		add esi, 4h
		push esi
		call L8f910
		add esp, 4h
		sub eax, 2h
		push eax
		lea eax, dword ptr [esi+6h]
		push eax
		push ebx
		call _AIL_set_sample_address
		add esp, 0ch
		test ebp, ebp
		je near ptr L8f8a2
		push ebx
		call _AIL_start_sample
		add esp, 4h
		jmp near ptr L8f8a2
		org	25b0h
L8f80c:
		cmp dword ptr [ebx+89ch], 0h
		je near ptr L8f8a7
		push esi
		call L8f910
		add esp, 4h
		sub eax, 0ch
		push eax
		lea eax, dword ptr [esi+10h]
		push eax
		push ebx
		call _AIL_set_sample_address
		add esp, 0ch
		mov ecx, dword ptr [esi+4h]
		push ecx
		push ebx
		call _AIL_set_sample_playback_rate
		mov ah, byte ptr [esi+9h]
		add esp, 8h
		cmp ah, 1h
		jne short L8f855
		cmp word ptr [esi+0ah], 0h
		jne short L8f855
		push 0h
		push 0h
		jmp short L8f88c
L8f855:
		cmp byte ptr [esi+9h], 2h
		jne short L8f868
		cmp word ptr [esi+0ah], 0h
		jne short L8f868
		push 0h
		push 2h
		jmp short L8f88c
L8f868:
		cmp byte ptr [esi+9h], 1h
		jne short L8f87b
		cmp word ptr [esi+0ah], 4h
		jne short L8f87b
		push 1h
		push 1h
		jmp short L8f88c
L8f87b:
		cmp byte ptr [esi+9h], 2h
		jne short L8f895
		cmp word ptr [esi+0ah], 4h
		jne short L8f895
		push 1h
		push 3h
L8f88c:
		push ebx
		call _AIL_set_sample_type
		add esp, 0ch
L8f895:
		test ebp, ebp
		je short L8f8a2
		push ebx
		call _AIL_start_sample
		add esp, 4h
L8f8a2:
		mov edi, 1h
L8f8a7:
		push esi
		call L8f910
		add eax, esi
		add eax, 4h
		add esp, 4h
		mov dword ptr [ebx+88ch], eax
		test edi, edi
		je near ptr L8f666
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2674h
L8f8d0:
		push ebx
		push esi
		mov esi, dword ptr [esp+0ch]
		cmp dword ptr [esi+888h], 0h
		je short L8f8e6
		push esi
		call dword ptr [esi+888h]
L8f8e6:
		cmp dword ptr [esi+8a0h], 0h
		jle short L8f8f8
		push esi
		call _AIL_release_sample_handle
		add esp, 4h
L8f8f8:
		mov dword ptr [esi+8a0h], 0ffffffffh
		pop esi
		pop ebx
		ret
		org	26b4h
L8f910:
		mov eax, dword ptr [esp+4h]
		mov eax, dword ptr [eax]
		shr eax, 8h
		ret
		org	2254h
L8f4b0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 4h
		xor edx, edx
		mov ebx, dword ptr [esp+18h]
		mov dword ptr [esp], edx
		add ebx, 0ch
		mov edx, offset Lc360c
		mov ebp, 4h
L8f4cd:
		mov ecx, ebp
		mov esi, edx
		mov edi, ebx
L8f4d3:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L8f4e1
		cmp al, 7ah
		ja short L8f4e1
		sub al, 20h
L8f4e1:
		cmp ah, 61h
		jb short L8f4ee
		cmp ah, 7ah
		ja short L8f4ee
		sub ah, 20h
L8f4ee:
		cmp al, ah
		jne short L8f4fd
		cmp al, 0h
		je short L8f4fd
		dec ecx
		je short L8f4fd
		inc esi
		inc edi
		jmp short L8f4d3
L8f4fd:
		setne al
		jbe short L8f504
		neg al
L8f504:
		test al, al
		je short L8f51a
		mov eax, dword ptr [ebx+4h]
		add eax, ebx
		mov ebx, dword ptr [ebx+4h]
		add eax, 8h
		and ebx, 1h
		add ebx, eax
		jmp short L8f4cd
L8f51a:
		mov dx, word ptr [ebx+0ah]
		xor ebp, ebp
		cmp dx, 2h
		jne short L8f52d
		mov dword ptr [esp], 2h
L8f52d:
		mov ax, word ptr [ebx+16h]
		; cmp ax,0x4
		db	66h,3dh,4h,0h
		jb short L8f553
		jbe short L8f541
		; cmp ax,0x10
		db	66h,3dh,10h,0h
		je short L8f545
		jmp short L8f553
L8f541:
		or byte ptr [esp], 4h
L8f545:
		mov dl, byte ptr [esp]
		or dl, 1h
		mov ebp, 1h
		mov byte ptr [esp], dl
L8f553:
		push ebp
		mov esi, dword ptr [esp+4h]
		push esi
		mov edi, dword ptr [esp+24h]
		push edi
		call _AIL_set_sample_type
		add esp, 0ch
		mov ebp, dword ptr [ebx+0ch]
		push ebp
		push edi
		call _AIL_set_sample_playback_rate
		add esp, 8h
		mov ebp, dword ptr [esp+18h]
		add ebp, 0ch
		mov edx, 4h
L8f57f:
		mov esi, offset Lc3614
		mov ecx, edx
		mov edi, ebp
L8f588:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L8f596
		cmp al, 7ah
		ja short L8f596
		sub al, 20h
L8f596:
		cmp ah, 61h
		jb short L8f5a3
		cmp ah, 7ah
		ja short L8f5a3
		sub ah, 20h
L8f5a3:
		cmp al, ah
		jne short L8f5b2
		cmp al, 0h
		je short L8f5b2
		dec ecx
		je short L8f5b2
		inc esi
		inc edi
		jmp short L8f588
L8f5b2:
		setne al
		jbe short L8f5b9
		neg al
L8f5b9:
		test al, al
		je short L8f5cf
		mov eax, dword ptr [ebp+4h]
		add eax, ebp
		mov ebp, dword ptr [ebp+4h]
		add eax, 8h
		and ebp, 1h
		add ebp, eax
		jmp short L8f57f
L8f5cf:
		test byte ptr [esp], 4h
		je short L8f5e9
		mov eax, dword ptr [ebx+12h]
		sar eax, 10h
		push eax
		mov edx, dword ptr [esp+20h]
		push edx
		call _AIL_set_sample_adpcm_block_size
		add esp, 8h
L8f5e9:
		mov ebx, dword ptr [ebp+4h]
		push ebx
		add ebp, 8h
		push ebp
		mov ecx, dword ptr [esp+24h]
		push ecx
		call _AIL_set_sample_address
		add esp, 0ch
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	23b4h
L8f610:
		push 1h
		mov edx, dword ptr [esp+8h]
		push edx
		call L8f658
		add esp, 8h
		ret 4h
		org	2064h
_AIL_API_allocate_file_sample:
		push ebx
		push esi
		push edi
		push ebp
		mov ebp, dword ptr [esp+18h]
		cmp dword ptr [Ld1b94], 0h
		jne short L8f2ee
		push offset L8f120
		push offset L8f920
		mov ebx, 1h
		call _AIL_vmm_lock_range
		add esp, 8h
		mov dword ptr [Ld1b94], ebx
L8f2ee:
		test ebp, ebp
		jne short L8f2f9
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8f2f9:
		mov ecx, 8h
		mov esi, offset Lc361c
		mov edi, ebp
L8f305:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L8f313
		cmp al, 7ah
		ja short L8f313
		sub al, 20h
L8f313:
		cmp ah, 61h
		jb short L8f320
		cmp ah, 7ah
		ja short L8f320
		sub ah, 20h
L8f320:
		cmp al, ah
		jne short L8f32f
		cmp al, 0h
		je short L8f32f
		dec ecx
		je short L8f32f
		inc esi
		inc edi
		jmp short L8f305
L8f32f:
		setne al
		jbe short L8f336
		neg al
L8f336:
		test al, al
		jne short L8f33e
		xor edi, edi
		jmp short L8f3a2
L8f33e:
		mov ecx, 4h
		mov esi, offset Lc3628
		lea edi, dword ptr [ebp+8h]
L8f34b:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L8f359
		cmp al, 7ah
		ja short L8f359
		sub al, 20h
L8f359:
		cmp ah, 61h
		jb short L8f366
		cmp ah, 7ah
		ja short L8f366
		sub ah, 20h
L8f366:
		cmp al, ah
		jne short L8f375
		cmp al, 0h
		je short L8f375
		dec ecx
		je short L8f375
		inc esi
		inc edi
		jmp short L8f34b
L8f375:
		setne al
		jbe short L8f37c
		neg al
L8f37c:
		test al, al
		je short L8f39d
		mov esi, offset Lc3630
		mov edi, offset _AIL_error
		mov edx, edi
L8f38c:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8f38c
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8f39d:
		mov edi, 1h
L8f3a2:
		mov ecx, dword ptr [esp+14h]
		push ecx
		call _AIL_allocate_sample_handle
		mov ebx, eax
		add esp, 4h
		mov esi, eax
		test eax, eax
		je near ptr L8f46a
		push eax
		call _AIL_init_sample
		add esp, 4h
		mov dword ptr [ebx+888h], 0h
		test edi, edi
		jbe short L8f3d9
		cmp edi, 1h
		je short L8f424
		jmp short L8f442
L8f3d9:
		xor eax, eax
		mov ax, word ptr [ebp+14h]
		add ebp, eax
		mov eax, dword ptr [esp+1ch]
		mov dword ptr [ebx+88ch], ebp
		mov dword ptr [ebx+898h], eax
		cmp eax, 0ffffffffh
		sete al
		push offset L8f610
		and eax, 0ffh
		mov dword ptr [ebx+8a0h], 1h
		push ebx
		mov dword ptr [ebx+89ch], eax
		call _AIL_register_EOS_callback
		add esp, 8h
		push 0h
		push ebx
		call L8f658
		jmp short L8f43f
L8f424:
		push offset L8f470
		push ebx
		mov dword ptr [ebx+8a0h], edi
		call _AIL_register_EOS_callback
		add esp, 8h
		push ebx
		push ebp
		call L8f4b0
L8f43f:
		add esp, 8h
L8f442:
		cmp dword ptr [esi+8a0h], 0ffffffffh
		jne short L8f468
		mov esi, offset Lc3658
		mov edi, offset _AIL_error
		mov edx, edi
L8f457:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8f457
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L8f468:
		mov eax, esi
L8f46a:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2214h
L8f470:
		push esi
		mov esi, dword ptr [esp+8h]
		cmp dword ptr [esi+888h], 0h
		je short L8f485
		push esi
		call dword ptr [esi+888h]
L8f485:
		cmp dword ptr [esi+8a0h], 0h
		jle short L8f497
		push esi
		call _AIL_release_sample_handle
		add esp, 4h
L8f497:
		mov dword ptr [esi+8a0h], 0ffffffffh
		pop esi
		ret 4h
		org	1f14h
_AIL_API_set_sample_file:
		push ebx
		push esi
		push edi
		mov ebx, dword ptr [esp+10h]
		mov edx, dword ptr [esp+14h]
		test edx, edx
		jne short L8f185
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
L8f185:
		mov ecx, 8h
		mov esi, offset Lc361c
		mov edi, edx
L8f191:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L8f19f
		cmp al, 7ah
		ja short L8f19f
		sub al, 20h
L8f19f:
		cmp ah, 61h
		jb short L8f1ac
		cmp ah, 7ah
		ja short L8f1ac
		sub ah, 20h
L8f1ac:
		cmp al, ah
		jne short L8f1bb
		cmp al, 0h
		je short L8f1bb
		dec ecx
		je short L8f1bb
		inc esi
		inc edi
		jmp short L8f191
L8f1bb:
		setne al
		jbe short L8f1c2
		neg al
L8f1c2:
		test al, al
		jne short L8f1ca
		xor eax, eax
		jmp short L8f22d
L8f1ca:
		mov ecx, 4h
		mov esi, offset Lc3628
		lea edi, dword ptr [edx+8h]
L8f1d7:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L8f1e5
		cmp al, 7ah
		ja short L8f1e5
		sub al, 20h
L8f1e5:
		cmp ah, 61h
		jb short L8f1f2
		cmp ah, 7ah
		ja short L8f1f2
		sub ah, 20h
L8f1f2:
		cmp al, ah
		jne short L8f201
		cmp al, 0h
		je short L8f201
		dec ecx
		je short L8f201
		inc esi
		inc edi
		jmp short L8f1d7
L8f201:
		setne al
		jbe short L8f208
		neg al
L8f208:
		test al, al
		je short L8f228
		mov esi, offset Lc3678
		mov edi, offset _AIL_error
		mov edx, edi
L8f218:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8f218
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
L8f228:
		mov eax, 1h
L8f22d:
		test eax, eax
		jbe short L8f238
		cmp eax, 1h
		je short L8f275
		jmp short L8f289
L8f238:
		xor eax, eax
		mov ax, word ptr [edx+14h]
		add edx, eax
		mov eax, dword ptr [esp+18h]
		mov dword ptr [ebx+88ch], edx
		mov dword ptr [ebx+898h], eax
		cmp eax, 0ffffffffh
		sete al
		push 0h
		and eax, 0ffh
		mov dword ptr [ebx+8a0h], 0h
		push ebx
		mov dword ptr [ebx+89ch], eax
		call L8f658
		jmp short L8f286
L8f275:
		push ebx
		push edx
		mov dword ptr [ebx+8a0h], 0h
		call L8f4b0
L8f286:
		add esp, 8h
L8f289:
		cmp dword ptr [ebx+8a0h], 0ffffffffh
		jne short L8f2ae
		mov esi, offset Lc36a0
		mov edi, offset _AIL_error
		mov edx, edi
L8f29e:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L8f29e
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
L8f2ae:
		mov eax, 1h
		pop edi
		pop esi
		pop ebx
		ret
		org	1ec4h
L8f120:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1b94], 0h
		je short L8f146
		push offset L8f120
		push offset L8f920
		xor ebx, ebx
		call _AIL_vmm_unlock_range
		add esp, 8h
		mov dword ptr [Ld1b94], ebx
L8f146:
		pop edx
		pop ecx
		pop ebx
		ret
		org	1ef4h
_AIL_API_register_EOF_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8f16b
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+888h]
		mov dword ptr [eax+888h], ebx
		mov eax, edx
L8f16b:
		pop ebx
		ret
		org	26f4h
L8f950:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1c1c], 0h
		je near ptr L8fa4f
		push offset L8f950
		push offset L93100
		call _AIL_vmm_unlock_range
		add esp, 8h
		push 80h
		push offset Ld1b98
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset Ld1c18
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc7c
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc80
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc88
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc94
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc8c
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc90
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc78
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc6c
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc74
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc70
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc64
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fc68
		xor ebx, ebx
		call _AIL_vmm_unlock
		add esp, 8h
		mov dword ptr [Ld1c1c], ebx
L8fa4f:
		pop edx
		pop ecx
		pop ebx
		ret
		org	2804h
_AIL_API_send_sysex_message:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 8h
		mov ebp, dword ptr [esp+1ch]
		mov esi, dword ptr [esp+20h]
		mov edx, dword ptr [ebp+18h]
		inc edx
		lea eax, dword ptr [esi+1h]
		mov dword ptr [ebp+18h], edx
		mov dword ptr [esp], eax
		mov eax, esp
		push eax
		call L92dd0
		add esp, 4h
		mov ebx, dword ptr [esp]
		push ebp
		sub ebx, esi
		mov dword ptr [esp+8h], ebp
		add ebx, eax
		call L93050
		add esp, 4h
		cmp ebx, 200h
		jbe short L8faaa
		mov ecx, 200h
		jmp short L8faac
L8faaa:
		mov ecx, ebx
L8faac:
		mov edi, dword ptr [esp+4h]
		mov edi, dword ptr [edi+0ch]
		add edi, 100h
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov ebx, dword ptr [esp+4h]
		mov ecx, dword ptr [ebx+1ach]
		inc ecx
		push ebx
		mov dword ptr [ebx+1ach], ecx
		call L93050
		mov esi, dword ptr [ebp+18h]
		dec esi
		add esp, 4h
		mov dword ptr [ebp+18h], esi
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2894h
_AIL_API_send_channel_voice_message:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 0ch
		mov edx, dword ptr [esp+20h]
		mov eax, dword ptr [esp+24h]
		mov ebp, dword ptr [esp+28h]
		mov edi, dword ptr [esp+30h]
		mov esi, edx
		test edx, edx
		jne short L8fb18
		test eax, eax
		je near ptr L8fbe4
		mov esi, dword ptr [eax+4h]
L8fb18:
		inc dword ptr [esi+18h]
		test eax, eax
		jne near ptr L8fb8e
		mov eax, ebp
		and eax, 0f0h
		cmp eax, 0b0h
		jne short L8fb5f
		cmp dword ptr [esp+2ch], 7h
		jne short L8fb5f
		mov edx, dword ptr [esi+1b4h]
		imul edx, edi
		mov edi, 7fh
		mov eax, edx
		sar edx, 1fh
		idiv edi
		mov edi, eax
		cmp eax, 7fh
		jle short L8fb59
		mov edi, 7fh
L8fb59:
		test edi, edi
		jge short L8fb5f
		xor edi, edi
L8fb5f:
		cmp dword ptr [esi+1a4h], 0h
		je short L8fb7c
		push esi
		push 0h
		push ebp
		mov edx, dword ptr [esp+38h]
		push edx
		push edi
		call dword ptr [esi+1a4h]
		test eax, eax
		jne short L8fba0
L8fb7c:
		push edi
		mov ebx, dword ptr [esp+30h]
		push ebx
		push ebp
		push esi
		call L92ed0
		add esp, 10h
		jmp short L8fba0
L8fb8e:
		push 0h
		push edi
		mov ebx, dword ptr [esp+34h]
		push ebx
		push ebp
		push eax
		call L92440
		add esp, 14h
L8fba0:
		cmp dword ptr [esi+1ach], 0h
		jle short L8fbe1
		mov ax, word ptr [esi+1ach]
		push 0h
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 502h
		mov edi, dword ptr [esi+4h]
		push edi
		call _AIL_call_driver
		mov dword ptr [esi+1ach], 0h
		add esp, 10h
		mov dword ptr [esi+1b0h], 0h
L8fbe1:
		dec dword ptr [esi+18h]
L8fbe4:
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2994h
_AIL_API_true_sequence_channel:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		jne short L8fbfb
		xor eax, eax
		ret
L8fbfb:
		mov eax, dword ptr [esp+8h]
		mov eax, dword ptr [edx+eax*4+94h]
		inc eax
		ret
		org	29b4h
_AIL_API_map_sequence_channel:
		push ebx
		mov eax, dword ptr [esp+8h]
		mov ebx, dword ptr [esp+10h]
		test eax, eax
		je short L8fc41
		mov edx, dword ptr [esp+0ch]
		lea ecx, dword ptr [ebx-1h]
		mov dword ptr [eax+edx*4+94h], ecx
		shl ebx, 2h
		mov edx, dword ptr [eax+4h]
		add edx, ebx
		cmp dword ptr [edx+20h], 1h
		jne short L8fc41
		cmp eax, dword ptr [edx+60h]
		je short L8fc41
		mov dword ptr [edx+60h], eax
L8fc41:
		pop ebx
		ret
		org	29f4h
_AIL_API_release_channel:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 8h
		mov ebp, dword ptr [esp+20h]
		dec ebp
		mov edx, dword ptr [esp+1ch]
		lea eax, dword ptr [ebp*4+0h]
		add eax, edx
		mov ebx, dword ptr [eax+24h]
		cmp ebx, 1h
		jne near ptr L8fd5a
		add dword ptr [edx+18h], ebx
		mov ebx, dword ptr [eax+124h]
		mov dword ptr [eax+24h], ebx
		mov ebx, dword ptr [eax+0a4h]
		push 0h
		mov dword ptr [eax+0e4h], ebx
		mov eax, ebp
		push 40h
		or al, 0b0h
		push eax
		push edx
		mov esi, edx
		call L92ed0
		mov eax, esi
		add esp, 10h
		mov eax, dword ptr [eax+20h]
		mov esi, dword ptr [esi+1ch]
		mov dword ptr [esp+4h], eax
		test eax, eax
		je near ptr L8fd28
		lea eax, dword ptr [esi+80h]
		mov dword ptr [esp], eax
L8fcbe:
		cmp dword ptr [esi+8h], 1h
		je short L8fd09
		mov edi, dword ptr [esp]
		mov ebx, esi
L8fcc9:
		mov edx, dword ptr [ebx+55ch]
		cmp edx, 0ffffffffh
		je short L8fd02
		mov eax, edx
		cmp ebp, dword ptr [esi+eax*4+98h]
		jne short L8fd02
		push 0h
		push 0h
		mov eax, dword ptr [ebx+5dch]
		push eax
		mov eax, edx
		or al, 80h
		push eax
		push esi
		call L92440
		add esp, 14h
		mov dword ptr [ebx+55ch], 0ffffffffh
L8fd02:
		add ebx, 4h
		cmp ebx, edi
		jne short L8fcc9
L8fd09:
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [esp]
		add esi, 71ch
		dec eax
		add edx, 71ch
		mov dword ptr [esp+4h], eax
		mov dword ptr [esp], edx
		test eax, eax
		jne short L8fcbe
L8fd28:
		mov ecx, dword ptr [esp+1ch]
		lea eax, dword ptr [ebp*4+0h]
		add eax, ecx
		mov esi, dword ptr [eax+0a4h]
		test esi, esi
		je short L8fd53
		mov edi, dword ptr [esi+8h]
		mov eax, esi
		cmp edi, 1h
		je short L8fd53
		push ebp
		push esi
		call L920a0
		add esp, 8h
L8fd53:
		mov eax, dword ptr [esp+1ch]
		dec dword ptr [eax+18h]
L8fd5a:
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2b14h
_AIL_API_lock_channel:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 8h
		mov eax, dword ptr [esp+1ch]
		mov edi, 0ffffffffh
		mov esi, 7fffffffh
		mov edx, dword ptr [eax+18h]
		add eax, 20h
		inc edx
		mov ebx, 8h
		mov dword ptr [eax-8h], edx
		mov ebp, 1h
L8fd99:
		cmp ebx, 9h
		je short L8fdb8
		mov ecx, dword ptr [eax+24h]
		cmp ebp, ecx
		je short L8fdb8
		cmp ecx, 2h
		je short L8fdb8
		mov ecx, dword ptr [eax+164h]
		cmp esi, ecx
		jle short L8fdb8
		mov esi, ecx
		mov edi, ebx
L8fdb8:
		dec ebx
		sub eax, 4h
		cmp ebx, 1h
		jge short L8fd99
		cmp edi, 0ffffffffh
		jne short L8fdf8
		mov eax, dword ptr [esp+1ch]
		mov ebx, 8h
		add eax, 20h
		mov ebp, 1h
L8fdd7:
		cmp ebx, 9h
		je short L8fdef
		cmp ebp, dword ptr [eax+24h]
		je short L8fdef
		mov ecx, dword ptr [eax+164h]
		cmp esi, ecx
		jle short L8fdef
		mov esi, ecx
		mov edi, ebx
L8fdef:
		dec ebx
		sub eax, 4h
		cmp ebx, 1h
		jge short L8fdd7
L8fdf8:
		cmp edi, 0ffffffffh
		jne short L8fe0f
		mov ebx, dword ptr [esp+1ch]
		mov edx, dword ptr [ebx+18h]
		dec edx
		xor eax, eax
		mov dword ptr [ebx+18h], edx
		jmp near ptr L8fee0
L8fe0f:
		push 0h
		mov eax, edi
		push 40h
		or al, 0b0h
		push eax
		mov esi, dword ptr [esp+28h]
		push esi
		call L92ed0
		add esp, 10h
		mov eax, dword ptr [esi+20h]
		mov dword ptr [esp+4h], eax
		mov esi, dword ptr [esi+1ch]
		test eax, eax
		je near ptr L8fea6
		lea eax, dword ptr [esi+80h]
		mov dword ptr [esp], eax
L8fe40:
		cmp dword ptr [esi+8h], 1h
		je short L8fe87
		mov ebp, dword ptr [esp]
		mov ebx, esi
L8fe4b:
		mov eax, dword ptr [ebx+55ch]
		cmp eax, 0ffffffffh
		je short L8fe80
		cmp edi, dword ptr [esi+eax*4+98h]
		jne short L8fe80
		push 0h
		push 0h
		mov ecx, dword ptr [ebx+5dch]
		push ecx
		or al, 80h
		push eax
		push esi
		call L92440
		add esp, 14h
		mov dword ptr [ebx+55ch], 0ffffffffh
L8fe80:
		add ebx, 4h
		cmp ebx, ebp
		jne short L8fe4b
L8fe87:
		mov ebx, dword ptr [esp+4h]
		mov ecx, dword ptr [esp]
		add esi, 71ch
		dec ebx
		add ecx, 71ch
		mov dword ptr [esp+4h], ebx
		mov dword ptr [esp], ecx
		test ebx, ebx
		jne short L8fe40
L8fea6:
		mov edx, dword ptr [esp+1ch]
		lea eax, dword ptr [edi*4+0h]
		add eax, edx
		mov dword ptr [eax+64h], 0h
		mov ebx, dword ptr [eax+24h]
		mov dword ptr [eax+24h], 1h
		mov dword ptr [eax+124h], ebx
		mov ebx, dword ptr [eax+0e4h]
		mov dword ptr [eax+0a4h], ebx
		mov ebx, dword ptr [edx+18h]
		dec ebx
		lea eax, dword ptr [edi+1h]
		mov dword ptr [edx+18h], ebx
L8fee0:
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2c94h
_AIL_API_register_ICA_array:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L8feff
		mov edx, dword ptr [esp+8h]
		mov dword ptr [eax+1ch], edx
L8feff:
		ret
		org	2ca4h
_AIL_API_sequence_user_data:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		jne short L8ff0b
		xor eax, eax
		ret
L8ff0b:
		mov eax, dword ptr [esp+8h]
		mov eax, dword ptr [edx+eax*4+6dch]
		ret
		org	2cc4h
_AIL_API_set_sequence_user_data:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		je short L8ff3b
		mov eax, dword ptr [esp+8h]
		shl eax, 2h
		add eax, edx
		mov edx, dword ptr [esp+0ch]
		mov dword ptr [eax+6dch], edx
L8ff3b:
		ret
		org	2ce4h
_AIL_API_register_timbre_callback:
		push ebx
		mov edx, dword ptr [esp+8h]
		mov ebx, dword ptr [esp+0ch]
		mov eax, dword ptr [edx+1a8h]
		mov dword ptr [edx+1a8h], ebx
		pop ebx
		ret
		org	2d04h
_AIL_API_register_event_callback:
		push ebx
		mov edx, dword ptr [esp+8h]
		mov ebx, dword ptr [esp+0ch]
		mov eax, dword ptr [edx+1a4h]
		mov dword ptr [edx+1a4h], ebx
		pop ebx
		ret
		org	2d24h
_AIL_API_register_beat_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8ff95
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+28h]
		mov dword ptr [eax+28h], ebx
		mov eax, edx
L8ff95:
		pop ebx
		ret
		org	2d44h
_AIL_API_register_sequence_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8ffb5
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+2ch]
		mov dword ptr [eax+2ch], ebx
		mov eax, edx
L8ffb5:
		pop ebx
		ret
		org	2d64h
_AIL_API_register_trigger_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8ffd5
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+24h]
		mov dword ptr [eax+24h], ebx
		mov eax, edx
L8ffd5:
		pop ebx
		ret
		org	2d84h
_AIL_API_register_prefix_callback:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L8fff5
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax+20h]
		mov dword ptr [eax+20h], ebx
		mov eax, edx
L8fff5:
		pop ebx
		ret
		org	4424h
L91680:
		; push ebx
		db	53h
		push esi
		push edi
		push ebp
		mov edi, dword ptr [esp+14h]
		mov edx, dword ptr [edi+20h]
		xor ebx, ebx
		test edx, edx
		jle short L916af
		xor esi, esi
L91693:
		mov eax, dword ptr [edi+1ch]
		add eax, esi
		push eax
		inc ebx
		call _AIL_end_sequence
		add esi, 71ch
		mov ecx, dword ptr [edi+20h]
		add esp, 4h
		cmp ebx, ecx
		jl short L91693
L916af:
		mov esi, dword ptr [edi+10h]
		push esi
		call _AIL_release_timer_handle
		add esp, 4h
		mov ebp, dword ptr [edi+1ch]
		push ebp
		call L703b0
		add esp, 4h
		push edi
		call L703b0
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	4484h
L916e0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov ebp, dword ptr [esp+2ch]
		mov esi, dword ptr [esp+30h]
		mov ecx, 6h
		mov edi, esp
		rep movsd
		mov eax, dword ptr [ebp+4h]
		mov eax, dword ptr [eax+10h]
		cmp word ptr [eax+10h], 0h
		jbe near ptr L91787
		mov edx, dword ptr [eax+0ch]
		mov ebx, dword ptr [eax+0ch]
		mov eax, dword ptr [esp-2h]
		shr edx, 10h
		and ebx, 0ffffh
		shl edx, 4h
		sar eax, 10h
		add ebx, edx
		cmp eax, 1h
		jge short L91730
		mov ax, word ptr [ebx]
		mov word ptr [esp], ax
L91730:
		mov eax, dword ptr [esp]
		sar eax, 10h
		cmp eax, 1h
		jge short L91744
		mov ax, word ptr [ebx+2h]
		mov word ptr [esp+2h], ax
L91744:
		mov eax, dword ptr [esp+2h]
		sar eax, 10h
		cmp eax, 1h
		jge short L91759
		mov ax, word ptr [ebx+4h]
		mov word ptr [esp+4h], ax
L91759:
		mov eax, dword ptr [esp+4h]
		sar eax, 10h
		cmp eax, 1h
		jge short L9176e
		mov ax, word ptr [ebx+6h]
		mov word ptr [esp+6h], ax
L9176e:
		xor eax, eax
L91770:
		cmp dword ptr [esp+eax*1+8h], 1h
		jge short L9177f
		mov edx, dword ptr [ebx+eax*1+8h]
		mov dword ptr [esp+eax*1+8h], edx
L9177f:
		add eax, 4h
		cmp eax, 10h
		jne short L91770
L91787:
		mov eax, dword ptr [ebp+4h]
		mov esi, dword ptr [eax+10h]
		mov ecx, 6h
		push 0h
		lea edi, dword ptr [esi+16h]
		lea esi, dword ptr [esp+4h]
		push 0h
		rep movsd
		push 304h
		mov ebx, dword ptr [ebp+4h]
		push ebx
		call _AIL_call_driver
		add esp, 10h
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3bc4h
_AIL_API_install_MDI_driver_image:
		push ebx
		push esi
		mov edx, dword ptr [esp+10h]
		push edx
		mov ebx, dword ptr [esp+10h]
		push ebx
		call _AIL_install_driver
		mov ebx, eax
		add esp, 8h
		test eax, eax
		je short L90e59
		mov ecx, dword ptr [esp+14h]
		push ecx
		push eax
		call L90fb0
		add esp, 8h
		mov esi, eax
		test eax, eax
		jne short L90e57
		push ebx
		call _AIL_uninstall_driver
		add esp, 4h
L90e57:
		mov eax, esi
L90e59:
		pop esi
		pop ebx
		ret
		org	3b24h
_AIL_API_uninstall_MDI_driver:
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [eax+4h]
		push edx
		call _AIL_uninstall_driver
		add esp, 4h
		ret
		org	3894h
_AIL_API_release_sequence_handle:
		push ebx
		mov ebx, dword ptr [esp+8h]
		test ebx, ebx
		je short L90b09
		push ebx
		call _AIL_stop_sequence
		add esp, 4h
		mov dword ptr [ebx+8h], 1h
L90b09:
		pop ebx
		ret
		org	30c4h
_AIL_API_timbre_status:
		sub esp, 0ch
		mov eax, dword ptr [esp+14h]
		mov edx, dword ptr [esp+18h]
		shl eax, 8h
		push 0h
		or edx, eax
		lea eax, dword ptr [esp+4h]
		push eax
		mov eax, dword ptr [esp+18h]
		mov word ptr [esp+0ch], dx
		push 504h
		mov edx, dword ptr [eax+4h]
		push edx
		call _AIL_call_driver
		add esp, 10h
		add esp, 0ch
		ret
		org	3104h
_AIL_API_XMIDI_master_volume:
		mov eax, dword ptr [esp+4h]
		mov eax, dword ptr [eax+1b4h]
		ret
		org	3114h
_AIL_API_set_XMIDI_master_volume:
		push ebx
		push esi
		push edi
		mov edi, dword ptr [esp+10h]
		mov ebx, dword ptr [esp+14h]
		cmp ebx, dword ptr [edi+1b4h]
		je short L903b3
		mov dword ptr [edi+1b4h], ebx
		inc dword ptr [edi+18h]
		mov esi, dword ptr [edi+20h]
		mov ebx, dword ptr [edi+1ch]
		test esi, esi
		je short L903b0
L90396:
		cmp dword ptr [ebx+8h], 4h
		jne short L903a5
		push ebx
		call L91f80
		add esp, 4h
L903a5:
		dec esi
		add ebx, 71ch
		test esi, esi
		jne short L90396
L903b0:
		dec dword ptr [edi+18h]
L903b3:
		pop edi
		pop esi
		pop ebx
		ret
		org	3164h
_AIL_API_sequence_volume:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L903c9
		ret
L903c9:
		mov eax, dword ptr [eax+3ch]
		ret
		org	3174h
_AIL_API_sequence_tempo:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L903d9
		ret
L903d9:
		mov eax, dword ptr [eax+4ch]
		ret
		org	3184h
_AIL_API_sequence_loop_count:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L903ee
		mov eax, 0ffffffffh
		ret
L903ee:
		mov eax, dword ptr [eax+30h]
		ret
		org	2eb4h
_AIL_API_channel_notes:
		push ebx
		mov ecx, dword ptr [esp+8h]
		test ecx, ecx
		jne short L9011d
		xor eax, eax
		pop ebx
		ret
L9011d:
		mov ebx, dword ptr [esp+0ch]
		mov eax, ecx
		xor edx, edx
		dec ebx
		add ecx, 40h
L90129:
		cmp ebx, dword ptr [eax+55ch]
		jne short L90132
		inc edx
L90132:
		add eax, 4h
		cmp eax, ecx
		jne short L90129
		mov eax, edx
		pop ebx
		ret
		org	31a4h
_AIL_API_sequence_status:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L90409
		ret
L90409:
		mov eax, dword ptr [eax+8h]
		ret
		org	2ee4h
_AIL_API_controller_value:
		push ebx
		mov edx, dword ptr [esp+8h]
		test edx, edx
		jne short L90150
		mov eax, 0ffffffffh
		pop ebx
		ret
L90150:
		mov eax, dword ptr [esp+0ch]
		mov ebx, dword ptr [esp+10h]
		dec eax
		push ebx
		or al, 0b0h
		push eax
		lea eax, dword ptr [edx+0d8h]
		push eax
		call L92a80
		add esp, 0ch
		pop ebx
		ret
		org	31b4h
_AIL_API_set_sequence_volume:
		push ebx
		push esi
		push ebp
		mov ebx, dword ptr [esp+10h]
		mov edx, dword ptr [esp+18h]
		test ebx, ebx
		je short L90489
		mov eax, dword ptr [ebx+4h]
		inc dword ptr [eax+18h]
		mov eax, dword ptr [esp+14h]
		mov dword ptr [ebx+40h], eax
		mov eax, dword ptr [ebx+3ch]
		mov esi, dword ptr [ebx+40h]
		cmp eax, esi
		jne short L90440
		mov eax, dword ptr [ebx+4h]
		dec dword ptr [eax+18h]
		pop ebp
		pop esi
		pop ebx
		ret
L90440:
		test edx, edx
		jne short L90449
		mov dword ptr [ebx+3ch], esi
		jmp short L90476
L90449:
		mov eax, edx
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add edx, eax
		mov eax, dword ptr [ebx+3ch]
		sub eax, esi
		shl edx, 3h
		test eax, eax
		jge short L90463
		neg eax
L90463:
		mov ecx, eax
		mov eax, edx
		sar edx, 1fh
		idiv ecx
		mov dword ptr [ebx+44h], 0h
		mov dword ptr [ebx+48h], eax
L90476:
		push ebx
		call L91f80
		mov eax, dword ptr [ebx+4h]
		mov ebp, dword ptr [eax+18h]
		dec ebp
		add esp, 4h
		mov dword ptr [eax+18h], ebp
L90489:
		pop ebp
		pop esi
		pop ebx
		ret
		org	2f14h
_AIL_API_active_sequence_count:
		push ebx
		push esi
		mov ecx, dword ptr [esp+0ch]
		mov edx, dword ptr [ecx+20h]
		xor ebx, ebx
		xor eax, eax
		test edx, edx
		jle short L90199
		mov edx, dword ptr [ecx+1ch]
L90184:
		cmp dword ptr [edx+8h], 4h
		jne short L9018b
		inc ebx
L9018b:
		inc eax
		mov esi, dword ptr [ecx+20h]
		add edx, 71ch
		cmp eax, esi
		jl short L90184
L90199:
		mov eax, ebx
		pop esi
		pop ebx
		ret
		org	3234h
_AIL_API_set_sequence_tempo:
		push ebx
		push esi
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [esp+14h]
		test ebx, ebx
		je short L904f1
		mov eax, dword ptr [ebx+4h]
		inc dword ptr [eax+18h]
		mov eax, dword ptr [esp+10h]
		mov dword ptr [ebx+50h], eax
		mov eax, dword ptr [ebx+4ch]
		mov esi, dword ptr [ebx+50h]
		cmp eax, esi
		je short L904eb
		test edx, edx
		jne short L904be
		mov dword ptr [ebx+4ch], esi
		jmp short L904eb
L904be:
		mov eax, edx
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add edx, eax
		mov eax, dword ptr [ebx+4ch]
		sub eax, esi
		shl edx, 3h
		test eax, eax
		jge short L904d8
		neg eax
L904d8:
		mov ecx, eax
		mov eax, edx
		sar edx, 1fh
		idiv ecx
		mov dword ptr [ebx+54h], 0h
		mov dword ptr [ebx+58h], eax
L904eb:
		mov eax, dword ptr [ebx+4h]
		dec dword ptr [eax+18h]
L904f1:
		pop esi
		pop ebx
		ret
		org	2f44h
_AIL_API_unprotect_timbre:
		sub esp, 0ch
		mov eax, dword ptr [esp+14h]
		mov edx, dword ptr [esp+18h]
		shl eax, 8h
		push 0h
		or edx, eax
		lea eax, dword ptr [esp+4h]
		mov word ptr [esp+8h], dx
		push eax
		xor edx, edx
		mov eax, dword ptr [esp+18h]
		mov word ptr [esp+0eh], dx
		push 505h
		mov edx, dword ptr [eax+4h]
		push edx
		call _AIL_call_driver
		add esp, 10h
		add esp, 0ch
		ret
		org	32a4h
_AIL_API_set_sequence_loop_count:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L9050f
		mov edx, dword ptr [esp+8h]
		mov dword ptr [eax+30h], edx
L9050f:
		ret
		org	2f84h
_AIL_API_protect_timbre:
		sub esp, 0ch
		mov eax, dword ptr [esp+14h]
		mov edx, dword ptr [esp+18h]
		shl eax, 8h
		push 0h
		or edx, eax
		lea eax, dword ptr [esp+4h]
		mov word ptr [esp+8h], dx
		mov edx, 1h
		push eax
		mov eax, dword ptr [esp+18h]
		mov word ptr [esp+0eh], dx
		push 505h
		mov edx, dword ptr [eax+4h]
		push edx
		call _AIL_call_driver
		add esp, 10h
		add esp, 0ch
		ret
		org	32b4h
_AIL_API_end_sequence:
		push ebx
		push esi
		mov ebx, dword ptr [esp+0ch]
		test ebx, ebx
		je short L90542
		mov edx, dword ptr [ebx+8h]
		cmp edx, 1h
		je short L90542
		cmp edx, 2h
		je short L90542
		push ebx
		call _AIL_stop_sequence
		add esp, 4h
		mov esi, dword ptr [ebx+2ch]
		mov dword ptr [ebx+8h], 2h
		test esi, esi
		je short L90542
		push ebx
		call dword ptr [ebx+2ch]
L90542:
		pop esi
		pop ebx
		ret
		org	32f4h
_AIL_API_resume_sequence:
		push ebx
		push esi
		push edi
		push ebp
		mov edi, dword ptr [esp+14h]
		test edi, edi
		je short L905ab
		cmp dword ptr [edi+8h], 8h
		jne short L905ab
		mov esi, edi
		mov ebp, dword ptr [edi+4h]
		xor ebx, ebx
L90569:
		cmp dword ptr [esi+198h], 40h
		jl short L90589
		push ebp
		call _AIL_lock_channel
		dec eax
		add esp, 4h
		cmp eax, 0ffffffffh
		jne short L90583
		mov eax, ebx
L90583:
		mov dword ptr [esi+98h], eax
L90589:
		inc ebx
		add esi, 4h
		cmp ebx, 10h
		jl short L90569
		xor ebx, ebx
L90594:
		push ebx
		push edi
		call L920a0
		inc ebx
		add esp, 8h
		cmp ebx, 10h
		jl short L90594
		mov dword ptr [edi+8h], 4h
L905ab:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	4564h
L917c0:
		push esi
		push edi
		push ebp
		sub esp, 10h
		mov eax, dword ptr [esp+20h]
		mov edx, dword ptr [eax+18h]
		mov dword ptr [esp+0ch], eax
		test edx, edx
		jne near ptr L91f6a
		cmp dword ptr [Ld1c18], 0h
		jne near ptr L91f6a
		mov ecx, 1h
		mov ebx, dword ptr [eax+20h]
		mov dword ptr [Ld1c18], ecx
		mov eax, dword ptr [eax+1ch]
		mov dword ptr [L11fc88], ebx
		mov dword ptr [L11fc7c], eax
		test ebx, ebx
		je near ptr L91f15
L9180a:
		mov eax, dword ptr [L11fc7c]
		cmp dword ptr [eax+8h], 4h
		jne near ptr L91ef1
		mov edx, dword ptr [eax+38h]
		mov ebx, dword ptr [eax+4ch]
		mov ecx, dword ptr [eax+5ch]
		xor ebp, ebp
		inc edx
		add ecx, ebx
		mov dword ptr [eax+38h], edx
		mov dword ptr [L11fc94], ebp
		mov dword ptr [eax+5ch], ecx
L91833:
		mov eax, dword ptr [L11fc7c]
		mov esi, dword ptr [eax+5ch]
		cmp esi, 64h
		jl near ptr L91e29
		lea ebx, dword ptr [esi-64h]
		mov ecx, dword ptr [eax+558h]
		mov dword ptr [eax+5ch], ebx
		test ecx, ecx
		jle near ptr L918eb
		xor esi, esi
		mov dword ptr [L11fc80], esi
		mov edi, 0ffffffffh
L91865:
		mov eax, dword ptr [L11fc80]
		mov ebx, dword ptr [L11fc7c]
		shl eax, 2h
		add eax, ebx
		cmp edi, dword ptr [eax+55ch]
		je short L918d5
		mov ebp, dword ptr [eax+65ch]
		add ebp, edi
		mov dword ptr [eax+65ch], ebp
		cmp esi, ebp
		jl short L918d5
		push esi
		mov eax, dword ptr [L11fc80]
		push esi
		mov ecx, dword ptr [ebx+eax*4+5dch]
		mov eax, dword ptr [ebx+eax*4+55ch]
		push ecx
		or al, 80h
		push eax
		push ebx
		call L92440
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [L11fc80]
		mov dword ptr [eax+ebx*4+55ch], edi
		mov ebp, dword ptr [eax+558h]
		add ebp, edi
		add esp, 14h
		mov dword ptr [eax+558h], ebp
		cmp esi, ebp
		je short L918eb
L918d5:
		mov ebx, dword ptr [L11fc80]
		inc ebx
		mov dword ptr [L11fc80], ebx
		cmp ebx, 20h
		jl near ptr L91865
L918eb:
		mov eax, dword ptr [L11fc7c]
		mov esi, dword ptr [eax+34h]
		dec esi
		mov dword ptr [eax+34h], esi
		test esi, esi
		jg near ptr L91d9c
L918ff:
		cmp dword ptr [L11fc94], 0h
		jne near ptr L91d7a
		mov ebx, dword ptr [L11fc7c]
		mov ebp, dword ptr [ebx+18h]
		xor eax, eax
		mov al, byte ptr [ebp+0h]
		mov dword ptr [L11fc6c], eax
		cmp eax, 80h
		jb near ptr L91d7a
		cmp eax, 0f7h
		jb short L91943
		jbe near ptr L91b2f
		cmp eax, 0ffh
		je short L91953
		jmp near ptr L91bce
L91943:
		cmp eax, 0f0h
		je near ptr L91b2f
		jmp near ptr L91bce
L91953:
		add ebp, 2h
		xor eax, eax
		add ebx, 18h
		mov al, byte ptr [ebp-1h]
		push ebx
		mov dword ptr [L11fc74], eax
		mov dword ptr [ebx], ebp
		call L92dd0
		mov dword ptr [L11fc70], eax
		mov eax, dword ptr [L11fc74]
		add esp, 4h
		cmp eax, 51h
		jb short L91991
		jbe near ptr L91a34
		cmp eax, 58h
		je near ptr L91a7b
		jmp near ptr L91b1c
L91991:
		cmp eax, 2fh
		jne near ptr L91b1c
		mov eax, dword ptr [L11fc7c]
		mov ebp, 1h
		mov edx, dword ptr [eax+30h]
		mov dword ptr [L11fc94], ebp
		test edx, edx
		je short L919ba
		mov ebx, edx
		sub ebx, ebp
		mov dword ptr [eax+30h], ebx
		je short L919f8
L919ba:
		mov eax, dword ptr [L11fc7c]
		mov dword ptr [eax+60h], 0h
		mov dword ptr [eax+64h], 0ffffffffh
		mov ebx, dword ptr [eax+14h]
		mov dword ptr [eax+70h], 0h
		add ebx, 8h
		mov edi, dword ptr [eax+28h]
		mov dword ptr [eax+18h], ebx
		test edi, edi
		je near ptr L91b1c
		mov ebp, dword ptr [eax+4h]
		push ebp
		push eax
		push 0h
		mov ebx, eax
		push 0h
		jmp near ptr L91b19
L919f8:
		push eax
		mov dword ptr [eax+30h], ebp
		call _AIL_stop_sequence
		mov eax, dword ptr [L11fc7c]
		add esp, 4h
		mov esi, dword ptr [eax+2ch]
		mov dword ptr [eax+8h], 2h
		test esi, esi
		je near ptr L91b1c
		mov ebx, eax
		push eax
		call dword ptr [ebx+2ch]
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [L11fc70]
		add dword ptr [eax+18h], ebx
		jmp near ptr L918ff
L91a34:
		mov ebx, dword ptr [L11fc7c]
		mov eax, dword ptr [ebx+18h]
		xor ecx, ecx
		mov cl, byte ptr [eax+1h]
		mov esi, ecx
		xor ecx, ecx
		mov cl, byte ptr [eax]
		shl esi, 8h
		shl ecx, 10h
		mov al, byte ptr [eax+2h]
		add ecx, esi
		and eax, 0ffh
		add ecx, eax
		mov eax, ecx
		shl eax, 4h
		mov dword ptr [L11fc90], ecx
		mov dword ptr [ebx+74h], eax
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [L11fc70]
		add dword ptr [eax+18h], ebx
		jmp near ptr L918ff
L91a7b:
		mov ebx, dword ptr [L11fc7c]
		mov eax, dword ptr [ebx+18h]
		mov al, byte ptr [eax]
		and eax, 0ffh
		mov dword ptr [ebx+68h], eax
		mov eax, dword ptr [ebx+18h]
		mov al, byte ptr [eax+1h]
		and eax, 0ffh
		sub eax, 2h
		mov dword ptr [L11fc90], eax
		mov eax, 0f42400h
		mov edx, eax
		mov ecx, dword ptr [L11faa0]
		sar edx, 1fh
		idiv ecx
		mov ecx, dword ptr [L11fc90]
		mov dword ptr [L11fc8c], eax
		test ecx, ecx
		jge short L91ad6
		mov esi, ecx
		neg esi
		mov dword ptr [L11fc90], esi
		mov cl, byte ptr [L11fc90]
		sar eax, cl
		jmp short L91ade
L91ad6:
		mov cl, byte ptr [L11fc90]
		shl eax, cl
L91ade:
		mov dword ptr [ebx+6ch], eax
		mov eax, dword ptr [L11fc7c]
		mov dword ptr [eax+70h], 0h
		mov ebx, dword ptr [eax+6ch]
		mov ebp, dword ptr [eax+64h]
		mov dword ptr [eax+60h], 0h
		inc ebp
		mov edi, dword ptr [eax+70h]
		mov dword ptr [eax+64h], ebp
		sub edi, ebx
		mov edx, dword ptr [eax+28h]
		mov dword ptr [eax+70h], edi
		test edx, edx
		je short L91b1c
		mov ecx, dword ptr [eax+4h]
		push ecx
		push eax
		mov esi, dword ptr [eax+60h]
		push esi
		mov ebx, eax
		push ebp
L91b19:
		call dword ptr [ebx+28h]
L91b1c:
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [L11fc70]
		add dword ptr [eax+18h], ebx
		jmp near ptr L918ff
L91b2f:
		mov eax, dword ptr [L11fc7c]
		mov eax, dword ptr [eax+18h]
		inc eax
		push offset L11fc64
		mov dword ptr [L11fc64], eax
		call L92dd0
		mov ecx, dword ptr [L11fc7c]
		mov ebx, dword ptr [L11fc64]
		add esp, 4h
		mov dword ptr [L11fc70], eax
		mov edx, dword ptr [ecx+18h]
		mov ebp, dword ptr [esp+0ch]
		sub ebx, edx
		mov esi, edx
		add eax, ebx
		push ebp
		mov dword ptr [L11fc70], eax
		mov ebx, eax
		call L93050
		add esp, 4h
		cmp ebx, 200h
		jbe short L91b87
		mov ecx, 200h
		jmp short L91b89
L91b87:
		mov ecx, ebx
L91b89:
		mov edi, dword ptr [ebp+0ch]
		add edi, 100h
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov esi, dword ptr [ebp+1ach]
		inc esi
		push ebp
		mov dword ptr [ebp+1ach], esi
		call L93050
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [L11fc70]
		mov edi, dword ptr [eax+18h]
		add edi, ebx
		add esp, 4h
		mov dword ptr [eax+18h], edi
		jmp near ptr L918ff
L91bce:
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+18h]
		mov dword ptr [L11fc68], ebx
		mov ebx, dword ptr [L11fc6c]
		and ebx, 0fh
		mov dword ptr [L11fc78], ebx
		and dword ptr [L11fc6c], 0f0h
		mov ebx, dword ptr [eax+18h]
		xor ecx, ecx
		push 1h
		mov cl, byte ptr [ebx+2h]
		push ecx
		xor ecx, ecx
		mov cl, byte ptr [ebx+1h]
		push ecx
		mov bl, byte ptr [ebx]
		and ebx, 0ffh
		push ebx
		push eax
		call L92440
		mov ecx, dword ptr [L11fc6c]
		add esp, 14h
		cmp ecx, 90h
		je near ptr L91ca7
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [L11fc68]
		mov edi, dword ptr [eax+18h]
		cmp ebx, edi
		jne near ptr L918ff
		mov al, byte ptr [edi]
		and eax, 0ffh
		and eax, 0f0h
		cmp eax, 0b0h
		jb short L91c70
		jbe short L91c89
		cmp eax, 0d0h
		jb short L91c67
		jbe short L91c90
		cmp eax, 0e0h
		je short L91c89
		jmp short L91c97
L91c67:
		cmp eax, 0c0h
		je short L91c90
		jmp short L91c97
L91c70:
		cmp eax, 90h
		jb short L91c82
		jbe short L91c89
		cmp eax, 0a0h
		je short L91c89
		jmp short L91c97
L91c82:
		cmp eax, 80h
		jne short L91c97
L91c89:
		mov eax, 3h
		jmp short L91c99
L91c90:
		mov eax, 2h
		jmp short L91c99
L91c97:
		xor eax, eax
L91c99:
		mov ebx, dword ptr [L11fc7c]
		add dword ptr [ebx+18h], eax
		jmp near ptr L918ff
L91ca7:
		mov ebx, dword ptr [L11fc7c]
		xor esi, esi
		xor eax, eax
		mov dword ptr [L11fc80], esi
L91cb7:
		cmp dword ptr [ebx+eax*1+55ch], 0ffffffffh
		je short L91cd8
		mov edx, dword ptr [L11fc80]
		inc edx
		add eax, 4h
		mov dword ptr [L11fc80], edx
		cmp eax, 80h
		jl short L91cb7
L91cd8:
		mov ebx, dword ptr [L11fc80]
		cmp ebx, 20h
		jne short L91d21
		mov esi, offset Lc36d8
		mov edi, offset _AIL_error
		mov edx, edi
L91cef:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L91cef
		mov edi, dword ptr [L11fc7c]
		push edi
		xor ebp, ebp
		call _AIL_stop_sequence
		mov eax, dword ptr [L11fc7c]
		add esp, 4h
		mov dword ptr [Ld1c18], ebp
		mov dword ptr [eax+8h], 2h
		jmp near ptr L91f6a
L91d21:
		mov eax, dword ptr [L11fc7c]
		inc dword ptr [eax+558h]
		mov ecx, dword ptr [L11fc78]
		mov dword ptr [eax+ebx*4+55ch], ecx
		mov ebx, dword ptr [eax+18h]
		xor ecx, ecx
		mov cl, byte ptr [ebx+1h]
		mov ebx, dword ptr [L11fc80]
		mov dword ptr [eax+ebx*4+5dch], ecx
		mov esi, dword ptr [eax+18h]
		add eax, 18h
		add esi, 3h
		push eax
		mov dword ptr [eax], esi
		call L92dd0
		mov ebx, dword ptr [L11fc7c]
		mov ecx, dword ptr [L11fc80]
		add esp, 4h
		mov dword ptr [ebx+ecx*4+65ch], eax
		jmp near ptr L918ff
L91d7a:
		cmp dword ptr [L11fc94], 0h
		jne short L91d9c
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+18h]
		lea ecx, dword ptr [ebx+1h]
		mov dword ptr [eax+18h], ecx
		mov bl, byte ptr [ebx]
		and ebx, 0ffh
		mov dword ptr [eax+34h], ebx
L91d9c:
		cmp dword ptr [L11fc94], 0h
		jne near ptr L91833
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+6ch]
		mov edx, dword ptr [eax+70h]
		add edx, ebx
		mov ecx, dword ptr [eax+74h]
		mov dword ptr [eax+70h], edx
		cmp edx, ecx
		jl near ptr L91833
		mov esi, edx
		sub esi, ecx
		mov edi, dword ptr [eax+60h]
		mov dword ptr [eax+70h], esi
		inc edi
		mov ebp, dword ptr [eax+68h]
		mov dword ptr [eax+60h], edi
		cmp edi, ebp
		jl short L91de7
		mov edx, dword ptr [eax+64h]
		mov dword ptr [eax+60h], 0h
		inc edx
		mov dword ptr [eax+64h], edx
L91de7:
		mov eax, dword ptr [L11fc7c]
		cmp dword ptr [eax+28h], 0h
		je near ptr L91833
		push offset L11fc84
		push offset L11fc80
		push eax
		call _AIL_sequence_position
		mov eax, dword ptr [L11fc7c]
		add esp, 0ch
		mov ecx, dword ptr [eax+4h]
		push ecx
		push eax
		mov esi, dword ptr [L11fc80]
		push esi
		mov edi, dword ptr [L11fc84]
		push edi
		call dword ptr [eax+28h]
		jmp near ptr L91833
L91e29:
		cmp dword ptr [L11fc94], 0h
		jne near ptr L91ef1
		mov ebx, dword ptr [eax+3ch]
		cmp ebx, dword ptr [eax+40h]
		je short L91e9b
		mov ebx, dword ptr [eax+4h]
		mov edx, dword ptr [eax+44h]
		mov ebx, dword ptr [ebx+14h]
		add edx, ebx
		mov dword ptr [eax+44h], edx
L91e4c:
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+44h]
		mov edi, dword ptr [eax+48h]
		cmp ebx, edi
		jl short L91e87
		mov ebp, ebx
		mov edx, dword ptr [eax+3ch]
		sub ebp, edi
		mov ebx, dword ptr [eax+40h]
		mov dword ptr [eax+44h], ebp
		cmp ebx, edx
		jle short L91e74
		lea ecx, dword ptr [edx+1h]
		mov dword ptr [eax+3ch], ecx
		jmp short L91e7a
L91e74:
		lea ebx, dword ptr [edx-1h]
		mov dword ptr [eax+3ch], ebx
L91e7a:
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+3ch]
		cmp ebx, dword ptr [eax+40h]
		jne short L91e4c
L91e87:
		mov eax, dword ptr [L11fc7c]
		test byte ptr [eax+38h], 7h
		jne short L91e9b
		push eax
		call L91f80
		add esp, 4h
L91e9b:
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+4ch]
		cmp ebx, dword ptr [eax+50h]
		je short L91ef1
		mov ebx, dword ptr [eax+4h]
		mov ebp, dword ptr [eax+54h]
		mov ebx, dword ptr [ebx+14h]
		add ebp, ebx
		mov dword ptr [eax+54h], ebp
L91eb6:
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+54h]
		mov edx, dword ptr [eax+58h]
		cmp ebx, edx
		jl short L91ef1
		mov ecx, ebx
		mov esi, dword ptr [eax+4ch]
		sub ecx, edx
		mov ebx, dword ptr [eax+50h]
		mov dword ptr [eax+54h], ecx
		cmp ebx, esi
		jle short L91ede
		lea ebp, dword ptr [esi+1h]
		mov dword ptr [eax+4ch], ebp
		jmp short L91ee4
L91ede:
		lea edi, dword ptr [esi-1h]
		mov dword ptr [eax+4ch], edi
L91ee4:
		mov eax, dword ptr [L11fc7c]
		mov ebx, dword ptr [eax+4ch]
		cmp ebx, dword ptr [eax+50h]
		jne short L91eb6
L91ef1:
		mov ebp, dword ptr [L11fc88]
		mov eax, dword ptr [L11fc7c]
		dec ebp
		add eax, 71ch
		mov dword ptr [L11fc88], ebp
		mov dword ptr [L11fc7c], eax
		test ebp, ebp
		jne near ptr L9180a
L91f15:
		mov eax, dword ptr [esp+0ch]
		cmp dword ptr [eax+1ach], 0h
		jle short L91f62
		mov ax, word ptr [eax+1ach]
		push 0h
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		mov eax, dword ptr [esp+14h]
		push 502h
		mov ecx, dword ptr [eax+4h]
		push ecx
		call _AIL_call_driver
		add esp, 10h
		mov eax, dword ptr [esp+0ch]
		mov dword ptr [eax+1ach], 0h
		mov dword ptr [eax+1b0h], 0h
L91f62:
		xor esi, esi
		mov dword ptr [Ld1c18], esi
L91f6a:
		add esp, 10h
		pop ebp
		pop edi
		pop esi
		ret 4h
		org	3d54h
L90fb0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 40h
		call L93100
		push 1d8h
		call L703e0
		mov ebp, eax
		add esp, 4h
		test eax, eax
		jne short L90fec
		mov esi, offset Lc36f8
		mov edi, offset _AIL_error
		mov edx, edi
L90fdb:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90fdb
		xor eax, eax
		; jmp 0x91678
		db	0e9h,8ch,6h,0h,0h
L90fec:
		mov ecx, 4h
		mov esi, offset Lc3720
		mov edi, eax
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, ebp
		mov edx, dword ptr [esp+54h]
		mov dword ptr [eax+4h], edx
		mov ebx, dword ptr [edx+14h]
		mov eax, edx
		cmp ebx, 1h
		je short L91044
		mov esi, offset Lc3728
		mov edi, offset _AIL_error
		mov ebx, ebp
		mov edx, edi
L91027:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L91027
		push ebx
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L91044:
		lea edx, dword ptr [esp+18h]
		push edx
		push 0h
		push 301h
		push eax
		call _AIL_call_driver
		add esp, 10h
		xor eax, eax
		mov ax, word ptr [esp+1eh]
		mov edx, eax
		xor eax, eax
		shl edx, 4h
		mov ax, word ptr [esp+18h]
		add edx, eax
		mov eax, ebp
		mov dword ptr [eax+8h], edx
		xor eax, eax
		xor edx, edx
		mov ax, word ptr [esp+1ch]
		mov dx, word ptr [esp+1ah]
		shl eax, 4h
		add eax, edx
		mov edx, ebp
		mov dword ptr [edx+0ch], eax
		mov eax, dword ptr [edx+8h]
		mov edx, dword ptr [eax]
		shr edx, 10h
		mov eax, dword ptr [eax]
		shl edx, 4h
		and eax, 0ffffh
		add eax, edx
		je short L910ec
		cmp byte ptr [eax], 0h
		je short L910ec
		push eax
		call dword ptr [Lcf9a4]
		mov esi, eax
		test eax, eax
		je short L910ec
		cmp byte ptr [eax], 0h
		je short L910ec
		mov edi, eax
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		mov edx, ecx
		cmp ecx, 7fh
		jle short L910d2
		mov edx, 7fh
L910d2:
		mov ecx, edx
		mov edi, dword ptr [ebp+0ch]
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, dword ptr [ebp+0ch]
		mov byte ptr [edx+eax*1], 0h
L910ec:
		mov eax, dword ptr [ebp+8h]
		mov edx, dword ptr [eax+4h]
		mov ebx, dword ptr [eax+4h]
		shr edx, 10h
		and ebx, 0ffffh
		shl edx, 4h
		add ebx, edx
		je short L91144
		cmp byte ptr [ebx], 0h
		je short L91144
		mov edi, dword ptr [ebp+0ch]
		mov esi, offset Ld1b98
		add edi, 80h
		mov edx, edi
L9111a:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L9111a
		mov edi, dword ptr [ebp+0ch]
		mov esi, ebx
		add edi, 80h
		cld
		mov ecx, 0ffffffffh
		mov edx, edi
		xor eax, eax
		repne scasb
		dec edi
L9113c:
		lodsb
		stosb
		test al, 0ffh
		jne short L9113c
		jmp short L9114e
L91144:
		mov eax, dword ptr [ebp+0ch]
		mov byte ptr [eax+80h], 0h
L9114e:
		mov ecx, 18h
		mov al, 0ffh
		mov edi, offset L11fac4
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
		xor ecx, ecx
		mov esi, dword ptr [esp+58h]
		mov dword ptr [esp+30h], ecx
		test esi, esi
		je short L911b5
		mov ecx, 6h
		mov edi, offset L11fac4
		rep movsd
		mov edi, dword ptr [esp+58h]
		push edi
		push ebp
		call L916e0
		add esp, 8h
		test eax, eax
		je short L911b5
		mov eax, 1h
		mov ecx, 6h
		mov edi, esp
		mov esi, dword ptr [esp+58h]
		mov dword ptr [esp+30h], eax
		rep movsd
L911b5:
		cmp dword ptr [esp+30h], 0h
		jne short L911fe
		mov ebx, dword ptr [ebp+4h]
		push ebx
		call _AIL_get_IO_environment
		mov ebx, eax
		add esp, 4h
		test eax, eax
		je short L911fe
		mov ecx, 6h
		push eax
		mov edi, offset L11fac4
		mov esi, eax
		push ebp
		rep movsd
		call L916e0
		add esp, 8h
		test eax, eax
		je short L911fe
		mov ecx, 1h
		mov edi, esp
		mov esi, ebx
		mov dword ptr [esp+30h], ecx
		mov ecx, 6h
		rep movsd
L911fe:
		mov esi, dword ptr [esp+30h]
		test esi, esi
		jne near ptr L91299
		cmp dword ptr [L11fab8], 1h
		jne near ptr L91299
		mov dword ptr [esp+34h], esi
		mov dword ptr [esp+38h], esi
		jmp short L91285
L91221:
		mov eax, dword ptr [edx+0ch]
		mov ebx, dword ptr [edx+0ch]
		shr eax, 10h
		and ebx, 0ffffh
		shl eax, 4h
		mov esi, dword ptr [esp+38h]
		add ebx, eax
		add ebx, esi
		test ecx, ecx
		jne short L9124d
		mov ecx, 6h
		mov edi, offset L11fac4
		mov esi, ebx
		rep movsd
L9124d:
		push ebx
		push ebp
		call L916e0
		add esp, 8h
		test eax, eax
		je short L91271
		mov ecx, 1h
		mov edi, esp
		mov esi, ebx
		mov dword ptr [esp+30h], ecx
		mov ecx, 6h
		rep movsd
		jmp short L91299
L91271:
		mov eax, dword ptr [esp+38h]
		mov edx, dword ptr [esp+34h]
		add eax, 18h
		inc edx
		mov dword ptr [esp+38h], eax
		mov dword ptr [esp+34h], edx
L91285:
		mov edx, dword ptr [ebp+4h]
		mov edx, dword ptr [edx+10h]
		xor eax, eax
		mov ecx, dword ptr [esp+34h]
		mov ax, word ptr [edx+10h]
		cmp eax, ecx
		jg short L91221
L91299:
		cmp dword ptr [esp+30h], 0h
		jne short L912c9
		mov esi, offset Lc3740
		mov edi, offset _AIL_error
		mov edx, edi
L912ac:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L912ac
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L912c9:
		mov ecx, 6h
		push 0h
		lea esi, dword ptr [esp+4h]
		mov edi, offset L11fac4
		push 0h
		rep movsd
		push 305h
		mov edi, dword ptr [ebp+4h]
		push edi
		call _AIL_call_driver
		mov eax, dword ptr [ebp+4h]
		add esp, 10h
		mov dword ptr [eax+18h], 1h
		lea eax, dword ptr [esp+18h]
		push eax
		push 0h
		push 501h
		mov eax, dword ptr [ebp+4h]
		push eax
		call _AIL_call_driver
		add esp, 10h
		cmp word ptr [esp+18h], 0h
		jne short L91360
		mov esi, offset Lc3760
		mov edi, offset _AIL_error
		mov edx, edi
L91324:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L91324
		push 0h
		push 0h
		push 306h
		mov edi, dword ptr [ebp+4h]
		push edi
		call _AIL_call_driver
		add esp, 10h
		mov eax, dword ptr [ebp+4h]
		push ebp
		mov dword ptr [eax+18h], 0h
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L91360:
		mov eax, dword ptr [L11faa4]
		mov edx, eax
		mov dword ptr [ebp+20h], eax
		shl eax, 3h
		sub eax, edx
		shl eax, 2h
		mov edx, eax
		shl eax, 6h
		add eax, edx
		push eax
		call L703e0
		add esp, 4h
		mov dword ptr [ebp+1ch], eax
		test eax, eax
		jne short L913d1
		mov esi, offset Lc378c
		mov edi, offset _AIL_error
		mov edx, edi
L91395:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L91395
		push 0h
		push 0h
		push 306h
		mov esi, dword ptr [ebp+4h]
		push esi
		call _AIL_call_driver
		add esp, 10h
		mov eax, dword ptr [ebp+4h]
		push ebp
		mov dword ptr [eax+18h], 0h
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L913d1:
		xor ebx, ebx
		mov ecx, dword ptr [ebp+20h]
		mov dword ptr [esp+3ch], ebx
		test ecx, ecx
		jle short L91425
		xor edx, edx
L913e0:
		mov ecx, 4h
		mov edi, dword ptr [ebp+1ch]
		mov esi, offset Lc37b4
		add edi, edx
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, dword ptr [ebp+1ch]
		mov dword ptr [edx+eax*1+8h], 1h
		mov eax, dword ptr [ebp+1ch]
		mov dword ptr [edx+eax*1+4h], ebp
		mov eax, dword ptr [esp+3ch]
		add edx, 71ch
		inc eax
		mov ebx, dword ptr [ebp+20h]
		mov dword ptr [esp+3ch], eax
		cmp eax, ebx
		jl short L913e0
L91425:
		mov eax, 0f4240h
		mov edx, eax
		mov ebx, dword ptr [L11faa0]
		sar edx, 1fh
		idiv ebx
		mov dword ptr [ebp+1a4h], 0h
		mov dword ptr [ebp+1a8h], 0h
		mov dword ptr [ebp+1ach], 0h
		mov dword ptr [ebp+1b0h], 0h
		mov dword ptr [ebp+18h], 0h
		mov dword ptr [ebp+1b4h], 7fh
		mov ebx, ebp
		mov dword ptr [ebp+14h], eax
		lea edx, dword ptr [ebp+40h]
		xor eax, eax
L9147a:
		add ebx, 4h
		mov dword ptr [ebx+20h], eax
		mov dword ptr [ebx+60h], eax
		mov dword ptr [ebx+0a0h], eax
		mov dword ptr [ebx+0e0h], eax
		mov dword ptr [ebx+120h], eax
		mov dword ptr [ebx+160h], eax
		cmp ebx, edx
		jne short L9147a
		push offset L917c0
		call _AIL_register_timer
		add esp, 4h
		mov dword ptr [ebp+10h], eax
		cmp eax, 0ffffffffh
		jne short L91508
		mov esi, offset Lc37bc
		mov edi, offset _AIL_error
		mov edx, edi
L914c0:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L914c0
		push 0h
		push 0h
		push 306h
		mov edi, dword ptr [ebp+4h]
		push edi
		call _AIL_call_driver
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [eax+18h], 0h
		add esp, 10h
		mov eax, dword ptr [ebp+1ch]
		push eax
		call L703b0
		add esp, 4h
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L91508:
		push ebp
		push eax
		call _AIL_set_timer_user
		mov eax, dword ptr [ebp+4h]
		mov dword ptr [eax+24h], offset L91680
		mov eax, dword ptr [ebp+4h]
		xor esi, esi
		add esp, 8h
		mov dword ptr [eax+28h], ebp
		xor edi, edi
L91526:
		push edi
		mov ebx, esi
		push 72h
		or bl, 0b0h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		mov eax, esi
		push edi
		or al, 0c0h
		push eax
		push ebp
		call L92ed0
		add esp, 10h
		push 40h
		mov eax, esi
		push edi
		or al, 0e0h
		push eax
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		push 70h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		push 1h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		mov eax, dword ptr [L11faa8]
		push eax
		push 7h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push 40h
		push 0ah
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		; push 0x7f
		db	6ah,7fh
		push 0bh
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		push 40h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push 28h
		push 5bh
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		push 5dh
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		push 64h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		push 65h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		push edi
		push 26h
		push ebx
		push ebp
		call L92ed0
		add esp, 10h
		mov edx, dword ptr [L11fab4]
		push edx
		push 6h
		push ebx
		push ebp
		call L92ed0
		mov ebx, dword ptr [ebp+1ach]
		add esp, 10h
		cmp edi, ebx
		jge short L9163c
		mov ax, word ptr [ebp+1ach]
		push edi
		mov word ptr [esp+2ch], ax
		lea eax, dword ptr [esp+28h]
		push eax
		push 502h
		mov ecx, dword ptr [ebp+4h]
		push ecx
		call _AIL_call_driver
		mov dword ptr [ebp+1ach], edi
		add esp, 10h
		mov dword ptr [ebp+1b0h], edi
L9163c:
		test si, 3h
		jne short L9164d
		push 3h
		call _AIL_delay
		add esp, 4h
L9164d:
		inc esi
		cmp esi, 10h
		jl near ptr L91526
		mov edx, dword ptr [L11faa0]
		push edx
		mov ebx, dword ptr [ebp+10h]
		push ebx
		call _AIL_set_timer_frequency
		add esp, 8h
		mov ecx, dword ptr [ebp+10h]
		push ecx
		call _AIL_start_timer
		add esp, 4h
		mov eax, ebp
L91678:
		add esp, 40h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3c04h
_AIL_API_install_MDI_driver_file:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 180h
		mov ebx, dword ptr [esp+194h]
		push 0ffffffffh
		xor ah, ah
		push ebx
		xor ebp, ebp
		mov byte ptr [esp+108h], ah
		call L6fff0
		add esp, 8h
		mov esi, eax
		test eax, eax
		jne near ptr L90f42
		cmp byte ptr [Lcf9d8], 0h
		je near ptr L90f2a
		mov esi, offset Lcf9d8
		mov edi, esp
		mov edx, edi
L90ea7:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90ea7
		mov edi, esp
		mov esi, ebx
		cld
		mov ecx, 0ffffffffh
		mov edx, edi
		xor eax, eax
		repne scasb
		dec edi
L90ec2:
		lodsb
		stosb
		test al, 0ffh
		jne short L90ec2
		mov esi, offset Ld1b98
		lea edi, dword ptr [esp+100h]
		mov edx, edi
L90ed6:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90ed6
		mov esi, offset Lcf9d8
		mov edi, offset Ld1b98
		mov edx, edi
L90eec:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90eec
		lea esi, dword ptr [esp+100h]
		mov edi, offset Ld1b98
		cld
		mov ecx, 0ffffffffh
		mov edx, edi
		xor eax, eax
		repne scasb
		dec edi
L90f0f:
		lodsb
		stosb
		test al, 0ffh
		jne short L90f0f
		push 0ffffffffh
		lea eax, dword ptr [esp+4h]
		push eax
		call L6fff0
		add esp, 8h
		mov esi, eax
		test eax, eax
		jne short L90f42
L90f2a:
		mov esi, offset Lc37d4
		mov edi, offset _AIL_error
		mov edx, edi
L90f36:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90f36
		jmp short L90f80
L90f42:
		mov edx, dword ptr [esi]
		push edx
		lea eax, dword ptr [esi+4h]
		push eax
		call _AIL_install_driver
		add esp, 8h
		push esi
		mov ebx, eax
		call L703b0
		add esp, 4h
		test ebx, ebx
		je short L90f80
		mov ecx, dword ptr [esp+198h]
		push ecx
		push ebx
		call L90fb0
		add esp, 8h
		mov ebp, eax
		test eax, eax
		jne short L90f80
		push ebx
		call _AIL_uninstall_driver
		add esp, 4h
L90f80:
		cmp byte ptr [esp+100h], 0h
		je short L90fa2
		lea esi, dword ptr [esp+100h]
		mov edi, offset Ld1b98
		mov edx, edi
L90f98:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90f98
L90fa2:
		mov eax, ebp
		add esp, 180h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3b44h
_AIL_API_install_MDI_INI:
		push esi
		push edi
		sub esp, 118h
		push offset Lc37ec
		lea eax, dword ptr [esp+4h]
		push eax
		call _AIL_API_read_INI
		add esp, 8h
		test eax, eax
		jne short L90ddb
		mov esi, offset Lc37f4
		mov edi, offset _AIL_error
		mov edx, edi
L90dca:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90dca
		mov eax, 1h
		jmp short L90e10
L90ddb:
		lea eax, dword ptr [esp+100h]
		push eax
		lea eax, dword ptr [esp+84h]
		push eax
		call _AIL_install_MDI_driver_file
		add esp, 8h
		mov edx, dword ptr [esp+124h]
		mov dword ptr [edx], eax
		test eax, eax
		jne short L90e0e
		mov eax, 2h
		add esp, 118h
		pop edi
		pop esi
		ret
L90e0e:
		xor eax, eax
L90e10:
		add esp, 118h
		pop edi
		pop esi
		ret
		org	39c4h
_AIL_API_MDI_driver_type:
		push ebx
		push esi
		push edi
		mov ebx, dword ptr [esp+10h]
		mov edx, dword ptr [ebx+4h]
		mov edx, dword ptr [edx+10h]
		cmp dword ptr [edx+8h], 112h
		jb near ptr L90cc4
		add edx, 0bah
		mov esi, offset Lc3814
		mov edi, edx
L90c47:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L90c55
		cmp al, 7ah
		ja short L90c55
		sub al, 20h
L90c55:
		cmp ah, 61h
		jb short L90c62
		cmp ah, 7ah
		ja short L90c62
		sub ah, 20h
L90c62:
		cmp al, ah
		jne short L90c6e
		cmp al, 0h
		je short L90c6e
		inc esi
		inc edi
		jmp short L90c47
L90c6e:
		setne al
		jbe short L90c75
		neg al
L90c75:
		test al, al
		jne short L90c82
		mov eax, 3h
		pop edi
		pop esi
		pop ebx
		ret
L90c82:
		mov esi, offset Lc3828
		mov edi, edx
L90c89:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L90c97
		cmp al, 7ah
		ja short L90c97
		sub al, 20h
L90c97:
		cmp ah, 61h
		jb short L90ca4
		cmp ah, 7ah
		ja short L90ca4
		sub ah, 20h
L90ca4:
		cmp al, ah
		jne short L90cb0
		cmp al, 0h
		je short L90cb0
		inc esi
		inc edi
		jmp short L90c89
L90cb0:
		setne al
		jbe short L90cb7
		neg al
L90cb7:
		test al, al
		jne short L90cc4
		mov eax, 3h
		pop edi
		pop esi
		pop ebx
		ret
L90cc4:
		mov eax, dword ptr [ebx+8h]
		mov ecx, dword ptr [eax+4h]
		mov edx, dword ptr [eax+4h]
		shr ecx, 10h
		and edx, 0ffffh
		shl ecx, 4h
		add edx, ecx
		je near ptr L90d7a
		cmp byte ptr [edx], 0h
		je near ptr L90d7a
		mov esi, offset Lc3844
		mov edi, edx
L90cf1:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L90cff
		cmp al, 7ah
		ja short L90cff
		sub al, 20h
L90cff:
		cmp ah, 61h
		jb short L90d0c
		cmp ah, 7ah
		ja short L90d0c
		sub ah, 20h
L90d0c:
		cmp al, ah
		jne short L90d18
		cmp al, 0h
		je short L90d18
		inc esi
		inc edi
		jmp short L90cf1
L90d18:
		setne al
		jbe short L90d1f
		neg al
L90d1f:
		test al, al
		jne short L90d38
		mov eax, dword ptr [ebx+4h]
		cmp dword ptr [eax+0ch], 5000h
		ja short L90d7a
		mov eax, 1h
		pop edi
		pop esi
		pop ebx
		ret
L90d38:
		mov esi, offset Lc3848
		mov edi, edx
L90d3f:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L90d4d
		cmp al, 7ah
		ja short L90d4d
		sub al, 20h
L90d4d:
		cmp ah, 61h
		jb short L90d5a
		cmp ah, 7ah
		ja short L90d5a
		sub ah, 20h
L90d5a:
		cmp al, ah
		jne short L90d66
		cmp al, 0h
		je short L90d66
		inc esi
		inc edi
		jmp short L90d3f
L90d66:
		setne al
		jbe short L90d6d
		neg al
L90d6d:
		test al, al
		jne short L90d7a
		mov eax, 2h
		pop edi
		pop esi
		pop ebx
		ret
L90d7a:
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
		org	3944h
_AIL_API_set_GTL_filename_prefix:
		push ebx
		push esi
		push edi
		mov esi, dword ptr [esp+10h]
		mov edi, offset Ld1b98
		mov edx, edi
L90bae:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90bae
		mov edi, offset Ld1b98
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		lea edx, dword ptr [ecx-1h]
		test edx, edx
		je short L90c11
L90bd0:
		mov ah, byte ptr [edx+Ld1b98]
		cmp ah, 5ch
		jne short L90bfd
		mov edi, offset Ld1b98
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		dec ecx
		cmp edx, ecx
		jne short L90c11
		xor cl, cl
		mov byte ptr [edx+Ld1b98], cl
		pop edi
		pop esi
		pop ebx
		ret
L90bfd:
		cmp ah, 2eh
		jne short L90c0e
		xor bh, bh
		mov byte ptr [edx+Ld1b98], bh
		pop edi
		pop esi
		pop ebx
		ret
L90c0e:
		dec edx
		jne short L90bd0
L90c11:
		pop edi
		pop esi
		pop ebx
		ret
		org	38b4h
_AIL_API_allocate_sequence_handle:
		push ebx
		push esi
		push edi
		mov ebx, dword ptr [esp+10h]
		call L79770
		mov edx, dword ptr [ebx+20h]
		xor eax, eax
		test edx, edx
		jle short L90b3c
		mov edx, dword ptr [ebx+1ch]
L90b28:
		cmp dword ptr [edx+8h], 1h
		je short L90b3c
		inc eax
		mov ecx, dword ptr [ebx+20h]
		add edx, 71ch
		cmp eax, ecx
		jl short L90b28
L90b3c:
		cmp eax, dword ptr [ebx+20h]
		jne short L90b62
		mov esi, offset Lc3850
		mov edi, offset _AIL_error
		mov edx, edi
L90b4d:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90b4d
		call L79760
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
L90b62:
		mov edx, eax
		shl eax, 3h
		sub eax, edx
		shl eax, 2h
		mov edx, eax
		shl eax, 6h
		mov ebx, dword ptr [ebx+1ch]
		add eax, edx
		add ebx, eax
		push ebx
		mov dword ptr [ebx+8h], 2h
		call L91fe0
		add esp, 4h
		mov dword ptr [ebx+2ch], 0h
		call L79760
		mov eax, ebx
		pop edi
		pop esi
		pop ebx
		ret
		org	3864h
L90ac0:
		push ebx
		push ecx
		sub esp, 8h
		push offset _AIL_error
		push offset Lc386c
		push 2h
		mov dword ptr [esp+0ch], eax
		lea eax, dword ptr [esp+0ch]
		push eax
		mov dword ptr [esp+14h], edx
		call dword ptr [Lcf9ac]
		add esp, 8h
		pop ecx
		pop ebx
		ret
		org	3444h
_AIL_API_init_sequence:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov edx, dword ptr [esp+2ch]
		test edx, edx
		jne short L906b6
		xor eax, eax
		jmp near ptr L90ab7
L906b6:
		mov ebx, dword ptr [esp+34h]
		push ebx
		mov ecx, dword ptr [esp+34h]
		push ecx
		mov dword ptr [edx+8h], 2h
		call L92c40
		add esp, 8h
		test eax, eax
		jne short L906f3
		mov esi, offset Lc38a0
		mov edi, offset _AIL_error
		mov edx, edi
L906df:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L906df
		xor eax, eax
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L906f3:
		mov edx, dword ptr [eax+4h]
		mov ecx, edx
		mov ebx, edx
		and ecx, 0ffh
		and ebx, 0ff00h
		shl ecx, 18h
		shl ebx, 8h
		add ecx, ebx
		mov ebx, edx
		and ebx, 0ff0000h
		and edx, 0ff000000h
		shr ebx, 8h
		shr edx, 18h
		add ebx, ecx
		add edx, ebx
		add edx, 8h
		lea ebp, dword ptr [eax+edx*1]
		mov edx, dword ptr [esp+2ch]
		mov dword ptr [edx+0ch], 0h
		mov dword ptr [edx+10h], 0h
		mov dword ptr [edx+14h], 0h
		lea edx, dword ptr [eax+0ch]
		cmp edx, ebp
		jae near ptr L907f2
L90750:
		mov ecx, 4h
		mov esi, offset Lc38b8
		mov edi, edx
		cld
		repe cmpsb
		setne al
		jbe short L90766
		neg al
L90766:
		test al, al
		jne short L90771
		mov eax, dword ptr [esp+2ch]
		mov dword ptr [eax+0ch], edx
L90771:
		mov ecx, 4h
		mov esi, offset Lc38c0
		mov edi, edx
		cld
		repe cmpsb
		setne al
		jbe short L90787
		neg al
L90787:
		test al, al
		jne short L90792
		mov eax, dword ptr [esp+2ch]
		mov dword ptr [eax+10h], edx
L90792:
		mov ecx, 4h
		mov esi, offset Lc38c8
		mov edi, edx
		cld
		repe cmpsb
		setne al
		jbe short L907a8
		neg al
L907a8:
		test al, al
		jne short L907b3
		mov eax, dword ptr [esp+2ch]
		mov dword ptr [eax+14h], edx
L907b3:
		mov eax, dword ptr [edx+4h]
		mov esi, eax
		mov ebx, eax
		and esi, 0ffh
		and ebx, 0ff00h
		shl esi, 18h
		shl ebx, 8h
		add esi, ebx
		mov ebx, eax
		and ebx, 0ff0000h
		and eax, 0ff000000h
		shr ebx, 8h
		shr eax, 18h
		add ebx, esi
		add eax, ebx
		add eax, 8h
		add edx, eax
		cmp edx, ebp
		jb near ptr L90750
L907f2:
		mov eax, dword ptr [esp+2ch]
		cmp dword ptr [eax+14h], 0h
		jne short L9081c
		mov esi, offset Lc38a0
		mov edi, offset _AIL_error
		mov edx, edi
L90808:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L90808
		xor eax, eax
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9081c:
		mov dword ptr [eax+1ch], 0h
		mov dword ptr [eax+20h], 0h
		mov dword ptr [eax+24h], 0h
		mov dword ptr [eax+28h], 0h
		push eax
		mov dword ptr [eax+2ch], 0h
		mov edi, eax
		mov dword ptr [eax+30h], 1h
		call L91fe0
		mov eax, edi
		mov eax, dword ptr [eax+14h]
		mov edx, edi
		add eax, 8h
		mov dword ptr [edx+18h], eax
		mov eax, dword ptr [L11faa8]
		mov dword ptr [edx+3ch], eax
		mov dword ptr [edx+40h], eax
		mov dword ptr [edi+48h], 0h
		mov dword ptr [edi+44h], 0h
		mov dword ptr [edi+4ch], 64h
		mov dword ptr [edi+50h], 64h
		mov dword ptr [edi+58h], 0h
		mov dword ptr [edi+54h], 0h
		add esp, 4h
		mov ebp, dword ptr [edi+0ch]
		mov dword ptr [edi+5ch], 0h
		test ebp, ebp
		je near ptr L90ab2
		mov edx, dword ptr [ebp+4h]
		push edx
		call L92d90
		add eax, 8h
		add esp, 4h
		cmp eax, 200h
		jbe short L908c2
		mov ecx, 200h
		jmp short L908d6
L908c2:
		mov eax, edi
		mov eax, dword ptr [eax+0ch]
		mov ebx, dword ptr [eax+4h]
		push ebx
		call L92d90
		add esp, 4h
		lea ecx, dword ptr [eax+8h]
L908d6:
		mov esi, dword ptr [esp+2ch]
		mov edi, offset L11fc98
		mov esi, dword ptr [esi+0ch]
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, dword ptr [esp+2ch]
		mov eax, dword ptr [eax+4h]
		mov ecx, dword ptr [eax+1a8h]
		mov ebp, offset L11fc98
		test ecx, ecx
		je near ptr L909aa
		mov edi, ebp
		xor esi, esi
L9090e:
		xor eax, eax
		mov ax, word ptr [ebp+8h]
		cmp esi, eax
		jae near ptr L909aa
		xor eax, eax
		mov ax, word ptr [edi+0ah]
		mov ebx, eax
		mov edx, eax
		mov eax, dword ptr [esp+2ch]
		mov eax, dword ptr [eax+4h]
		and edx, 0ff00h
		push eax
		shr edx, 8h
		push edx
		and ebx, 0ffh
		push ebx
		call dword ptr [eax+1a8h]
		lea ebx, dword ptr [esi+1h]
		test eax, eax
		jne short L90953
		add edi, 2h
		mov esi, ebx
		jmp short L9090e
L90953:
		mov edx, ebx
		lea eax, dword ptr [ebx*2+0h]
		add eax, offset L11fc98
		jmp short L9096f
L90963:
		add eax, 2h
		mov bx, word ptr [eax+8h]
		inc edx
		mov word ptr [eax+6h], bx
L9096f:
		xor ebx, ebx
		mov bx, word ptr [ebp+8h]
		cmp edx, ebx
		jb short L90963
		mov edx, ebx
		dec edx
		mov ah, byte ptr [ebp+5h]
		mov word ptr [ebp+8h], dx
		cmp ah, 2h
		jae short L9099d
		mov dh, ah
		mov bl, byte ptr [ebp+4h]
		sub dh, 2h
		dec bl
		mov byte ptr [ebp+5h], dh
		mov byte ptr [ebp+4h], bl
		jmp near ptr L9090e
L9099d:
		mov dl, ah
		sub dl, 2h
		mov byte ptr [ebp+5h], dl
		jmp near ptr L9090e
L909aa:
		cmp word ptr [ebp+8h], 0h
		je near ptr L90ab2
		call L79210
		test eax, eax
		je short L909e1
		mov esi, offset Lc38d0
		mov edi, offset _AIL_error
		mov edx, edi
L909ca:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L909ca
		mov eax, 0ffffffffh
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L909e1:
		mov eax, dword ptr [esp+2ch]
		mov eax, dword ptr [eax+4h]
		mov esi, dword ptr [eax+18h]
		inc esi
		mov ebx, dword ptr [esp+2ch]
		mov dword ptr [eax+18h], esi
		mov ebx, dword ptr [ebx+4h]
		cmp dword ptr [ebx+1ach], 0h
		jle short L90a37
		mov ax, word ptr [ebx+1ach]
		push 0h
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 502h
		mov eax, dword ptr [ebx+4h]
		push eax
		call _AIL_call_driver
		mov dword ptr [ebx+1ach], 0h
		add esp, 10h
		mov dword ptr [ebx+1b0h], 0h
L90a37:
		mov edi, dword ptr [esp+2ch]
		mov edi, dword ptr [edi+4h]
		mov ecx, 200h
		mov edi, dword ptr [edi+0ch]
		mov esi, ebp
		add edi, 100h
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		lea eax, dword ptr [esp+0ch]
		push eax
		mov eax, dword ptr [esp+30h]
		push 0h
		mov eax, dword ptr [eax+4h]
		push 503h
		mov edx, dword ptr [eax+4h]
		push edx
		call _AIL_call_driver
		add esp, 10h
		mov eax, dword ptr [esp+2ch]
		mov eax, dword ptr [eax+4h]
		dec dword ptr [eax+18h]
		cmp word ptr [esp+0ch], 0h
		jne short L90ab2
		mov eax, dword ptr [esp+0eh]
		xor ah, ah
		movsx edx, ax
		mov eax, dword ptr [esp+0ch]
		sar eax, 10h
		sar eax, 8h
		call L90ac0
		mov eax, 0ffffffffh
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L90ab2:
		mov eax, 1h
L90ab7:
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2fc4h
_AIL_API_install_timbre:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov ebp, dword ptr [esp+2ch]
		cmp dword ptr [ebp+1a8h], 0h
		je short L90253
		push ebp
		mov ebx, dword ptr [esp+34h]
		push ebx
		mov ecx, dword ptr [esp+3ch]
		push ecx
		call dword ptr [ebp+1a8h]
		test eax, eax
		je short L90253
		mov eax, 1h
		jmp near ptr L90311
L90253:
		mov al, byte ptr [esp+34h]
		mov esi, dword ptr [ebp+18h]
		mov edi, dword ptr [ebp+1ach]
		mov byte ptr [Ld1c2a], al
		mov al, byte ptr [esp+30h]
		inc esi
		mov byte ptr [Ld1c2b], al
		mov dword ptr [ebp+18h], esi
		test edi, edi
		jle short L902ae
		mov ax, word ptr [ebp+1ach]
		push 0h
		mov word ptr [esp+14h], ax
		lea eax, dword ptr [esp+10h]
		push eax
		push 502h
		mov eax, dword ptr [ebp+4h]
		push eax
		call _AIL_call_driver
		mov dword ptr [ebp+1ach], 0h
		add esp, 10h
		mov dword ptr [ebp+1b0h], 0h
L902ae:
		mov ecx, 0ch
		mov edi, dword ptr [ebp+0ch]
		mov esi, offset Ld1c20
		add edi, 100h
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, esp
		push eax
		push 0h
		push 503h
		mov edx, dword ptr [ebp+4h]
		push edx
		call _AIL_call_driver
		mov ebx, dword ptr [ebp+18h]
		dec ebx
		add esp, 10h
		mov dword ptr [ebp+18h], ebx
		cmp word ptr [esp], 0h
		jne short L9030a
		mov eax, dword ptr [esp+2h]
		xor ah, ah
		movsx edx, ax
		mov eax, dword ptr [esp]
		sar eax, 10h
		sar eax, 8h
		call L90ac0
L9030a:
		mov eax, dword ptr [esp-2h]
		sar eax, 10h
L90311:
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2e34h
_AIL_API_sequence_position:
		push ebx
		push esi
		push edi
		push ebp
		mov edx, dword ptr [esp+14h]
		test edx, edx
		je short L900fd
		mov eax, dword ptr [edx+4h]
		mov ebx, dword ptr [eax+18h]
		inc ebx
		mov edi, dword ptr [L11faac]
		mov dword ptr [eax+18h], ebx
		xor ecx, ecx
		mov ebx, dword ptr [edx+60h]
		mov esi, dword ptr [edx+64h]
		mov eax, dword ptr [edx+70h]
		test edi, edi
		jle short L900dd
L900bb:
		mov edi, dword ptr [edx+6ch]
		mov ebp, dword ptr [edx+74h]
		add eax, edi
		cmp eax, ebp
		jl short L900d2
		inc ebx
		sub eax, ebp
		cmp ebx, dword ptr [edx+68h]
		jl short L900d2
		inc esi
		xor ebx, ebx
L900d2:
		mov ebp, dword ptr [L11faac]
		inc ecx
		cmp ecx, ebp
		jl short L900bb
L900dd:
		test esi, esi
		jge short L900e3
		xor esi, esi
L900e3:
		mov eax, dword ptr [esp+1ch]
		test eax, eax
		je short L900ed
		mov dword ptr [eax], esi
L900ed:
		mov ecx, dword ptr [esp+18h]
		test ecx, ecx
		je short L900f7
		mov dword ptr [ecx], ebx
L900f7:
		mov eax, dword ptr [edx+4h]
		dec dword ptr [eax+18h]
L900fd:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2da4h
_AIL_API_branch_index:
		push ebx
		push esi
		push edi
		push ebp
		mov edi, dword ptr [esp+14h]
		mov esi, dword ptr [esp+18h]
		test edi, edi
		je near ptr L90087
		mov edx, dword ptr [edi+10h]
		test edx, edx
		je near ptr L90087
		mov eax, edx
		mov ecx, dword ptr [edx+6h]
		lea ebp, dword ptr [edx+0ah]
		sar ecx, 10h
		xor eax, edx
		test ecx, ecx
		jle short L90043
		mov edx, ebp
L90032:
		xor ebx, ebx
		mov bx, word ptr [edx]
		cmp ebx, esi
		je short L90043
		inc eax
		add edx, 6h
		cmp eax, ecx
		jl short L90032
L90043:
		cmp eax, ecx
		je short L90087
		mov edx, eax
		shl eax, 2h
		sub eax, edx
		add eax, eax
		add ebp, eax
		mov eax, dword ptr [edi+14h]
		mov edx, dword ptr [ebp+2h]
		add eax, 8h
		mov dword ptr [edi+34h], 0h
		add eax, edx
		mov ebx, dword ptr [L11fab0]
		mov dword ptr [edi+18h], eax
		test ebx, ebx
		jne short L90087
		mov eax, edi
		lea edx, dword ptr [edi+10h]
L90076:
		add eax, 4h
		mov dword ptr [eax+84h], 0ffffffffh
		cmp eax, edx
		jne short L90076
L90087:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3354h
_AIL_API_stop_sequence:
		push ebx
		push esi
		push edi
		push ebp
		mov ebp, dword ptr [esp+14h]
		test ebp, ebp
		je near ptr L9064c
		cmp dword ptr [ebp+8h], 4h
		jne near ptr L9064c
		push ebp
		mov ebx, ebp
		mov dword ptr [ebp+8h], 8h
		add ebp, 40h
		call L92380
		add esp, 4h
		mov edi, dword ptr [ebp-3ch]
L905e2:
		mov ecx, dword ptr [ebx+458h]
		mov esi, dword ptr [ebx+98h]
		cmp ecx, 40h
		jl short L90605
		push 0h
		mov eax, esi
		push 40h
		or al, 0b0h
		push eax
		push edi
		call L92ed0
		add esp, 10h
L90605:
		cmp dword ptr [ebx+1d8h], 40h
		jl short L90616
		mov dword ptr [edi+esi*4+24h], 0h
L90616:
		cmp dword ptr [ebx+258h], 40h
		jl short L90631
		push 0h
		mov eax, esi
		push 70h
		or al, 0b0h
		push eax
		push edi
		call L92ed0
		add esp, 10h
L90631:
		cmp dword ptr [ebx+198h], 40h
		jl short L90645
		inc esi
		push esi
		push edi
		call _AIL_release_channel
		add esp, 8h
L90645:
		add ebx, 4h
		cmp ebx, ebp
		jne short L905e2
L9064c:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	4d24h
L91f80:
		push ebx
		push esi
		push edi
		mov edi, dword ptr [esp+10h]
		mov ebx, edi
		xor esi, esi
L91f8b:
		mov edx, dword ptr [ebx+398h]
		cmp edx, 0ffffffffh
		je short L91fa9
		push 0h
		push edx
		mov eax, esi
		push 7h
		or al, 0b0h
		push eax
		push edi
		call L92440
		add esp, 14h
L91fa9:
		inc esi
		add ebx, 4h
		cmp esi, 10h
		jl short L91f8b
		pop edi
		pop esi
		pop ebx
		ret
		org	3404h
_AIL_API_start_sequence:
		push ebx
		mov ebx, dword ptr [esp+8h]
		test ebx, ebx
		je short L90691
		cmp dword ptr [ebx+8h], 1h
		je short L90691
		push ebx
		call _AIL_stop_sequence
		add esp, 4h
		push ebx
		call L91fe0
		mov eax, dword ptr [ebx+14h]
		mov dword ptr [ebx+8h], 4h
		add eax, 8h
		add esp, 4h
		mov dword ptr [ebx+18h], eax
L90691:
		pop ebx
		ret
		org	4d64h
L91fc0:
		push ebx
		mov ebx, dword ptr [esp+8h]
		push ebx
		call L91fe0
		mov eax, dword ptr [ebx+14h]
		add eax, 8h
		add esp, 4h
		mov dword ptr [ebx+18h], eax
		pop ebx
		ret
		org	4d84h
L91fe0:
		push ebx
		push esi
		push edi
		mov esi, dword ptr [esp+10h]
		mov edx, esi
		xor eax, eax
L91feb:
		mov dword ptr [edx+98h], eax
		inc eax
		add edx, 4h
		cmp eax, 10h
		jl short L91feb
		mov ecx, 480h
		mov al, 0ffh
		lea edi, dword ptr [esi+0d8h]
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
		lea edx, dword ptr [esi+10h]
L92025:
		add eax, 4h
		mov dword ptr [eax+84h], 0ffffffffh
		cmp eax, edx
		jne short L92025
		mov eax, esi
		lea edx, dword ptr [esi+80h]
L9203e:
		add eax, 4h
		mov dword ptr [eax+558h], 0ffffffffh
		cmp eax, edx
		jne short L9203e
		mov dword ptr [esi+558h], 0h
		mov dword ptr [esi+34h], 0h
		mov dword ptr [esi+60h], 0h
		mov dword ptr [esi+64h], 0ffffffffh
		mov dword ptr [esi+70h], 0h
		mov dword ptr [esi+6ch], 0h
		mov dword ptr [esi+68h], 4h
		mov dword ptr [esi+74h], 7a1200h
		mov dword ptr [esi+38h], 0h
		pop edi
		pop esi
		pop ebx
		ret
		org	4e44h
L920a0:
		push ebx
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+14h]
		mov ebx, dword ptr [esp+18h]
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov edx, dword ptr [eax+298h]
		cmp edx, 0ffffffffh
		je short L920d3
		push 0h
		push edx
		mov eax, ebx
		push 72h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L920d3:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov edi, dword ptr [eax+0d8h]
		cmp edi, 0ffffffffh
		je short L920fa
		push 0h
		push 0h
		mov eax, ebx
		push edi
		or al, 0c0h
		push eax
		push esi
		call L92440
		add esp, 14h
L920fa:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov edx, dword ptr [eax+158h]
		cmp edx, 0ffffffffh
		je short L92126
		push 0h
		push edx
		mov edi, dword ptr [eax+118h]
		mov eax, ebx
		push edi
		or al, 0e0h
		push eax
		push esi
		call L92440
		add esp, 14h
L92126:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ebp, dword ptr [eax+218h]
		cmp ebp, 0ffffffffh
		je short L9214d
		push 0h
		push ebp
		mov eax, ebx
		push 6bh
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L9214d:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ecx, dword ptr [eax+1d8h]
		cmp ecx, 0ffffffffh
		je short L92174
		push 0h
		push ecx
		mov eax, ebx
		push 6fh
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L92174:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ebp, dword ptr [eax+258h]
		cmp ebp, 0ffffffffh
		je short L9219b
		push 0h
		push ebp
		mov eax, ebx
		push 70h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L9219b:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ecx, dword ptr [eax+358h]
		cmp ecx, 0ffffffffh
		je short L921c2
		push 0h
		push ecx
		mov eax, ebx
		push 1h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L921c2:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ebp, dword ptr [eax+398h]
		cmp ebp, 0ffffffffh
		je short L921e9
		push 0h
		push ebp
		mov eax, ebx
		push 7h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L921e9:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ecx, dword ptr [eax+3d8h]
		cmp ecx, 0ffffffffh
		je short L92210
		push 0h
		push ecx
		mov eax, ebx
		push 0ah
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L92210:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ebp, dword ptr [eax+418h]
		cmp ebp, 0ffffffffh
		je short L92237
		push 0h
		push ebp
		mov eax, ebx
		push 0bh
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L92237:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ecx, dword ptr [eax+458h]
		cmp ecx, 0ffffffffh
		je short L9225e
		push 0h
		push ecx
		mov eax, ebx
		push 40h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L9225e:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ebp, dword ptr [eax+498h]
		cmp ebp, 0ffffffffh
		je short L92285
		push 0h
		push ebp
		mov eax, ebx
		push 5bh
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L92285:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ecx, dword ptr [eax+4d8h]
		cmp ecx, 0ffffffffh
		je short L922ac
		push 0h
		push ecx
		mov eax, ebx
		push 5dh
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L922ac:
		lea eax, dword ptr [ebx*4+0h]
		add eax, esi
		mov ebp, dword ptr [eax+518h]
		cmp ebp, 0ffffffffh
		je short L922d2
		push 0h
		push ebp
		push 6h
		or bl, 0b0h
		push ebx
		push esi
		call L92440
		add esp, 14h
L922d2:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5084h
L922e0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 0ch
		mov esi, dword ptr [esp+20h]
		mov ebp, dword ptr [esp+24h]
		mov ebx, esi
		lea edi, dword ptr [esi+80h]
L922f7:
		mov eax, dword ptr [ebx+55ch]
		cmp ebp, eax
		jne short L92322
		push 0h
		push 0h
		mov edx, dword ptr [ebx+5dch]
		push edx
		or al, 80h
		push eax
		push esi
		call L92440
		add esp, 14h
		mov dword ptr [ebx+55ch], 0ffffffffh
L92322:
		add ebx, 4h
		cmp ebx, edi
		jne short L922f7
		mov ebx, dword ptr [esi+4h]
		cmp dword ptr [ebx+1ach], 0h
		jle short L9236d
		mov ax, word ptr [ebx+1ach]
		push 0h
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 502h
		mov ecx, dword ptr [ebx+4h]
		push ecx
		call _AIL_call_driver
		mov dword ptr [ebx+1ach], 0h
		add esp, 10h
		mov dword ptr [ebx+1b0h], 0h
L9236d:
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5124h
L92380:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 0ch
		mov edi, dword ptr [esp+20h]
		mov ebx, edi
		xor esi, esi
		lea ebp, dword ptr [edi+80h]
L92395:
		mov eax, dword ptr [ebx+55ch]
		cmp eax, 0ffffffffh
		je short L923c2
		push 0h
		push 0h
		mov edx, dword ptr [ebx+5dch]
		push edx
		or al, 80h
		push eax
		push edi
		inc esi
		call L92440
		add esp, 14h
		mov dword ptr [ebx+55ch], 0ffffffffh
L923c2:
		add ebx, 4h
		cmp ebx, ebp
		jne short L92395
		mov ebx, dword ptr [edi+4h]
		mov dword ptr [edi+558h], 0h
		cmp dword ptr [ebx+1ach], 0h
		jle short L92417
		mov ax, word ptr [ebx+1ach]
		push 0h
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 502h
		mov ecx, dword ptr [ebx+4h]
		push ecx
		call _AIL_call_driver
		mov dword ptr [ebx+1ach], 0h
		add esp, 10h
		mov dword ptr [ebx+1b0h], 0h
L92417:
		test esi, esi
		je short L9242e
		call L79210
		test eax, eax
		jne short L9242e
		push 3h
		call _AIL_delay
		add esp, 4h
L9242e:
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	51e4h
L92440:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 14h
		mov esi, dword ptr [esp+28h]
		mov eax, dword ptr [esp+2ch]
		mov ebp, dword ptr [esp+30h]
		mov edi, dword ptr [esp+34h]
		mov edx, dword ptr [esi+4h]
		mov dword ptr [esp+10h], edx
		mov edx, eax
		and eax, 0fh
		and edx, 0f0h
		mov dword ptr [esp+0ch], eax
		mov eax, dword ptr [esi+eax*4+98h]
		mov dword ptr [esp+8h], edx
		mov dword ptr [esp+4h], eax
		cmp edx, 0b0h
		je short L92494
		cmp edx, 0c0h
		je short L92494
		cmp edx, 0e0h
		jne short L924b0
L92494:
		push edi
		mov eax, dword ptr [esp+0ch]
		mov edx, dword ptr [esp+10h]
		push ebp
		or eax, edx
		push eax
		lea eax, dword ptr [esi+0d8h]
		push eax
		call L928b0
		add esp, 10h
L924b0:
		cmp dword ptr [esp+8h], 0b0h
		jne near ptr L925e7
		cmp dword ptr [esp+38h], 0h
		je short L924e5
		mov eax, dword ptr [esp+0ch]
		shl eax, 2h
		add eax, esi
		mov edx, dword ptr [eax+2d8h]
		cmp edx, 0ffffffffh
		je short L924e5
		mov edi, edx
		mov dword ptr [eax+2d8h], 0ffffffffh
L924e5:
		mov edx, dword ptr [esp+0ch]
		shl edx, 2h
		mov eax, dword ptr [esp+4h]
		lea ebx, dword ptr [esi+edx*1]
		shl eax, 2h
		mov dword ptr [esp], ebx
		mov ebx, dword ptr [esp+10h]
		add eax, ebx
		cmp ebp, 6fh
		jb short L9253c
		jbe near ptr L92770
		cmp ebp, 75h
		jb short L9252c
		jbe near ptr L926e9
		cmp ebp, 76h
		jbe near ptr L92658
		cmp ebp, 77h
		je near ptr L92698
		jmp near ptr L925e7
L9252c:
		cmp ebp, 73h
		jb near ptr L925e7
		jbe short L9256a
		jmp near ptr L926b4
L9253c:
		cmp ebp, 6ch
		jb short L92551
		jbe short L92583
		cmp ebp, 6dh
		jbe near ptr L9275e
		jmp near ptr L9279d
L92551:
		cmp ebp, 6h
		jb near ptr L925e7
		jbe short L925a5
		cmp ebp, 7h
		je near ptr L9262b
		jmp near ptr L925e7
L9256a:
		mov eax, dword ptr [esi+1ch]
		mov al, byte ptr [edi+eax*1]
		mov edx, dword ptr [esp]
		and eax, 0ffh
		mov dword ptr [edx+2d8h], eax
		jmp near ptr L925e7
L92583:
		cmp dword ptr [esi+20h], 0h
		je near ptr L925e7
		push esi
		mov edx, dword ptr [esp+10h]
		push edx
		push edi
		call dword ptr [esi+20h]
		mov edx, dword ptr [esp]
		mov dword ptr [edx+2d8h], eax
		jmp near ptr L925e7
L925a5:
		push 0h
		push 0h
		mov eax, dword ptr [esp+14h]
		push 64h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
		push 0h
		push 0h
		mov eax, dword ptr [esp+14h]
		push 65h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
		push 0h
		push 0h
		mov eax, dword ptr [esp+14h]
		push 26h
		or al, 0b0h
		push eax
		push esi
		call L92440
		add esp, 14h
L925e7:
		mov eax, dword ptr [esp+4h]
		mov ecx, dword ptr [esp+10h]
		shl eax, 2h
		add eax, ecx
		cmp dword ptr [eax+24h], 1h
		jne short L92603
		cmp esi, dword ptr [eax+64h]
		jne near ptr L9289f
L92603:
		mov eax, dword ptr [esp+4h]
		mov ecx, dword ptr [esp+10h]
		shl eax, 2h
		mov edx, dword ptr [esp+8h]
		add eax, ecx
		cmp edx, 90h
		jne near ptr L92822
		inc dword ptr [eax+164h]
		jmp near ptr L92830
L9262b:
		mov edx, dword ptr [esi+3ch]
		imul edx, edi
		imul edx, dword ptr [ebx+1b4h]
		mov edi, 3f01h
		mov eax, edx
		sar edx, 1fh
		idiv edi
		mov edi, eax
		cmp eax, 7fh
		jle short L92650
		mov edi, 7fh
L92650:
		test edi, edi
		jge short L925e7
		xor edi, edi
		jmp short L925e7
L92658:
		mov dword ptr [esi+60h], 0h
		mov dword ptr [esi+70h], 0h
		mov eax, dword ptr [esi+6ch]
		mov edx, dword ptr [esi+70h]
		mov dword ptr [esi+64h], 0h
		sub edx, eax
		mov ebx, dword ptr [esi+28h]
		mov dword ptr [esi+70h], edx
		test ebx, ebx
		je near ptr L9289f
		mov ecx, dword ptr [esp+10h]
		push ecx
		push esi
		push 0h
		push 0h
		call dword ptr [esi+28h]
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L92698:
		cmp dword ptr [esi+24h], 0h
		je near ptr L9289f
		push esi
		mov ebp, dword ptr [esp+10h]
		push ebp
		push edi
		call dword ptr [esi+24h]
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L926b4:
		mov edx, esi
		xor eax, eax
L926b8:
		cmp dword ptr [edx+88h], 0ffffffffh
		je short L926ca
		inc eax
		add edx, 4h
		cmp eax, 4h
		jl short L926b8
L926ca:
		cmp eax, 4h
		je near ptr L9289f
		mov dword ptr [esi+eax*4+88h], edi
		mov edx, dword ptr [esi+18h]
		mov dword ptr [esi+eax*4+78h], edx
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L926e9:
		cmp edi, 40h
		jl near ptr L9289f
		mov eax, 3h
		lea edx, dword ptr [esi+0ch]
L926fa:
		cmp dword ptr [edx+88h], 0ffffffffh
		jne short L9270b
		dec eax
		sub edx, 4h
		test eax, eax
		jge short L926fa
L9270b:
		cmp eax, 0ffffffffh
		je near ptr L9289f
		shl eax, 2h
		add eax, esi
		mov ecx, dword ptr [eax+88h]
		test ecx, ecx
		jne short L92731
		mov eax, dword ptr [eax+78h]
		mov dword ptr [esi+18h], eax
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L92731:
		lea edi, dword ptr [ecx-1h]
		mov dword ptr [eax+88h], edi
		test edi, edi
		je short L9274c
		mov eax, dword ptr [eax+78h]
		mov dword ptr [esi+18h], eax
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9274c:
		mov dword ptr [eax+88h], 0ffffffffh
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9275e:
		push edi
		push esi
		call _AIL_branch_index
		add esp, 8h
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L92770:
		cmp dword ptr [eax+24h], 1h
		je near ptr L9289f
		cmp edi, 40h
		jge short L9278e
		mov dword ptr [eax+24h], 0h
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9278e:
		mov dword ptr [eax+24h], 2h
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9279d:
		mov ebp, dword ptr [esp+0ch]
		inc ebp
		cmp edi, 40h
		jl short L927e5
		cmp dword ptr [eax+24h], 1h
		je near ptr L9289f
		mov ecx, dword ptr [esp+10h]
		push ecx
		call _AIL_lock_channel
		mov edi, eax
		add esp, 4h
		test eax, eax
		je near ptr L9289f
		push eax
		push ebp
		push esi
		call _AIL_map_sequence_channel
		add esp, 0ch
		shl edi, 2h
		add edi, dword ptr [esp+10h]
		mov dword ptr [edi+60h], esi
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L927e5:
		mov edi, dword ptr [eax+24h]
		cmp edi, 1h
		jne near ptr L9289f
		mov eax, dword ptr [esp+0ch]
		push eax
		push esi
		call L922e0
		add esp, 8h
		mov eax, dword ptr [esp+4h]
		add eax, edi
		push eax
		push ebx
		call _AIL_release_channel
		add esp, 8h
		push ebp
		push ebp
		push esi
		call _AIL_map_sequence_channel
		add esp, 0ch
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L92822:
		cmp edx, 80h
		jne short L92830
		dec dword ptr [eax+164h]
L92830:
		mov eax, dword ptr [esp+4h]
		mov ebx, dword ptr [esp+10h]
		shl eax, 2h
		add eax, ebx
		mov ecx, dword ptr [esp+8h]
		mov dword ptr [eax+0e4h], esi
		cmp ecx, 90h
		jne short L9285d
		mov eax, dword ptr [esp+0ch]
		cmp dword ptr [esi+eax*4+218h], 40h
		jge short L9289f
L9285d:
		mov eax, dword ptr [esp+10h]
		cmp dword ptr [eax+1a4h], 0h
		je short L92885
		push eax
		mov ecx, eax
		mov eax, dword ptr [esp+0ch]
		push esi
		or eax, dword ptr [esp+0ch]
		push eax
		push ebp
		mov eax, ecx
		push edi
		call dword ptr [eax+1a4h]
		test eax, eax
		jne short L9289f
L92885:
		push edi
		mov eax, dword ptr [esp+0ch]
		mov edi, dword ptr [esp+8h]
		push ebp
		or eax, edi
		push eax
		mov ebp, dword ptr [esp+1ch]
		push ebp
		call L92ed0
		add esp, 10h
L9289f:
		add esp, 14h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5654h
L928b0:
		push ebx
		push esi
		push edi
		mov esi, dword ptr [esp+10h]
		mov ecx, dword ptr [esp+14h]
		mov eax, dword ptr [esp+18h]
		mov edx, dword ptr [esp+1ch]
		mov edi, ecx
		and ecx, 0fh
		lea ebx, dword ptr [ecx*4+0h]
		and edi, 0f0h
		add ebx, esi
		cmp edi, 0c0h
		jb short L928ed
		jbe short L928f9
		cmp edi, 0e0h
		je short L92902
		pop edi
		pop esi
		pop ebx
		ret
L928ed:
		cmp edi, 0b0h
		je short L92915
		pop edi
		pop esi
		pop ebx
		ret
L928f9:
		movsx eax, al
		mov dword ptr [ebx], eax
		pop edi
		pop esi
		pop ebx
		ret
L92902:
		movsx eax, al
		mov dword ptr [ebx+40h], eax
		movsx eax, dl
		mov dword ptr [ebx+80h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92915:
		cmp eax, 5dh
		jb short L92966
		jbe near ptr L92a61
		cmp eax, 70h
		jb short L92950
		jbe near ptr L929da
		cmp eax, 73h
		jb short L92943
		jbe near ptr L929f4
		cmp eax, 77h
		je near ptr L92a01
		pop edi
		pop esi
		pop ebx
		ret
L92943:
		cmp eax, 72h
		je near ptr L929e7
		pop edi
		pop esi
		pop ebx
		ret
L92950:
		cmp eax, 6eh
		jb short L92959
		jbe short L929b3
		jmp short L929c0
L92959:
		cmp eax, 6bh
		je near ptr L929cd
		pop edi
		pop esi
		pop ebx
		ret
L92966:
		cmp eax, 0ah
		jb short L92996
		jbe near ptr L92a2a
		cmp eax, 40h
		jb short L92989
		jbe near ptr L92a46
		cmp eax, 5bh
		je near ptr L92a54
		pop edi
		pop esi
		pop ebx
		ret
L92989:
		cmp eax, 0bh
		je near ptr L92a38
		pop edi
		pop esi
		pop ebx
		ret
L92996:
		cmp eax, 6h
		jb short L929aa
		jbe near ptr L92a6e
		cmp eax, 7h
		je short L92a1c
		pop edi
		pop esi
		pop ebx
		ret
L929aa:
		cmp eax, 1h
		je short L92a0e
		pop edi
		pop esi
		pop ebx
		ret
L929b3:
		movsx eax, dl
		mov dword ptr [ebx+0c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L929c0:
		movsx eax, dl
		mov dword ptr [ebx+100h], eax
		pop edi
		pop esi
		pop ebx
		ret
L929cd:
		movsx eax, dl
		mov dword ptr [ebx+140h], eax
		pop edi
		pop esi
		pop ebx
		ret
L929da:
		movsx eax, dl
		mov dword ptr [ebx+180h], eax
		pop edi
		pop esi
		pop ebx
		ret
L929e7:
		movsx eax, dl
		mov dword ptr [ebx+1c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L929f4:
		movsx eax, dl
		mov dword ptr [ebx+200h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a01:
		movsx eax, dl
		mov dword ptr [ebx+240h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a0e:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+280h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a1c:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+2c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a2a:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+300h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a38:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+340h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a46:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+380h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a54:
		movsx eax, dl
		mov dword ptr [ebx+3c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a61:
		movsx eax, dl
		mov dword ptr [ebx+400h], eax
		pop edi
		pop esi
		pop ebx
		ret
L92a6e:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+440h], eax
		pop edi
		pop esi
		pop ebx
		ret
		org	5824h
L92a80:
		push ebx
		push esi
		mov ecx, dword ptr [esp+0ch]
		mov ebx, dword ptr [esp+10h]
		mov eax, dword ptr [esp+14h]
		mov esi, ebx
		and ebx, 0fh
		lea edx, dword ptr [ebx*4+0h]
		and esi, 0f0h
		add edx, ecx
		cmp esi, 0c0h
		jb short L92ab9
		jbe short L92ac6
		cmp esi, 0e0h
		je short L92acb
		jmp near ptr L92c2a
L92ab9:
		cmp esi, 0b0h
		je short L92adc
		jmp near ptr L92c2a
L92ac6:
		mov eax, dword ptr [edx]
		pop esi
		pop ebx
		ret
L92acb:
		mov eax, dword ptr [edx+80h]
		mov ebx, dword ptr [edx+40h]
		shl eax, 7h
		or eax, ebx
		pop esi
		pop ebx
		ret
L92adc:
		cmp eax, 5dh
		jb short L92b40
		jbe near ptr L92c17
		cmp eax, 70h
		jb short L92b1f
		jbe near ptr L92bb8
		cmp eax, 73h
		jb short L92b0e
		jbe near ptr L92bca
		cmp eax, 77h
		je near ptr L92bd3
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
L92b0e:
		cmp eax, 72h
		je near ptr L92bc1
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
L92b1f:
		cmp eax, 6eh
		jb short L92b2f
		jbe near ptr L92b9d
		jmp near ptr L92ba6
L92b2f:
		cmp eax, 6bh
		je near ptr L92baf
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
L92b40:
		cmp eax, 0ah
		jb short L92b78
		jbe near ptr L92bf0
		cmp eax, 40h
		jb short L92b67
		jbe near ptr L92c04
		cmp eax, 5bh
		je near ptr L92c0e
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
L92b67:
		cmp eax, 0bh
		je near ptr L92bfa
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
L92b78:
		cmp eax, 6h
		jb short L92b90
		jbe near ptr L92c20
		cmp eax, 7h
		je short L92be6
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
L92b90:
		cmp eax, 1h
		je short L92bdc
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
L92b9d:
		mov eax, dword ptr [edx+0c0h]
		pop esi
		pop ebx
		ret
L92ba6:
		mov eax, dword ptr [edx+100h]
		pop esi
		pop ebx
		ret
L92baf:
		mov eax, dword ptr [edx+140h]
		pop esi
		pop ebx
		ret
L92bb8:
		mov eax, dword ptr [edx+180h]
		pop esi
		pop ebx
		ret
L92bc1:
		mov eax, dword ptr [edx+1c0h]
		pop esi
		pop ebx
		ret
L92bca:
		mov eax, dword ptr [edx+200h]
		pop esi
		pop ebx
		ret
L92bd3:
		mov eax, dword ptr [edx+240h]
		pop esi
		pop ebx
		ret
L92bdc:
		mov eax, dword ptr [ecx+ebx*4+280h]
		pop esi
		pop ebx
		ret
L92be6:
		mov eax, dword ptr [ecx+ebx*4+2c0h]
		pop esi
		pop ebx
		ret
L92bf0:
		mov eax, dword ptr [ecx+ebx*4+300h]
		pop esi
		pop ebx
		ret
L92bfa:
		mov eax, dword ptr [ecx+ebx*4+340h]
		pop esi
		pop ebx
		ret
L92c04:
		mov eax, dword ptr [ecx+ebx*4+380h]
		pop esi
		pop ebx
		ret
L92c0e:
		mov eax, dword ptr [edx+3c0h]
		pop esi
		pop ebx
		ret
L92c17:
		mov eax, dword ptr [edx+400h]
		pop esi
		pop ebx
		ret
L92c20:
		mov eax, dword ptr [ecx+ebx*4+440h]
		pop esi
		pop ebx
		ret
L92c2a:
		mov eax, 0ffffffffh
		pop esi
		pop ebx
		ret
		org	5c74h
L92ed0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov ebx, dword ptr [esp+2ch]
		mov edx, dword ptr [esp+30h]
		mov ecx, dword ptr [esp+38h]
		mov esi, dword ptr [L11fac0]
		mov edi, 1h
		test esi, esi
		je short L92f10
		mov eax, edx
		and eax, 0f0h
		cmp eax, 80h
		je short L92f0b
		cmp eax, 90h
		jne short L92f10
		test ecx, ecx
		jne short L92f10
L92f0b:
		mov edi, 2h
L92f10:
		mov al, byte ptr [esp+34h]
		mov byte ptr [esp+14h], cl
		mov byte ptr [esp+10h], dl
		mov esi, edx
		mov byte ptr [esp+0ch], al
		and esi, 0f0h
L92f28:
		dec edi
		cmp edi, 0ffffffffh
		je near ptr L93042
		cmp esi, 0b0h
		jb short L92f5a
		jbe short L92f76
		cmp esi, 0d0h
		jb short L92f50
		jbe short L92f7d
		cmp esi, 0e0h
		je short L92f76
		jmp short L92f84
L92f50:
		cmp esi, 0c0h
		je short L92f7d
		jmp short L92f84
L92f5a:
		cmp esi, 90h
		jb short L92f6e
		jbe short L92f76
		cmp esi, 0a0h
		je short L92f76
		jmp short L92f84
L92f6e:
		cmp esi, 80h
		jne short L92f84
L92f76:
		mov eax, 3h
		jmp short L92f86
L92f7d:
		mov eax, 2h
		jmp short L92f86
L92f84:
		xor eax, eax
L92f86:
		mov edx, dword ptr [ebx+1b0h]
		mov ebp, eax
		add eax, edx
		cmp eax, 200h
		jbe short L92fd8
		cmp dword ptr [ebx+1ach], 0h
		jle short L92fd8
		mov ax, word ptr [ebx+1ach]
		push 0h
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 502h
		mov eax, dword ptr [ebx+4h]
		push eax
		call _AIL_call_driver
		mov dword ptr [ebx+1ach], 0h
		add esp, 10h
		mov dword ptr [ebx+1b0h], 0h
L92fd8:
		mov eax, dword ptr [ebx+1b0h]
		mov edx, dword ptr [ebx+0ch]
		lea ecx, dword ptr [eax+1h]
		add eax, edx
		mov dword ptr [ebx+1b0h], ecx
		mov dl, byte ptr [esp+10h]
		mov byte ptr [eax+100h], dl
		mov eax, dword ptr [ebx+1b0h]
		mov edx, dword ptr [ebx+0ch]
		lea ecx, dword ptr [eax+1h]
		add eax, edx
		mov dword ptr [ebx+1b0h], ecx
		mov dl, byte ptr [esp+0ch]
		mov byte ptr [eax+100h], dl
		cmp ebp, 3h
		jne short L93037
		mov eax, dword ptr [ebx+1b0h]
		mov edx, dword ptr [ebx+0ch]
		lea ecx, dword ptr [eax+1h]
		add eax, edx
		mov dword ptr [ebx+1b0h], ecx
		mov dl, byte ptr [esp+14h]
		mov byte ptr [eax+100h], dl
L93037:
		inc dword ptr [ebx+1ach]
		jmp near ptr L92f28
L93042:
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5df4h
L93050:
		push ebx
		sub esp, 0ch
		mov ebx, dword ptr [esp+14h]
		cmp dword ptr [ebx+1ach], 0h
		jle short L93099
		mov ax, word ptr [ebx+1ach]
		push 0h
		mov word ptr [esp+8h], ax
		lea eax, dword ptr [esp+4h]
		push eax
		push 502h
		mov ecx, dword ptr [ebx+4h]
		push ecx
		call _AIL_call_driver
		mov dword ptr [ebx+1ach], 0h
		add esp, 10h
		mov dword ptr [ebx+1b0h], 0h
L93099:
		add esp, 0ch
		pop ebx
		ret
		org	59e4h
L92c40:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov edx, dword ptr [esp+18h]
		mov ebx, dword ptr [esp+1ch]
		xor ebp, ebp
L92c51:
		mov ecx, 4h
		add edx, ebp
		mov esi, offset Lc36c0
		mov edi, edx
		cld
		repe cmpsb
		setne al
		jbe short L92c69
		neg al
L92c69:
		test al, al
		je short L92c8b
		mov ecx, 4h
		mov esi, offset Lc36c8
		mov edi, edx
		cld
		repe cmpsb
		setne al
		jbe short L92c83
		neg al
L92c83:
		test al, al
		jne near ptr L92d7e
L92c8b:
		mov eax, dword ptr [edx+4h]
		mov ebp, eax
		mov edi, eax
		and ebp, 0ffh
		and edi, 0ff00h
		shl ebp, 18h
		shl edi, 8h
		add ebp, edi
		mov edi, eax
		and edi, 0ff0000h
		and eax, 0ff000000h
		shr edi, 8h
		shr eax, 18h
		add edi, ebp
		mov ecx, 4h
		add eax, edi
		mov esi, offset Lc36d0
		lea ebp, dword ptr [eax+8h]
		lea edi, dword ptr [edx+8h]
		cld
		repe cmpsb
		setne al
		jbe short L92cd7
		neg al
L92cd7:
		test al, al
		jne near ptr L92c51
		mov ecx, 4h
		mov esi, offset Lc36c0
		mov edi, edx
		cld
		repe cmpsb
		setne al
		jbe short L92cf5
		neg al
L92cf5:
		test al, al
		jne short L92d08
		test ebx, ebx
		jne near ptr L92d7e
		mov eax, edx
		jmp near ptr L92d80
L92d08:
		lea eax, dword ptr [edx+ebp*1]
		add edx, 0ch
		mov dword ptr [esp], eax
		cmp edx, eax
		jae short L92d7e
L92d15:
		mov ecx, 4h
		mov esi, offset Lc36d0
		lea edi, dword ptr [edx+8h]
		cld
		repe cmpsb
		setne al
		jbe short L92d2c
		neg al
L92d2c:
		test al, al
		jne short L92d40
		dec ebx
		cmp ebx, 0ffffffffh
		jne short L92d40
		mov eax, edx
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L92d40:
		mov eax, dword ptr [edx+4h]
		mov ebp, eax
		mov edi, eax
		and ebp, 0ffh
		and edi, 0ff00h
		shl ebp, 18h
		shl edi, 8h
		add ebp, edi
		mov edi, eax
		and edi, 0ff0000h
		and eax, 0ff000000h
		shr edi, 8h
		shr eax, 18h
		add edi, ebp
		add eax, edi
		add eax, 8h
		mov esi, dword ptr [esp]
		add edx, eax
		cmp edx, esi
		jb short L92d15
L92d7e:
		xor eax, eax
L92d80:
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5e44h
L930a0:
		mov eax, dword ptr [esp+4h]
		and eax, 0f0h
		cmp eax, 0b0h
		jb short L930cf
		jbe short L930e9
		cmp eax, 0d0h
		jb short L930c5
		jbe short L930ef
		cmp eax, 0e0h
		je short L930e9
		xor eax, eax
		ret
L930c5:
		cmp eax, 0c0h
		je short L930ef
		xor eax, eax
		ret
L930cf:
		cmp eax, 90h
		jb short L930e2
		jbe short L930e9
		cmp eax, 0a0h
		je short L930e9
		xor eax, eax
		ret
L930e2:
		cmp eax, 80h
		jne short L930f5
L930e9:
		mov eax, 3h
		ret
L930ef:
		mov eax, 2h
		ret
L930f5:
		xor eax, eax
		ret
		org	5b34h
L92d90:
		push ebx
		mov eax, dword ptr [esp+8h]
		mov ebx, eax
		mov edx, eax
		and ebx, 0ffh
		and edx, 0ff00h
		shl ebx, 18h
		shl edx, 8h
		add edx, ebx
		mov ebx, eax
		and ebx, 0ff0000h
		and eax, 0ff000000h
		shr ebx, 8h
		shr eax, 18h
		add edx, ebx
		add eax, edx
		pop ebx
		ret
		org	5b74h
L92dd0:
		push ebx
		push esi
		push edi
		mov edi, dword ptr [esp+10h]
		mov eax, 4h
		xor ecx, ecx
L92dde:
		mov edx, dword ptr [edi]
		xor ebx, ebx
		mov bl, byte ptr [edx]
		shl ecx, 7h
		mov esi, ebx
		inc edx
		and esi, 7fh
		mov dword ptr [edi], edx
		or ecx, esi
		test bl, 80h
		je short L92df9
		dec eax
		jne short L92dde
L92df9:
		mov eax, ecx
		pop edi
		pop esi
		pop ebx
		ret
		org	5ba4h
L92e00:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov ebp, dword ptr [esp+2ch]
		mov edi, dword ptr [esp+34h]
		cmp dword ptr [ebp+1ach], 0h
		jle short L92e50
		push 0h
		lea ecx, dword ptr [esp+10h]
		mov ax, word ptr [ebp+1ach]
		push ecx
		mov word ptr [esp+18h], ax
		push 502h
		mov ebx, dword ptr [ebp+4h]
		push ebx
		call _AIL_call_driver
		mov dword ptr [ebp+1ach], 0h
		add esp, 10h
		mov dword ptr [ebp+1b0h], 0h
L92e50:
		cmp edi, 200h
		jbe short L92e5f
		mov ecx, 200h
		jmp short L92e61
L92e5f:
		mov ecx, edi
L92e61:
		mov edi, dword ptr [ebp+0ch]
		mov esi, dword ptr [esp+30h]
		add edi, 100h
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov ecx, dword ptr [ebp+1ach]
		inc ecx
		mov dword ptr [ebp+1ach], ecx
		test ecx, ecx
		jle short L92ec5
		push 0h
		lea ecx, dword ptr [esp+4h]
		mov ax, word ptr [ebp+1ach]
		push ecx
		mov word ptr [esp+0ch], ax
		push 502h
		mov edi, dword ptr [ebp+4h]
		push edi
		call _AIL_call_driver
		mov dword ptr [ebp+1ach], 0h
		add esp, 10h
		mov dword ptr [ebp+1b0h], 0h
L92ec5:
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5ea4h
L93100:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1c1c], 0h
		jne near ptr L93211
		push offset L8f950
		push offset L93100
		call _AIL_vmm_lock_range
		add esp, 8h
		push 80h
		push offset Ld1b98
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Ld1c18
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc7c
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc80
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc84
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc88
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc94
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc8c
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc90
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc78
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc6c
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc74
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc70
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc64
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fc68
		mov ebx, 1h
		call _AIL_vmm_lock
		add esp, 8h
		mov dword ptr [Ld1c1c], ebx
L93211:
		pop edx
		pop ecx
		pop ebx
		ret
		org	6c24h
L93e80:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1c2c], 0h
		jne short L93ea9
		push offset L93420
		push offset L93e80
		mov ebx, 1h
		call _AIL_vmm_lock_range
		add esp, 8h
		mov dword ptr [Ld1c2c], ebx
L93ea9:
		pop edx
		pop ecx
		pop ebx
		ret
		org	6c54h
_AIL_API_redbook_set_volume:
		push ebx
		mov ebx, dword ptr [esp+8h]
		mov eax, dword ptr [esp+0ch]
		test ebx, ebx
		je short L93edc
		test eax, eax
		jl short L93edc
		cmp eax, 7fh
		jg short L93edc
		xor edx, edx
		mov dl, al
		mov eax, dword ptr [ebx]
		call L94440
		push ebx
		call _AIL_redbook_volume
		add esp, 4h
		pop ebx
		ret
L93edc:
		mov eax, 0ffffffffh
		pop ebx
		ret
		org	6c94h
_AIL_API_redbook_volume:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L93eff
		mov eax, dword ptr [eax]
		jmp near ptr L943a0
L93eff:
		mov eax, 0ffffffffh
		ret
		org	6cb4h
_AIL_API_redbook_resume:
		push ebx
		mov ebx, dword ptr [esp+8h]
		push ebx
		call _AIL_redbook_status
		add esp, 4h
		cmp eax, 2h
		jne short L93f3b
		mov edx, dword ptr [ebx+0ch]
		push edx
		mov ecx, dword ptr [ebx+8h]
		push ecx
		push ebx
		mov dword ptr [ebx+4h], 0h
		call _AIL_redbook_play
		add esp, 0ch
L93f3b:
		push ebx
		call _AIL_redbook_status
		add esp, 4h
		pop ebx
		ret
		org	68b4h
L93b10:
		push ebx
		push ecx
		push esi
		push edi
		push ebp
		sub esp, 10h
		mov esi, eax
		mov dword ptr [esp+0ch], edx
		mov eax, edx
		mov edi, dword ptr [esi+eax*4+518h]
		mov edx, dword ptr [esi+eax*4+598h]
		mov ebx, dword ptr [esi+eax*4+5d8h]
		mov dword ptr [esp], edx
		mov eax, dword ptr [esi+eax*4+558h]
		mov edx, dword ptr [esi+edi*4+94h]
		mov dword ptr [esp+8h], eax
		shl edx, 7h
		mov eax, dword ptr [esi+edi*4+54h]
		or eax, edx
		cmp eax, 2000h
		jle short L93b66
		mov edx, 1h
		sub eax, 1fffh
		jmp short L93b7c
L93b66:
		jge short L93b78
		mov edx, 2000h
		sub edx, eax
		mov eax, edx
		mov edx, 0ffffffffh
		jmp short L93b7c
L93b78:
		xor eax, eax
		xor edx, edx
L93b7c:
		imul edx, dword ptr [esi+edi*4+454h]
		add edx, dword ptr [esp+8h]
		test edx, edx
		jge short L93b8e
		xor edx, edx
L93b8e:
		cmp edx, 7fh
		jle short L93b98
		mov edx, 7fh
L93b98:
		mov ecx, dword ptr [esp]
		; mov ecx,DWORD PTR [ecx*4+0x93220]
		db	8bh,0ch,8dh
		dd	offset L93220
		mov dword ptr [esp+4h], ecx
		mov ecx, dword ptr [esp+8h]
		; mov edx,DWORD PTR [edx*4+0x93220]
		db	8bh,14h,95h
		dd	offset L93220
		; mov ecx,DWORD PTR [ecx*4+0x93220]
		db	8bh,0ch,8dh
		dd	offset L93220
		sub edx, ecx
		imul edx, eax
		mov eax, edx
		sar edx, 1fh
		shl edx, 0dh
		; sbb eax,edx
		db	1bh,0c2h
		sar eax, 0dh
		lea ebp, dword ptr [ecx+eax*1]
		cmp edi, 9h
		je short L93be9
		mov edx, ebx
		imul edx, ecx
		mov ebx, dword ptr [esp+4h]
		mov eax, edx
		sar edx, 1fh
		idiv ebx
		imul eax, ebp
		mov edx, eax
		jmp short L93bf0
L93be9:
		mov edx, ebx
		imul edx, ebp
		mov eax, edx
L93bf0:
		sar edx, 1fh
		idiv ecx
		mov ebx, eax
		mov eax, dword ptr [esp+0ch]
		push ebx
		mov ecx, dword ptr [esi+eax*4+4d4h]
		push ecx
		call _AIL_set_sample_playback_rate
		add esp, 8h
		add esp, 10h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
		org	69c4h
L93c20:
		push ebx
		push ecx
		push esi
		push edi
		push ebp
		shl edx, 2h
		lea ebx, dword ptr [eax+edx*1]
		mov edx, dword ptr [ebx+518h]
		shl edx, 2h
		lea esi, dword ptr [eax+edx*1]
		mov edx, dword ptr [esi+2d4h]
		imul edx, dword ptr [esi+354h]
		mov ecx, 7fh
		mov eax, edx
		sar edx, 1fh
		idiv ecx
		mov edx, dword ptr [ebx+618h]
		imul edx, eax
		mov eax, edx
		sar edx, 1fh
		idiv ecx
		push eax
		mov edi, dword ptr [ebx+4d4h]
		push edi
		call _AIL_set_sample_volume
		add esp, 8h
		mov ebp, dword ptr [esi+314h]
		push ebp
		mov eax, dword ptr [ebx+4d4h]
		push eax
		call _AIL_set_sample_pan
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
		org	6a34h
L93c90:
		push ecx
		push esi
		mov ecx, edx
		xor edx, edx
L93c96:
		mov esi, dword ptr [eax]
		cmp esi, 0ffffffffh
		je short L93cb2
		cmp ecx, esi
		jne short L93ca6
		cmp ebx, dword ptr [eax+4h]
		je short L93cb4
L93ca6:
		inc edx
		add eax, 20h
		cmp edx, 200h
		jl short L93c96
L93cb2:
		xor eax, eax
L93cb4:
		pop esi
		pop ecx
		ret
		org	6a64h
L93cc0:
		push ebx
		push esi
		push edi
		mov esi, dword ptr [esp+10h]
		mov ecx, dword ptr [esp+14h]
		mov eax, dword ptr [esp+18h]
		mov edx, dword ptr [esp+1ch]
		mov edi, ecx
		and ecx, 0fh
		lea ebx, dword ptr [ecx*4+0h]
		and edi, 0f0h
		add ebx, esi
		cmp edi, 0c0h
		jb short L93cfd
		jbe short L93d09
		cmp edi, 0e0h
		je short L93d12
		pop edi
		pop esi
		pop ebx
		ret
L93cfd:
		cmp edi, 0b0h
		je short L93d25
		pop edi
		pop esi
		pop ebx
		ret
L93d09:
		movsx eax, al
		mov dword ptr [ebx], eax
		pop edi
		pop esi
		pop ebx
		ret
L93d12:
		movsx eax, al
		mov dword ptr [ebx+40h], eax
		movsx eax, dl
		mov dword ptr [ebx+80h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93d25:
		cmp eax, 5bh
		jb short L93d76
		jbe near ptr L93e51
		cmp eax, 70h
		jb short L93d60
		jbe near ptr L93dd8
		cmp eax, 73h
		jb short L93d53
		jbe near ptr L93df2
		cmp eax, 77h
		je near ptr L93dff
		pop edi
		pop esi
		pop ebx
		ret
L93d53:
		cmp eax, 72h
		je near ptr L93de5
		pop edi
		pop esi
		pop ebx
		ret
L93d60:
		cmp eax, 6eh
		jb short L93d69
		jbe short L93dbe
		jmp short L93dcb
L93d69:
		cmp eax, 5dh
		je near ptr L93e5e
		pop edi
		pop esi
		pop ebx
		ret
L93d76:
		cmp eax, 7h
		jb short L93da6
		jbe near ptr L93e1a
		cmp eax, 0bh
		jb short L93d99
		jbe near ptr L93e36
		cmp eax, 40h
		je near ptr L93e44
		pop edi
		pop esi
		pop ebx
		ret
L93d99:
		cmp eax, 0ah
		je near ptr L93e28
		pop edi
		pop esi
		pop ebx
		ret
L93da6:
		cmp eax, 1h
		jb near ptr L93e75
		jbe short L93e0c
		cmp eax, 6h
		je near ptr L93e6b
		pop edi
		pop esi
		pop ebx
		ret
L93dbe:
		movsx eax, dl
		mov dword ptr [ebx+0c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93dcb:
		movsx eax, dl
		mov dword ptr [ebx+100h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93dd8:
		movsx eax, dl
		mov dword ptr [ebx+180h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93de5:
		movsx eax, dl
		mov dword ptr [ebx+1c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93df2:
		movsx eax, dl
		mov dword ptr [ebx+200h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93dff:
		movsx eax, dl
		mov dword ptr [ebx+240h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e0c:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+280h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e1a:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+2c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e28:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+300h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e36:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+340h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e44:
		movsx eax, dl
		mov dword ptr [ebx+380h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e51:
		movsx eax, dl
		mov dword ptr [ebx+3c0h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e5e:
		movsx eax, dl
		mov dword ptr [ebx+400h], eax
		pop edi
		pop esi
		pop ebx
		ret
L93e6b:
		movsx eax, dl
		mov dword ptr [esi+ecx*4+440h], eax
L93e75:
		pop edi
		pop esi
		pop ebx
		ret
		org	6264h
_AIL_API_create_wave_synthesizer:
		push ebx
		push esi
		push edi
		push ebp
		mov ebp, dword ptr [esp+18h]
		mov esi, dword ptr [esp+20h]
		cmp dword ptr [Ld1c2c], 0h
		jne short L934f2
		push offset L93420
		push offset L93e80
		mov ebx, 1h
		call _AIL_vmm_lock_range
		add esp, 8h
		mov dword ptr [Ld1c2c], ebx
L934f2:
		push 69ch
		call L703e0
		mov edi, eax
		add esp, 4h
		mov ebx, eax
		test eax, eax
		jne short L93524
		mov esi, offset Lc38e4
		mov edi, offset _AIL_error
		mov edx, edi
L93513:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L93513
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L93524:
		mov eax, dword ptr [esp+14h]
		mov dword ptr [edi], ebp
		push offset L936c0
		mov dword ptr [edi+4h], eax
		mov eax, dword ptr [esp+20h]
		push ebp
		mov dword ptr [edi+8h], eax
		call _AIL_register_event_callback
		add esp, 8h
		push offset L93ae0
		push ebp
		mov dword ptr [edi+0ch], eax
		call _AIL_register_timbre_callback
		add esp, 8h
		mov dword ptr [edi+10h], eax
		mov edx, edi
		mov dword ptr [ebp+1b8h], edi
		add edi, 40h
		mov ecx, 40h
		xor ebp, ebp
L93568:
		add edx, 4h
		mov dword ptr [edx+2d0h], 7fh
		mov dword ptr [edx+350h], 7fh
		mov dword ptr [edx+10h], ebp
		mov dword ptr [edx+50h], ebp
		mov dword ptr [edx+90h], ecx
		mov dword ptr [edx+1d0h], ebp
		mov eax, dword ptr [L11fab4]
		mov dword ptr [edx+310h], ecx
		mov dword ptr [edx+450h], eax
		cmp edx, edi
		jne short L93568
		mov edi, 10h
		mov dword ptr [ebx+514h], 0h
		cmp esi, 10h
		jle near ptr L9365f
		mov eax, edi
		jmp near ptr L93661
L935c5:
		mov ebp, dword ptr [ebx+4h]
		push ebp
		call _AIL_allocate_sample_handle
		mov edx, dword ptr [ebx+514h]
		mov dword ptr [ebx+edx*4+4d4h], eax
		mov eax, dword ptr [ebx+514h]
		mov edx, dword ptr [ebx+eax*4+4d4h]
		add esp, 4h
		test edx, edx
		jne short L9364d
		mov esi, offset Lc3910
		mov edi, offset _AIL_error
		mov edx, edi
L935fb:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L935fb
		mov esi, dword ptr [ebx+514h]
		dec esi
		mov dword ptr [ebx+514h], esi
		test esi, esi
		jl short L9363d
L93616:
		mov eax, dword ptr [ebx+514h]
		mov esi, dword ptr [ebx+eax*4+4d4h]
		push esi
		call _AIL_release_sample_handle
		mov edi, dword ptr [ebx+514h]
		dec edi
		add esp, 4h
		mov dword ptr [ebx+514h], edi
		test edi, edi
		jge short L93616
L9363d:
		push ebx
		call L703b0
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9364d:
		lea ecx, dword ptr [eax+1h]
		mov dword ptr [ebx+514h], ecx
		cmp esi, 10h
		jle short L9365f
		mov eax, edi
		jmp short L93661
L9365f:
		mov eax, esi
L93661:
		cmp eax, dword ptr [ebx+514h]
		jg near ptr L935c5
		mov edx, ebx
		lea eax, dword ptr [ebx+40h]
L93672:
		add edx, 4h
		mov dword ptr [edx+490h], 0h
		cmp edx, eax
		jne short L93672
		mov ebp, dword ptr [ebx+514h]
		xor eax, eax
		test ebp, ebp
		jle short L936a9
		mov edx, ebx
L93691:
		mov dword ptr [edx+518h], 0ffffffffh
		inc eax
		mov ecx, dword ptr [ebx+514h]
		add edx, 4h
		cmp eax, ecx
		jl short L93691
L936a9:
		mov eax, ebx
		mov dword ptr [ebx+698h], 0h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6464h
L936c0:
		push esi
		push edi
		push ebp
		mov eax, dword ptr [esp+18h]
		mov esi, dword ptr [esp+20h]
		mov ebx, eax
		mov edi, eax
		and ebx, 0f0h
		and edi, 0fh
		mov esi, dword ptr [esi+1b8h]
		cmp ebx, 0b0h
		je short L936f6
		cmp ebx, 0c0h
		je short L936f6
		cmp ebx, 0e0h
		jne short L9370d
L936f6:
		mov edx, dword ptr [esp+10h]
		push edx
		mov ecx, dword ptr [esp+18h]
		push ecx
		push eax
		lea eax, dword ptr [esi+14h]
		push eax
		call L93cc0
		add esp, 10h
L9370d:
		cmp ebx, 90h
		jne short L93721
		cmp dword ptr [esp+10h], 0h
		jne short L93721
		mov ebx, 80h
L93721:
		lea ebp, dword ptr [edi*4+0h]
		add ebp, esi
		cmp ebx, 0b0h
		jb short L93757
		jbe short L9377a
		cmp ebx, 0c0h
		jb near ptr L93ad8
		jbe near ptr L93898
		cmp ebx, 0e0h
		je near ptr L938b8
		jmp near ptr L93ad8
L93757:
		cmp ebx, 80h
		jb near ptr L93ad8
		jbe near ptr L93a75
		cmp ebx, 90h
		je near ptr L93903
		jmp near ptr L93ad8
L9377a:
		mov edx, dword ptr [esp+14h]
		cmp edx, 7h
		jb short L937a4
		jbe short L937b1
		cmp edx, 0ah
		jb near ptr L93ad8
		cmp edx, 0bh
		jbe short L937b1
		cmp edx, 7bh
		je near ptr L93847
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 14h
L937a4:
		cmp edx, 6h
		je short L937fc
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 14h
L937b1:
		mov ecx, dword ptr [esi+514h]
		xor ebx, ebx
		test ecx, ecx
		jle near ptr L93ad8
		mov ebp, esi
L937c3:
		cmp edi, dword ptr [ebp+518h]
		jne short L937e8
		mov edx, dword ptr [ebp+4d4h]
		push edx
		call _AIL_sample_status
		add esp, 4h
		cmp eax, 4h
		jne short L937e8
		mov edx, ebx
		mov eax, esi
		call L93c20
L937e8:
		inc ebx
		mov ecx, dword ptr [esi+514h]
		add ebp, 4h
		cmp ebx, ecx
		jge near ptr L93ad8
		jmp short L937c3
L937fc:
		mov eax, dword ptr [esi+514h]
		xor ebx, ebx
		test eax, eax
		jle near ptr L93ad8
		mov ebp, esi
L9380e:
		cmp edi, dword ptr [ebp+518h]
		jne short L93833
		mov edx, dword ptr [ebp+4d4h]
		push edx
		call _AIL_sample_status
		add esp, 4h
		cmp eax, 4h
		jne short L93833
		mov edx, ebx
		mov eax, esi
		call L93b10
L93833:
		inc ebx
		mov ecx, dword ptr [esi+514h]
		add ebp, 4h
		cmp ebx, ecx
		jge near ptr L93ad8
		jmp short L9380e
L93847:
		mov edx, dword ptr [esi+514h]
		xor ebp, ebp
		test edx, edx
		jle near ptr L93ad8
		mov ebx, esi
L93859:
		cmp edi, dword ptr [ebx+518h]
		jne short L93884
		mov eax, dword ptr [ebx+4d4h]
		push eax
		call _AIL_sample_status
		add esp, 4h
		cmp eax, 4h
		jne short L93884
		mov edx, dword ptr [ebx+4d4h]
		push edx
		call _AIL_end_sample
		add esp, 4h
L93884:
		inc ebp
		mov edx, dword ptr [esi+514h]
		add ebx, 4h
		cmp ebp, edx
		jge near ptr L93ad8
		jmp short L93859
L93898:
		mov ebx, dword ptr [esp+14h]
		mov edx, dword ptr [ebp+1d4h]
		mov eax, dword ptr [esi+8h]
		call L93c90
		mov dword ptr [ebp+494h], eax
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 14h
L938b8:
		mov eax, dword ptr [esi+514h]
		xor ebx, ebx
		test eax, eax
		jle near ptr L93ad8
		mov ebp, esi
L938ca:
		cmp edi, dword ptr [ebp+518h]
		jne short L938ef
		mov eax, dword ptr [ebp+4d4h]
		push eax
		call _AIL_sample_status
		add esp, 4h
		cmp eax, 4h
		jne short L938ef
		mov edx, ebx
		mov eax, esi
		call L93b10
L938ef:
		inc ebx
		mov edx, dword ptr [esi+514h]
		add ebp, 4h
		cmp ebx, edx
		jge near ptr L93ad8
		jmp short L938ca
L93903:
		cmp edi, 9h
		jne short L9391f
		mov ebx, dword ptr [esp+14h]
		mov edx, 7fh
		mov eax, dword ptr [esi+8h]
		call L93c90
		mov dword ptr [ebp+494h], eax
L9391f:
		cmp dword ptr [esi+edi*4+494h], 0h
		je near ptr L93ad8
		mov ecx, dword ptr [esi+514h]
		xor ebx, ebx
		test ecx, ecx
		jle short L9395d
		mov ebp, esi
L9393b:
		mov eax, dword ptr [ebp+4d4h]
		push eax
		call _AIL_sample_status
		add esp, 4h
		cmp eax, 2h
		je short L9395d
		inc ebx
		mov ecx, dword ptr [esi+514h]
		add ebp, 4h
		cmp ebx, ecx
		jl short L9393b
L9395d:
		cmp ebx, dword ptr [esi+514h]
		jne short L939a0
		mov edx, 0ffffffffh
		mov ecx, ebx
		xor ebp, ebp
		test ecx, ecx
		jle short L93990
		mov eax, esi
L93974:
		mov ecx, dword ptr [eax+658h]
		cmp edx, ecx
		jb short L93982
		mov edx, ecx
		mov ebx, ebp
L93982:
		inc ebp
		mov ecx, dword ptr [esi+514h]
		add eax, 4h
		cmp ebp, ecx
		jl short L93974
L93990:
		mov ebp, dword ptr [esi+ebx*4+4d4h]
		push ebp
		call _AIL_end_sample
		add esp, 4h
L939a0:
		mov eax, dword ptr [esp+14h]
		mov dword ptr [esi+ebx*4+518h], edi
		mov dword ptr [esi+ebx*4+558h], eax
		mov eax, dword ptr [esi+edi*4+494h]
		mov eax, dword ptr [eax+8h]
		mov dword ptr [esi+ebx*4+598h], eax
		mov eax, dword ptr [esi+edi*4+494h]
		mov eax, dword ptr [eax+1ch]
		mov dword ptr [esi+ebx*4+5d8h], eax
		mov eax, dword ptr [esp+10h]
		mov dword ptr [esi+ebx*4+618h], eax
		mov eax, dword ptr [esi+698h]
		lea edx, dword ptr [eax+1h]
		mov dword ptr [esi+698h], edx
		mov ebp, dword ptr [esi+ebx*4+4d4h]
		push ebp
		mov dword ptr [esi+ebx*4+658h], eax
		call _AIL_init_sample
		mov eax, dword ptr [esi+edi*4+494h]
		add esp, 4h
		mov edx, dword ptr [eax+18h]
		push edx
		mov ecx, dword ptr [eax+14h]
		push ecx
		mov ebp, dword ptr [esi+ebx*4+4d4h]
		push ebp
		call _AIL_set_sample_type
		mov eax, dword ptr [esi+edi*4+494h]
		add esp, 0ch
		mov edx, dword ptr [eax+10h]
		mov ecx, dword ptr [eax+0ch]
		push edx
		mov edx, dword ptr [esi+8h]
		add edx, ecx
		push edx
		mov edi, dword ptr [esi+ebx*4+4d4h]
		push edi
		call _AIL_set_sample_address
		add esp, 0ch
		mov edx, ebx
		mov eax, esi
		call L93b10
		mov edx, ebx
		mov eax, esi
		call L93c20
		mov ebp, dword ptr [esi+ebx*4+4d4h]
		push ebp
		call _AIL_start_sample
		mov eax, 1h
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		ret 14h
L93a75:
		cmp edi, 9h
		je short L93ad8
		mov eax, dword ptr [esi+514h]
		xor ebp, ebp
		test eax, eax
		jle short L93ad8
		mov ebx, esi
L93a88:
		cmp edi, dword ptr [ebx+518h]
		jne short L93aca
		mov ecx, dword ptr [esp+14h]
		cmp ecx, dword ptr [ebx+558h]
		jne short L93aca
		mov eax, dword ptr [ebx+4d4h]
		push eax
		call _AIL_sample_status
		add esp, 4h
		cmp eax, 4h
		jne short L93aca
		mov edx, dword ptr [ebx+4d4h]
		push edx
		call _AIL_end_sample
		mov eax, 1h
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		ret 14h
L93aca:
		inc ebp
		mov eax, dword ptr [esi+514h]
		add ebx, 4h
		cmp ebp, eax
		jl short L93a88
L93ad8:
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		ret 14h
		org	6884h
L93ae0:
		mov ebx, dword ptr [esp+4h]
		mov edx, dword ptr [esp+8h]
		mov eax, dword ptr [esp+0ch]
		mov eax, dword ptr [eax+1b8h]
		mov eax, dword ptr [eax+8h]
		call L93c90
		test eax, eax
		setne al
		and eax, 0ffh
		ret 0ch
		org	5fc4h
L93220:
		or byte ptr [eax], al
		add byte ptr [eax], al
		adc dword ptr [eax], eax
		add byte ptr [eax], al
		adc al, byte ptr [eax]
		add byte ptr [eax], al
		adc eax, dword ptr [eax]
		add byte ptr [eax], al
		adc al, 0h
		add byte ptr [eax], al
		adc eax, 17000000h
		add byte ptr [eax], al
		add byte ptr [eax], bl
		add byte ptr [eax], al
		add byte ptr [edx], bl
		add byte ptr [eax], al
		add byte ptr [ebx], bl
		add byte ptr [eax], al
		add byte ptr ds:1e000000h, bl
		add byte ptr [eax], al
		add byte ptr [eax], ah
		add byte ptr [eax], al
		add byte ptr [edx], ah
		add byte ptr [eax], al
		add byte ptr [eax+eax*1], ah
		add byte ptr [eax], al
		add byte ptr es:[eax], al
		add byte ptr [ecx], ch
		add byte ptr [eax], al
		add byte ptr [ebx], ch
		add byte ptr [eax], al
		add byte ptr [esi], ch
		add byte ptr [eax], al
		add byte ptr [ecx], dh
		add byte ptr [eax], al
		add byte ptr [ebx], dh
		add byte ptr [eax], al
		add byte ptr [edi], dh
		add byte ptr [eax], al
		add byte ptr [edx], bh
		add byte ptr [eax], al
		add byte ptr ds:41000000h, bh
		add byte ptr [eax], al
		add byte ptr [ebp+0h], al
		add byte ptr [eax], al
		dec ecx
		add byte ptr [eax], al
		add byte ptr [ebp+0h], cl
		add byte ptr [eax], al
		push edx
		add byte ptr [eax], al
		; add BYTE PTR [edi+0x0],dl
		db	0h,57h,0h
		add byte ptr [eax], al
		pop esp
		add byte ptr [eax], al
		; add BYTE PTR [edx+0x0],ah
		db	0h,62h,0h
		add byte ptr [eax], al
		add byte ptr [bx+si], al
		; add BYTE PTR [esi+0x0],ch
		db	0h,6eh,0h
		add byte ptr [eax], al
		je short L932aa
L932aa:
		add byte ptr [eax], al
		jnp short L932ae
L932ae:
		add byte ptr [eax], al
		; add BYTE PTR [eax],0x0
		db	82h,0h,0h
		add byte ptr [edx-6e000000h], cl
		add byte ptr [eax], al
		add byte ptr [ebx-5c000000h], bl
		add byte ptr [eax], al
		add byte ptr [esi-47000000h], ch
		add byte ptr [eax], al
		add ah, al
		add byte ptr [eax], al
		add bh, cl
		add byte ptr [eax], al
		add ah, bl
		add byte ptr [eax], al
		add cl, ch
		add byte ptr [eax], al
		add bh, dh
		add byte ptr [eax], al
		add byte ptr ds:15000001h, al
		add dword ptr [eax], eax
		add byte ptr ds:37000001h, ah
		add dword ptr [eax], eax
		add byte ptr [ecx+1h], cl
		add byte ptr [eax], al
		pop ebp
		add dword ptr [eax], eax
		add byte ptr [edx+1h], dh
		add byte ptr [eax], al
		mov byte ptr [ecx], al
		add byte ptr [eax], al
		lahf
		add dword ptr [eax], eax
		add byte ptr [eax-2dffffffh], bh
		add dword ptr [eax], eax
		add ch, ch
		add dword ptr [eax], eax
		add byte ptr [ebx], cl
		add al, byte ptr [eax]
		add byte ptr [edx], ch
		add al, byte ptr [eax]
		add byte ptr [ebx+2h], cl
		add byte ptr [eax], al
		outsb
		add al, byte ptr [eax]
		add byte ptr [ebx-45fffffeh], dl
		add al, byte ptr [eax]
		add ah, ah
		add al, byte ptr [eax]
		add byte ptr [eax], dl
		add eax, dword ptr [eax]
		add byte ptr [esi], bh
		add eax, dword ptr [eax]
		add byte ptr [eax+3h], dh
		add byte ptr [eax], al
		movsb
		add eax, dword ptr [eax]
		add bl, bl
		add eax, dword ptr [eax]
		add byte ptr [esi], dl
		add al, 0h
		; add BYTE PTR [esp+eax*1+0x0],dl
		db	0h,54h,4h,0h
		add byte ptr [esi-23fffffch], dl
		add al, 0h
		add byte ptr [esi], ah
		add eax, 5740000h
		add byte ptr [eax], al
		enter 5h, 0h
		and byte ptr [esi], al
		add byte ptr [eax], al
		jge short L93368
		add byte ptr [eax], al
		loopne L9336c
		add byte ptr [eax], al
L93368:
		dec eax
		pop es
		add byte ptr [eax], al
L9336c:
		mov bh, 7h
		add byte ptr [eax], al
		sub eax, 0a9000008h
		or byte ptr [eax], al
		add byte ptr ds:0b8000009h, ch
		or dword ptr [eax], eax
		; add BYTE PTR [edx+ecx*1+0x0],cl
		db	0h,4ch,0ah,0h
		add cl, ch
		or al, byte ptr [eax]
		add byte ptr [eax+4000000bh], dl
		or al, 0h
		add dl, bh
		or al, 0h
		add al, al
		or eax, 0e910000h
		add byte ptr [eax], al
		outsd
		; sldt WORD PTR [eax]
		db	0fh,0h,0h
		pop edx
		adc byte ptr [eax], al
		add byte ptr [ebx+11h], dl
		add byte ptr [eax], al
		pop ebx
		adc al, byte ptr [eax]
		add byte ptr [ecx+13h], dh
		add byte ptr [eax], al
		cdq
		adc al, 0h
		add bl, dl
		adc eax, 17200000h
		add byte ptr [eax], al
		sbb byte ptr [eax], 0h
		add ah, dh
		sbb dword ptr [eax], eax
		add byte ptr [eax+2300001bh], al
		sbb eax, 1ede0000h
		add byte ptr [eax], al
		mov ah, 20h
		add byte ptr [eax], al
		cmpsb
		and al, byte ptr [eax]
		add byte ptr [esi-1cffffdch], dh
		add byte ptr es:[eax], al
		xor ebp, dword ptr [ecx]
		add byte ptr [eax], al
		cmpsb
		sub eax, dword ptr [eax]
		add byte ptr [eax+2eh], al
		add byte ptr [eax], al
		add byte ptr [ecx], dh
		add byte ptr [eax], al
		; jmp 0x93428
		db	0e9h,33h,0h,0h,0h
		; aaa
		db	37h
		add byte ptr [eax], al
		inc esi
		cmp al, byte ptr [eax]
		add byte ptr [ebp+edi*1+41690000h], bh
		add byte ptr [eax], al
		dec esp
		inc ebp
		add byte ptr [eax], al
		insb
		dec ecx
		add byte ptr [eax], al
		; (bad)
		db	0c6h
		dec ebp
		add byte ptr [eax], al
		push dx
		add byte ptr [eax], al
		dec esp
		push edi
		add byte ptr [eax], al
		; sbb BYTE PTR [eax+eax*1+0x0],0x0
		db	80h,5ch,0h,0h,0h
		; bound eax,QWORD PTR [eax]
		db	62h,0h
		; add BYTE PTR [ebx+0x51],dl
		db	0h
L93420	label	byte
		db	53h,51h
		push edx
		; cmp DWORD PTR ds:0xd1c2c,0x0
		db	83h,3dh
		dd	offset Ld1c2c
		db	0h
		je short L93446
		push offset L93420
		push offset L93e80
		xor ebx, ebx
		call _AIL_vmm_unlock_range
		add esp, 8h
		mov dword ptr [Ld1c2c], ebx
L93446:
		pop edx
		pop ecx
		pop ebx
		ret
		org	61f4h
_AIL_API_destroy_wave_synthesizer:
		push ebx
		push esi
		push edi
		push ebp
		mov edi, dword ptr [esp+14h]
		test edi, edi
		je short L934ae
		mov edx, dword ptr [edi+514h]
		xor esi, esi
		test edx, edx
		jle short L93487
		mov ebx, edi
L9346a:
		mov ecx, dword ptr [ebx+4d4h]
		push ecx
		add ebx, 4h
		inc esi
		call _AIL_release_sample_handle
		mov ebp, dword ptr [edi+514h]
		add esp, 4h
		cmp esi, ebp
		jl short L9346a
L93487:
		mov eax, dword ptr [edi+0ch]
		push eax
		mov edx, dword ptr [edi]
		push edx
		call _AIL_register_event_callback
		add esp, 8h
		mov ebx, dword ptr [edi+10h]
		push ebx
		mov ecx, dword ptr [edi]
		push ecx
		call _AIL_register_timbre_callback
		add esp, 8h
		push edi
		call L703b0
		add esp, 4h
L934ae:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6d44h
_AIL_API_redbook_stop:
		push ebx
		push esi
		mov esi, dword ptr [esp+0ch]
		push esi
		call _AIL_redbook_status
		add esp, 4h
		test eax, eax
		je short L93fec
		mov edx, dword ptr [L11fe9c]
		mov dword ptr [esi+4h], 0h
		mov ebx, dword ptr [L11fe98]
		mov eax, dword ptr [esi]
		xor ecx, ecx
		mov byte ptr [edx+2h], 85h
		call L94db0
		mov edx, dword ptr [L11fe9c]
		mov ebx, dword ptr [L11fe98]
		mov eax, dword ptr [esi]
		xor ecx, ecx
		mov byte ptr [edx+2h], 85h
		call L94db0
L93fec:
		push esi
		call _AIL_redbook_status
		add esp, 4h
		pop esi
		pop ebx
		ret
		org	6cf4h
_AIL_API_redbook_pause:
		push ebx
		push esi
		mov esi, dword ptr [esp+0ch]
		push esi
		call _AIL_redbook_status
		add esp, 4h
		cmp eax, 1h
		jne short L93f90
		push esi
		call _AIL_redbook_position
		mov edx, dword ptr [L11fe9c]
		mov ebx, dword ptr [L11fe98]
		mov dword ptr [esi+4h], 1h
		add esp, 4h
		mov dword ptr [esi+8h], eax
		xor ecx, ecx
		mov eax, dword ptr [esi]
		mov byte ptr [edx+2h], 85h
		call L94db0
L93f90:
		push esi
		call _AIL_redbook_status
		add esp, 4h
		pop esi
		pop ebx
		ret
		org	7c14h
L94e70:
		push ebx
		push ecx
		sub esp, 38h
		mov ebx, 300h
		push 31h
		mov dword ptr [esp+24h], eax
		mov dword ptr [esp+34h], edx
		xor ecx, ecx
		lea eax, dword ptr [esp+20h]
		mov dword ptr [esp+20h], ebx
		mov dword ptr [esp+28h], ecx
		push eax
		lea eax, dword ptr [esp+8h]
		mov word ptr [edx+30h], 0h
		push eax
		mov word ptr [edx+2eh], 0h
		call dword ptr [Lcf9a8]
		add esp, 38h
		pop ecx
		pop ebx
		ret
		org	7b54h
L94db0:
		push esi
		push edi
		push ebp
		sub esp, 74h
		mov ebp, eax
		mov esi, edx
		mov dword ptr [esp+70h], ebx
		mov dword ptr [esp+6ch], ecx
		mov ecx, 32h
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
		mov edx, 1510h
		mov eax, dword ptr [esp+70h]
		mov ebx, 300h
		mov ecx, 2fh
		shr eax, 10h
		mov dword ptr [esp+18h], ebp
		mov word ptr [esp+22h], ax
		mov eax, dword ptr [esp+6ch]
		mov dword ptr [esp+1ch], edx
		mov dword ptr [esp+10h], eax
		push 31h
		mov word ptr [esi+3h], 0ffffh
		xor edi, edi
		mov byte ptr [esi], 0dh
		xor edx, edx
		mov byte ptr [esi+1h], 0h
		lea eax, dword ptr [esp+4h]
		mov dword ptr [esp+54h], ebx
		mov dword ptr [esp+58h], ecx
		mov dword ptr [esp+68h], eax
		lea eax, dword ptr [esp+54h]
		mov dword ptr [esp+5ch], edi
		push eax
		lea eax, dword ptr [esp+3ch]
		xor ebx, ebx
		push eax
		mov word ptr [esp+3ch], dx
		mov word ptr [esp+3ah], bx
		call dword ptr [Lcf9a8]
		test byte ptr [esi+4h], 80h
		sete al
		and eax, 0ffh
		add esp, 74h
		pop ebp
		pop edi
		pop esi
		ret
		org	7874h
L94ad0:
		push ebx
		push ecx
		push esi
		push edi
		push ebp
		sub esp, 10h
		mov dword ptr [esp+4h], eax
		mov dword ptr [esp], edx
		mov esi, dword ptr [L11fe9c]
		lea edi, dword ptr [esi+0dh]
		lea ebp, dword ptr [esi+1ah]
		lea eax, dword ptr [esi+21h]
		mov ebx, ebp
		mov dword ptr [esp+8h], eax
		sub ebx, esi
		mov eax, dword ptr [L11fe98]
		mov word ptr [edi+5h], 7h
		add eax, ebx
		mov dword ptr [edi+1h], eax
		mov byte ptr [ebp+0h], 0ah
		xor ecx, ecx
		mov byte ptr [esi+2h], 3h
		mov edx, esi
		mov byte ptr [edi], 0h
		mov ebx, dword ptr [L11fe98]
		mov word ptr [edi+7h], 0h
		mov eax, dword ptr [esp+4h]
		mov dword ptr [edi+9h], 0h
		call L94db0
		test eax, eax
		je near ptr L94bf3
		mov ebx, dword ptr [esp+8h]
		mov eax, dword ptr [L11fe98]
		sub ebx, esi
		add eax, ebx
		mov dword ptr [edi+1h], eax
		mov eax, dword ptr [esp+8h]
		mov word ptr [edi+5h], 7h
		mov byte ptr [eax], 0bh
		xor eax, eax
		mov al, byte ptr [ebp+1h]
		mov dword ptr [esp+0ch], eax
		jmp short L94bc0
L94b61:
		mov edx, dword ptr [esp+8h]
		mov al, byte ptr [esp+0ch]
		mov byte ptr [edx+1h], al
		mov ebx, dword ptr [L11fe98]
		mov byte ptr [esi+2h], 3h
		xor ecx, ecx
		mov byte ptr [edi], 0h
		mov eax, dword ptr [esp+4h]
		mov word ptr [edi+7h], 0h
		mov edx, esi
		mov dword ptr [edi+9h], 0h
		call L94db0
		test eax, eax
		je short L94bf3
		mov eax, dword ptr [esp+8h]
		mov edx, dword ptr [esp+0ch]
		mov eax, dword ptr [eax+2h]
		xor ebx, ebx
		call L94d10
		mov bl, byte ptr [ebp+1h]
		sub edx, ebx
		lea ebx, dword ptr [edx*4+0h]
		add ebx, dword ptr [esp]
		inc eax
		mov dword ptr [ebx+4h], eax
		inc dword ptr [esp+0ch]
L94bc0:
		xor eax, eax
		mov edx, dword ptr [esp+0ch]
		mov al, byte ptr [ebp+2h]
		cmp eax, edx
		jge short L94b61
		xor ebx, ebx
		mov bl, byte ptr [ebp+1h]
		sub eax, ebx
		mov edx, dword ptr [esp]
		inc eax
		mov dword ptr [edx], eax
		mov eax, dword ptr [ebp+3h]
		call L94d10
		mov ebx, dword ptr [edx]
		shl ebx, 2h
		add ebx, edx
		mov dword ptr [ebx+4h], eax
		mov eax, 1h
		jmp short L94bf5
L94bf3:
		xor eax, eax
L94bf5:
		add esp, 10h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
		org	79a4h
L94c00:
		push ebx
		push edx
		mov bl, al
		xor edx, edx
		mov dl, al
		mov eax, edx
		sar edx, 1fh
		shl edx, 4h
		; sbb eax,edx
		db	1bh,0c2h
		sar eax, 4h
		mov edx, eax
		shl eax, 2h
		add eax, edx
		mov dl, bl
		add eax, eax
		and dl, 0fh
		and edx, 0ffh
		add eax, edx
		pop edx
		pop ebx
		ret
		org	79d4h
L94c30:
		push ebx
		push ecx
		push edx
		push esi
		mov ebx, eax
		mov ecx, 3e8h
		xor edx, edx
		div ecx
		mov ecx, 3ch
		xor edx, edx
		div ecx
		lea eax, dword ptr [edx*4+0h]
		add eax, edx
		mov ecx, 0ea60h
		mov esi, eax
		mov edx, eax
		shl esi, 4h
		xor edx, eax
		sub esi, eax
		mov eax, ebx
		div ecx
		mov edx, eax
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add eax, edx
		shl eax, 2h
		mov edx, eax
		shl eax, 3h
		add eax, edx
		mov ecx, 3e8h
		add esi, eax
		xor edx, edx
		mov eax, ebx
		div ecx
		lea eax, dword ptr [edx*4+0h]
		add eax, edx
		mov edx, eax
		shl eax, 4h
		sub eax, edx
		xor edx, edx
		div ecx
		add eax, esi
		sub eax, 96h
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	7a54h
L94cb0:
		push ecx
		push esi
		mov ecx, eax
		and edx, 0ffh
		mov esi, edx
		shl esi, 5h
		sub esi, edx
		shl esi, 2h
		and eax, 0ffh
		add esi, edx
		mov edx, eax
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add eax, edx
		shl eax, 5h
		mov edx, eax
		shl eax, 4h
		shl esi, 3h
		sub eax, edx
		lea ecx, dword ptr [esi+eax*1]
		mov eax, ebx
		shl eax, 5h
		sub eax, ebx
		shl eax, 2h
		xor edx, edx
		add eax, ebx
		mov ebx, 4bh
		shl eax, 3h
		div ebx
		add eax, ecx
		pop esi
		pop ecx
		ret
		org	7ab4h
L94d10:
		push ebx
		push ecx
		push edx
		mov ebx, eax
		mov edx, eax
		shr edx, 8h
		and edx, 0ffh
		mov ecx, edx
		shl ecx, 5h
		sub ecx, edx
		shl ecx, 2h
		add ecx, edx
		mov edx, eax
		shr edx, 10h
		and edx, 0ffh
		mov eax, edx
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add eax, edx
		shl eax, 5h
		mov edx, eax
		shl eax, 4h
		sub eax, edx
		mov edx, ebx
		shl ecx, 3h
		and edx, 0ffh
		add ecx, eax
		mov eax, edx
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add eax, edx
		mov ebx, 4bh
		shl eax, 3h
		xor edx, edx
		div ebx
		add eax, ecx
		pop edx
		pop ecx
		pop ebx
		ret
		org	7b24h
L94d80:
		push esi
		mov esi, eax
		lea eax, dword ptr [edx+0dh]
		mov byte ptr [edx+2h], 3h
		mov byte ptr [eax], 0h
		mov word ptr [eax+7h], 0h
		mov dword ptr [eax+9h], 0h
		mov eax, esi
		call L94db0
		pop esi
		ret
		org	7724h
L94980:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		sub esp, 0a4h
		mov esi, eax
		mov ecx, 32h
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
		mov edx, 1500h
		mov ecx, 300h
		mov edi, 2fh
		mov eax, esp
		push 31h
		xor ebx, ebx
		mov dword ptr [esp+20h], edx
		mov dword ptr [esp+14h], ebx
		mov dword ptr [esp+54h], ecx
		mov dword ptr [esp+58h], edi
		mov dword ptr [esp+68h], eax
		lea eax, dword ptr [esp+54h]
		mov dword ptr [esp+5ch], ebx
		push eax
		lea eax, dword ptr [esp+74h]
		xor edx, edx
		push eax
		mov word ptr [esp+3ch], dx
		mov word ptr [esp+3ah], dx
		call dword ptr [Lcf9a8]
		cmp esi, dword ptr [esp+10h]
		jb short L94a09
		mov eax, 0ffh
		jmp near ptr L94abc
L94a09:
		cmp dword ptr [Ld1c30], 0h
		jne short L94a47
		push offset L11fea0
		push offset L11fe98
		push offset L11fe9c
		push 8h
		call L70320
		mov ebx, dword ptr [L11fe9c]
		add esp, 10h
		test ebx, ebx
		jne short L94a47
		mov eax, 0ffh
		add esp, 0a4h
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L94a47:
		mov ecx, 150dh
		mov ebp, 300h
		push 31h
		mov eax, dword ptr [L11fe98]
		xor edi, edi
		shr eax, 10h
		mov dword ptr [esp+20h], ecx
		mov word ptr [esp+26h], ax
		mov eax, 2fh
		mov dword ptr [esp+14h], edi
		mov dword ptr [esp+3ch], eax
		lea eax, dword ptr [esp+4h]
		mov dword ptr [esp+38h], ebp
		mov dword ptr [esp+4ch], eax
		lea eax, dword ptr [esp+38h]
		mov dword ptr [esp+40h], edi
		push eax
		lea eax, dword ptr [esp+90h]
		xor ecx, ecx
		push eax
		mov word ptr [esp+3ch], cx
		mov word ptr [esp+3ah], cx
		call dword ptr [Lcf9a8]
		mov ebx, dword ptr [Ld1c30]
		mov eax, dword ptr [L11fe9c]
		inc ebx
		mov al, byte ptr [esi+eax*1]
		mov dword ptr [Ld1c30], ebx
		and eax, 0ffh
L94abc:
		add esp, 0a4h
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	7614h
L94870:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		sub esp, 6ch
		mov esi, eax
		cmp eax, 61h
		jb short L94884
		lea esi, dword ptr [eax-61h]
		jmp short L94887
L94884:
		lea esi, dword ptr [eax-41h]
L94887:
		cmp esi, 19h
		jbe short L94896
		mov esi, 0ffh
		jmp near ptr L94974
L94896:
		mov ecx, 32h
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
		mov edx, 150bh
		mov ecx, 300h
		mov edi, 2fh
		push 31h
		mov dword ptr [esp+1ch], esi
		xor ebx, ebx
		mov dword ptr [esp+20h], edx
		mov dword ptr [esp+14h], ebx
		mov dword ptr [esp+3ch], edi
		lea edi, dword ptr [esp+4h]
		mov dword ptr [esp+38h], ecx
		mov dword ptr [esp+4ch], edi
		lea edi, dword ptr [esp+38h]
		mov dword ptr [esp+40h], ebx
		push edi
		lea edi, dword ptr [esp+58h]
		xor edx, edx
		push edi
		mov word ptr [esp+3ch], dx
		mov word ptr [esp+3ah], dx
		call dword ptr [Lcf9a8]
		mov edi, dword ptr [esp+10h]
		and edi, 0ffffh
		cmp edi, 0adadh
		jne short L94922
		test word ptr [esp+1ch], 0ffffh
		jne short L94932
L94922:
		mov esi, 0ffh
		mov eax, esi
		add esp, 6ch
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L94932:
		cmp dword ptr [Ld1c30], 0h
		jne short L9496e
		push offset L11fea0
		push offset L11fe98
		push offset L11fe9c
		push 8h
		call L70320
		mov edx, dword ptr [L11fe9c]
		add esp, 10h
		test edx, edx
		jne short L9496e
		mov esi, 0ffh
		mov eax, esi
		add esp, 6ch
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L9496e:
		inc dword ptr [Ld1c30]
L94974:
		mov eax, esi
		add esp, 6ch
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	75c4h
L94820:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		mov edx, dword ptr [Ld1c30]
		test edx, edx
		je short L9485a
		lea ebx, dword ptr [edx-1h]
		mov dword ptr [Ld1c30], ebx
		test ebx, ebx
		jne short L9485a
		mov esi, dword ptr [L11fea0]
		push esi
		mov edi, dword ptr [L11fe98]
		push edi
		mov ebp, dword ptr [L11fe9c]
		push ebp
		call L702e0
		add esp, 0ch
L9485a:
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	7564h
L947c0:
		push ebx
		push ecx
		push esi
		push edi
		sub esp, 4h
		mov esi, eax
		mov dword ptr [esp], edx
		mov edx, dword ptr [L11fe9c]
		lea eax, dword ptr [edx+0dh]
		lea ecx, dword ptr [edx+1ah]
		mov edi, ecx
		mov ebx, dword ptr [L11fe98]
		sub edi, edx
		mov word ptr [eax+5h], 1h
		add ebx, edi
		mov dword ptr [eax+1h], ebx
		mov bl, byte ptr [esp]
		mov byte ptr [ecx], bl
		mov byte ptr [edx+2h], 0ch
		mov byte ptr [eax], 0h
		mov ebx, dword ptr [L11fe98]
		mov word ptr [eax+7h], 0h
		xor ecx, ecx
		mov dword ptr [eax+9h], 0h
		mov eax, esi
		call L94db0
		add esp, 4h
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
		org	7464h
L946c0:
		push ebx
		push ecx
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov edi, eax
		mov ebp, edx
		mov edx, dword ptr [L11fe9c]
		lea eax, dword ptr [edx+0dh]
		lea esi, dword ptr [edx+1ah]
		mov ebx, esi
		sub ebx, edx
		mov dword ptr [esp], ebx
		mov ecx, dword ptr [esp]
		mov ebx, dword ptr [L11fe98]
		mov word ptr [eax+5h], 0bh
		add ebx, ecx
		mov dword ptr [eax+1h], ebx
		mov byte ptr [esi], 0ch
		mov byte ptr [edx+2h], 3h
		mov byte ptr [eax], 0h
		xor ecx, ecx
		mov word ptr [eax+7h], 0h
		mov ebx, dword ptr [L11fe98]
		mov dword ptr [eax+9h], 0h
		mov eax, edi
		call L94db0
		test eax, eax
		je near ptr L947b2
		test ebp, ebp
		jne short L94786
		xor edx, edx
		movzx edi, byte ptr [esi+0ah]
		mov dl, byte ptr [esi+9h]
		xor ebx, ebx
		and edx, 0ffh
		mov bl, byte ptr [esi+8h]
		mov esi, edx
		shl esi, 5h
		sub esi, edx
		shl esi, 2h
		add esi, edx
		mov edx, ebx
		and edx, 0ffh
		mov eax, edx
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add eax, edx
		shl eax, 5h
		mov edx, eax
		shl eax, 4h
		shl esi, 3h
		sub eax, edx
		add esi, eax
		mov eax, edi
		shl eax, 5h
		sub eax, edi
		mov ebx, 4bh
		shl eax, 2h
		mov edx, edi
		add eax, edi
		xor edx, edi
		shl eax, 3h
		div ebx
		add eax, esi
		jmp short L947b2
L94786:
		mov bl, byte ptr [esi+2h]
		xor edx, edx
		mov dl, bl
		mov eax, edx
		sar edx, 1fh
		shl edx, 4h
		; sbb eax,edx
		db	1bh,0c2h
		sar eax, 4h
		mov edx, eax
		shl eax, 2h
		add edx, eax
		mov al, bl
		add edx, edx
		and al, 0fh
		and eax, 0ffh
		add edx, eax
		xor eax, eax
		mov al, dl
L947b2:
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ecx
		pop ebx
		ret
		org	7304h
L94560:
		push ecx
		push esi
		push edi
		push ebp
		sub esp, 8h
		mov ebp, eax
		mov ecx, edx
		mov edx, 3e8h
		mov eax, ecx
		mov dword ptr [esp+4h], edx
		xor edx, edx
		div dword ptr [esp+4h]
		mov dword ptr [esp+4h], 3ch
		xor edx, edx
		div dword ptr [esp+4h]
		mov dword ptr [esp+4h], edx
		lea eax, dword ptr [edx*4+0h]
		add eax, edx
		mov dword ptr [esp+4h], eax
		mov edx, dword ptr [esp+4h]
		shl eax, 4h
		sub eax, edx
		mov dword ptr [esp], eax
		mov eax, 0ea60h
		xor edx, edx
		mov dword ptr [esp+4h], eax
		mov eax, ecx
		div dword ptr [esp+4h]
		mov edx, eax
		shl eax, 5h
		sub eax, edx
		shl eax, 2h
		add eax, edx
		shl eax, 2h
		mov edx, eax
		shl eax, 3h
		add eax, edx
		mov edx, dword ptr [esp]
		add edx, eax
		mov dword ptr [esp], edx
		mov dword ptr [esp+4h], 3e8h
		mov eax, ecx
		mov ecx, dword ptr [esp+4h]
		xor edx, edx
		div ecx
		lea eax, dword ptr [edx*4+0h]
		add eax, edx
		mov edx, eax
		shl eax, 4h
		mov ecx, 3e8h
		sub eax, edx
		xor edx, edx
		div ecx
		mov esi, dword ptr [L11fe9c]
		mov edx, dword ptr [esp]
		lea edi, dword ptr [esi+0dh]
		add eax, edx
		mov byte ptr [esi+2h], 84h
		sub eax, 96h
		xor edx, edx
		mov dword ptr [edi+1h], eax
		mov eax, ebx
		div ecx
		mov ecx, 3ch
		xor edx, edx
		div ecx
		lea eax, dword ptr [edx*4+0h]
		add eax, edx
		mov edx, eax
		shl eax, 4h
		sub eax, edx
		mov ecx, 0ea60h
		mov dword ptr [esp+4h], eax
		xor edx, edx
		mov eax, ebx
		div ecx
		mov ecx, eax
		shl eax, 5h
		sub eax, ecx
		shl eax, 2h
		add eax, ecx
		shl eax, 2h
		mov ecx, eax
		shl eax, 3h
		add eax, ecx
		mov ecx, dword ptr [esp+4h]
		add ecx, eax
		mov eax, 3e8h
		xor edx, edx
		mov dword ptr [esp+4h], eax
		mov eax, ebx
		div dword ptr [esp+4h]
		lea eax, dword ptr [edx*4+0h]
		add eax, edx
		mov edx, eax
		shl eax, 4h
		mov ebx, 3e8h
		sub eax, edx
		xor edx, edx
		div ebx
		mov ebx, dword ptr [L11fe98]
		add eax, ecx
		mov edx, esi
		sub eax, 96h
		xor ecx, ecx
		mov dword ptr [edi+5h], eax
		mov eax, ebp
		mov byte ptr [edi], 0h
		call L94db0
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ecx
		ret
		org	72e4h
L94540:
		push ebx
		push ecx
		push edx
		mov edx, dword ptr [L11fe9c]
		mov ebx, dword ptr [L11fe98]
		xor ecx, ecx
		mov byte ptr [edx+2h], 85h
		call L94db0
		pop edx
		pop ecx
		pop ebx
		ret
		org	7264h
L944c0:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		mov ebp, eax
		mov esi, dword ptr [L11fe9c]
		lea eax, dword ptr [esi+0dh]
		lea edi, dword ptr [esi+1ah]
		mov ebx, edi
		mov edx, dword ptr [L11fe98]
		sub ebx, esi
		mov word ptr [eax+5h], 5h
		add edx, ebx
		mov dword ptr [eax+1h], edx
		mov byte ptr [edi], 6h
		mov byte ptr [esi+2h], 3h
		xor ecx, ecx
		mov byte ptr [eax], 0h
		mov ebx, dword ptr [L11fe98]
		mov word ptr [eax+7h], 0h
		mov edx, esi
		mov dword ptr [eax+9h], 0h
		mov eax, ebp
		call L94db0
		mov ah, byte ptr [esi+4h]
		test ah, 80h
		jne short L9451f
		test byte ptr [edi+1h], 1h
		je short L94523
L9451f:
		xor eax, eax
		jmp short L9452f
L94523:
		test ah, 2h
		sete al
		and eax, 0ffh
		inc eax
L9452f:
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	71e4h
L94440:
		push ebx
		push ecx
		push esi
		mov esi, eax
		mov cl, dl
		mov edx, dword ptr [L11fe9c]
		mov byte ptr [edx], 1ah
		mov byte ptr [edx+1h], 0h
		mov byte ptr [edx+2h], 0ch
		lea ebx, dword ptr [edx+0dh]
		mov word ptr [edx+3h], 0h
		mov byte ptr [ebx], 0h
		mov word ptr [ebx+7h], 0h
		lea eax, dword ptr [edx+1ah]
		mov dword ptr [ebx+9h], 0h
		mov byte ptr [eax], 3h
		mov byte ptr [eax+1h], 0h
		mov byte ptr [eax+3h], 1h
		mov byte ptr [eax+5h], 2h
		mov byte ptr [eax+6h], 0h
		mov byte ptr [eax+7h], 3h
		add cl, cl
		mov byte ptr [eax+8h], 0h
		mov byte ptr [eax+2h], cl
		mov byte ptr [eax+4h], cl
		mov ecx, eax
		mov eax, dword ptr [L11fe98]
		sub ecx, edx
		mov word ptr [ebx+5h], 9h
		add eax, ecx
		xor ecx, ecx
		mov dword ptr [ebx+1h], eax
		mov ebx, dword ptr [L11fe98]
		mov eax, esi
		call L94db0
		pop esi
		pop ecx
		pop ebx
		ret
		org	7144h
L943a0:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		mov edi, eax
		mov edx, dword ptr [L11fe9c]
		mov byte ptr [edx], 1ah
		mov byte ptr [edx+1h], 0h
		mov byte ptr [edx+2h], 3h
		lea eax, dword ptr [edx+0dh]
		mov word ptr [edx+3h], 0h
		mov byte ptr [eax], 0h
		mov word ptr [eax+7h], 0h
		lea esi, dword ptr [edx+1ah]
		mov dword ptr [eax+9h], 0h
		mov byte ptr [esi], 4h
		mov byte ptr [esi+1h], 0h
		mov byte ptr [esi+2h], 0h
		mov byte ptr [esi+3h], 1h
		mov byte ptr [esi+4h], 0h
		mov byte ptr [esi+5h], 2h
		mov byte ptr [esi+6h], 0h
		mov ebx, dword ptr [L11fe98]
		mov byte ptr [esi+7h], 3h
		mov ecx, esi
		mov byte ptr [esi+8h], 0h
		sub ecx, edx
		mov word ptr [eax+5h], 9h
		add ebx, ecx
		xor ecx, ecx
		mov dword ptr [eax+1h], ebx
		mov ebx, dword ptr [L11fe98]
		mov eax, edi
		call L94db0
		xor edx, edx
		xor eax, eax
		mov dl, byte ptr [esi+2h]
		mov al, byte ptr [esi+4h]
		add edx, eax
		mov eax, edx
		sar edx, 1fh
		; sub eax,edx
		db	2bh,0c2h
		sar eax, 1
		shr eax, 1
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	7064h
_AIL_API_redbook_close:
		push ebx
		push edi
		push ebp
		cmp dword ptr [esp+10h], 0h
		je short L9430a
		mov ebx, dword ptr [Ld1c30]
		test ebx, ebx
		je short L942fd
		lea ecx, dword ptr [ebx-1h]
		mov dword ptr [Ld1c30], ecx
		test ecx, ecx
		jne short L942fd
		mov edi, dword ptr [L11fea0]
		push edi
		mov ebp, dword ptr [L11fe98]
		push ebp
		mov eax, dword ptr [L11fe9c]
		push eax
		call L702e0
		add esp, 0ch
L942fd:
		mov edx, dword ptr [esp+10h]
		push edx
		call L703b0
		add esp, 4h
L9430a:
		pop ebp
		pop edi
		pop ebx
		ret
		org	70b4h
_AIL_API_redbook_open_drive:
		mov eax, dword ptr [esp+4h]
		call L94870
		jmp near ptr L94330
		org	70c4h
_AIL_API_redbook_open:
		mov eax, dword ptr [esp+4h]
		call L94980
		jmp near ptr L94330
		org	70d4h
L94330:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		mov ebp, eax
		cmp eax, 0ffh
		jne short L94343
		xor esi, esi
		jmp short L94388
L94343:
		push 1a8h
		call L703e0
		mov esi, eax
		add esp, 4h
		test eax, eax
		je short L94388
		mov ecx, 1a8h
		mov edi, esi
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
		mov dword ptr [esi+10h], 1h
		mov dword ptr [esi+4h], 0h
		mov dword ptr [esi], ebp
L94388:
		mov eax, esi
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	6e94h
_AIL_API_redbook_id:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 8h
		mov edx, dword ptr [esp+1ch]
		push edx
		call _AIL_redbook_status
		add esp, 4h
		test eax, eax
		je near ptr L94195
		mov ebx, dword ptr [esp+1ch]
		push ebx
		call _AIL_redbook_tracks
		mov ebx, dword ptr [Ld1c38]
		xor ebx, eax
		mov esi, 1h
		mov edi, ebx
		add esp, 4h
		shl edi, 8h
		shr ebx, 18h
		mov ebp, eax
		or ebx, edi
		xor edi, edi
		test eax, eax
		jbe short L94193
L94138:
		mov eax, esp
		push eax
		lea eax, dword ptr [esp+8h]
		push eax
		lea eax, dword ptr [edi+1h]
		push eax
		mov ecx, dword ptr [esp+28h]
		push ecx
		inc esi
		call _AIL_redbook_track_info
		mov eax, esi
		and eax, 3h
		add esp, 10h
		mov edx, dword ptr [eax*4+Ld1c34]
		mov ecx, dword ptr [esp+4h]
		xor ebx, edx
		xor ebx, ecx
		mov eax, ebx
		shl eax, 8h
		shr ebx, 18h
		inc esi
		or ebx, eax
		mov eax, esi
		and eax, 3h
		mov edx, dword ptr [eax*4+Ld1c34]
		mov ecx, dword ptr [esp]
		xor ebx, edx
		xor ebx, ecx
		mov eax, ebx
		shl eax, 8h
		shr ebx, 18h
		inc edi
		or ebx, eax
		cmp edi, ebp
		jb short L94138
L94193:
		mov eax, ebx
L94195:
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6f44h
_AIL_API_redbook_track_info:
		push ebx
		push esi
		push edi
		push ebp
		mov ebx, dword ptr [esp+14h]
		mov esi, dword ptr [esp+18h]
		mov edi, dword ptr [esp+1ch]
		mov ebp, dword ptr [esp+20h]
		push ebx
		call _AIL_redbook_status
		add esp, 4h
		test eax, eax
		je short L941cb
		cmp esi, 1h
		jb short L941cb
		cmp esi, dword ptr [ebx+14h]
		jbe short L941e5
L941cb:
		test edi, edi
		je short L941d5
		mov dword ptr [edi], 0h
L941d5:
		test ebp, ebp
		je short L941fb
		mov dword ptr [ebp+0h], 0h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L941e5:
		test edi, edi
		je short L941ef
		mov eax, dword ptr [ebx+esi*4+14h]
		mov dword ptr [edi], eax
L941ef:
		test ebp, ebp
		je short L941fb
		mov eax, dword ptr [ebx+esi*4+18h]
		dec eax
		mov dword ptr [ebp+0h], eax
L941fb:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6fa4h
_AIL_API_redbook_tracks:
		mov edx, dword ptr [esp+4h]
		push edx
		call _AIL_redbook_status
		add esp, 4h
		test eax, eax
		jne short L94212
		ret
L94212:
		mov eax, dword ptr [esp+4h]
		mov eax, dword ptr [eax+14h]
		ret
		org	6fc4h
_AIL_API_redbook_status:
		push ebx
		mov ebx, dword ptr [esp+8h]
		test ebx, ebx
		je short L94279
		mov eax, dword ptr [ebx]
		call L944c0
		mov ecx, eax
		test eax, eax
		je short L9426b
		cmp dword ptr [ebx+10h], 0h
		je short L94251
		lea edx, dword ptr [ebx+14h]
		mov eax, dword ptr [ebx]
		call L94ad0
		test eax, eax
		je short L9426b
		mov dword ptr [ebx+10h], 0h
L94251:
		cmp ecx, 1h
		jne short L9425a
		mov eax, ecx
		pop ebx
		ret
L9425a:
		cmp dword ptr [ebx+4h], 0h
		sete al
		and eax, 0ffh
		add eax, 2h
		pop ebx
		ret
L9426b:
		mov dword ptr [ebx+4h], 0h
		mov dword ptr [ebx+10h], 1h
L94279:
		xor eax, eax
		pop ebx
		ret
		org	7024h
_AIL_API_redbook_retract:
		push ebx
		mov ebx, dword ptr [esp+8h]
		test ebx, ebx
		je short L9429c
		mov edx, 5h
		mov eax, dword ptr [ebx]
		call L947c0
		mov dword ptr [ebx+4h], 0h
L9429c:
		pop ebx
		ret
		org	7044h
_AIL_API_redbook_eject:
		push ebx
		mov ebx, dword ptr [esp+8h]
		test ebx, ebx
		je short L942b9
		mov eax, dword ptr [ebx]
		xor edx, edx
		call L947c0
		mov dword ptr [ebx+4h], 0h
L942b9:
		pop ebx
		ret
		org	6da4h
_AIL_API_redbook_play:
		push ebx
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+14h]
		mov ebp, dword ptr [esp+18h]
		push esi
		call _AIL_redbook_status
		add esp, 4h
		test eax, eax
		je short L9407f
		cmp eax, 3h
		je short L94037
		mov edx, dword ptr [L11fe9c]
		mov ebx, dword ptr [L11fe98]
		mov eax, dword ptr [esi]
		xor ecx, ecx
		mov byte ptr [edx+2h], 85h
		call L94db0
L94037:
		mov eax, dword ptr [esp+1ch]
		or eax, ebp
		je short L9407f
		mov eax, dword ptr [esp+1ch]
		mov edx, dword ptr [L11fe9c]
		mov edi, dword ptr [esi]
		mov ecx, eax
		lea ebx, dword ptr [edx+0dh]
		mov dword ptr [esi+0ch], eax
		mov eax, ebp
		mov byte ptr [edx+2h], 84h
		sub ecx, ebp
		mov byte ptr [ebx], 0h
		call L94c30
		mov dword ptr [ebx+1h], eax
		mov eax, ecx
		call L94c30
		xor ecx, ecx
		mov dword ptr [ebx+5h], eax
		mov ebx, dword ptr [L11fe98]
		mov eax, edi
		call L94db0
L9407f:
		push esi
		call _AIL_redbook_status
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6e34h
_AIL_API_redbook_track:
		mov edx, dword ptr [esp+4h]
		push edx
		call _AIL_redbook_status
		add esp, 4h
		cmp eax, 1h
		jne short L940b2
		mov eax, dword ptr [esp+4h]
		mov edx, 1h
		mov eax, dword ptr [eax]
		jmp near ptr L946c0
L940b2:
		xor eax, eax
		ret
		org	6e64h
_AIL_API_redbook_position:
		mov edx, dword ptr [esp+4h]
		push edx
		call _AIL_redbook_status
		add esp, 4h
		cmp eax, 1h
		jne short L940df
		mov eax, dword ptr [esp+4h]
		xor edx, edx
		mov eax, dword ptr [eax]
		jmp near ptr L946c0
L940df:
		xor eax, eax
		ret
		org	7c54h
L94eb0:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1c48], 0h
		je short L94ed6
		push offset L94eb0
		push offset L958e0
		xor ebx, ebx
		call _AIL_vmm_unlock_range
		add esp, 8h
		mov dword ptr [Ld1c48], ebx
L94ed6:
		pop edx
		pop ecx
		pop ebx
		ret
		org	7c84h
_AIL_API_quick_set_volume:
		push ebx
		push esi
		push edi
		mov ebx, dword ptr [esp+10h]
		test ebx, ebx
		je near ptr L94f75
		mov eax, dword ptr [esp+14h]
		mov dword ptr [ebx+18h], eax
		mov eax, dword ptr [esp+18h]
		push ebx
		mov dword ptr [ebx+1ch], eax
		call _AIL_quick_status
		add esp, 4h
		cmp eax, 3h
		jne near ptr L94f75
		mov eax, dword ptr [ebx+4h]
		cmp eax, 1h
		jb short L94f75
		jbe short L94f22
		cmp eax, 2h
		je short L94f4b
		pop edi
		pop esi
		pop ebx
		ret
L94f22:
		cmp dword ptr [ebx+18h], 0ffffffffh
		je short L94f75
		mov ecx, dword ptr [ebx+1ch]
		cmp ecx, 0ffffffffh
		jne short L94f34
		xor eax, eax
		jmp short L94f36
L94f34:
		mov eax, ecx
L94f36:
		push eax
		mov esi, dword ptr [ebx+18h]
		push esi
		mov edi, dword ptr [ebx+8h]
		push edi
		call _AIL_set_sequence_volume
		add esp, 0ch
		pop edi
		pop esi
		pop ebx
		ret
L94f4b:
		mov edx, dword ptr [ebx+18h]
		cmp edx, 0ffffffffh
		je short L94f60
		push edx
		mov esi, dword ptr [ebx+8h]
		push esi
		call _AIL_set_sample_volume
		add esp, 8h
L94f60:
		mov edi, dword ptr [ebx+1ch]
		cmp edi, 0ffffffffh
		je short L94f75
		push edi
		mov eax, dword ptr [ebx+8h]
		push eax
		call _AIL_set_sample_pan
		add esp, 8h
L94f75:
		pop edi
		pop esi
		pop ebx
		ret
		org	7d24h
_AIL_API_quick_set_speed:
		push ebx
		push esi
		push edi
		push ebp
		mov ebx, dword ptr [esp+14h]
		test ebx, ebx
		je short L94fe1
		mov eax, dword ptr [esp+18h]
		mov dword ptr [ebx+14h], eax
		cmp eax, 0ffffffffh
		je short L94fe1
		push ebx
		call _AIL_quick_status
		add esp, 4h
		cmp eax, 3h
		jne short L94fe1
		mov eax, dword ptr [ebx+4h]
		cmp eax, 1h
		jb short L94fe1
		jbe short L94fba
		cmp eax, 2h
		je short L94fd1
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L94fba:
		push 0h
		mov edi, dword ptr [ebx+14h]
		push edi
		mov ebp, dword ptr [ebx+8h]
		push ebp
		call _AIL_set_sequence_tempo
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L94fd1:
		mov ecx, dword ptr [ebx+14h]
		push ecx
		mov esi, dword ptr [ebx+8h]
		push esi
		call _AIL_set_sample_playback_rate
		add esp, 8h
L94fe1:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7d94h
_AIL_API_quick_status:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		jne short L94ffe
		mov eax, 1h
		ret
L94ffe:
		mov eax, dword ptr [eax+0ch]
		ret
		org	7db4h
_AIL_API_quick_load_and_play:
		push ebx
		push esi
		mov edx, dword ptr [esp+0ch]
		push edx
		call _AIL_quick_load
		mov esi, eax
		add esp, 4h
		mov ebx, eax
		test eax, eax
		je near ptr L95091
		mov ecx, dword ptr [esp+10h]
		push ecx
		push eax
		call _AIL_quick_play
		add esp, 8h
		test eax, eax
		jne short L9504b
		push esi
		call L71db0
		add esp, 4h
		xor eax, eax
		pop esi
		pop ebx
		ret
L9504b:
		cmp dword ptr [esp+14h], 0h
		je short L9508f
		cmp dword ptr [esp+10h], 0h
		je short L9508f
		mov eax, dword ptr [esi+4h]
		cmp eax, 1h
		jb short L9508f
		jbe short L95068
		cmp eax, 2h
		jmp short L9508d
L95068:
		mov edx, dword ptr [ebx+8h]
		push edx
		call _AIL_sequence_status
		add esp, 4h
		cmp eax, 4h
		je short L95068
		mov eax, ebx
		pop esi
		pop ebx
		ret
L9507e:
		mov eax, dword ptr [ebx+8h]
		push eax
		call _AIL_sample_status
		add esp, 4h
		cmp eax, 4h
L9508d:
		je short L9507e
L9508f:
		mov eax, ebx
L95091:
		pop esi
		pop ebx
		ret
		org	7e44h
_AIL_API_quick_halt:
		push ebx
		mov ebx, dword ptr [esp+8h]
		test ebx, ebx
		je short L950e3
		call L79770
		mov edx, dword ptr [ebx+8h]
		test edx, edx
		je short L950de
		mov eax, dword ptr [ebx+4h]
		cmp eax, 1h
		jb short L950d7
		jbe short L950c6
		cmp eax, 2h
		je short L950ce
		jmp short L950d7
L950c6:
		push edx
		call _AIL_end_sequence
		jmp short L950d4
L950ce:
		push edx
		call _AIL_end_sample
L950d4:
		add esp, 4h
L950d7:
		mov dword ptr [ebx+8h], 0h
L950de:
		call L79760
L950e3:
		pop ebx
		ret
		org	8684h
L958e0:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1c48], 0h
		jne short L95945
		push offset L94eb0
		push offset L958e0
		call _AIL_vmm_lock_range
		add esp, 8h
		push 4h
		push offset L11fea8
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fea4
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Ld1c44
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Ld1c4c
		mov ebx, 1h
		call _AIL_vmm_lock
		add esp, 8h
		mov dword ptr [Ld1c48], ebx
L95945:
		pop edx
		pop ecx
		pop ebx
		ret
		org	84f4h
L95750:
		push ebx
		push esi
		push ebp
		cmp dword ptr [Ld1c4c], 0h
		je short L95762
		xor eax, eax
		pop ebp
		pop esi
		pop ebx
		ret
L95762:
		call dword ptr [esp+10h]
		test eax, eax
		setne al
		and eax, 0ffh
		inc eax
		mov ebx, dword ptr [esp+14h]
		mov dword ptr [Ld1c4c], eax
		call L958e0
		test ebx, ebx
		jne short L95790
		cmp dword ptr [esp+18h], 0h
		jne short L95790
		xor eax, eax
		pop ebp
		pop esi
		pop ebx
		ret
L95790:
		xor esi, esi
		mov ebp, dword ptr [esp+18h]
		mov dword ptr [L11fea8], esi
		mov dword ptr [L11fea4], esi
		test ebp, ebp
		je short L957d3
		push offset L11fea8
		call _AIL_install_MDI_INI
		add esp, 4h
		test eax, eax
		je short L957d3
		cmp dword ptr [Ld1c4c], 2h
		jne short L957c5
		call _AIL_shutdown
L957c5:
		xor ecx, ecx
		xor eax, eax
		mov dword ptr [Ld1c4c], ecx
		pop ebp
		pop esi
		pop ebx
		ret
L957d3:
		mov eax, dword ptr [esp+1ch]
		test eax, eax
		je short L957e6
		push eax
		push 1h
		call _AIL_set_preference
		add esp, 8h
L957e6:
		mov ebx, dword ptr [esp+20h]
		test ebx, ebx
		je short L95804
		cmp ebx, 10h
		sete al
		and eax, 0ffh
		push eax
		push 8h
		call _AIL_set_preference
		add esp, 8h
L95804:
		mov esi, dword ptr [esp+24h]
		test esi, esi
		je short L95822
		cmp esi, 2h
		sete al
		and eax, 0ffh
		push eax
		push 7h
		call _AIL_set_preference
		add esp, 8h
L95822:
		cmp dword ptr [esp+14h], 0h
		je short L95856
		push offset L11fea4
		call _AIL_install_DIG_INI
		add esp, 4h
		test eax, eax
		je short L95856
		cmp dword ptr [Ld1c4c], 2h
		jne short L95848
		call _AIL_shutdown
L95848:
		xor edx, edx
		xor eax, eax
		mov dword ptr [Ld1c4c], edx
		pop ebp
		pop esi
		pop ebx
		ret
L95856:
		mov eax, 1h
		pop ebp
		pop esi
		pop ebx
		ret
		org	8604h
L95860:
		mov ebx, dword ptr [esp+4h]
		push 0h
		push ebx
		call _AIL_sample_user_data
		add esp, 8h
		push 0h
		push ebx
		mov dword ptr [eax+8h], 0h
		call _AIL_sample_user_data
		add esp, 8h
		push ebx
		mov dword ptr [eax+0ch], 1h
		call _AIL_release_sample_handle
		add esp, 4h
		ret 4h
		org	8644h
L958a0:
		mov ebx, dword ptr [esp+4h]
		push 0h
		push ebx
		call _AIL_sequence_user_data
		add esp, 8h
		push 0h
		push ebx
		mov dword ptr [eax+8h], 0h
		call _AIL_sequence_user_data
		add esp, 8h
		push ebx
		mov dword ptr [eax+0ch], 1h
		call _AIL_release_sequence_handle
		add esp, 4h
		ret 4h
		org	8494h
_AIL_API_quick_shutdown:
		push esi
		push ebp
		cmp dword ptr [Ld1c4c], 0h
		je short L95744
		cmp dword ptr [L11fea8], 0h
		jne short L9570d
		cmp dword ptr [L11fea4], 0h
		je short L95744
L9570d:
		mov esi, dword ptr [Ld1c44]
		test esi, esi
		je short L95722
		push esi
		call L71db0
		add esp, 4h
		jmp short L9570d
L95722:
		cmp dword ptr [Ld1c4c], 2h
		jne short L95730
		call _AIL_shutdown
L95730:
		xor ebp, ebp
		mov dword ptr [Ld1c4c], ebp
		mov dword ptr [L11fea8], ebp
		mov dword ptr [L11fea4], ebp
L95744:
		pop ebp
		pop esi
		ret
		org	8464h
_AIL_API_quick_unload:
		push ebx
		mov ebx, dword ptr [esp+8h]
		mov edx, dword ptr [esp+0ch]
		test ebx, ebx
		je short L956d4
		mov eax, dword ptr [L11fea4]
		mov dword ptr [ebx], eax
L956d4:
		test edx, edx
		je short L956df
		mov eax, dword ptr [L11fea8]
		mov dword ptr [edx], eax
L956df:
		pop ebx
		ret
		org	8234h
L95490:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		mov edx, eax
		mov ebx, dword ptr [eax]
		test ebx, ebx
		jne short L954c3
		push eax
		call L71db0
		add esp, 4h
		mov esi, offset Lc393c
		mov edi, offset _AIL_error
		mov edx, edi
L954b2:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L954b2
		xor edx, edx
		jmp near ptr L956aa
L954c3:
		mov ecx, 8h
		mov esi, offset Lc394c
		mov edi, ebx
L954cf:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L954dd
		cmp al, 7ah
		ja short L954dd
		sub al, 20h
L954dd:
		cmp ah, 61h
		jb short L954ea
		cmp ah, 7ah
		ja short L954ea
		sub ah, 20h
L954ea:
		cmp al, ah
		jne short L954f9
		cmp al, 0h
		je short L954f9
		dec ecx
		je short L954f9
		inc esi
		inc edi
		jmp short L954cf
L954f9:
		setne al
		jbe short L95500
		neg al
L95500:
		test al, al
		jne short L95510
		mov dword ptr [edx+4h], 2h
		jmp near ptr L95615
L95510:
		mov ecx, 4h
		mov edi, dword ptr [edx]
		mov esi, offset Lc3958
		add edi, 8h
L9551f:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L9552d
		cmp al, 7ah
		ja short L9552d
		sub al, 20h
L9552d:
		cmp ah, 61h
		jb short L9553a
		cmp ah, 7ah
		ja short L9553a
		sub ah, 20h
L9553a:
		cmp al, ah
		jne short L95549
		cmp al, 0h
		je short L95549
		dec ecx
		je short L95549
		inc esi
		inc edi
		jmp short L9551f
L95549:
		setne al
		jbe short L95550
		neg al
L95550:
		test al, al
		jne short L95560
		mov dword ptr [edx+4h], 2h
		jmp near ptr L95615
L95560:
		mov ecx, 4h
		mov esi, offset Lc3960
		mov edi, dword ptr [edx]
L9556c:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L9557a
		cmp al, 7ah
		ja short L9557a
		sub al, 20h
L9557a:
		cmp ah, 61h
		jb short L95587
		cmp ah, 7ah
		ja short L95587
		sub ah, 20h
L95587:
		cmp al, ah
		jne short L95596
		cmp al, 0h
		je short L95596
		dec ecx
		je short L95596
		inc esi
		inc edi
		jmp short L9556c
L95596:
		setne al
		jbe short L9559d
		neg al
L9559d:
		test al, al
		jne short L955e5
		mov ecx, 4h
		mov edi, dword ptr [edx]
		mov esi, offset Lc3968
		add edi, 8h
L955b0:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L955be
		cmp al, 7ah
		ja short L955be
		sub al, 20h
L955be:
		cmp ah, 61h
		jb short L955cb
		cmp ah, 7ah
		ja short L955cb
		sub ah, 20h
L955cb:
		cmp al, ah
		jne short L955da
		cmp al, 0h
		je short L955da
		dec ecx
		je short L955da
		inc esi
		inc edi
		jmp short L955b0
L955da:
		setne al
		jbe short L955e1
		neg al
L955e1:
		test al, al
		je short L9560e
L955e5:
		push edx
		call L71db0
		add esp, 4h
		mov esi, offset Lc3970
		mov edi, offset _AIL_error
		mov edx, edi
L955fa:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L955fa
		xor edx, edx
		mov eax, edx
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L9560e:
		mov dword ptr [edx+4h], 1h
L95615:
		cmp dword ptr [edx+4h], 1h
		jne short L9564d
		cmp dword ptr [L11fea8], 0h
		jne short L9564d
		push edx
		call L71db0
		add esp, 4h
		mov esi, offset Lc3984
		mov edi, offset _AIL_error
		mov edx, edi
L95639:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L95639
		xor edx, edx
		mov eax, edx
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L9564d:
		cmp dword ptr [edx+4h], 2h
		jne short L95685
		cmp dword ptr [L11fea4], 0h
		jne short L95685
		push edx
		call L71db0
		add esp, 4h
		mov esi, offset Lc39a0
		mov edi, offset _AIL_error
		mov edx, edi
L95671:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L95671
		xor edx, edx
		mov eax, edx
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L95685:
		mov dword ptr [edx+0ch], 2h
		mov dword ptr [edx+14h], 0ffffffffh
		mov dword ptr [edx+18h], 0ffffffffh
		mov edi, dword ptr [Ld1c44]
		mov dword ptr [edx+1ch], 0ffffffffh
		mov dword ptr [edx+10h], edi
L956aa:
		mov eax, edx
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	81c4h
_AIL_API_quick_load:
		push ebx
		push esi
		push edi
		push 20h
		call L703e0
		mov esi, eax
		add esp, 4h
		test eax, eax
		jne short L9544f
		mov esi, offset Lc39c0
		mov edi, offset _AIL_error
		mov edx, edi
L9543f:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L9543f
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
L9544f:
		mov ecx, 20h
		mov edi, esi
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
		push 0h
		mov edx, dword ptr [esp+14h]
		push edx
		call L6fff0
		add esp, 8h
		mov dword ptr [esi], eax
		mov eax, esi
		call L95490
		pop edi
		pop esi
		pop ebx
		ret
		org	8154h
_AIL_API_quick_copy:
		push ebx
		push esi
		push edi
		push 20h
		call L703e0
		mov esi, eax
		add esp, 4h
		test eax, eax
		jne short L953df
		mov esi, offset Lc39c0
		mov edi, offset _AIL_error
		mov edx, edi
L953cf:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L953cf
		xor eax, eax
		pop edi
		pop esi
		pop ebx
		ret
L953df:
		mov ecx, 20h
		mov edi, esi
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
		mov eax, dword ptr [esp+10h]
		mov eax, dword ptr [eax]
		mov dword ptr [esi], eax
		mov eax, esi
		call L95490
		pop edi
		pop esi
		pop ebx
		ret
		org	8084h
L952e0:
		push ebx
		push esi
		push edi
		push ebp
		mov ebx, dword ptr [esp+14h]
		test ebx, ebx
		je near ptr L9539f
		call L79770
		mov edx, dword ptr [ebx+8h]
		test edx, edx
		je short L95325
		mov eax, dword ptr [ebx+4h]
		cmp eax, 1h
		jb short L9531e
		jbe short L9530d
		cmp eax, 2h
		je short L95315
		jmp short L9531e
L9530d:
		push edx
		call _AIL_end_sequence
		jmp short L9531b
L95315:
		push edx
		call _AIL_end_sample
L9531b:
		add esp, 4h
L9531e:
		mov dword ptr [ebx+8h], 0h
L95325:
		call L79760
		cmp dword ptr [ebx], 0h
		je short L9535a
		mov eax, dword ptr [Ld1c44]
		test eax, eax
		je short L95349
L95338:
		mov edx, dword ptr [eax]
		cmp edx, dword ptr [ebx]
		jne short L95342
		cmp eax, ebx
		jne short L95354
L95342:
		mov eax, dword ptr [eax+10h]
		test eax, eax
		jne short L95338
L95349:
		mov ebp, dword ptr [ebx]
		push ebp
		call L703b0
		add esp, 4h
L95354:
		mov dword ptr [ebx], 0h
L9535a:
		mov esi, dword ptr [Ld1c44]
		cmp ebx, esi
		jne short L9536e
		mov eax, dword ptr [esi+10h]
		mov dword ptr [Ld1c44], eax
		jmp short L95396
L9536e:
		mov eax, esi
		test esi, esi
		je short L95396
L95374:
		mov edi, dword ptr [eax+10h]
		cmp ebx, edi
		jne short L9538f
		mov edx, dword ptr [edi+10h]
		mov dword ptr [eax+10h], edx
		push ebx
		call L703b0
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9538f:
		mov eax, dword ptr [eax+10h]
		test eax, eax
		jne short L95374
L95396:
		push ebx
		call L703b0
		add esp, 4h
L9539f:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7e94h
_AIL_API_quick_play:
		push ebx
		push esi
		push edi
		push ebp
		mov ebx, dword ptr [esp+14h]
		test ebx, ebx
		je near ptr L952d0
		cmp dword ptr [ebx+8h], 0h
		je short L9510f
		push ebx
		call _AIL_quick_halt
		add esp, 4h
L9510f:
		mov eax, dword ptr [ebx+4h]
		cmp eax, 1h
		jb near ptr L952d0
		jbe short L9512b
		cmp eax, 2h
		je near ptr L951f8
		jmp near ptr L952d0
L9512b:
		mov edi, dword ptr [L11fea8]
		push edi
		call _AIL_allocate_sequence_handle
		add esp, 4h
		mov dword ptr [ebx+8h], eax
		test eax, eax
		je near ptr L952d2
		push 0h
		mov eax, dword ptr [ebx]
		push eax
		mov edx, dword ptr [ebx+8h]
		push edx
		call _AIL_init_sequence
		add esp, 0ch
		cmp eax, 1h
		je short L9516e
		mov ecx, dword ptr [ebx+8h]
		push ecx
		call _AIL_release_sequence_handle
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9516e:
		push ebx
		push 0h
		mov ecx, dword ptr [ebx+8h]
		push ecx
		call _AIL_set_sequence_user_data
		add esp, 0ch
		push offset L958a0
		mov esi, dword ptr [ebx+8h]
		push esi
		call _AIL_register_sequence_callback
		mov edi, dword ptr [ebx+14h]
		add esp, 8h
		cmp edi, 0ffffffffh
		je short L951a5
		push 0h
		push edi
		mov eax, dword ptr [ebx+8h]
		push eax
		call _AIL_set_sequence_tempo
		add esp, 0ch
L951a5:
		cmp dword ptr [ebx+18h], 0ffffffffh
		je short L951ca
		mov ecx, dword ptr [ebx+1ch]
		cmp ecx, 0ffffffffh
		jne short L951b7
		xor eax, eax
		jmp short L951b9
L951b7:
		mov eax, ecx
L951b9:
		push eax
		mov esi, dword ptr [ebx+18h]
		push esi
		mov edi, dword ptr [ebx+8h]
		push edi
		call _AIL_set_sequence_volume
		add esp, 0ch
L951ca:
		mov ebp, dword ptr [esp+18h]
		push ebp
		mov eax, dword ptr [ebx+8h]
		push eax
		call _AIL_set_sequence_loop_count
		add esp, 8h
		mov edx, dword ptr [ebx+8h]
		push edx
		mov dword ptr [ebx+0ch], 3h
		call _AIL_start_sequence
		mov eax, 1h
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L951f8:
		mov ecx, dword ptr [L11fea4]
		push ecx
		call _AIL_allocate_sample_handle
		add esp, 4h
		mov dword ptr [ebx+8h], eax
		test eax, eax
		je near ptr L952d2
		push eax
		call _AIL_init_sample
		add esp, 4h
		push 0ffffffffh
		mov ebp, dword ptr [ebx]
		push ebp
		mov eax, dword ptr [ebx+8h]
		push eax
		call _AIL_set_sample_file
		add esp, 0ch
		test eax, eax
		jne short L95243
		mov esi, dword ptr [ebx+8h]
		push esi
		call _AIL_release_sample_handle
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L95243:
		push ebx
		push 0h
		mov edx, dword ptr [ebx+8h]
		push edx
		call _AIL_set_sample_user_data
		add esp, 0ch
		push offset L95860
		mov ecx, dword ptr [ebx+8h]
		push ecx
		call _AIL_register_EOS_callback
		mov esi, dword ptr [ebx+14h]
		add esp, 8h
		cmp esi, 0ffffffffh
		je short L95278
		push esi
		mov ebp, dword ptr [ebx+8h]
		push ebp
		call _AIL_set_sample_playback_rate
		add esp, 8h
L95278:
		mov eax, dword ptr [ebx+18h]
		cmp eax, 0ffffffffh
		je short L9528d
		push eax
		mov ecx, dword ptr [ebx+8h]
		push ecx
		call _AIL_set_sample_volume
		add esp, 8h
L9528d:
		mov esi, dword ptr [ebx+1ch]
		cmp esi, 0ffffffffh
		je short L952a2
		push esi
		mov ebp, dword ptr [ebx+8h]
		push ebp
		call _AIL_set_sample_pan
		add esp, 8h
L952a2:
		mov eax, dword ptr [esp+18h]
		push eax
		mov edx, dword ptr [ebx+8h]
		push edx
		call _AIL_set_sample_loop_count
		add esp, 8h
		mov ecx, dword ptr [ebx+8h]
		push ecx
		mov dword ptr [ebx+0ch], 3h
		call _AIL_start_sample
		mov eax, 1h
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L952d0:
		xor eax, eax
L952d2:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	8e24h
L96080:
		push ecx
		push esi
		push edi
		push ebp
		sub esp, 8h
		mov esi, eax
		mov edi, edx
		mov ebp, ebx
		mov ebx, dword ptr [eax+50h]
		mov edx, dword ptr [eax+6ch]
		mov ecx, dword ptr [eax+24h]
		sub ebx, edx
		cmp ebx, ecx
		jle short L9609e
		mov ebx, ecx
L9609e:
		mov eax, dword ptr [esi+20h]
		sub eax, dword ptr [ebp+0h]
		cmp ebx, eax
		jle short L960aa
		mov ebx, eax
L960aa:
		test ebx, ebx
		je short L960cb
		mov eax, dword ptr [esi+edi*4+8h]
		mov edx, dword ptr [ebp+0h]
		push ebx
		add eax, edx
		push eax
		mov ecx, dword ptr [esi+4h]
		push ecx
		call L8cd51
		add esp, 0ch
		mov dword ptr [esp+4h], eax
		jmp short L960cf
L960cb:
		mov dword ptr [esp+4h], ebx
L960cf:
		mov eax, dword ptr [esp+4h]
		add dword ptr [esi+6ch], eax
		add dword ptr [ebp+0h], eax
		cmp ebx, eax
		je short L960e4
		mov dword ptr [esi+74h], 1h
L960e4:
		mov eax, dword ptr [esi+50h]
		sub eax, dword ptr [esi+6ch]
		jne near ptr L961a3
		mov ebx, dword ptr [esi+70h]
		cmp ebx, 1h
		jne short L96103
		mov dword ptr [esi+84h], ebx
		jmp near ptr L961a3
L96103:
		mov eax, dword ptr [esi+5ch]
		cmp eax, 0ffffffffh
		jne short L96112
		mov dword ptr [esi+5ch], 0h
L96112:
		mov eax, dword ptr [esi+58h]
		sub eax, dword ptr [esi+5ch]
		mov ebx, dword ptr [esi+20h]
		mov dword ptr [esp], eax
		mov eax, dword ptr [ebp+0h]
		mov edx, dword ptr [esp]
		sub ebx, eax
		cmp ebx, edx
		jge short L9612d
		mov dword ptr [esp], ebx
L9612d:
		mov ecx, dword ptr [esp]
		mov edi, dword ptr [esi+edi*4+8h]
		mov ebx, dword ptr [ebp+0h]
		xor al, al
		add edi, ebx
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
		mov eax, dword ptr [esp]
		mov edi, dword ptr [ebp+0h]
		add edi, eax
		mov ecx, dword ptr [esp+4h]
		mov dword ptr [ebp+0h], edi
		add ecx, eax
		mov ebp, dword ptr [esi+5ch]
		mov dword ptr [esp+4h], ecx
		add ebp, eax
		mov edx, dword ptr [esi+58h]
		mov dword ptr [esi+5ch], ebp
		cmp ebp, edx
		jne short L961a3
		mov ebx, dword ptr [esi+70h]
		test ebx, ebx
		je short L96185
		lea ecx, dword ptr [ebx-1h]
		mov dword ptr [esi+70h], ecx
L96185:
		mov edi, dword ptr [esi+68h]
		push edi
		mov ebp, dword ptr [esi+4h]
		mov dword ptr [esi+5ch], 0ffffffffh
		push ebp
		mov dword ptr [esi+6ch], 0h
		call L8cdd5
		add esp, 8h
L961a3:
		mov eax, dword ptr [esp+4h]
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ecx
		ret
		org	8f54h
_AIL_API_stream_status:
		push esi
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L961e2
		cmp dword ptr [eax+74h], 0h
		jne short L961e2
		cmp dword ptr [eax+90h], 1h
		jne short L961d5
		cmp dword ptr [eax+64h], 0h
		jne short L961d5
		mov eax, 4h
		pop esi
		ret
L961d5:
		mov esi, dword ptr [eax]
		push esi
		call _AIL_sample_status
		add esp, 4h
		pop esi
		ret
L961e2:
		mov eax, 0ffffffffh
		pop esi
		ret
		org	8744h
_AIL_API_stream_user_data:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		je short L959b4
		mov eax, dword ptr [esp+8h]
		mov eax, dword ptr [edx+eax*4+98h]
		ret
L959b4:
		xor eax, eax
		ret
		org	8764h
_AIL_API_set_stream_user_data:
		mov edx, dword ptr [esp+4h]
		test edx, edx
		je short L959db
		mov eax, dword ptr [esp+8h]
		shl eax, 2h
		add eax, edx
		mov edx, dword ptr [esp+0ch]
		mov dword ptr [eax+98h], edx
L959db:
		ret
		org	8784h
_AIL_API_register_stream_callback:
		push ebx
		mov edx, dword ptr [esp+8h]
		mov eax, 0ffffffffh
		test edx, edx
		je short L959fe
		mov ebx, dword ptr [esp+0ch]
		mov eax, dword ptr [edx+94h]
		mov dword ptr [edx+94h], ebx
L959fe:
		pop ebx
		ret
		org	87a4h
_AIL_API_stream_info:
		push ebx
		mov eax, dword ptr [esp+8h]
		mov ebx, dword ptr [esp+0ch]
		mov ecx, dword ptr [esp+14h]
		test eax, eax
		je short L95a58
		test ebx, ebx
		je short L95a1a
		mov edx, dword ptr [eax+44h]
		mov dword ptr [ebx], edx
L95a1a:
		cmp dword ptr [esp+10h], 0h
		je short L95a2a
		mov ebx, dword ptr [esp+10h]
		mov edx, dword ptr [eax+48h]
		mov dword ptr [ebx], edx
L95a2a:
		test ecx, ecx
		je short L95a33
		mov edx, dword ptr [eax+50h]
		mov dword ptr [ecx], edx
L95a33:
		cmp dword ptr [esp+18h], 0h
		je short L95a58
		cmp dword ptr [eax+78h], 0h
		je short L95a47
		mov edx, 1h
		jmp short L95a4c
L95a47:
		mov edx, 3h
L95a4c:
		mov eax, dword ptr [eax+20h]
		imul eax, edx
		mov edx, dword ptr [esp+18h]
		mov dword ptr [edx], eax
L95a58:
		pop ebx
		ret
		org	8804h
_AIL_API_stream_loop_count:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L95a81
		cmp dword ptr [eax+78h], 0h
		je short L95a7c
		mov ebx, dword ptr [eax]
		push ebx
		call _AIL_sample_loop_count
		add esp, 4h
		pop ebx
		ret
L95a7c:
		mov eax, dword ptr [eax+70h]
		pop ebx
		ret
L95a81:
		mov eax, 0ffffffffh
		pop ebx
		ret
		org	8834h
_AIL_API_set_stream_loop_count:
		mov eax, dword ptr [esp+4h]
		mov edx, dword ptr [esp+8h]
		test eax, eax
		je short L95ab2
		cmp dword ptr [eax+78h], 0h
		je short L95aaf
		push edx
		mov ecx, dword ptr [eax]
		push ecx
		call _AIL_set_sample_loop_count
		add esp, 8h
		ret
L95aaf:
		mov dword ptr [eax+70h], edx
L95ab2:
		ret
		org	8864h
_AIL_API_stream_playback_rate:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L95ad4
		mov edx, dword ptr [eax]
		push edx
		call _AIL_sample_playback_rate
		add esp, 4h
		ret
L95ad4:
		mov eax, 0ffffffffh
		ret
		org	8884h
_AIL_API_set_stream_playback_rate:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L95af9
		mov edx, dword ptr [esp+0ch]
		push edx
		mov ebx, dword ptr [eax]
		push ebx
		call _AIL_set_sample_playback_rate
		add esp, 8h
L95af9:
		pop ebx
		ret
		org	88a4h
_AIL_API_stream_pan:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L95b14
		mov edx, dword ptr [eax]
		push edx
		call _AIL_sample_pan
		add esp, 4h
		ret
L95b14:
		mov eax, 0ffffffffh
		ret
		org	88c4h
_AIL_API_stream_volume:
		mov eax, dword ptr [esp+4h]
		test eax, eax
		je short L95b34
		mov edx, dword ptr [eax]
		push edx
		call _AIL_sample_volume
		add esp, 4h
		ret
L95b34:
		mov eax, 0ffffffffh
		ret
		org	88e4h
_AIL_API_set_stream_pan:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L95b59
		mov edx, dword ptr [esp+0ch]
		push edx
		mov ebx, dword ptr [eax]
		push ebx
		call _AIL_set_sample_pan
		add esp, 8h
L95b59:
		pop ebx
		ret
		org	8904h
_AIL_API_set_stream_volume:
		push ebx
		mov eax, dword ptr [esp+8h]
		test eax, eax
		je short L95b79
		mov edx, dword ptr [esp+0ch]
		push edx
		mov ebx, dword ptr [eax]
		push ebx
		call _AIL_set_sample_volume
		add esp, 8h
L95b79:
		pop ebx
		ret
		org	8924h
_AIL_API_pause_stream:
		push ebx
		push esi
		mov ebx, dword ptr [esp+0ch]
		test ebx, ebx
		je near ptr L95c07
		cmp dword ptr [esp+10h], 0h
		je short L95bca
		push ebx
		call _AIL_stream_status
		add esp, 4h
		cmp eax, 4h
		jne short L95bc0
		mov esi, dword ptr [ebx]
		push esi
		call _AIL_stop_sample
		mov ch, byte ptr [ebx+90h]
		or ch, 18h
		add esp, 4h
		mov byte ptr [ebx+90h], ch
		pop esi
		pop ebx
		ret
L95bc0:
		or byte ptr [ebx+90h], 8h
		pop esi
		pop ebx
		ret
L95bca:
		mov ah, byte ptr [ebx+90h]
		test ah, 7h
		jne short L95be1
		push ebx
		call _AIL_start_stream
		add esp, 4h
		pop esi
		pop ebx
		ret
L95be1:
		test ah, 10h
		je short L95bf1
		mov ecx, dword ptr [ebx]
		push ecx
		call _AIL_resume_sample
		add esp, 4h
L95bf1:
		mov dh, byte ptr [ebx+90h]
		and dh, 0e7h
		push 0h
		mov byte ptr [ebx+90h], dh
		call L96a20
L95c07:
		pop esi
		pop ebx
		ret
		org	89b4h
_AIL_API_start_stream:
		push ebx
		push esi
		push edi
		mov esi, dword ptr [esp+10h]
		test esi, esi
		je short L95c56
		mov edx, dword ptr [esi+78h]
		test edx, edx
		je short L95c35
		cmp dword ptr [esi+64h], 0h
		je short L95c4c
		mov edi, dword ptr [esi]
		push edi
		call _AIL_start_sample
		add esp, 4h
		jmp short L95c4c
L95c35:
		cmp dword ptr [esi+64h], 0h
		je short L95c45
		push edx
		push esi
		call _AIL_set_stream_position
		add esp, 8h
L95c45:
		push 0h
		call L96a20
L95c4c:
		mov dword ptr [esi+90h], 1h
L95c56:
		pop edi
		pop esi
		pop ebx
		ret
		org	9924h
L96b80:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Ld1c50], 0h
		jne short L96bd6
		push offset L95950
		push offset L96b80
		call _AIL_vmm_lock_range
		add esp, 8h
		push 4h
		push offset Ld1c54
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Ld1c58
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Ld1c5c
		mov ebx, 1h
		call _AIL_vmm_lock
		add esp, 8h
		mov dword ptr [Ld1c50], ebx
L96bd6:
		pop edx
		pop ecx
		pop ebx
		ret
		org	8a04h
_AIL_API_stream_position:
		push ebx
		push esi
		push edi
		sub esp, 10h
		mov ebx, dword ptr [esp+20h]
		test ebx, ebx
		je near ptr L95cf5
		cmp dword ptr [ebx+74h], 0h
		jne near ptr L95cf5
		cmp dword ptr [ebx+78h], 0h
		je short L95c8f
		mov edi, dword ptr [ebx]
		push edi
		call _AIL_sample_position
		add esp, 4h
		jmp short L95cfa
L95c8f:
		mov eax, esp
		push eax
		lea eax, dword ptr [esp+8h]
		push eax
		lea eax, dword ptr [esp+10h]
		push eax
		lea eax, dword ptr [esp+18h]
		push eax
		mov esi, dword ptr [ebx]
		push esi
		call _AIL_sample_buffer_info
		mov eax, dword ptr [ebx+50h]
		mov edi, dword ptr [ebx+20h]
		add eax, edi
		mov edx, dword ptr [ebx+60h]
		add eax, edi
		add esp, 14h
		cmp eax, edx
		jge short L95cca
		mov eax, edx
		mov ecx, dword ptr [ebx+50h]
		sar edx, 1fh
		idiv ecx
		mov dword ptr [ebx+60h], edx
L95cca:
		mov eax, dword ptr [esp+8h]
		sub eax, dword ptr [esp+0ch]
		mov ecx, dword ptr [ebx+60h]
		mov esi, dword ptr [esp+4h]
		sub ecx, eax
		mov eax, dword ptr [esp]
		xor edx, edx
		sub eax, esi
		mov ebx, dword ptr [ebx+50h]
		sub ecx, eax
		inc ebx
		mov eax, ecx
		div ebx
		mov eax, edx
		add esp, 10h
		pop edi
		pop esi
		pop ebx
		ret
L95cf5:
		mov eax, 0ffffffffh
L95cfa:
		add esp, 10h
		pop edi
		pop esi
		pop ebx
		ret
		org	8ab4h
_AIL_API_set_stream_position:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov ebx, dword ptr [esp+18h]
		mov esi, dword ptr [esp+1ch]
		test ebx, ebx
		je near ptr L95e87
		test byte ptr [ebx+48h], 4h
		je short L95d47
		mov eax, esi
		mov ecx, dword ptr [ebx+54h]
		xor edx, edx
		div ecx
		imul eax, ecx
		mov edi, ecx
		shr edi, 1
		sub esi, eax
		cmp esi, edi
		jbe short L95d45
		add eax, ecx
L95d45:
		mov esi, eax
L95d47:
		mov eax, dword ptr [ebx+50h]
		cmp esi, eax
		jle short L95d50
		mov esi, eax
L95d50:
		cmp dword ptr [ebx+78h], 0h
		je short L95d67
		push esi
		mov edi, dword ptr [ebx]
		push edi
		call _AIL_set_sample_position
		add esp, 8h
		jmp near ptr L95e87
L95d67:
		cmp dword ptr [ebx+64h], 0h
		je near ptr L95df9
		mov edi, dword ptr [ebx]
		push edi
		call _AIL_sample_playback_rate
		add esp, 4h
		mov ebp, dword ptr [ebx]
		push ebp
		mov edi, eax
		call _AIL_sample_volume
		mov dword ptr [esp+4h], eax
		add esp, 4h
		mov eax, dword ptr [ebx]
		push eax
		call _AIL_sample_pan
		add esp, 4h
		mov edx, dword ptr [ebx]
		push edx
		mov ebp, eax
		call _AIL_end_sample
		add esp, 4h
		mov ecx, dword ptr [ebx]
		push ecx
		call _AIL_init_sample
		add esp, 4h
		push edi
		mov edi, dword ptr [ebx]
		push edi
		call _AIL_set_sample_playback_rate
		add esp, 8h
		mov eax, dword ptr [ebx+4ch]
		push eax
		mov edx, dword ptr [ebx+48h]
		push edx
		mov ecx, dword ptr [ebx]
		push ecx
		call _AIL_set_sample_type
		add esp, 0ch
		mov edi, dword ptr [ebx+54h]
		push edi
		mov eax, dword ptr [ebx]
		push eax
		call _AIL_set_sample_adpcm_block_size
		add esp, 8h
		mov edx, dword ptr [esp]
		push edx
		mov ecx, dword ptr [ebx]
		push ecx
		call _AIL_set_sample_volume
		add esp, 8h
		push ebp
		mov edi, dword ptr [ebx]
		push edi
		call _AIL_set_sample_pan
		add esp, 8h
L95df9:
		mov dword ptr [ebx+6ch], esi
		mov ebp, dword ptr [ebx+68h]
		mov dword ptr [ebx+60h], esi
		add esi, ebp
		push esi
		mov eax, dword ptr [ebx+4h]
		push eax
		call L8cdd5
		mov dword ptr [ebx+28h], 0h
		mov dword ptr [ebx+30h], 1h
		mov dword ptr [ebx+38h], 2h
		mov dword ptr [ebx+2ch], 0h
		mov dword ptr [ebx+34h], 0h
		mov dword ptr [ebx+3ch], 0h
		mov dword ptr [ebx+64h], 0h
		add esp, 8h
		mov eax, dword ptr [ebx+88h]
		mov edx, dword ptr [ebx+80h]
		mov dword ptr [ebx+8ch], eax
		inc edx
		mov ecx, dword ptr [ebx+90h]
		mov dword ptr [ebx+80h], edx
		cmp ecx, 1h
		je short L95e70
		mov dword ptr [ebx+90h], 0h
L95e70:
		mov esi, dword ptr [ebx+80h]
		mov dword ptr [ebx+84h], 0h
		dec esi
		mov dword ptr [ebx+80h], esi
L95e87:
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	97c4h
L96a20:
		push esi
		mov ebx, dword ptr [Ld1c5c]
		inc ebx
		mov edx, dword ptr [Ld1c54]
		mov dword ptr [Ld1c5c], ebx
		cmp ebx, 1h
		jne short L96a75
		mov ebx, 0ffffffffh
L96a3e:
		test edx, edx
		je short L96a75
		mov esi, dword ptr [edx+80h]
		inc esi
		mov dword ptr [edx+80h], esi
		cmp esi, 1h
		jne short L96a67
		mov eax, edx
		call L96a80
		cmp eax, 0ffffffffh
		je short L96a67
		mov eax, edx
		call L96a80
L96a67:
		add dword ptr [edx+80h], ebx
		mov edx, dword ptr [edx+0b8h]
		jmp short L96a3e
L96a75:
		dec dword ptr [Ld1c5c]
		pop esi
		ret 4h
		org	9824h
L96a80:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		mov ebx, eax
		mov edx, dword ptr [eax+2ch]
		mov esi, 0ffffffffh
		test edx, edx
		jne short L96aa1
		cmp dword ptr [eax+84h], 1h
		jne near ptr L96b72
L96aa1:
		mov edi, dword ptr [ebx+90h]
		cmp edi, 1h
		jne near ptr L96b72
		cmp dword ptr [ebx+78h], 0h
		je short L96ae6
		mov ebp, dword ptr [ebx+2ch]
		push ebp
		mov eax, dword ptr [ebx+8h]
		push eax
		mov edx, dword ptr [ebx]
		push edx
		call _AIL_set_sample_address
		add esp, 0ch
		mov ecx, dword ptr [ebx]
		push ecx
		call _AIL_start_sample
		mov dword ptr [ebx+80h], 4h
		add esp, 4h
		mov dword ptr [ebx+64h], edi
		jmp near ptr L96b72
L96ae6:
		mov eax, dword ptr [ebx]
		push eax
		call _AIL_sample_buffer_ready
		add esp, 4h
		mov esi, eax
		cmp eax, 0ffffffffh
		je near ptr L96b72
		mov edx, dword ptr [ebx+2ch]
		push edx
		mov edx, dword ptr [ebx+28h]
		mov ecx, dword ptr [ebx+edx*4+8h]
		push ecx
		push eax
		mov edi, dword ptr [ebx]
		push edi
		call _AIL_load_sample_buffer
		add esp, 10h
		mov eax, dword ptr [ebx+2ch]
		mov ebp, dword ptr [ebx+60h]
		mov dword ptr [ebx+64h], 1h
		add ebp, eax
		mov eax, dword ptr [ebx+84h]
		mov dword ptr [ebx+60h], ebp
		cmp eax, 1h
		jne short L96b41
		cmp dword ptr [ebx+2ch], 0h
		jne short L96b41
		mov dword ptr [ebx+84h], 2h
L96b41:
		mov eax, dword ptr [ebx+30h]
		mov dword ptr [ebx+28h], eax
		mov eax, dword ptr [ebx+38h]
		mov dword ptr [ebx+30h], eax
		lea ecx, dword ptr [eax+1h]
		mov dword ptr [ebx+38h], ecx
		cmp ecx, 3h
		jne short L96b5f
		mov dword ptr [ebx+38h], 0h
L96b5f:
		mov eax, dword ptr [ebx+34h]
		mov dword ptr [ebx+2ch], eax
		mov eax, dword ptr [ebx+3ch]
		mov dword ptr [ebx+3ch], 0h
		mov dword ptr [ebx+34h], eax
L96b72:
		mov eax, esi
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	9094h
_AIL_API_open_stream:
		push ebx
		push esi
		push edi
		push ebp
		cmp dword ptr [esp+14h], 0h
		je short L96302
		cmp dword ptr [esp+18h], 0h
		jne short L96309
L96302:
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L96309:
		push 0bch
		call L703e0
		mov ebp, eax
		add esp, 4h
		test eax, eax
		jne short L96339
		mov esi, offset Lc39d0
		mov edi, offset _AIL_error
		mov edx, edi
L96328:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L96328
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L96339:
		mov ecx, 0bch
		mov edi, ebp
		xor al, al
		mov esi, offset Lc39e0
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
		mov ecx, 4h
		mov edi, dword ptr [esp+18h]
L96369:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L96377
		cmp al, 7ah
		ja short L96377
		sub al, 20h
L96377:
		cmp ah, 61h
		jb short L96384
		cmp ah, 7ah
		ja short L96384
		sub ah, 20h
L96384:
		cmp al, ah
		jne short L96393
		cmp al, 0h
		je short L96393
		dec ecx
		je short L96393
		inc esi
		inc edi
		jmp short L96369
L96393:
		setne al
		jbe short L9639a
		neg al
L9639a:
		test al, al
		jne short L963ea
		mov esi, dword ptr [esp+18h]
		add esi, 4h
		cld
		xor ecx, ecx
		xor ebx, ebx
		xor edi, edi
		lodsb
		cmp al, 2dh
		jne short L963c3
		mov edi, 1h
		jmp short L963c2
L963b8:
		mov eax, 0ah
		mul ecx
		lea ecx, dword ptr [eax+ebx*1]
L963c2:
		lodsb
L963c3:
		cmp al, 39h
		ja short L963d2
		cmp al, 30h
		jb short L963d2
		mov bl, al
		sub bl, 30h
		jmp short L963b8
L963d2:
		test edi, 1h
		je short L963dc
		neg ecx
L963dc:
		mov eax, ebp
		mov dword ptr [eax+7ch], 1h
		mov dword ptr [eax+4h], ecx
		jmp short L963fe
L963ea:
		push 0h
		mov esi, dword ptr [esp+1ch]
		push esi
		call L8ccdb
		mov edx, ebp
		add esp, 8h
		mov dword ptr [edx+4h], eax
L963fe:
		cmp dword ptr [ebp+4h], 0ffffffffh
		jne short L9642a
		mov esi, offset Lc39e8
		mov edi, offset _AIL_error
		mov edx, edi
L96410:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L96410
L9641a:
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L9642a:
		mov eax, dword ptr [esp+14h]
		push eax
		call _AIL_allocate_sample_handle
		add esp, 4h
		mov dword ptr [ebp+0h], eax
		test eax, eax
		jne short L96476
		mov esi, offset Lc39fc
		mov edi, offset _AIL_error
		mov edx, edi
L9644a:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L9644a
L96454:
		cmp dword ptr [ebp+7ch], 0h
		jne short L9641a
		mov edx, dword ptr [ebp+4h]
		push edx
		call L8ce05
		add esp, 4h
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L96476:
		push eax
		call _AIL_init_sample
		add esp, 4h
		mov eax, ebp
		call L966c0
		test eax, eax
		jne short L964ae
		mov esi, offset Lc3a20
L9648f:
		mov edi, offset _AIL_error
		mov edx, edi
L96496:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L96496
		mov edi, dword ptr [ebp+0h]
		push edi
		call _AIL_release_sample_handle
		add esp, 4h
		jmp short L96454
L964ae:
		mov ecx, dword ptr [ebp+4ch]
		push ecx
		mov esi, dword ptr [ebp+44h]
		push esi
		mov edi, dword ptr [esp+1ch]
		push edi
		call _AIL_minimum_sample_buffer_size
		add esp, 0ch
		mov edx, dword ptr [esp+1ch]
		mov ecx, eax
		test edx, edx
		jne short L964e2
		mov edx, dword ptr [ebp+40h]
		shr edx, 2h
		mov dword ptr [ebp+20h], edx
		cmp eax, edx
		jle short L964dd
		mov dword ptr [ebp+20h], eax
L964dd:
		mov eax, dword ptr [ebp+20h]
		jmp short L964ee
L964e2:
		mov esi, 3h
		mov eax, edx
		sar edx, 1fh
		idiv esi
L964ee:
		add eax, 0fffh
		and ax, 0f000h
		mov dword ptr [ebp+20h], eax
		cmp dword ptr [ebp+20h], 0h
		jne short L96507
		mov dword ptr [ebp+20h], 1000h
L96507:
		mov edx, dword ptr [ebp+20h]
		lea eax, dword ptr [edx*4+0h]
		sub eax, edx
		mov edx, dword ptr [ebp+50h]
		sub edx, eax
		cmp edx, 3000h
		jge short L96548
		mov eax, dword ptr [ebp+50h]
		mov dword ptr [ebp+20h], eax
		push eax
		mov dword ptr [ebp+88h], eax
		call L703e0
		add esp, 4h
		mov dword ptr [ebp+8h], eax
		test eax, eax
		je short L96572
		mov dword ptr [ebp+78h], 1h
		jmp near ptr L965da
L96548:
		mov eax, dword ptr [ebp+20h]
		add ecx, ecx
		add eax, eax
		mov dword ptr [ebp+88h], ecx
		cmp eax, ecx
		jle short L9655f
		mov dword ptr [ebp+88h], eax
L9655f:
		mov eax, dword ptr [ebp+20h]
		push eax
		call L703e0
		add esp, 4h
		mov dword ptr [ebp+8h], eax
		test eax, eax
		jne short L9657c
L96572:
		mov esi, offset Lc3a3c
		jmp near ptr L9648f
L9657c:
		mov ebx, dword ptr [ebp+20h]
		push ebx
		call L703e0
		add esp, 4h
		mov dword ptr [ebp+0ch], eax
		test eax, eax
		jne short L965a5
		mov eax, dword ptr [ebp+8h]
		push eax
		call L703b0
		add esp, 4h
		mov esi, offset Lc3a3c
		jmp near ptr L9648f
L965a5:
		mov esi, dword ptr [ebp+20h]
		push esi
		call L703e0
		add esp, 4h
		mov dword ptr [ebp+10h], eax
		test eax, eax
		jne short L965da
L965b8:
		mov ecx, dword ptr [ebp+8h]
		push ecx
		call L703b0
		add esp, 4h
		mov esi, dword ptr [ebp+0ch]
		push esi
		call L703b0
		add esp, 4h
		mov esi, offset Lc3a3c
		jmp near ptr L9648f
L965da:
		push ebp
		push 0h
		mov ecx, dword ptr [ebp+0h]
		push ecx
		call _AIL_set_sample_user_data
		add esp, 0ch
		push offset L96a20
		mov esi, dword ptr [ebp+0h]
		push esi
		call _AIL_register_EOB_callback
		add esp, 8h
		push offset L969f0
		mov edi, dword ptr [ebp+0h]
		push edi
		call _AIL_register_EOS_callback
		mov edx, dword ptr [ebp+20h]
		mov eax, edx
		sar edx, 1fh
		; sub eax,edx
		db	2bh,0c2h
		sar eax, 1
		mov dword ptr [ebp+30h], 1h
		mov dword ptr [ebp+38h], 2h
		mov dword ptr [ebp+24h], eax
		mov eax, dword ptr [ebp+88h]
		add esp, 8h
		mov dword ptr [ebp+8ch], eax
		mov eax, dword ptr [Ld1c54]
		mov dword ptr [ebp+70h], 1h
		test eax, eax
		jne short L966a4
		push offset L96a20
		mov dword ptr [Ld1c54], ebp
		call _AIL_register_timer
		add esp, 4h
		mov dword ptr [Ld1c58], eax
		cmp eax, 0ffffffffh
		jne short L96688
		mov esi, offset Lc3a4c
		mov edi, offset _AIL_error
		mov edx, edi
L9666d:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L9666d
		mov ebx, dword ptr [ebp+10h]
		push ebx
		call L703b0
		add esp, 4h
		jmp near ptr L965b8
L96688:
		push 10h
		push eax
		call _AIL_set_timer_frequency
		add esp, 8h
		mov edx, dword ptr [Ld1c58]
		push edx
		call _AIL_start_timer
		add esp, 4h
		jmp short L966b0
L966a4:
		mov dword ptr [Ld1c54], ebp
		mov dword ptr [ebp+0b8h], eax
L966b0:
		mov eax, ebp
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9464h
L966c0:
		push ebx
		push ecx
		push edx
		push esi
		push edi
		push ebp
		sub esp, 0ch
		mov ebx, eax
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov edx, dword ptr [ebx+4h]
		push edx
		call L8cd51
		add esp, 0ch
		cmp dword ptr [esp+8h], 46464952h
		jne near ptr L969d8
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov esi, dword ptr [ebx+4h]
		push esi
		call L8cd51
		add esp, 0ch
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov edi, dword ptr [ebx+4h]
		push edi
		call L8cd51
		add esp, 0ch
		cmp dword ptr [esp+8h], 45564157h
		jne near ptr L969d8
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov eax, dword ptr [ebx+4h]
		push eax
		call L8cd51
		add esp, 0ch
		cmp dword ptr [esp+8h], 20746d66h
		je short L9678e
L9673d:
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov ecx, dword ptr [ebx+4h]
		push ecx
		call L8cd51
		add esp, 0ch
		cmp eax, 4h
		jne near ptr L969d8
		mov eax, dword ptr [esp+8h]
		inc eax
		and al, 0feh
		mov dword ptr [esp+8h], eax
		push eax
		mov esi, dword ptr [ebx+4h]
		push esi
		call L8cdf9
		add esp, 8h
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov edi, dword ptr [ebx+4h]
		push edi
		call L8cd51
		add esp, 0ch
		cmp dword ptr [esp+8h], 20746d66h
		jne short L9673d
L9678e:
		push 4h
		lea eax, dword ptr [esp+8h]
		push eax
		mov eax, dword ptr [ebx+4h]
		push eax
		call L8cd51
		add esp, 0ch
		push 0h
		mov edx, dword ptr [ebx+4h]
		push edx
		call L8cdf9
		add esp, 8h
		mov ecx, dword ptr [esp+4h]
		push 4h
		add ecx, eax
		lea eax, dword ptr [esp+0ch]
		mov dword ptr [esp+8h], ecx
		push eax
		mov esi, dword ptr [ebx+4h]
		push esi
		call L8cd51
		add esp, 0ch
		mov edx, dword ptr [esp+8h]
		cmp dx, 1h
		je short L967e0
		cmp dx, 11h
		jne near ptr L969d8
L967e0:
		push 4h
		lea eax, dword ptr [esp+4h]
		push eax
		mov ebp, dword ptr [ebx+4h]
		push ebp
		mov edi, dword ptr [esp+14h]
		call L8cd51
		add esp, 0ch
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov eax, dword ptr [ebx+4h]
		push eax
		call L8cd51
		add esp, 0ch
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov edx, dword ptr [ebx+4h]
		push edx
		call L8cd51
		add esp, 0ch
		mov eax, dword ptr [esp+8h]
		and eax, 0ffffh
		mov esi, dword ptr [esp+8h]
		mov dword ptr [ebx+54h], eax
		mov ecx, dword ptr [esp+4h]
		push ecx
		mov ebp, dword ptr [ebx+4h]
		push ebp
		call L8cdd5
		add esp, 8h
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov eax, dword ptr [ebx+4h]
		push eax
		call L8cd51
		add esp, 0ch
		shr edi, 10h
		mov edx, dword ptr [esp+8h]
		shr esi, 10h
		cmp edx, 61746164h
		je short L968b4
L96863:
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov eax, dword ptr [ebx+4h]
		push eax
		call L8cd51
		add esp, 0ch
		cmp eax, 4h
		jne near ptr L969d8
		mov eax, dword ptr [esp+8h]
		inc eax
		and al, 0feh
		mov dword ptr [esp+8h], eax
		push eax
		mov eax, dword ptr [ebx+4h]
		push eax
		call L8cdf9
		add esp, 8h
		push 4h
		lea eax, dword ptr [esp+0ch]
		push eax
		mov edx, dword ptr [ebx+4h]
		push edx
		call L8cd51
		add esp, 0ch
		cmp dword ptr [esp+8h], 61746164h
		jne short L96863
L968b4:
		push 4h
		lea eax, dword ptr [ebx+50h]
		push eax
		mov ebp, dword ptr [ebx+4h]
		push ebp
		call L8cd51
		add esp, 0ch
		cmp esi, 4h
		jne short L968df
		lea eax, dword ptr [edi*4+0h]
		dec eax
		mov ecx, dword ptr [ebx+50h]
		not eax
		and ecx, eax
		mov dword ptr [ebx+50h], ecx
		jmp short L968f2
L968df:
		mov eax, esi
		imul eax, edi
		shr eax, 3h
		dec eax
		mov edx, dword ptr [ebx+50h]
		not eax
		and edx, eax
		mov dword ptr [ebx+50h], edx
L968f2:
		push 0h
		mov ebp, dword ptr [ebx+4h]
		push ebp
		call L8cdf9
		add esp, 8h
		mov dword ptr [ebx+68h], eax
		cmp esi, 8h
		jb short L96914
		jbe short L9692e
		cmp esi, 10h
		je short L9691e
		jmp near ptr L969d8
L96914:
		cmp esi, 4h
		je short L9693e
		jmp near ptr L969d8
L9691e:
		mov dword ptr [ebx+4ch], 1h
		mov dword ptr [ebx+48h], 1h
		jmp short L9694c
L9692e:
		mov dword ptr [ebx+4ch], 0h
		mov dword ptr [ebx+48h], 0h
		jmp short L9694c
L9693e:
		mov dword ptr [ebx+4ch], 1h
		mov dword ptr [ebx+48h], 5h
L9694c:
		cmp edi, 2h
		jne short L96955
		or byte ptr [ebx+48h], 2h
L96955:
		mov eax, dword ptr [esp]
		imul esi, eax
		imul esi, edi
		mov dword ptr [ebx+44h], eax
		shr esi, 3h
		mov dl, byte ptr [ebx+48h]
		mov dword ptr [ebx+40h], esi
		test dl, 4h
		je short L9698a
		mov eax, dword ptr [ebx+50h]
		mov ecx, dword ptr [ebx+54h]
		xor edx, edx
		div ecx
		mov dword ptr [ebx+58h], edx
		test edx, edx
		je short L96991
		mov eax, dword ptr [ebx+54h]
		sub eax, edx
		mov dword ptr [ebx+58h], eax
		jmp short L96991
L9698a:
		mov dword ptr [ebx+58h], 0h
L96991:
		mov ebp, dword ptr [ebx+44h]
		push ebp
		mov eax, dword ptr [ebx]
		push eax
		mov dword ptr [ebx+5ch], 0ffffffffh
		call _AIL_set_sample_playback_rate
		add esp, 8h
		mov edx, dword ptr [ebx+4ch]
		push edx
		mov ecx, dword ptr [ebx+48h]
		push ecx
		mov esi, dword ptr [ebx]
		push esi
		call _AIL_set_sample_type
		add esp, 0ch
		mov edi, dword ptr [ebx+54h]
		push edi
		mov ebp, dword ptr [ebx]
		push ebp
		call _AIL_set_sample_adpcm_block_size
		mov eax, 1h
		add esp, 8h
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
L969d8:
		xor eax, eax
		add esp, 0ch
		pop ebp
		pop edi
		pop esi
		pop edx
		pop ecx
		pop ebx
		ret
		org	9794h
L969f0:
		push 0h
		mov edx, dword ptr [esp+8h]
		push edx
		call _AIL_sample_user_data
		add esp, 8h
		mov edx, eax
		test eax, eax
		je short L96a15
		cmp dword ptr [eax+94h], 0h
		je short L96a15
		push eax
		call dword ptr [edx+94h]
L96a15:
		ret 4h
		org	8f94h
_AIL_API_close_stream:
		push ebx
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+14h]
		test esi, esi
		je near ptr L962df
		cmp dword ptr [esi], 0h
		je near ptr L962df
		mov ebx, dword ptr [Ld1c54]
		cmp esi, ebx
		jne short L96220
		mov eax, dword ptr [ebx+0b8h]
		mov dword ptr [Ld1c54], eax
		jmp short L96248
L96220:
		mov eax, ebx
		test ebx, ebx
		je short L96248
L96226:
		mov ecx, dword ptr [eax+0b8h]
		cmp esi, ecx
		jne short L9623e
		mov edx, dword ptr [ecx+0b8h]
		mov dword ptr [eax+0b8h], edx
		jmp short L96248
L9623e:
		mov eax, dword ptr [eax+0b8h]
		test eax, eax
		jne short L96226
L96248:
		mov edi, dword ptr [Ld1c54]
		test edi, edi
		jne short L96267
		mov ebp, dword ptr [Ld1c58]
		push ebp
		call _AIL_release_timer_handle
		add esp, 4h
		mov dword ptr [Ld1c58], edi
L96267:
		mov edx, dword ptr [esi]
		push edx
		call _AIL_release_sample_handle
		mov ebx, dword ptr [esi+8h]
		add esp, 4h
		test ebx, ebx
		je short L96282
		push ebx
		call L703b0
		add esp, 4h
L96282:
		mov edi, dword ptr [esi+0ch]
		test edi, edi
		je short L96292
		push edi
		call L703b0
		add esp, 4h
L96292:
		mov eax, dword ptr [esi+10h]
		test eax, eax
		je short L962a2
		push eax
		call L703b0
		add esp, 4h
L962a2:
		cmp dword ptr [esi+7ch], 0h
		jne short L962b4
		mov ecx, dword ptr [esi+4h]
		push ecx
		call L8ce05
		add esp, 4h
L962b4:
		mov ecx, 0bch
		mov edi, esi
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
		push esi
		call L703b0
		add esp, 4h
L962df:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	8c34h
_AIL_API_service_stream:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 18h
		mov esi, dword ptr [esp+2ch]
		mov ebp, dword ptr [esp+30h]
		xor edi, edi
		mov dword ptr [esp+14h], edi
		mov dword ptr [esp+10h], edi
		test esi, esi
		je near ptr L9606e
		mov ecx, dword ptr [Ld1c60]
		inc ecx
		mov dword ptr [Ld1c60], ecx
		cmp ecx, 1h
		jne near ptr L96068
		cmp dword ptr [esi+74h], 0h
		jne near ptr L96068
		cmp dword ptr [esi+84h], 0h
		jne near ptr L96068
		cmp dword ptr [esi], 0h
		je near ptr L96068
		mov eax, dword ptr [esi+80h]
		inc eax
		mov dword ptr [esi+80h], eax
		cmp eax, 1h
		jne near ptr L96044
		mov eax, esp
		push eax
		lea eax, dword ptr [esp+8h]
		push eax
		lea eax, dword ptr [esp+10h]
		push eax
		lea eax, dword ptr [esp+18h]
		push eax
		mov ebx, dword ptr [esi]
		push ebx
		call _AIL_sample_buffer_info
		add esp, 14h
		mov eax, dword ptr [esp+0ch]
		cmp eax, dword ptr [esp+8h]
		jne short L95f48
		mov eax, dword ptr [esp+4h]
		cmp eax, dword ptr [esp]
		jne short L95f48
		mov edx, 1h
		mov eax, dword ptr [esi+88h]
		mov dword ptr [esp+14h], edx
		mov dword ptr [esp+10h], edx
		mov dword ptr [esi+8ch], eax
		jmp short L95f6f
L95f48:
		mov eax, dword ptr [esp+0ch]
		cmp eax, dword ptr [esp+8h]
		je short L95f5b
		mov eax, dword ptr [esp+4h]
		cmp eax, dword ptr [esp]
		jne short L95f6f
L95f5b:
		mov eax, dword ptr [esi+88h]
		mov dword ptr [esi+8ch], eax
		mov dword ptr [esp+14h], 1h
L95f6f:
		lea ecx, dword ptr [esi+2ch]
L95f72:
		mov ebx, ecx
		mov eax, esi
		mov edx, dword ptr [esi+28h]
		call L96080
		cmp dword ptr [esi+74h], 0h
		jne near ptr L95fe4
		add edi, eax
		test eax, eax
		je short L95f9a
		cmp edi, dword ptr [esi+8ch]
		jl short L95f72
		test ebp, ebp
		jne short L95f72
L95f9a:
		cmp dword ptr [esp+14h], 0h
		je short L95fc8
		lea ecx, dword ptr [esi+34h]
L95fa4:
		mov ebx, ecx
		mov eax, esi
		mov edx, dword ptr [esi+30h]
		call L96080
		cmp dword ptr [esi+74h], 0h
		jne short L95fe4
		add edi, eax
		test eax, eax
		je short L95fc8
		cmp edi, dword ptr [esi+8ch]
		jl short L95fa4
		test ebp, ebp
		jne short L95fa4
L95fc8:
		cmp dword ptr [esp+10h], 0h
		je short L96013
		lea ecx, dword ptr [esi+3ch]
L95fd2:
		mov ebx, ecx
		mov eax, esi
		mov edx, dword ptr [esi+38h]
		call L96080
		cmp dword ptr [esi+74h], 0h
		je short L96001
L95fe4:
		dec dword ptr [esi+80h]
		mov esi, dword ptr [Ld1c60]
		dec esi
		mov eax, 0ffffffffh
		mov dword ptr [Ld1c60], esi
		jmp near ptr L96073
L96001:
		add edi, eax
		test eax, eax
		je short L96013
		cmp edi, dword ptr [esi+8ch]
		jl short L95fd2
		test ebp, ebp
		jne short L95fd2
L96013:
		mov ecx, dword ptr [esi+78h]
		mov dword ptr [esi+8ch], 0h
		test ecx, ecx
		je short L96044
		cmp dword ptr [esi+7ch], 0h
		jne short L96044
		mov eax, dword ptr [esi+4h]
		push eax
		mov dword ptr [esi+7ch], 1h
		call L8ce05
		add esp, 4h
		mov dword ptr [esi+4h], 0ffffffffh
L96044:
		mov ebx, dword ptr [Ld1c60]
		mov eax, edi
		mov edx, dword ptr [esi+80h]
		dec ebx
		dec edx
		mov dword ptr [Ld1c60], ebx
		mov dword ptr [esi+80h], edx
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L96068:
		dec dword ptr [Ld1c60]
L9606e:
		mov eax, 0ffffffffh
L96073:
		add esp, 18h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	86f4h
L95950:
		push ebx
		push ecx
		push edx
		push edi
		cmp dword ptr [Ld1c54], 0h
		je short L95976
L9595d:
		mov ebx, dword ptr [Ld1c54]
		push ebx
		call _AIL_close_stream
		mov ecx, dword ptr [Ld1c54]
		add esp, 4h
		test ecx, ecx
		jne short L9595d
L95976:
		cmp dword ptr [Ld1c50], 0h
		je short L95999
		push offset L95950
		push offset L96b80
		xor edi, edi
		call _AIL_vmm_unlock_range
		add esp, 8h
		mov dword ptr [Ld1c50], edi
L95999:
		pop edi
		pop edx
		pop ecx
		pop ebx
		ret
_TEXT		ends
CONST		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Lc3490	label	byte
		db	4dh,69h,6eh,69h,6dh,75h,6dh,20h,44h,4dh,41h,20h,62h,75h,66h,66h
		db	65h,72h,20h,73h,69h,7ah,65h,20h,74h,6fh,6fh,20h,6ch,61h,72h,67h
		db	65h,20h,66h,6fh,72h,20h,56h,44h,4dh,0ah,0h,0h
Lc34bc	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,61h,6ch,6ch,6fh,63h,61h
		db	74h,65h,20h,6dh,65h,6dh,6fh,72h,79h,20h,66h,6fh,72h,20h,64h,72h
		db	69h,76h,65h,72h,0ah,0h,0h,0h
Lc34e4	label	byte
		db	48h,44h,49h,47h,0h,0h,0h,0h
Lc34ec	label	byte
		db	2eh,44h,49h,47h,20h,64h,72h,69h,76h,65h,72h,20h,72h,65h,71h,75h
		db	69h,72h,65h,64h,0ah,0h,0h,0h
Lc3504	label	byte
		db	44h,69h,67h,69h,74h,61h,6ch,20h,73h,6fh,75h,6eh,64h,20h,68h,61h
		db	72h,64h,77h,61h,72h,65h,20h,6eh,6fh,74h,20h,66h,6fh,75h,6eh,64h
		db	0ah,0h,0h,0h
Lc3528	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,61h,6ch,6ch,6fh,63h,61h
		db	74h,65h,20h,44h,4dh,41h,20h,62h,75h,66h,66h,65h,72h,73h,0ah,0h
Lc3548	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,61h,6ch,6ch,6fh,63h,61h
		db	74h,65h,20h,62h,75h,69h,6ch,64h,20h,62h,75h,66h,66h,65h,72h,0ah
		db	0h,0h,0h,0h
Lc356c	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,61h,6ch,6ch,6fh,63h,61h
		db	74h,65h,20h,53h,41h,4dh,50h,4ch,45h,20h,73h,74h,72h,75h,63h,74h
		db	75h,72h,65h,73h,0ah,0h,0h,0h
Lc3594	label	byte
		db	48h,53h,41h,4dh,0h,0h,0h,0h
Lc359c	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,74h,69h,6dh,65h,72h,20h,68h,61h,6eh
		db	64h,6ch,65h,73h,0ah,0h,0h,0h
Lc35b4	label	byte
		db	44h,72h,69h,76h,65h,72h,20h,66h,69h,6ch,65h,20h,6eh,6fh,74h,20h
		db	66h,6fh,75h,6eh,64h,0ah,0h,0h
Lc35cc	label	byte
		db	44h,49h,47h,2eh,49h,4eh,49h,0h
Lc35d4	label	byte
		db	55h,6eh,61h,62h,6ch,65h,20h,74h,6fh,20h,6fh,70h,65h,6eh,20h,66h
		db	69h,6ch,65h,20h,44h,49h,47h,2eh,49h,4eh,49h,0ah,0h,0h,0h,0h
Lc35f4	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,73h,61h,6dh,70h,6ch,65h,20h,68h,61h
		db	6eh,64h,6ch,65h,73h,0ah,0h,0h
Lc360c	label	byte
		db	66h,6dh,74h,20h,0h,0h,0h,0h
Lc3614	label	byte
		db	64h,61h,74h,61h,0h,0h,0h,0h
Lc361c	label	byte
		db	43h,72h,65h,61h,74h,69h,76h,65h,0h,0h,0h,0h
Lc3628	label	byte
		db	57h,41h,56h,45h,0h,0h,0h,0h
Lc3630	label	byte
		db	55h,6eh,72h,65h,63h,6fh,67h,6eh,69h,7ah,65h,64h,20h,64h,69h,67h
		db	69h,74h,61h,6ch,20h,61h,75h,64h,69h,6fh,20h,66h,69h,6ch,65h,20h
		db	74h,79h,70h,65h,0ah,0h,0h,0h
Lc3658	label	byte
		db	49h,6eh,76h,61h,6ch,69h,64h,20h,6fh,72h,20h,6dh,69h,73h,73h,69h
		db	6eh,67h,20h,64h,61h,74h,61h,20h,62h,6ch,6fh,63h,6bh,0ah,0h,0h
Lc3678	label	byte
		db	55h,6eh,72h,65h,63h,6fh,67h,6eh,69h,7ah,65h,64h,20h,64h,69h,67h
		db	69h,74h,61h,6ch,20h,61h,75h,64h,69h,6fh,20h,66h,69h,6ch,65h,20h
		db	74h,79h,70h,65h,0ah,0h,0h,0h
Lc36a0	label	byte
		db	49h,6eh,76h,61h,6ch,69h,64h,20h,6fh,72h,20h,6dh,69h,73h,73h,69h
		db	6eh,67h,20h,64h,61h,74h,61h,20h,62h,6ch,6fh,63h,6bh,0ah,0h,0h
Lc36c0	label	byte
		db	46h,4fh,52h,4dh,0h,0h,0h,0h
Lc36c8	label	byte
		db	43h,41h,54h,20h,0h,0h,0h,0h
Lc36d0	label	byte
		db	58h,4dh,49h,44h,0h,0h,0h,0h
Lc36d8	label	byte
		db	49h,6eh,74h,65h,72h,6eh,61h,6ch,20h,6eh,6fh,74h,65h,20h,71h,75h
		db	65h,75h,65h,20h,6fh,76h,65h,72h,66h,6ch,6fh,77h,0ah,0h,0h,0h
Lc36f8	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,61h,6ch,6ch,6fh,63h,61h
		db	74h,65h,20h,6dh,65h,6dh,6fh,72h,79h,20h,66h,6fh,72h,20h,64h,72h
		db	69h,76h,65h,72h,0ah,0h,0h,0h
Lc3720	label	byte
		db	48h,4dh,44h,49h,0h,0h,0h,0h
Lc3728	label	byte
		db	2eh,4dh,44h,49h,20h,64h,72h,69h,76h,65h,72h,20h,72h,65h,71h,75h
		db	69h,72h,65h,64h,0ah,0h,0h,0h
Lc3740	label	byte
		db	58h,4dh,49h,44h,49h,20h,73h,6fh,75h,6eh,64h,20h,68h,61h,72h,64h
		db	77h,61h,72h,65h,20h,6eh,6fh,74h,20h,66h,6fh,75h,6eh,64h,0ah,0h
Lc3760	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,69h,6eh,69h,74h,69h,61h
		db	6ch,69h,7ah,65h,20h,69h,6eh,73h,74h,72h,75h,6dh,65h,6eh,74h,20h
		db	6dh,61h,6eh,61h,67h,65h,72h,0ah,0h,0h,0h,0h
Lc378c	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,61h,6ch,6ch,6fh,63h,61h
		db	74h,65h,20h,53h,45h,51h,55h,45h,4eh,43h,45h,20h,73h,74h,72h,75h
		db	63h,74h,75h,72h,65h,73h,0ah,0h
Lc37b4	label	byte
		db	48h,53h,45h,51h,0h,0h,0h,0h
Lc37bc	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,74h,69h,6dh,65h,72h,20h,68h,61h,6eh
		db	64h,6ch,65h,73h,0ah,0h,0h,0h
Lc37d4	label	byte
		db	44h,72h,69h,76h,65h,72h,20h,66h,69h,6ch,65h,20h,6eh,6fh,74h,20h
		db	66h,6fh,75h,6eh,64h,0ah,0h,0h
Lc37ec	label	byte
		db	4dh,44h,49h,2eh,49h,4eh,49h,0h
Lc37f4	label	byte
		db	55h,6eh,61h,62h,6ch,65h,20h,74h,6fh,20h,6fh,70h,65h,6eh,20h,66h
		db	69h,6ch,65h,20h,4dh,44h,49h,2eh,49h,4eh,49h,0ah,0h,0h,0h,0h
Lc3814	label	byte
		db	54h,61h,6eh,64h,79h,20h,33h,2dh,76h,6fh,69h,63h,65h,20h,6dh,75h
		db	73h,69h,63h,0h
Lc3828	label	byte
		db	49h,42h,4dh,20h,69h,6eh,74h,65h,72h,6eh,61h,6ch,20h,73h,70h,65h
		db	61h,6bh,65h,72h,20h,6dh,75h,73h,69h,63h,0h,0h
Lc3844	label	byte
		db	2eh,41h,44h,0h
Lc3848	label	byte
		db	2eh,4fh,50h,4ch,0h,0h,0h,0h
Lc3850	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,73h,65h,71h,75h,65h,6eh,63h,65h,20h
		db	68h,61h,6eh,64h,6ch,65h,73h,0ah,0h,0h,0h,0h
Lc386c	label	byte
		db	44h,72h,69h,76h,65h,72h,20h,63h,6fh,75h,6ch,64h,20h,6eh,6fh,74h
		db	20h,69h,6eh,73h,74h,61h,6ch,6ch,20h,74h,69h,6dh,62h,72h,65h,20h
		db	62h,61h,6eh,6bh,20h,25h,64h,2ch,20h,70h,61h,74h,63h,68h,20h,25h
		db	64h,0ah,0h,0h
Lc38a0	label	byte
		db	49h,6eh,76h,61h,6ch,69h,64h,20h,58h,4dh,49h,44h,49h,20h,73h,65h
		db	71h,75h,65h,6eh,63h,65h,0ah,0h
Lc38b8	label	byte
		db	54h,49h,4dh,42h,0h,0h,0h,0h
Lc38c0	label	byte
		db	52h,42h,52h,4eh,0h,0h,0h,0h
Lc38c8	label	byte
		db	45h,56h,4eh,54h,0h,0h,0h,0h
Lc38d0	label	byte
		db	4eh,6fh,20h,74h,69h,6dh,62h,72h,65h,73h,20h,6ch,6fh,61h,64h,65h
		db	64h,0ah,0h,0h
Lc38e4	label	byte
		db	49h,6eh,73h,75h,66h,66h,69h,63h,69h,65h,6eh,74h,20h,6dh,65h,6dh
		db	6fh,72h,79h,20h,66h,6fh,72h,20h,48h,57h,41h,56h,45h,20h,64h,65h
		db	73h,63h,72h,69h,70h,74h,6fh,72h,0ah,0h,0h,0h
Lc3910	label	byte
		db	43h,6fh,75h,6ch,64h,20h,6eh,6fh,74h,20h,61h,6ch,6ch,6fh,63h,61h
		db	74h,65h,20h,65h,6eh,6fh,75h,67h,68h,20h,53h,41h,4dh,50h,4ch,45h
		db	20h,68h,61h,6eh,64h,6ch,65h,73h,0ah,0h,0h,0h
Lc393c	label	byte
		db	46h,69h,6ch,65h,20h,6eh,6fh,74h,20h,66h,6fh,75h,6eh,64h,0ah,0h
Lc394c	label	byte
		db	43h,72h,65h,61h,74h,69h,76h,65h,0h,0h,0h,0h
Lc3958	label	byte
		db	57h,41h,56h,45h,0h,0h,0h,0h
Lc3960	label	byte
		db	46h,4fh,52h,4dh,0h,0h,0h,0h
Lc3968	label	byte
		db	58h,44h,49h,52h,0h,0h,0h,0h
Lc3970	label	byte
		db	55h,6eh,6bh,6eh,6fh,77h,6eh,20h,66h,69h,6ch,65h,20h,74h,79h,70h
		db	65h,0ah,0h,0h
Lc3984	label	byte
		db	58h,4dh,49h,44h,49h,20h,73h,75h,70h,70h,6fh,72h,74h,20h,6eh,6fh
		db	74h,20h,65h,6eh,61h,62h,6ch,65h,64h,0ah,0h,0h
Lc39a0	label	byte
		db	44h,69h,67h,69h,74h,61h,6ch,20h,73h,75h,70h,70h,6fh,72h,74h,20h
		db	6eh,6fh,74h,20h,65h,6eh,61h,62h,6ch,65h,64h,0ah,0h,0h,0h,0h
Lc39c0	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,6dh,65h,6dh,6fh,72h,79h,0ah,0h,0h
Lc39d0	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,6dh,65h,6dh,6fh,72h,79h,0ah,0h,0h
Lc39e0	label	byte
		db	5ch,5ch,5ch,5ch,0h,0h,0h,0h
Lc39e8	label	byte
		db	45h,72h,72h,6fh,72h,20h,6fh,70h,65h,6eh,69h,6eh,67h,20h,66h,69h
		db	6ch,65h,2eh,0h
Lc39fc	label	byte
		db	55h,6eh,61h,62h,6ch,65h,20h,74h,6fh,20h,6fh,62h,74h,61h,69h,6eh
		db	20h,61h,20h,73h,61h,6dh,70h,6ch,65h,20h,68h,61h,6eh,64h,6ch,65h
		db	2eh,0h,0h,0h
Lc3a20	label	byte
		db	45h,72h,72h,6fh,72h,20h,67h,65h,74h,74h,69h,6eh,67h,20h,73h,6fh
		db	75h,6eh,64h,20h,66h,6fh,72h,6dh,61h,74h,2eh,0h
Lc3a3c	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,6dh,65h,6dh,6fh,72h,79h,2eh,0h,0h
Lc3a4c	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,74h,69h,6dh,65h,72h,20h,68h,61h,6eh
		db	64h,6ch,65h,73h,2eh,0h,0h,0h
CONST		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Ld1b8c	label	byte
		db	0h,0h,0h,0h
Ld1b90	label	byte
		db	0h,0h,0h,0h
Ld1b94	label	byte
		db	0h,0h,0h,0h
Ld1b98	label	byte
		db	46h,41h,54h,4dh,41h,4eh,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Ld1c18	label	byte
		db	0h,0h,0h,0h
Ld1c1c	label	byte
		db	0h,0h,0h,0h
Ld1c20	label	byte
		db	54h,49h,4dh,42h,0h,0h,0h,4h,1h,0h
Ld1c2a	label	byte
		db	0ffh
Ld1c2b	label	byte
		db	0ffh
Ld1c2c	label	byte
		db	0h,0h,0h,0h
Ld1c30	label	byte
		db	0h,0h,0h,0h
Ld1c34	label	byte
		db	0e1h,0adh,6eh,0b1h
Ld1c38	label	byte
		db	5ah,29h,1fh,47h,0d5h,0a4h,0bch,38h,0fch,26h,19h,0e4h
Ld1c44	label	byte
		db	0h,0h,0h,0h
Ld1c48	label	byte
		db	0h,0h,0h,0h
Ld1c4c	label	byte
		db	0h,0h,0h,0h
Ld1c50	label	byte
		db	0h,0h,0h,0h
Ld1c54	label	byte
		db	0h,0h,0h,0h
Ld1c58	label	byte
		db	0ffh,0ffh,0ffh,0ffh
Ld1c5c	label	byte
		db	0h,0h,0h,0h
Ld1c60	label	byte
		db	0h,0h,0h,0h
_DATA		ends
_BSS		segment	byte public use32 'BSS'
		assume	ds:DGROUP
L11fc40	label	byte
		db	4 dup (?)
L11fc44	label	byte
		db	4 dup (?)
L11fc48	label	byte
		db	2 dup (?)
L11fc4a	label	byte
		db	6 dup (?)
L11fc50	label	byte
		db	4 dup (?)
L11fc54	label	byte
		db	4 dup (?)
L11fc58	label	byte
		db	4 dup (?)
L11fc5c	label	byte
		db	4 dup (?)
L11fc60	label	byte
		db	4 dup (?)
L11fc64	label	byte
		db	4 dup (?)
L11fc68	label	byte
		db	4 dup (?)
L11fc6c	label	byte
		db	4 dup (?)
L11fc70	label	byte
		db	4 dup (?)
L11fc74	label	byte
		db	4 dup (?)
L11fc78	label	byte
		db	4 dup (?)
L11fc7c	label	byte
		db	4 dup (?)
L11fc80	label	byte
		db	4 dup (?)
L11fc84	label	byte
		db	4 dup (?)
L11fc88	label	byte
		db	4 dup (?)
L11fc8c	label	byte
		db	4 dup (?)
L11fc90	label	byte
		db	4 dup (?)
L11fc94	label	byte
		db	4 dup (?)
L11fc98	label	byte
		db	512 dup (?)
L11fe98	label	byte
		db	4 dup (?)
L11fe9c	label	byte
		db	4 dup (?)
L11fea0	label	byte
		db	4 dup (?)
L11fea4	label	byte
		db	4 dup (?)
L11fea8	label	byte
		db	4 dup (?)
_BSS		ends
		end
