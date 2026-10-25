; mssapi.asm: MSS 3.6B's API: each AIL_ function traces its call, then
; calls its implementation, _TEXT at 0x70449 (43041 bytes), CONST at
; 0xc1bbc (6016 bytes), _DATA at 0xcf9a4 (316 bytes), _BSS at 0x11f920
; (472 bytes) in LBA2.DOS, written from it for WASM.

		.386p
		.387
_TEXT		segment	byte public use32 'CODE'
_TEXT		ends
CONST		segment	byte public use32 'DATA'
CONST		ends
_BSS		segment	byte public use32 'BSS'
_BSS		ends
_DATA		segment	byte public use32 'DATA'
_DATA		ends
DGROUP		group	_DATA, CONST, _BSS
		public	L11f920
		public	L11f924
		public	L11f928
		public	L11f92c
		public	L11f930
		public	L11f934
		public	L11fa74
		public	L11fa78
		public	L11fa7c
		public	L11fa80
		public	L11fa84
		public	L11fa88
		public	L11fa8c
		public	L11fa90
		public	L11fa94
		public	L11fa98
		public	L11fa9c
		public	L11faa0
		public	L11faa4
		public	L11faa8
		public	L11faac
		public	L11fab0
		public	L11fab4
		public	L11fab8
		public	L11fabc
		public	L11fac0
		public	L11fac4
		public	L11fadc
		public	L11fae0
		public	L70450
		public	L71db0
		public	L79210
		public	L79400
		public	L79410
		public	L79760
		public	L79770
		public	L79a60
		public	L79b80
		public	L79c00
		public	L79c70
		public	L79cd0
		public	L79d30
		public	L79d90
		public	L79de0
		public	L79e30
		public	L79e60
		public	L79ef0
		public	L7a010
		public	L7a040
		public	L7a590
		public	L7a5c0
		public	L7aa60
		public	L7aae0
		public	L7ab80
		public	L7abe0
		public	Lc1bbc
		public	Lc1bcc
		public	Lc1bdc
		public	Lc1bf8
		public	Lc1c08
		public	Lc1c1c
		public	Lc1c30
		public	Lc1c50
		public	Lc1c6c
		public	Lc1c88
		public	Lc1ca8
		public	Lc1cc8
		public	Lc1ce4
		public	Lc1d0c
		public	Lc1d1c
		public	Lc1d38
		public	Lc1d48
		public	Lc1d58
		public	Lc1d68
		public	Lc1d78
		public	Lc1d88
		public	Lc1d98
		public	Lc1db4
		public	Lc1dd0
		public	Lc1df0
		public	Lc1e14
		public	Lc1e34
		public	Lc1e50
		public	Lc1e68
		public	Lc1e84
		public	Lc1e9c
		public	Lc1eb4
		public	Lc1ed4
		public	Lc1ef0
		public	Lc1f10
		public	Lc1f30
		public	Lc1f50
		public	Lc1f6c
		public	Lc1f94
		public	Lc1fb8
		public	Lc1fdc
		public	Lc2008
		public	Lc202c
		public	Lc2044
		public	Lc2068
		public	Lc2094
		public	Lc20bc
		public	Lc20e0
		public	Lc20fc
		public	Lc2114
		public	Lc2130
		public	Lc2148
		public	Lc2170
		public	Lc2194
		public	Lc21b4
		public	Lc21dc
		public	Lc2208
		public	Lc2224
		public	Lc2248
		public	Lc2264
		public	Lc227c
		public	Lc229c
		public	Lc22c8
		public	Lc22ec
		public	Lc2324
		public	Lc233c
		public	Lc236c
		public	Lc239c
		public	Lc23bc
		public	Lc23e8
		public	Lc241c
		public	Lc2440
		public	Lc245c
		public	Lc2484
		public	Lc24ac
		public	Lc24d4
		public	Lc24fc
		public	Lc2524
		public	Lc2544
		public	Lc2564
		public	Lc2580
		public	Lc25a8
		public	Lc25cc
		public	Lc25f4
		public	Lc2618
		public	Lc263c
		public	Lc2658
		public	Lc2674
		public	Lc2690
		public	Lc26ac
		public	Lc26d4
		public	Lc26fc
		public	Lc2724
		public	Lc2740
		public	Lc275c
		public	Lc2778
		public	Lc2798
		public	Lc27c0
		public	Lc27e0
		public	Lc2810
		public	Lc282c
		public	Lc2850
		public	Lc2870
		public	Lc2894
		public	Lc28b8
		public	Lc28dc
		public	Lc2900
		public	Lc2924
		public	Lc2944
		public	Lc296c
		public	Lc2980
		public	Lc299c
		public	Lc29c8
		public	Lc29f4
		public	Lc2a20
		public	Lc2a48
		public	Lc2a74
		public	Lc2aa0
		public	Lc2acc
		public	Lc2af0
		public	Lc2b14
		public	Lc2b30
		public	Lc2b50
		public	Lc2b78
		public	Lc2ba0
		public	Lc2bdc
		public	Lc2c00
		public	Lc2c34
		public	Lc2c5c
		public	Lc2c74
		public	Lc2c94
		public	Lc2cb0
		public	Lc2ccc
		public	Lc2cec
		public	Lc2d08
		public	Lc2d24
		public	Lc2d58
		public	Lc2d70
		public	Lc2d90
		public	Lc2dac
		public	Lc2dd0
		public	Lc2dec
		public	Lc2e08
		public	Lc2e24
		public	Lc2e40
		public	Lc2e64
		public	Lc2e7c
		public	Lc2e94
		public	Lc2eb0
		public	Lc2ed0
		public	Lc2eec
		public	Lc2f04
		public	Lc2f20
		public	Lc2f44
		public	Lc2f64
		public	Lc2f88
		public	Lc2fa0
		public	Lc2fc0
		public	Lc2fdc
		public	Lc2ffc
		public	Lc3018
		public	Lc3034
		public	Lc3058
		public	Lc3078
		public	Lc3094
		public	Lc30ac
		public	Lc30d4
		public	Lc30f8
		public	Lc3118
		public	Lc3140
		public	Lc315c
		public	Lc3180
		public	Lc319c
		public	Lc31c8
		public	Lc31f4
		public	Lc321c
		public	Lc323c
		public	Lc3250
		public	Lc3258
		public	Lc3260
		public	Lc3268
		public	Lc326c
		public	Lc3278
		public	Lc3284
		public	Lc329c
		public	Lc32c8
		public	Lc32e4
		public	Lc32ec
		public	Lc32f4
		public	Lc330c
		public	Lc3324
		public	Lcf9a4
		public	Lcf9a8
		public	Lcf9ac
		public	Lcf9b0
		public	Lcf9b4
		public	Lcf9b8
		public	Lcf9d7
		public	Lcf9d8
		public	Lcf9d9
		public	Lcfad8
		public	Lcfadc
		public	_AIL_API_delay
		public	_AIL_API_get_IO_environment
		public	_AIL_API_install_driver
		public	_AIL_API_read_INI
		public	_AIL_API_set_driver_directory
		public	_AIL_API_set_preference
		public	_AIL_API_uninstall_driver
		public	_AIL_MDI_driver_type
		public	_AIL_XMIDI_master_volume
		public	_AIL_active_sample_count
		public	_AIL_active_sequence_count
		public	_AIL_allocate_file_sample
		public	_AIL_allocate_sample_handle
		public	_AIL_allocate_sequence_handle
		public	_AIL_branch_index
		public	_AIL_call_driver
		public	_AIL_channel_notes
		public	_AIL_close_stream
		public	_AIL_controller_value
		public	_AIL_create_wave_synthesizer
		public	_AIL_delay
		public	_AIL_destroy_wave_synthesizer
		public	_AIL_digital_configuration
		public	_AIL_digital_master_volume
		public	_AIL_end_sample
		public	_AIL_end_sequence
		public	_AIL_error
		public	_AIL_get_IO_environment
		public	_AIL_get_real_vect
		public	_AIL_init_sample
		public	_AIL_init_sequence
		public	_AIL_install_DIG_INI
		public	_AIL_install_DIG_driver_file
		public	_AIL_install_DIG_driver_image
		public	_AIL_install_MDI_INI
		public	_AIL_install_MDI_driver_file
		public	_AIL_install_MDI_driver_image
		public	_AIL_install_driver
		public	_AIL_install_timbre
		public	_AIL_interrupt_divisor
		public	_AIL_load_sample_buffer
		public	_AIL_lock_channel
		public	_AIL_map_sequence_channel
		public	_AIL_minimum_sample_buffer_size
		public	_AIL_open_stream
		public	_AIL_pause_stream
		public	_AIL_protect_timbre
		public	_AIL_quick_copy
		public	_AIL_quick_halt
		public	_AIL_quick_load
		public	_AIL_quick_load_and_play
		public	_AIL_quick_play
		public	_AIL_quick_set_speed
		public	_AIL_quick_set_volume
		public	_AIL_quick_shutdown
		public	_AIL_quick_status
		public	_AIL_quick_unload
		public	_AIL_redbook_close
		public	_AIL_redbook_eject
		public	_AIL_redbook_id
		public	_AIL_redbook_open
		public	_AIL_redbook_open_drive
		public	_AIL_redbook_pause
		public	_AIL_redbook_play
		public	_AIL_redbook_position
		public	_AIL_redbook_resume
		public	_AIL_redbook_retract
		public	_AIL_redbook_set_volume
		public	_AIL_redbook_status
		public	_AIL_redbook_stop
		public	_AIL_redbook_track
		public	_AIL_redbook_track_info
		public	_AIL_redbook_tracks
		public	_AIL_redbook_volume
		public	_AIL_register_EOB_callback
		public	_AIL_register_EOF_callback
		public	_AIL_register_EOS_callback
		public	_AIL_register_ICA_array
		public	_AIL_register_SOB_callback
		public	_AIL_register_beat_callback
		public	_AIL_register_event_callback
		public	_AIL_register_prefix_callback
		public	_AIL_register_sequence_callback
		public	_AIL_register_stream_callback
		public	_AIL_register_timbre_callback
		public	_AIL_register_timer
		public	_AIL_register_trigger_callback
		public	_AIL_release_all_timers
		public	_AIL_release_channel
		public	_AIL_release_sample_handle
		public	_AIL_release_sequence_handle
		public	_AIL_release_timer_handle
		public	_AIL_restore_USE16_ISR
		public	_AIL_resume_sample
		public	_AIL_resume_sequence
		public	_AIL_sample_buffer_info
		public	_AIL_sample_buffer_ready
		public	_AIL_sample_loop_count
		public	_AIL_sample_pan
		public	_AIL_sample_playback_rate
		public	_AIL_sample_position
		public	_AIL_sample_status
		public	_AIL_sample_user_data
		public	_AIL_sample_volume
		public	_AIL_send_channel_voice_message
		public	_AIL_send_sysex_message
		public	_AIL_sequence_loop_count
		public	_AIL_sequence_position
		public	_AIL_sequence_status
		public	_AIL_sequence_tempo
		public	_AIL_sequence_user_data
		public	_AIL_sequence_volume
		public	_AIL_service_stream
		public	_AIL_set_GTL_filename_prefix
		public	_AIL_set_USE16_ISR
		public	_AIL_set_XMIDI_master_volume
		public	_AIL_set_digital_master_volume
		public	_AIL_set_driver_directory
		public	_AIL_set_preference
		public	_AIL_set_real_vect
		public	_AIL_set_sample_address
		public	_AIL_set_sample_adpcm_block_size
		public	_AIL_set_sample_file
		public	_AIL_set_sample_loop_block
		public	_AIL_set_sample_loop_count
		public	_AIL_set_sample_pan
		public	_AIL_set_sample_playback_rate
		public	_AIL_set_sample_position
		public	_AIL_set_sample_type
		public	_AIL_set_sample_user_data
		public	_AIL_set_sample_volume
		public	_AIL_set_sequence_loop_count
		public	_AIL_set_sequence_tempo
		public	_AIL_set_sequence_user_data
		public	_AIL_set_sequence_volume
		public	_AIL_set_stream_loop_count
		public	_AIL_set_stream_pan
		public	_AIL_set_stream_playback_rate
		public	_AIL_set_stream_position
		public	_AIL_set_stream_user_data
		public	_AIL_set_stream_volume
		public	_AIL_set_timer_divisor
		public	_AIL_set_timer_frequency
		public	_AIL_set_timer_period
		public	_AIL_set_timer_user
		public	_AIL_shutdown
		public	_AIL_start_all_timers
		public	_AIL_start_sample
		public	_AIL_start_sequence
		public	_AIL_start_stream
		public	_AIL_start_timer
		public	_AIL_stop_all_timers
		public	_AIL_stop_sample
		public	_AIL_stop_sequence
		public	_AIL_stop_timer
		public	_AIL_stream_info
		public	_AIL_stream_loop_count
		public	_AIL_stream_pan
		public	_AIL_stream_playback_rate
		public	_AIL_stream_position
		public	_AIL_stream_status
		public	_AIL_stream_user_data
		public	_AIL_stream_volume
		public	_AIL_timbre_status
		public	_AIL_true_sequence_channel
		public	_AIL_uninstall_DIG_driver
		public	_AIL_uninstall_MDI_driver
		public	_AIL_uninstall_driver
		public	_AIL_unprotect_timbre
_TEXT		segment	byte public use32 'CODE'
		assume	cs:_TEXT, ds:DGROUP, es:DGROUP, ss:DGROUP
		extrn	L702e0:near
		extrn	L70320:near
		extrn	L703b0:near
		extrn	L703e0:near
		extrn	L8c250:near
		extrn	L8c25e:near
		extrn	L8c312:near
		extrn	L8c68a:near
		extrn	L8c74f:near
		extrn	L8c9c0:near
		extrn	L8cb01:near
		extrn	L8ccdb:near
		extrn	L8cd51:near
		extrn	L8cd93:near
		extrn	L8ce05:near
		extrn	L8d4e0:near
		extrn	L952e0:near
		extrn	_AIL_API_MDI_driver_type:near
		extrn	_AIL_API_XMIDI_master_volume:near
		extrn	_AIL_API_active_sample_count:near
		extrn	_AIL_API_active_sequence_count:near
		extrn	_AIL_API_allocate_file_sample:near
		extrn	_AIL_API_allocate_sample_handle:near
		extrn	_AIL_API_allocate_sequence_handle:near
		extrn	_AIL_API_branch_index:near
		extrn	_AIL_API_call_driver:near
		extrn	_AIL_API_channel_notes:near
		extrn	_AIL_API_close_stream:near
		extrn	_AIL_API_controller_value:near
		extrn	_AIL_API_create_wave_synthesizer:near
		extrn	_AIL_API_destroy_wave_synthesizer:near
		extrn	_AIL_API_digital_configuration:near
		extrn	_AIL_API_digital_master_volume:near
		extrn	_AIL_API_end_sample:near
		extrn	_AIL_API_end_sequence:near
		extrn	_AIL_API_get_real_vect:near
		extrn	_AIL_API_init_sample:near
		extrn	_AIL_API_init_sequence:near
		extrn	_AIL_API_install_DIG_INI:near
		extrn	_AIL_API_install_DIG_driver_file:near
		extrn	_AIL_API_install_DIG_driver_image:near
		extrn	_AIL_API_install_MDI_INI:near
		extrn	_AIL_API_install_MDI_driver_file:near
		extrn	_AIL_API_install_MDI_driver_image:near
		extrn	_AIL_API_install_timbre:near
		extrn	_AIL_API_interrupt_divisor:near
		extrn	_AIL_API_load_sample_buffer:near
		extrn	_AIL_API_lock_channel:near
		extrn	_AIL_API_map_sequence_channel:near
		extrn	_AIL_API_open_stream:near
		extrn	_AIL_API_pause_stream:near
		extrn	_AIL_API_protect_timbre:near
		extrn	_AIL_API_quick_copy:near
		extrn	_AIL_API_quick_halt:near
		extrn	_AIL_API_quick_load:near
		extrn	_AIL_API_quick_load_and_play:near
		extrn	_AIL_API_quick_play:near
		extrn	_AIL_API_quick_set_speed:near
		extrn	_AIL_API_quick_set_volume:near
		extrn	_AIL_API_quick_shutdown:near
		extrn	_AIL_API_quick_status:near
		extrn	_AIL_API_quick_unload:near
		extrn	_AIL_API_redbook_close:near
		extrn	_AIL_API_redbook_eject:near
		extrn	_AIL_API_redbook_id:near
		extrn	_AIL_API_redbook_open:near
		extrn	_AIL_API_redbook_open_drive:near
		extrn	_AIL_API_redbook_pause:near
		extrn	_AIL_API_redbook_play:near
		extrn	_AIL_API_redbook_position:near
		extrn	_AIL_API_redbook_resume:near
		extrn	_AIL_API_redbook_retract:near
		extrn	_AIL_API_redbook_set_volume:near
		extrn	_AIL_API_redbook_status:near
		extrn	_AIL_API_redbook_stop:near
		extrn	_AIL_API_redbook_track:near
		extrn	_AIL_API_redbook_track_info:near
		extrn	_AIL_API_redbook_tracks:near
		extrn	_AIL_API_redbook_volume:near
		extrn	_AIL_API_register_EOB_callback:near
		extrn	_AIL_API_register_EOF_callback:near
		extrn	_AIL_API_register_EOS_callback:near
		extrn	_AIL_API_register_ICA_array:near
		extrn	_AIL_API_register_SOB_callback:near
		extrn	_AIL_API_register_beat_callback:near
		extrn	_AIL_API_register_event_callback:near
		extrn	_AIL_API_register_prefix_callback:near
		extrn	_AIL_API_register_sequence_callback:near
		extrn	_AIL_API_register_stream_callback:near
		extrn	_AIL_API_register_timbre_callback:near
		extrn	_AIL_API_register_timer:near
		extrn	_AIL_API_register_trigger_callback:near
		extrn	_AIL_API_release_all_timers:near
		extrn	_AIL_API_release_channel:near
		extrn	_AIL_API_release_sample_handle:near
		extrn	_AIL_API_release_sequence_handle:near
		extrn	_AIL_API_release_timer_handle:near
		extrn	_AIL_API_restore_USE16_ISR:near
		extrn	_AIL_API_resume_sample:near
		extrn	_AIL_API_resume_sequence:near
		extrn	_AIL_API_sample_buffer_info:near
		extrn	_AIL_API_sample_buffer_ready:near
		extrn	_AIL_API_sample_loop_count:near
		extrn	_AIL_API_sample_pan:near
		extrn	_AIL_API_sample_playback_rate:near
		extrn	_AIL_API_sample_position:near
		extrn	_AIL_API_sample_status:near
		extrn	_AIL_API_sample_user_data:near
		extrn	_AIL_API_sample_volume:near
		extrn	_AIL_API_send_channel_voice_message:near
		extrn	_AIL_API_send_sysex_message:near
		extrn	_AIL_API_sequence_loop_count:near
		extrn	_AIL_API_sequence_position:near
		extrn	_AIL_API_sequence_status:near
		extrn	_AIL_API_sequence_tempo:near
		extrn	_AIL_API_sequence_user_data:near
		extrn	_AIL_API_sequence_volume:near
		extrn	_AIL_API_service_stream:near
		extrn	_AIL_API_set_GTL_filename_prefix:near
		extrn	_AIL_API_set_USE16_ISR:near
		extrn	_AIL_API_set_XMIDI_master_volume:near
		extrn	_AIL_API_set_digital_master_volume:near
		extrn	_AIL_API_set_real_vect:near
		extrn	_AIL_API_set_sample_address:near
		extrn	_AIL_API_set_sample_adpcm_block_size:near
		extrn	_AIL_API_set_sample_file:near
		extrn	_AIL_API_set_sample_loop_block:near
		extrn	_AIL_API_set_sample_loop_count:near
		extrn	_AIL_API_set_sample_pan:near
		extrn	_AIL_API_set_sample_playback_rate:near
		extrn	_AIL_API_set_sample_position:near
		extrn	_AIL_API_set_sample_type:near
		extrn	_AIL_API_set_sample_user_data:near
		extrn	_AIL_API_set_sample_volume:near
		extrn	_AIL_API_set_sequence_loop_count:near
		extrn	_AIL_API_set_sequence_tempo:near
		extrn	_AIL_API_set_sequence_user_data:near
		extrn	_AIL_API_set_sequence_volume:near
		extrn	_AIL_API_set_stream_loop_count:near
		extrn	_AIL_API_set_stream_pan:near
		extrn	_AIL_API_set_stream_playback_rate:near
		extrn	_AIL_API_set_stream_position:near
		extrn	_AIL_API_set_stream_user_data:near
		extrn	_AIL_API_set_stream_volume:near
		extrn	_AIL_API_set_timer_divisor:near
		extrn	_AIL_API_set_timer_frequency:near
		extrn	_AIL_API_set_timer_period:near
		extrn	_AIL_API_set_timer_user:near
		extrn	_AIL_API_start_all_timers:near
		extrn	_AIL_API_start_sample:near
		extrn	_AIL_API_start_sequence:near
		extrn	_AIL_API_start_stream:near
		extrn	_AIL_API_start_timer:near
		extrn	_AIL_API_stop_all_timers:near
		extrn	_AIL_API_stop_sample:near
		extrn	_AIL_API_stop_sequence:near
		extrn	_AIL_API_stop_timer:near
		extrn	_AIL_API_stream_info:near
		extrn	_AIL_API_stream_loop_count:near
		extrn	_AIL_API_stream_pan:near
		extrn	_AIL_API_stream_playback_rate:near
		extrn	_AIL_API_stream_position:near
		extrn	_AIL_API_stream_status:near
		extrn	_AIL_API_stream_user_data:near
		extrn	_AIL_API_stream_volume:near
		extrn	_AIL_API_timbre_status:near
		extrn	_AIL_API_true_sequence_channel:near
		extrn	_AIL_API_uninstall_DIG_driver:near
		extrn	_AIL_API_uninstall_MDI_driver:near
		extrn	_AIL_API_unprotect_timbre:near
		extrn	_AIL_vmm_lock:near
		extrn	_AIL_vmm_lock_range:near
		extrn	_AIL_vmm_unlock:near
		extrn	_AIL_vmm_unlock_range:near
		org	2ac7h
_AIL_redbook_open:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72f58
		cmp edx, 1h
		je short L72f3f
		cmp dword ptr [L11f928], 0h
		je short L72f58
L72f3f:
		call L8cb01
		test eax, eax
		jne short L72f58
		call L79a60
		test eax, eax
		je short L72f58
		mov eax, 1h
		jmp short L72f5a
L72f58:
		xor eax, eax
L72f5a:
		test eax, eax
		je short L72f8c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2c5c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72f8c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_open
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L72fe7
		cmp dword ptr [L11f920], 1h
		je short L72fba
		cmp dword ptr [L11f928], 0h
		je short L72fe7
L72fba:
		call L8cb01
		test eax, eax
		jne short L72fe7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L72fe7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	29c7h
_AIL_redbook_open_drive:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72e58
		cmp edx, 1h
		je short L72e3f
		cmp dword ptr [L11f928], 0h
		je short L72e58
L72e3f:
		call L8cb01
		test eax, eax
		jne short L72e58
		call L79a60
		test eax, eax
		je short L72e58
		mov eax, 1h
		jmp short L72e5a
L72e58:
		xor eax, eax
L72e5a:
		test eax, eax
		je short L72e8c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2c74
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72e8c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_open_drive
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L72ee7
		cmp dword ptr [L11f920], 1h
		je short L72eba
		cmp dword ptr [L11f928], 0h
		je short L72ee7
L72eba:
		call L8cb01
		test eax, eax
		jne short L72ee7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L72ee7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2917h
_AIL_redbook_close:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72da7
		cmp edx, 1h
		je short L72d8e
		cmp dword ptr [L11f928], 0h
		je short L72da7
L72d8e:
		call L8cb01
		test eax, eax
		jne short L72da7
		call L79a60
		test eax, eax
		je short L72da7
		mov eax, 1h
		jmp short L72da9
L72da7:
		xor eax, eax
L72da9:
		test eax, eax
		je short L72ddb
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2c94
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72ddb:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_redbook_close
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	2867h
_AIL_redbook_eject:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72cf7
		cmp edx, 1h
		je short L72cde
		cmp dword ptr [L11f928], 0h
		je short L72cf7
L72cde:
		call L8cb01
		test eax, eax
		jne short L72cf7
		call L79a60
		test eax, eax
		je short L72cf7
		mov eax, 1h
		jmp short L72cf9
L72cf7:
		xor eax, eax
L72cf9:
		test eax, eax
		je short L72d2b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2cb0
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72d2b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_redbook_eject
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	27b7h
_AIL_redbook_retract:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72c47
		cmp edx, 1h
		je short L72c2e
		cmp dword ptr [L11f928], 0h
		je short L72c47
L72c2e:
		call L8cb01
		test eax, eax
		jne short L72c47
		call L79a60
		test eax, eax
		je short L72c47
		mov eax, 1h
		jmp short L72c49
L72c47:
		xor eax, eax
L72c49:
		test eax, eax
		je short L72c7b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2ccc
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72c7b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_redbook_retract
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	26b7h
_AIL_redbook_status:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72b48
		cmp edx, 1h
		je short L72b2f
		cmp dword ptr [L11f928], 0h
		je short L72b48
L72b2f:
		call L8cb01
		test eax, eax
		jne short L72b48
		call L79a60
		test eax, eax
		je short L72b48
		mov eax, 1h
		jmp short L72b4a
L72b48:
		xor eax, eax
L72b4a:
		test eax, eax
		je short L72b7c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2cec
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72b7c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_status
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L72bd7
		cmp dword ptr [L11f920], 1h
		je short L72baa
		cmp dword ptr [L11f928], 0h
		je short L72bd7
L72baa:
		call L8cb01
		test eax, eax
		jne short L72bd7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L72bd7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	25b7h
_AIL_redbook_tracks:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72a48
		cmp edx, 1h
		je short L72a2f
		cmp dword ptr [L11f928], 0h
		je short L72a48
L72a2f:
		call L8cb01
		test eax, eax
		jne short L72a48
		call L79a60
		test eax, eax
		je short L72a48
		mov eax, 1h
		jmp short L72a4a
L72a48:
		xor eax, eax
L72a4a:
		test eax, eax
		je short L72a7c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2d08
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72a7c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_tracks
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L72ad7
		cmp dword ptr [L11f920], 1h
		je short L72aaa
		cmp dword ptr [L11f928], 0h
		je short L72ad7
L72aaa:
		call L8cb01
		test eax, eax
		jne short L72ad7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L72ad7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	24c7h
_AIL_redbook_track_info:
		push ebx
		push edi
		push ebp
		sub esp, 90h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72957
		cmp edx, 1h
		je short L7293e
		cmp dword ptr [L11f928], 0h
		je short L72957
L7293e:
		call L8cb01
		test eax, eax
		jne short L72957
		call L79a60
		test eax, eax
		je short L72957
		mov eax, 1h
		jmp short L72959
L72957:
		xor eax, eax
L72959:
		test eax, eax
		je short L729b5
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a8h]
		mov dword ptr [esp+88h], eax
		mov eax, dword ptr [esp+0ach]
		mov dword ptr [esp+8ch], eax
		mov eax, esp
		push eax
		push offset Lc2d24
		push 4h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L729b5:
		mov edi, dword ptr [esp+0ach]
		push edi
		mov ebp, dword ptr [esp+0ach]
		push ebp
		mov eax, dword ptr [esp+0ach]
		push eax
		mov edx, dword ptr [esp+0ach]
		push edx
		call _AIL_API_redbook_track_info
		mov ebx, dword ptr [L11f920]
		dec ebx
		add esp, 10h
		mov dword ptr [L11f920], ebx
		add esp, 90h
		pop ebp
		pop edi
		pop ebx
		ret
		org	23c7h
_AIL_redbook_id:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72858
		cmp edx, 1h
		je short L7283f
		cmp dword ptr [L11f928], 0h
		je short L72858
L7283f:
		call L8cb01
		test eax, eax
		jne short L72858
		call L79a60
		test eax, eax
		je short L72858
		mov eax, 1h
		jmp short L7285a
L72858:
		xor eax, eax
L7285a:
		test eax, eax
		je short L7288c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2d58
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7288c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_id
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L728e7
		cmp dword ptr [L11f920], 1h
		je short L728ba
		cmp dword ptr [L11f928], 0h
		je short L728e7
L728ba:
		call L8cb01
		test eax, eax
		jne short L728e7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L728e7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	22c7h
_AIL_redbook_position:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72758
		cmp edx, 1h
		je short L7273f
		cmp dword ptr [L11f928], 0h
		je short L72758
L7273f:
		call L8cb01
		test eax, eax
		jne short L72758
		call L79a60
		test eax, eax
		je short L72758
		mov eax, 1h
		jmp short L7275a
L72758:
		xor eax, eax
L7275a:
		test eax, eax
		je short L7278c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2d70
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7278c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_position
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L727e7
		cmp dword ptr [L11f920], 1h
		je short L727ba
		cmp dword ptr [L11f928], 0h
		je short L727e7
L727ba:
		call L8cb01
		test eax, eax
		jne short L727e7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L727e7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	21c7h
_AIL_redbook_track:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72658
		cmp edx, 1h
		je short L7263f
		cmp dword ptr [L11f928], 0h
		je short L72658
L7263f:
		call L8cb01
		test eax, eax
		jne short L72658
		call L79a60
		test eax, eax
		je short L72658
		mov eax, 1h
		jmp short L7265a
L72658:
		xor eax, eax
L7265a:
		test eax, eax
		je short L7268c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2d90
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7268c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_track
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L726e7
		cmp dword ptr [L11f920], 1h
		je short L726ba
		cmp dword ptr [L11f928], 0h
		je short L726e7
L726ba:
		call L8cb01
		test eax, eax
		jne short L726e7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L726e7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	20a7h
_AIL_redbook_play:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72537
		cmp edx, 1h
		je short L7251e
		cmp dword ptr [L11f928], 0h
		je short L72537
L7251e:
		call L8cb01
		test eax, eax
		jne short L72537
		call L79a60
		test eax, eax
		je short L72537
		mov eax, 1h
		jmp short L72539
L72537:
		xor eax, eax
L72539:
		test eax, eax
		je short L72587
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2dac
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L72587:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_redbook_play
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L725f2
		cmp dword ptr [L11f920], 1h
		je short L725c5
		cmp dword ptr [L11f928], 0h
		je short L725f2
L725c5:
		call L8cb01
		test eax, eax
		jne short L725f2
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L725f2:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	1fa7h
_AIL_redbook_stop:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72438
		cmp edx, 1h
		je short L7241f
		cmp dword ptr [L11f928], 0h
		je short L72438
L7241f:
		call L8cb01
		test eax, eax
		jne short L72438
		call L79a60
		test eax, eax
		je short L72438
		mov eax, 1h
		jmp short L7243a
L72438:
		xor eax, eax
L7243a:
		test eax, eax
		je short L7246c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2dd0
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7246c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_stop
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L724c7
		cmp dword ptr [L11f920], 1h
		je short L7249a
		cmp dword ptr [L11f928], 0h
		je short L724c7
L7249a:
		call L8cb01
		test eax, eax
		jne short L724c7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L724c7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1ea7h
_AIL_redbook_pause:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72338
		cmp edx, 1h
		je short L7231f
		cmp dword ptr [L11f928], 0h
		je short L72338
L7231f:
		call L8cb01
		test eax, eax
		jne short L72338
		call L79a60
		test eax, eax
		je short L72338
		mov eax, 1h
		jmp short L7233a
L72338:
		xor eax, eax
L7233a:
		test eax, eax
		je short L7236c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2dec
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7236c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_pause
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L723c7
		cmp dword ptr [L11f920], 1h
		je short L7239a
		cmp dword ptr [L11f928], 0h
		je short L723c7
L7239a:
		call L8cb01
		test eax, eax
		jne short L723c7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L723c7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1da7h
_AIL_redbook_resume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72238
		cmp edx, 1h
		je short L7221f
		cmp dword ptr [L11f928], 0h
		je short L72238
L7221f:
		call L8cb01
		test eax, eax
		jne short L72238
		call L79a60
		test eax, eax
		je short L72238
		mov eax, 1h
		jmp short L7223a
L72238:
		xor eax, eax
L7223a:
		test eax, eax
		je short L7226c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2e08
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7226c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_resume
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L722c7
		cmp dword ptr [L11f920], 1h
		je short L7229a
		cmp dword ptr [L11f928], 0h
		je short L722c7
L7229a:
		call L8cb01
		test eax, eax
		jne short L722c7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L722c7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1ca7h
_AIL_redbook_volume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72138
		cmp edx, 1h
		je short L7211f
		cmp dword ptr [L11f928], 0h
		je short L72138
L7211f:
		call L8cb01
		test eax, eax
		jne short L72138
		call L79a60
		test eax, eax
		je short L72138
		mov eax, 1h
		jmp short L7213a
L72138:
		xor eax, eax
L7213a:
		test eax, eax
		je short L7216c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2e24
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7216c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_redbook_volume
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L721c7
		cmp dword ptr [L11f920], 1h
		je short L7219a
		cmp dword ptr [L11f928], 0h
		je short L721c7
L7219a:
		call L8cb01
		test eax, eax
		jne short L721c7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L721c7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1b97h
_AIL_redbook_set_volume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L72028
		cmp edx, 1h
		je short L7200f
		cmp dword ptr [L11f928], 0h
		je short L72028
L7200f:
		call L8cb01
		test eax, eax
		jne short L72028
		call L79a60
		test eax, eax
		je short L72028
		mov eax, 1h
		jmp short L7202a
L72028:
		xor eax, eax
L7202a:
		test eax, eax
		je short L7206a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2e40
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7206a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_redbook_set_volume
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L720cc
		cmp dword ptr [L11f920], 1h
		je short L7209f
		cmp dword ptr [L11f928], 0h
		je short L720cc
L7209f:
		call L8cb01
		test eax, eax
		jne short L720cc
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L720cc:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1b17h
_AIL_quick_shutdown:
		push ebx
		push edi
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71fa0
		cmp edx, 1h
		je short L71f87
		cmp dword ptr [L11f928], 0h
		je short L71fa0
L71f87:
		call L8cb01
		test eax, eax
		jne short L71fa0
		call L79a60
		test eax, eax
		je short L71fa0
		mov eax, 1h
		jmp short L71fa2
L71fa0:
		xor eax, eax
L71fa2:
		test eax, eax
		je short L71fcc
		mov edi, offset Lc2e64
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push offset Lc2e64
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
L71fcc:
		call _AIL_API_quick_shutdown
		dec dword ptr [L11f920]
		pop edi
		pop ebx
		ret
		org	1a17h
_AIL_quick_load:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71ea8
		cmp edx, 1h
		je short L71e8f
		cmp dword ptr [L11f928], 0h
		je short L71ea8
L71e8f:
		call L8cb01
		test eax, eax
		jne short L71ea8
		call L79a60
		test eax, eax
		je short L71ea8
		mov eax, 1h
		jmp short L71eaa
L71ea8:
		xor eax, eax
L71eaa:
		test eax, eax
		je short L71edc
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2e7c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71edc:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_quick_load
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L71f37
		cmp dword ptr [L11f920], 1h
		je short L71f0a
		cmp dword ptr [L11f928], 0h
		je short L71f37
L71f0a:
		call L8cb01
		test eax, eax
		jne short L71f37
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L71f37:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1967h
L71db0:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71df7
		cmp edx, 1h
		je short L71dde
		cmp dword ptr [L11f928], 0h
		je short L71df7
L71dde:
		call L8cb01
		test eax, eax
		jne short L71df7
		call L79a60
		test eax, eax
		je short L71df7
		mov eax, 1h
		jmp short L71df9
L71df7:
		xor eax, eax
L71df9:
		test eax, eax
		je short L71e2b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2e94
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71e2b:
		mov edi, dword ptr [esp+94h]
		push edi
		call L952e0
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	18a7h
_AIL_quick_unload:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71d37
		cmp edx, 1h
		je short L71d1e
		cmp dword ptr [L11f928], 0h
		je short L71d37
L71d1e:
		call L8cb01
		test eax, eax
		jne short L71d37
		call L79a60
		test eax, eax
		je short L71d37
		mov eax, 1h
		jmp short L71d39
L71d37:
		xor eax, eax
L71d39:
		test eax, eax
		je short L71d79
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2eb0
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71d79:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_quick_unload
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	1797h
_AIL_quick_play:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71c28
		cmp edx, 1h
		je short L71c0f
		cmp dword ptr [L11f928], 0h
		je short L71c28
L71c0f:
		call L8cb01
		test eax, eax
		jne short L71c28
		call L79a60
		test eax, eax
		je short L71c28
		mov eax, 1h
		jmp short L71c2a
L71c28:
		xor eax, eax
L71c2a:
		test eax, eax
		je short L71c6a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2ed0
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71c6a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_quick_play
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L71ccc
		cmp dword ptr [L11f920], 1h
		je short L71c9f
		cmp dword ptr [L11f928], 0h
		je short L71ccc
L71c9f:
		call L8cb01
		test eax, eax
		jne short L71ccc
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L71ccc:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	16e7h
_AIL_quick_halt:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71b77
		cmp edx, 1h
		je short L71b5e
		cmp dword ptr [L11f928], 0h
		je short L71b77
L71b5e:
		call L8cb01
		test eax, eax
		jne short L71b77
		call L79a60
		test eax, eax
		je short L71b77
		mov eax, 1h
		jmp short L71b79
L71b77:
		xor eax, eax
L71b79:
		test eax, eax
		je short L71bab
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2eec
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71bab:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_quick_halt
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	15e7h
_AIL_quick_status:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71a78
		cmp edx, 1h
		je short L71a5f
		cmp dword ptr [L11f928], 0h
		je short L71a78
L71a5f:
		call L8cb01
		test eax, eax
		jne short L71a78
		call L79a60
		test eax, eax
		je short L71a78
		mov eax, 1h
		jmp short L71a7a
L71a78:
		xor eax, eax
L71a7a:
		test eax, eax
		je short L71aac
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2f04
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71aac:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_quick_status
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L71b07
		cmp dword ptr [L11f920], 1h
		je short L71ada
		cmp dword ptr [L11f928], 0h
		je short L71b07
L71ada:
		call L8cb01
		test eax, eax
		jne short L71b07
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L71b07:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	14c7h
_AIL_quick_load_and_play:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71957
		cmp edx, 1h
		je short L7193e
		cmp dword ptr [L11f928], 0h
		je short L71957
L7193e:
		call L8cb01
		test eax, eax
		jne short L71957
		call L79a60
		test eax, eax
		je short L71957
		mov eax, 1h
		jmp short L71959
L71957:
		xor eax, eax
L71959:
		test eax, eax
		je short L719a7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2f20
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L719a7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_quick_load_and_play
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L71a12
		cmp dword ptr [L11f920], 1h
		je short L719e5
		cmp dword ptr [L11f928], 0h
		je short L71a12
L719e5:
		call L8cb01
		test eax, eax
		jne short L71a12
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L71a12:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	1407h
_AIL_quick_set_speed:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71897
		cmp edx, 1h
		je short L7187e
		cmp dword ptr [L11f928], 0h
		je short L71897
L7187e:
		call L8cb01
		test eax, eax
		jne short L71897
		call L79a60
		test eax, eax
		je short L71897
		mov eax, 1h
		jmp short L71899
L71897:
		xor eax, eax
L71899:
		test eax, eax
		je short L718d9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2f44
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L718d9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_quick_set_speed
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	1337h
_AIL_quick_set_volume:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L717c7
		cmp edx, 1h
		je short L717ae
		cmp dword ptr [L11f928], 0h
		je short L717c7
L717ae:
		call L8cb01
		test eax, eax
		jne short L717c7
		call L79a60
		test eax, eax
		je short L717c7
		mov eax, 1h
		jmp short L717c9
L717c7:
		xor eax, eax
L717c9:
		test eax, eax
		je short L71817
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2f64
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71817:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_quick_set_volume
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	1237h
_AIL_quick_copy:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L716c8
		cmp edx, 1h
		je short L716af
		cmp dword ptr [L11f928], 0h
		je short L716c8
L716af:
		call L8cb01
		test eax, eax
		jne short L716c8
		call L79a60
		test eax, eax
		je short L716c8
		mov eax, 1h
		jmp short L716ca
L716c8:
		xor eax, eax
L716ca:
		test eax, eax
		je short L716fc
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2f88
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L716fc:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_quick_copy
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L71757
		cmp dword ptr [L11f920], 1h
		je short L7172a
		cmp dword ptr [L11f928], 0h
		je short L71757
L7172a:
		call L8cb01
		test eax, eax
		jne short L71757
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L71757:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	1117h
_AIL_open_stream:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L715a7
		cmp edx, 1h
		je short L7158e
		cmp dword ptr [L11f928], 0h
		je short L715a7
L7158e:
		call L8cb01
		test eax, eax
		jne short L715a7
		call L79a60
		test eax, eax
		je short L715a7
		mov eax, 1h
		jmp short L715a9
L715a7:
		xor eax, eax
L715a9:
		test eax, eax
		je short L715f7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2fa0
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L715f7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_open_stream
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L71662
		cmp dword ptr [L11f920], 1h
		je short L71635
		cmp dword ptr [L11f928], 0h
		je short L71662
L71635:
		call L8cb01
		test eax, eax
		jne short L71662
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L71662:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	1067h
_AIL_close_stream:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L714f7
		cmp edx, 1h
		je short L714de
		cmp dword ptr [L11f928], 0h
		je short L714f7
L714de:
		call L8cb01
		test eax, eax
		jne short L714f7
		call L79a60
		test eax, eax
		je short L714f7
		mov eax, 1h
		jmp short L714f9
L714f7:
		xor eax, eax
L714f9:
		test eax, eax
		je short L7152b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2fc0
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7152b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_close_stream
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	0f57h
_AIL_service_stream:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L713e8
		cmp edx, 1h
		je short L713cf
		cmp dword ptr [L11f928], 0h
		je short L713e8
L713cf:
		call L8cb01
		test eax, eax
		jne short L713e8
		call L79a60
		test eax, eax
		je short L713e8
		mov eax, 1h
		jmp short L713ea
L713e8:
		xor eax, eax
L713ea:
		test eax, eax
		je short L7142a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2fdc
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7142a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_service_stream
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7148c
		cmp dword ptr [L11f920], 1h
		je short L7145f
		cmp dword ptr [L11f928], 0h
		je short L7148c
L7145f:
		call L8cb01
		test eax, eax
		jne short L7148c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L7148c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	0ea7h
_AIL_start_stream:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71337
		cmp edx, 1h
		je short L7131e
		cmp dword ptr [L11f928], 0h
		je short L71337
L7131e:
		call L8cb01
		test eax, eax
		jne short L71337
		call L79a60
		test eax, eax
		je short L71337
		mov eax, 1h
		jmp short L71339
L71337:
		xor eax, eax
L71339:
		test eax, eax
		je short L7136b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2ffc
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7136b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_start_stream
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	0de7h
_AIL_pause_stream:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L71277
		cmp edx, 1h
		je short L7125e
		cmp dword ptr [L11f928], 0h
		je short L71277
L7125e:
		call L8cb01
		test eax, eax
		jne short L71277
		call L79a60
		test eax, eax
		je short L71277
		mov eax, 1h
		jmp short L71279
L71277:
		xor eax, eax
L71279:
		test eax, eax
		je short L712b9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc3018
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L712b9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_pause_stream
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	0d27h
_AIL_set_stream_volume:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L711b7
		cmp edx, 1h
		je short L7119e
		cmp dword ptr [L11f928], 0h
		je short L711b7
L7119e:
		call L8cb01
		test eax, eax
		jne short L711b7
		call L79a60
		test eax, eax
		je short L711b7
		mov eax, 1h
		jmp short L711b9
L711b7:
		xor eax, eax
L711b9:
		test eax, eax
		je short L711f9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc3034
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L711f9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_stream_volume
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	0c67h
_AIL_set_stream_pan:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L710f7
		cmp edx, 1h
		je short L710de
		cmp dword ptr [L11f928], 0h
		je short L710f7
L710de:
		call L8cb01
		test eax, eax
		jne short L710f7
		call L79a60
		test eax, eax
		je short L710f7
		mov eax, 1h
		jmp short L710f9
L710f7:
		xor eax, eax
L710f9:
		test eax, eax
		je short L71139
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc3058
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L71139:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_stream_pan
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	0b67h
_AIL_stream_volume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L70ff8
		cmp edx, 1h
		je short L70fdf
		cmp dword ptr [L11f928], 0h
		je short L70ff8
L70fdf:
		call L8cb01
		test eax, eax
		jne short L70ff8
		call L79a60
		test eax, eax
		je short L70ff8
		mov eax, 1h
		jmp short L70ffa
L70ff8:
		xor eax, eax
L70ffa:
		test eax, eax
		je short L7102c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc3078
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7102c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_stream_volume
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L71087
		cmp dword ptr [L11f920], 1h
		je short L7105a
		cmp dword ptr [L11f928], 0h
		je short L71087
L7105a:
		call L8cb01
		test eax, eax
		jne short L71087
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L71087:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	0a67h
_AIL_stream_pan:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L70ef8
		cmp edx, 1h
		je short L70edf
		cmp dword ptr [L11f928], 0h
		je short L70ef8
L70edf:
		call L8cb01
		test eax, eax
		jne short L70ef8
		call L79a60
		test eax, eax
		je short L70ef8
		mov eax, 1h
		jmp short L70efa
L70ef8:
		xor eax, eax
L70efa:
		test eax, eax
		je short L70f2c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc3094
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70f2c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_stream_pan
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L70f87
		cmp dword ptr [L11f920], 1h
		je short L70f5a
		cmp dword ptr [L11f928], 0h
		je short L70f87
L70f5a:
		call L8cb01
		test eax, eax
		jne short L70f87
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L70f87:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9a7h
_AIL_set_stream_playback_rate:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L70e37
		cmp edx, 1h
		je short L70e1e
		cmp dword ptr [L11f928], 0h
		je short L70e37
L70e1e:
		call L8cb01
		test eax, eax
		jne short L70e37
		call L79a60
		test eax, eax
		je short L70e37
		mov eax, 1h
		jmp short L70e39
L70e37:
		xor eax, eax
L70e39:
		test eax, eax
		je short L70e79
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc30ac
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70e79:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_stream_playback_rate
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8a7h
_AIL_stream_playback_rate:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L70d38
		cmp edx, 1h
		je short L70d1f
		cmp dword ptr [L11f928], 0h
		je short L70d38
L70d1f:
		call L8cb01
		test eax, eax
		jne short L70d38
		call L79a60
		test eax, eax
		je short L70d38
		mov eax, 1h
		jmp short L70d3a
L70d38:
		xor eax, eax
L70d3a:
		test eax, eax
		je short L70d6c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc30d4
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70d6c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_stream_playback_rate
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L70dc7
		cmp dword ptr [L11f920], 1h
		je short L70d9a
		cmp dword ptr [L11f928], 0h
		je short L70dc7
L70d9a:
		call L8cb01
		test eax, eax
		jne short L70dc7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L70dc7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7a7h
_AIL_stream_loop_count:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L70c38
		cmp edx, 1h
		je short L70c1f
		cmp dword ptr [L11f928], 0h
		je short L70c38
L70c1f:
		call L8cb01
		test eax, eax
		jne short L70c38
		call L79a60
		test eax, eax
		je short L70c38
		mov eax, 1h
		jmp short L70c3a
L70c38:
		xor eax, eax
L70c3a:
		test eax, eax
		je short L70c6c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc30f8
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70c6c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_stream_loop_count
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L70cc7
		cmp dword ptr [L11f920], 1h
		je short L70c9a
		cmp dword ptr [L11f928], 0h
		je short L70cc7
L70c9a:
		call L8cb01
		test eax, eax
		jne short L70cc7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L70cc7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6e7h
_AIL_set_stream_loop_count:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L70b77
		cmp edx, 1h
		je short L70b5e
		cmp dword ptr [L11f928], 0h
		je short L70b77
L70b5e:
		call L8cb01
		test eax, eax
		jne short L70b77
		call L79a60
		test eax, eax
		je short L70b77
		mov eax, 1h
		jmp short L70b79
L70b77:
		xor eax, eax
L70b79:
		test eax, eax
		je short L70bb9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc3118
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70bb9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_stream_loop_count
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	5e7h
_AIL_stream_status:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L70a78
		cmp edx, 1h
		je short L70a5f
		cmp dword ptr [L11f928], 0h
		je short L70a78
L70a5f:
		call L8cb01
		test eax, eax
		jne short L70a78
		call L79a60
		test eax, eax
		je short L70a78
		mov eax, 1h
		jmp short L70a7a
L70a78:
		xor eax, eax
L70a7a:
		test eax, eax
		je short L70aac
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc3140
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70aac:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_stream_status
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L70b07
		cmp dword ptr [L11f920], 1h
		je short L70ada
		cmp dword ptr [L11f928], 0h
		je short L70b07
L70ada:
		call L8cb01
		test eax, eax
		jne short L70b07
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L70b07:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	527h
_AIL_set_stream_position:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L709b7
		cmp edx, 1h
		je short L7099e
		cmp dword ptr [L11f928], 0h
		je short L709b7
L7099e:
		call L8cb01
		test eax, eax
		jne short L709b7
		call L79a60
		test eax, eax
		je short L709b7
		mov eax, 1h
		jmp short L709b9
L709b7:
		xor eax, eax
L709b9:
		test eax, eax
		je short L709f9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc315c
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L709f9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_stream_position
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	427h
_AIL_stream_position:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L708b8
		cmp edx, 1h
		je short L7089f
		cmp dword ptr [L11f928], 0h
		je short L708b8
L7089f:
		call L8cb01
		test eax, eax
		jne short L708b8
		call L79a60
		test eax, eax
		je short L708b8
		mov eax, 1h
		jmp short L708ba
L708b8:
		xor eax, eax
L708ba:
		test eax, eax
		je short L708ec
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc3180
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L708ec:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_stream_position
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L70947
		cmp dword ptr [L11f920], 1h
		je short L7091a
		cmp dword ptr [L11f928], 0h
		je short L70947
L7091a:
		call L8cb01
		test eax, eax
		jne short L70947
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L70947:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	327h
_AIL_stream_info:
		push ebx
		push edi
		push ebp
		sub esp, 94h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L707b7
		cmp edx, 1h
		je short L7079e
		cmp dword ptr [L11f928], 0h
		je short L707b7
L7079e:
		call L8cb01
		test eax, eax
		jne short L707b7
		call L79a60
		test eax, eax
		je short L707b7
		mov eax, 1h
		jmp short L707b9
L707b7:
		xor eax, eax
L707b9:
		test eax, eax
		je short L70823
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a8h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0ach]
		mov dword ptr [esp+88h], eax
		mov eax, dword ptr [esp+0b0h]
		mov dword ptr [esp+8ch], eax
		mov eax, dword ptr [esp+0b4h]
		mov dword ptr [esp+90h], eax
		mov eax, esp
		push eax
		push offset Lc319c
		push 5h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70823:
		mov edi, dword ptr [esp+0b4h]
		push edi
		mov ebp, dword ptr [esp+0b4h]
		push ebp
		mov eax, dword ptr [esp+0b4h]
		push eax
		mov edx, dword ptr [esp+0b4h]
		push edx
		mov ebx, dword ptr [esp+0b4h]
		push ebx
		call _AIL_API_stream_info
		mov ecx, dword ptr [L11f920]
		dec ecx
		add esp, 14h
		mov dword ptr [L11f920], ecx
		add esp, 94h
		pop ebp
		pop edi
		pop ebx
		ret
		org	217h
_AIL_register_stream_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L706a8
		cmp edx, 1h
		je short L7068f
		cmp dword ptr [L11f928], 0h
		je short L706a8
L7068f:
		call L8cb01
		test eax, eax
		jne short L706a8
		call L79a60
		test eax, eax
		je short L706a8
		mov eax, 1h
		jmp short L706aa
L706a8:
		xor eax, eax
L706aa:
		test eax, eax
		je short L706ea
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc31c8
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L706ea:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_stream_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7074c
		cmp dword ptr [L11f920], 1h
		je short L7071f
		cmp dword ptr [L11f928], 0h
		je short L7074c
L7071f:
		call L8cb01
		test eax, eax
		jne short L7074c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L7074c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	147h
_AIL_set_stream_user_data:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L705d7
		cmp edx, 1h
		je short L705be
		cmp dword ptr [L11f928], 0h
		je short L705d7
L705be:
		call L8cb01
		test eax, eax
		jne short L705d7
		call L79a60
		test eax, eax
		je short L705d7
		mov eax, 1h
		jmp short L705d9
L705d7:
		xor eax, eax
L705d9:
		test eax, eax
		je short L70627
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc31f4
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L70627:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_stream_user_data
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	37h
_AIL_stream_user_data:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L704c8
		cmp edx, 1h
		je short L704af
		cmp dword ptr [L11f928], 0h
		je short L704c8
L704af:
		call L8cb01
		test eax, eax
		jne short L704c8
		call L79a60
		test eax, eax
		je short L704c8
		mov eax, 1h
		jmp short L704ca
L704c8:
		xor eax, eax
L704ca:
		test eax, eax
		je short L7050a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc321c
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7050a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_stream_user_data
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7056c
		cmp dword ptr [L11f920], 1h
		je short L7053f
		cmp dword ptr [L11f928], 0h
		je short L7056c
L7053f:
		call L8cb01
		test eax, eax
		jne short L7056c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L7056c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7h
L70450:
		cmp dword ptr [Lcf9b4], 0h
		je short L70473
		push offset L70450
		push offset L79e60
		xor ebx, ebx
		call _AIL_vmm_unlock_range
		add esp, 8h
		mov dword ptr [Lcf9b4], ebx
L70473:
		ret
		org	6ac7h
_AIL_sample_pan:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76f58
		cmp edx, 1h
		je short L76f3f
		cmp dword ptr [L11f928], 0h
		je short L76f58
L76f3f:
		call L8cb01
		test eax, eax
		jne short L76f58
		call L79a60
		test eax, eax
		je short L76f58
		mov eax, 1h
		jmp short L76f5a
L76f58:
		xor eax, eax
L76f5a:
		test eax, eax
		je short L76f8c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2264
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76f8c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sample_pan
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L76fe7
		cmp dword ptr [L11f920], 1h
		je short L76fba
		cmp dword ptr [L11f928], 0h
		je short L76fe7
L76fba:
		call L8cb01
		test eax, eax
		jne short L76fe7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L76fe7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	69c7h
_AIL_sample_loop_count:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76e58
		cmp edx, 1h
		je short L76e3f
		cmp dword ptr [L11f928], 0h
		je short L76e58
L76e3f:
		call L8cb01
		test eax, eax
		jne short L76e58
		call L79a60
		test eax, eax
		je short L76e58
		mov eax, 1h
		jmp short L76e5a
L76e58:
		xor eax, eax
L76e5a:
		test eax, eax
		je short L76e8c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc227c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76e8c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sample_loop_count
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L76ee7
		cmp dword ptr [L11f920], 1h
		je short L76eba
		cmp dword ptr [L11f928], 0h
		je short L76ee7
L76eba:
		call L8cb01
		test eax, eax
		jne short L76ee7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L76ee7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6907h
_AIL_set_digital_master_volume:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76d97
		cmp edx, 1h
		je short L76d7e
		cmp dword ptr [L11f928], 0h
		je short L76d97
L76d7e:
		call L8cb01
		test eax, eax
		jne short L76d97
		call L79a60
		test eax, eax
		je short L76d97
		mov eax, 1h
		jmp short L76d99
L76d97:
		xor eax, eax
L76d99:
		test eax, eax
		je short L76dd9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc229c
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76dd9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_digital_master_volume
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	6807h
_AIL_digital_master_volume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76c98
		cmp edx, 1h
		je short L76c7f
		cmp dword ptr [L11f928], 0h
		je short L76c98
L76c7f:
		call L8cb01
		test eax, eax
		jne short L76c98
		call L79a60
		test eax, eax
		je short L76c98
		mov eax, 1h
		jmp short L76c9a
L76c98:
		xor eax, eax
L76c9a:
		test eax, eax
		je short L76ccc
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc22c8
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76ccc:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_digital_master_volume
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L76d27
		cmp dword ptr [L11f920], 1h
		je short L76cfa
		cmp dword ptr [L11f928], 0h
		je short L76d27
L76cfa:
		call L8cb01
		test eax, eax
		jne short L76d27
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L76d27:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	66a7h
_AIL_digital_configuration:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 11ch
		mov edi, dword ptr [esp+134h]
		mov esi, dword ptr [esp+138h]
		mov ebp, dword ptr [esp+13ch]
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76b4d
		cmp edx, 1h
		je short L76b34
		cmp dword ptr [L11f928], 0h
		je short L76b4d
L76b34:
		call L8cb01
		test eax, eax
		jne short L76b4d
		call L79a60
		test eax, eax
		je short L76b4d
		mov eax, 1h
		jmp short L76b4f
L76b4d:
		xor eax, eax
L76b4f:
		test eax, eax
		je short L76ba0
		mov eax, dword ptr [esp+130h]
		mov dword ptr [esp+100h], eax
		lea eax, dword ptr [esp+80h]
		push eax
		push offset Lc22ec
		push 4h
		lea eax, dword ptr [esp+10ch]
		mov dword ptr [esp+110h], edi
		push eax
		mov dword ptr [esp+118h], esi
		mov dword ptr [esp+11ch], ebp
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+80h]
		push eax
		call L79e30
L76ba0:
		push ebp
		push esi
		push edi
		mov edx, dword ptr [esp+13ch]
		push edx
		call _AIL_API_digital_configuration
		mov ebx, dword ptr [L11f924]
		add esp, 10h
		test ebx, ebx
		je near ptr L76c37
		cmp dword ptr [L11f920], 1h
		je short L76bd3
		cmp dword ptr [L11f928], 0h
		je short L76c37
L76bd3:
		call L8cb01
		test eax, eax
		jne short L76c37
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		mov edi, dword ptr [edi]
		xor edx, edx
		mov eax, dword ptr [esi]
		mov dl, byte ptr [ebp+0h]
		mov dword ptr [esp+114h], eax
		mov eax, esp
		push eax
		push offset Lc2324
		push 3h
		lea eax, dword ptr [esp+11ch]
		push eax
		mov dword ptr [esp+120h], edi
		mov dword ptr [esp+128h], edx
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76c37:
		dec dword ptr [L11f920]
		add esp, 11ch
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6587h
_AIL_install_DIG_driver_image:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76a17
		cmp edx, 1h
		je short L769fe
		cmp dword ptr [L11f928], 0h
		je short L76a17
L769fe:
		call L8cb01
		test eax, eax
		jne short L76a17
		call L79a60
		test eax, eax
		je short L76a17
		mov eax, 1h
		jmp short L76a19
L76a17:
		xor eax, eax
L76a19:
		test eax, eax
		je short L76a67
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc233c
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76a67:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_install_DIG_driver_image
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L76ad2
		cmp dword ptr [L11f920], 1h
		je short L76aa5
		cmp dword ptr [L11f928], 0h
		je short L76ad2
L76aa5:
		call L8cb01
		test eax, eax
		jne short L76ad2
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L76ad2:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	6467h
_AIL_minimum_sample_buffer_size:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L768f7
		cmp edx, 1h
		je short L768de
		cmp dword ptr [L11f928], 0h
		je short L768f7
L768de:
		call L8cb01
		test eax, eax
		jne short L768f7
		call L79a60
		test eax, eax
		je short L768f7
		mov eax, 1h
		jmp short L768f9
L768f7:
		xor eax, eax
L768f9:
		test eax, eax
		je short L76947
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc236c
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76947:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call L8d4e0
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L769b2
		cmp dword ptr [L11f920], 1h
		je short L76985
		cmp dword ptr [L11f928], 0h
		je short L769b2
L76985:
		call L8cb01
		test eax, eax
		jne short L769b2
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L769b2:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	6367h
_AIL_sample_buffer_ready:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L767f8
		cmp edx, 1h
		je short L767df
		cmp dword ptr [L11f928], 0h
		je short L767f8
L767df:
		call L8cb01
		test eax, eax
		jne short L767f8
		call L79a60
		test eax, eax
		je short L767f8
		mov eax, 1h
		jmp short L767fa
L767f8:
		xor eax, eax
L767fa:
		test eax, eax
		je short L7682c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc239c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7682c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sample_buffer_ready
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L76887
		cmp dword ptr [L11f920], 1h
		je short L7685a
		cmp dword ptr [L11f928], 0h
		je short L76887
L7685a:
		call L8cb01
		test eax, eax
		jne short L76887
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L76887:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6277h
_AIL_load_sample_buffer:
		push ebx
		push edi
		push ebp
		sub esp, 90h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76707
		cmp edx, 1h
		je short L766ee
		cmp dword ptr [L11f928], 0h
		je short L76707
L766ee:
		call L8cb01
		test eax, eax
		jne short L76707
		call L79a60
		test eax, eax
		je short L76707
		mov eax, 1h
		jmp short L76709
L76707:
		xor eax, eax
L76709:
		test eax, eax
		je short L76765
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a8h]
		mov dword ptr [esp+88h], eax
		mov eax, dword ptr [esp+0ach]
		mov dword ptr [esp+8ch], eax
		mov eax, esp
		push eax
		push offset Lc23bc
		push 4h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76765:
		mov edi, dword ptr [esp+0ach]
		push edi
		mov ebp, dword ptr [esp+0ach]
		push ebp
		mov eax, dword ptr [esp+0ach]
		push eax
		mov edx, dword ptr [esp+0ach]
		push edx
		call _AIL_API_load_sample_buffer
		mov ebx, dword ptr [L11f920]
		dec ebx
		add esp, 10h
		mov dword ptr [L11f920], ebx
		add esp, 90h
		pop ebp
		pop edi
		pop ebx
		ret
		org	6137h
_AIL_sample_buffer_info:
		push ebx
		push edi
		push ebp
		sub esp, 94h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L765c7
		cmp edx, 1h
		je short L765ae
		cmp dword ptr [L11f928], 0h
		je short L765c7
L765ae:
		call L8cb01
		test eax, eax
		jne short L765c7
		call L79a60
		test eax, eax
		je short L765c7
		mov eax, 1h
		jmp short L765c9
L765c7:
		xor eax, eax
L765c9:
		test eax, eax
		je short L76633
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a8h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0ach]
		mov dword ptr [esp+88h], eax
		mov eax, dword ptr [esp+0b0h]
		mov dword ptr [esp+8ch], eax
		mov eax, dword ptr [esp+0b4h]
		mov dword ptr [esp+90h], eax
		mov eax, esp
		push eax
		push offset Lc23e8
		push 5h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76633:
		mov edi, dword ptr [esp+0b4h]
		push edi
		mov ebp, dword ptr [esp+0b4h]
		push ebp
		mov eax, dword ptr [esp+0b4h]
		push eax
		mov edx, dword ptr [esp+0b4h]
		push edx
		mov ebx, dword ptr [esp+0b4h]
		push ebx
		call _AIL_API_sample_buffer_info
		mov ecx, dword ptr [L11f924]
		add esp, 14h
		mov ebx, eax
		test ecx, ecx
		je short L766ae
		cmp dword ptr [L11f920], 1h
		je short L76681
		cmp dword ptr [L11f928], 0h
		je short L766ae
L76681:
		call L8cb01
		test eax, eax
		jne short L766ae
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ebp, dword ptr [L11f930]
		push ebp
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L766ae:
		dec dword ptr [L11f920]
		mov eax, ebx
		add esp, 94h
		pop ebp
		pop edi
		pop ebx
		ret
		org	6077h
_AIL_set_sample_position:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76507
		cmp edx, 1h
		je short L764ee
		cmp dword ptr [L11f928], 0h
		je short L76507
L764ee:
		call L8cb01
		test eax, eax
		jne short L76507
		call L79a60
		test eax, eax
		je short L76507
		mov eax, 1h
		jmp short L76509
L76507:
		xor eax, eax
L76509:
		test eax, eax
		je short L76549
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc241c
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L76549:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_sample_position
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	5f77h
_AIL_sample_position:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L76408
		cmp edx, 1h
		je short L763ef
		cmp dword ptr [L11f928], 0h
		je short L76408
L763ef:
		call L8cb01
		test eax, eax
		jne short L76408
		call L79a60
		test eax, eax
		je short L76408
		mov eax, 1h
		jmp short L7640a
L76408:
		xor eax, eax
L7640a:
		test eax, eax
		je short L7643c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2440
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7643c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sample_position
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L76497
		cmp dword ptr [L11f920], 1h
		je short L7646a
		cmp dword ptr [L11f928], 0h
		je short L76497
L7646a:
		call L8cb01
		test eax, eax
		jne short L76497
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L76497:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5e67h
_AIL_register_SOB_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L762f8
		cmp edx, 1h
		je short L762df
		cmp dword ptr [L11f928], 0h
		je short L762f8
L762df:
		call L8cb01
		test eax, eax
		jne short L762f8
		call L79a60
		test eax, eax
		je short L762f8
		mov eax, 1h
		jmp short L762fa
L762f8:
		xor eax, eax
L762fa:
		test eax, eax
		je short L7633a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc245c
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7633a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_SOB_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7639c
		cmp dword ptr [L11f920], 1h
		je short L7636f
		cmp dword ptr [L11f928], 0h
		je short L7639c
L7636f:
		call L8cb01
		test eax, eax
		jne short L7639c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L7639c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5d57h
_AIL_register_EOB_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L761e8
		cmp edx, 1h
		je short L761cf
		cmp dword ptr [L11f928], 0h
		je short L761e8
L761cf:
		call L8cb01
		test eax, eax
		jne short L761e8
		call L79a60
		test eax, eax
		je short L761e8
		mov eax, 1h
		jmp short L761ea
L761e8:
		xor eax, eax
L761ea:
		test eax, eax
		je short L7622a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2484
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7622a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_EOB_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7628c
		cmp dword ptr [L11f920], 1h
		je short L7625f
		cmp dword ptr [L11f928], 0h
		je short L7628c
L7625f:
		call L8cb01
		test eax, eax
		jne short L7628c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L7628c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5c47h
_AIL_register_EOS_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L760d8
		cmp edx, 1h
		je short L760bf
		cmp dword ptr [L11f928], 0h
		je short L760d8
L760bf:
		call L8cb01
		test eax, eax
		jne short L760d8
		call L79a60
		test eax, eax
		je short L760d8
		mov eax, 1h
		jmp short L760da
L760d8:
		xor eax, eax
L760da:
		test eax, eax
		je short L7611a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc24ac
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7611a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_EOS_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7617c
		cmp dword ptr [L11f920], 1h
		je short L7614f
		cmp dword ptr [L11f928], 0h
		je short L7617c
L7614f:
		call L8cb01
		test eax, eax
		jne short L7617c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L7617c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5b37h
_AIL_register_EOF_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75fc8
		cmp edx, 1h
		je short L75faf
		cmp dword ptr [L11f928], 0h
		je short L75fc8
L75faf:
		call L8cb01
		test eax, eax
		jne short L75fc8
		call L79a60
		test eax, eax
		je short L75fc8
		mov eax, 1h
		jmp short L75fca
L75fc8:
		xor eax, eax
L75fca:
		test eax, eax
		je short L7600a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc24d4
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7600a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_EOF_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7606c
		cmp dword ptr [L11f920], 1h
		je short L7603f
		cmp dword ptr [L11f928], 0h
		je short L7606c
L7603f:
		call L8cb01
		test eax, eax
		jne short L7606c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L7606c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5a67h
_AIL_set_sample_user_data:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75ef7
		cmp edx, 1h
		je short L75ede
		cmp dword ptr [L11f928], 0h
		je short L75ef7
L75ede:
		call L8cb01
		test eax, eax
		jne short L75ef7
		call L79a60
		test eax, eax
		je short L75ef7
		mov eax, 1h
		jmp short L75ef9
L75ef7:
		xor eax, eax
L75ef9:
		test eax, eax
		je short L75f47
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc24fc
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75f47:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sample_user_data
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	5957h
_AIL_sample_user_data:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75de8
		cmp edx, 1h
		je short L75dcf
		cmp dword ptr [L11f928], 0h
		je short L75de8
L75dcf:
		call L8cb01
		test eax, eax
		jne short L75de8
		call L79a60
		test eax, eax
		je short L75de8
		mov eax, 1h
		jmp short L75dea
L75de8:
		xor eax, eax
L75dea:
		test eax, eax
		je short L75e2a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2524
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75e2a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_sample_user_data
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L75e8c
		cmp dword ptr [L11f920], 1h
		je short L75e5f
		cmp dword ptr [L11f928], 0h
		je short L75e8c
L75e5f:
		call L8cb01
		test eax, eax
		jne short L75e8c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L75e8c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5857h
_AIL_active_sample_count:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75ce8
		cmp edx, 1h
		je short L75ccf
		cmp dword ptr [L11f928], 0h
		je short L75ce8
L75ccf:
		call L8cb01
		test eax, eax
		jne short L75ce8
		call L79a60
		test eax, eax
		je short L75ce8
		mov eax, 1h
		jmp short L75cea
L75ce8:
		xor eax, eax
L75cea:
		test eax, eax
		je short L75d1c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2544
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75d1c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_active_sample_count
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L75d77
		cmp dword ptr [L11f920], 1h
		je short L75d4a
		cmp dword ptr [L11f928], 0h
		je short L75d77
L75d4a:
		call L8cb01
		test eax, eax
		jne short L75d77
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L75d77:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5757h
_AIL_install_MDI_INI:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75be8
		cmp edx, 1h
		je short L75bcf
		cmp dword ptr [L11f928], 0h
		je short L75be8
L75bcf:
		call L8cb01
		test eax, eax
		jne short L75be8
		call L79a60
		test eax, eax
		je short L75be8
		mov eax, 1h
		jmp short L75bea
L75be8:
		xor eax, eax
L75bea:
		test eax, eax
		je short L75c1c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2564
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75c1c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_install_MDI_INI
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L75c77
		cmp dword ptr [L11f920], 1h
		je short L75c4a
		cmp dword ptr [L11f928], 0h
		je short L75c77
L75c4a:
		call L8cb01
		test eax, eax
		jne short L75c77
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L75c77:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5647h
_AIL_install_MDI_driver_file:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75ad8
		cmp edx, 1h
		je short L75abf
		cmp dword ptr [L11f928], 0h
		je short L75ad8
L75abf:
		call L8cb01
		test eax, eax
		jne short L75ad8
		call L79a60
		test eax, eax
		je short L75ad8
		mov eax, 1h
		jmp short L75ada
L75ad8:
		xor eax, eax
L75ada:
		test eax, eax
		je short L75b1a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2580
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75b1a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_install_MDI_driver_file
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L75b7c
		cmp dword ptr [L11f920], 1h
		je short L75b4f
		cmp dword ptr [L11f928], 0h
		je short L75b7c
L75b4f:
		call L8cb01
		test eax, eax
		jne short L75b7c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L75b7c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	5597h
_AIL_uninstall_MDI_driver:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75a27
		cmp edx, 1h
		je short L75a0e
		cmp dword ptr [L11f928], 0h
		je short L75a27
L75a0e:
		call L8cb01
		test eax, eax
		jne short L75a27
		call L79a60
		test eax, eax
		je short L75a27
		mov eax, 1h
		jmp short L75a29
L75a27:
		xor eax, eax
L75a29:
		test eax, eax
		je short L75a5b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc25a8
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75a5b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_uninstall_MDI_driver
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	5497h
_AIL_allocate_sequence_handle:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75928
		cmp edx, 1h
		je short L7590f
		cmp dword ptr [L11f928], 0h
		je short L75928
L7590f:
		call L8cb01
		test eax, eax
		jne short L75928
		call L79a60
		test eax, eax
		je short L75928
		mov eax, 1h
		jmp short L7592a
L75928:
		xor eax, eax
L7592a:
		test eax, eax
		je short L7595c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc25cc
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7595c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_allocate_sequence_handle
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L759b7
		cmp dword ptr [L11f920], 1h
		je short L7598a
		cmp dword ptr [L11f928], 0h
		je short L759b7
L7598a:
		call L8cb01
		test eax, eax
		jne short L759b7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L759b7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	53e7h
_AIL_release_sequence_handle:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75877
		cmp edx, 1h
		je short L7585e
		cmp dword ptr [L11f928], 0h
		je short L75877
L7585e:
		call L8cb01
		test eax, eax
		jne short L75877
		call L79a60
		test eax, eax
		je short L75877
		mov eax, 1h
		jmp short L75879
L75877:
		xor eax, eax
L75879:
		test eax, eax
		je short L758ab
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc25f4
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L758ab:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_release_sequence_handle
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	52c7h
_AIL_init_sequence:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75757
		cmp edx, 1h
		je short L7573e
		cmp dword ptr [L11f928], 0h
		je short L75757
L7573e:
		call L8cb01
		test eax, eax
		jne short L75757
		call L79a60
		test eax, eax
		je short L75757
		mov eax, 1h
		jmp short L75759
L75757:
		xor eax, eax
L75759:
		test eax, eax
		je short L757a7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2618
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L757a7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_init_sequence
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L75812
		cmp dword ptr [L11f920], 1h
		je short L757e5
		cmp dword ptr [L11f928], 0h
		je short L75812
L757e5:
		call L8cb01
		test eax, eax
		jne short L75812
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L75812:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	5217h
_AIL_start_sequence:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L756a7
		cmp edx, 1h
		je short L7568e
		cmp dword ptr [L11f928], 0h
		je short L756a7
L7568e:
		call L8cb01
		test eax, eax
		jne short L756a7
		call L79a60
		test eax, eax
		je short L756a7
		mov eax, 1h
		jmp short L756a9
L756a7:
		xor eax, eax
L756a9:
		test eax, eax
		je short L756db
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc263c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L756db:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_start_sequence
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	5167h
_AIL_stop_sequence:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L755f7
		cmp edx, 1h
		je short L755de
		cmp dword ptr [L11f928], 0h
		je short L755f7
L755de:
		call L8cb01
		test eax, eax
		jne short L755f7
		call L79a60
		test eax, eax
		je short L755f7
		mov eax, 1h
		jmp short L755f9
L755f7:
		xor eax, eax
L755f9:
		test eax, eax
		je short L7562b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2658
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7562b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_stop_sequence
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	50b7h
_AIL_resume_sequence:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75547
		cmp edx, 1h
		je short L7552e
		cmp dword ptr [L11f928], 0h
		je short L75547
L7552e:
		call L8cb01
		test eax, eax
		jne short L75547
		call L79a60
		test eax, eax
		je short L75547
		mov eax, 1h
		jmp short L75549
L75547:
		xor eax, eax
L75549:
		test eax, eax
		je short L7557b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2674
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7557b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_resume_sequence
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	5007h
_AIL_end_sequence:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75497
		cmp edx, 1h
		je short L7547e
		cmp dword ptr [L11f928], 0h
		je short L75497
L7547e:
		call L8cb01
		test eax, eax
		jne short L75497
		call L79a60
		test eax, eax
		je short L75497
		mov eax, 1h
		jmp short L75499
L75497:
		xor eax, eax
L75499:
		test eax, eax
		je short L754cb
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2690
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L754cb:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_end_sequence
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	4f37h
_AIL_set_sequence_tempo:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L753c7
		cmp edx, 1h
		je short L753ae
		cmp dword ptr [L11f928], 0h
		je short L753c7
L753ae:
		call L8cb01
		test eax, eax
		jne short L753c7
		call L79a60
		test eax, eax
		je short L753c7
		mov eax, 1h
		jmp short L753c9
L753c7:
		xor eax, eax
L753c9:
		test eax, eax
		je short L75417
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc26ac
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75417:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sequence_tempo
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	4e67h
_AIL_set_sequence_volume:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L752f7
		cmp edx, 1h
		je short L752de
		cmp dword ptr [L11f928], 0h
		je short L752f7
L752de:
		call L8cb01
		test eax, eax
		jne short L752f7
		call L79a60
		test eax, eax
		je short L752f7
		mov eax, 1h
		jmp short L752f9
L752f7:
		xor eax, eax
L752f9:
		test eax, eax
		je short L75347
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc26d4
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75347:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sequence_volume
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	4da7h
_AIL_set_sequence_loop_count:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75237
		cmp edx, 1h
		je short L7521e
		cmp dword ptr [L11f928], 0h
		je short L75237
L7521e:
		call L8cb01
		test eax, eax
		jne short L75237
		call L79a60
		test eax, eax
		je short L75237
		mov eax, 1h
		jmp short L75239
L75237:
		xor eax, eax
L75239:
		test eax, eax
		je short L75279
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc26fc
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L75279:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_sequence_loop_count
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	4ca7h
_AIL_sequence_status:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75138
		cmp edx, 1h
		je short L7511f
		cmp dword ptr [L11f928], 0h
		je short L75138
L7511f:
		call L8cb01
		test eax, eax
		jne short L75138
		call L79a60
		test eax, eax
		je short L75138
		mov eax, 1h
		jmp short L7513a
L75138:
		xor eax, eax
L7513a:
		test eax, eax
		je short L7516c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2724
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7516c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sequence_status
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L751c7
		cmp dword ptr [L11f920], 1h
		je short L7519a
		cmp dword ptr [L11f928], 0h
		je short L751c7
L7519a:
		call L8cb01
		test eax, eax
		jne short L751c7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L751c7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	4ba7h
_AIL_sequence_tempo:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L75038
		cmp edx, 1h
		je short L7501f
		cmp dword ptr [L11f928], 0h
		je short L75038
L7501f:
		call L8cb01
		test eax, eax
		jne short L75038
		call L79a60
		test eax, eax
		je short L75038
		mov eax, 1h
		jmp short L7503a
L75038:
		xor eax, eax
L7503a:
		test eax, eax
		je short L7506c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2740
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7506c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sequence_tempo
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L750c7
		cmp dword ptr [L11f920], 1h
		je short L7509a
		cmp dword ptr [L11f928], 0h
		je short L750c7
L7509a:
		call L8cb01
		test eax, eax
		jne short L750c7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L750c7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	4aa7h
_AIL_sequence_volume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74f38
		cmp edx, 1h
		je short L74f1f
		cmp dword ptr [L11f928], 0h
		je short L74f38
L74f1f:
		call L8cb01
		test eax, eax
		jne short L74f38
		call L79a60
		test eax, eax
		je short L74f38
		mov eax, 1h
		jmp short L74f3a
L74f38:
		xor eax, eax
L74f3a:
		test eax, eax
		je short L74f6c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc275c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L74f6c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sequence_volume
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L74fc7
		cmp dword ptr [L11f920], 1h
		je short L74f9a
		cmp dword ptr [L11f928], 0h
		je short L74fc7
L74f9a:
		call L8cb01
		test eax, eax
		jne short L74fc7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74fc7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	49a7h
_AIL_sequence_loop_count:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74e38
		cmp edx, 1h
		je short L74e1f
		cmp dword ptr [L11f928], 0h
		je short L74e38
L74e1f:
		call L8cb01
		test eax, eax
		jne short L74e38
		call L79a60
		test eax, eax
		je short L74e38
		mov eax, 1h
		jmp short L74e3a
L74e38:
		xor eax, eax
L74e3a:
		test eax, eax
		je short L74e6c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2778
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L74e6c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sequence_loop_count
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L74ec7
		cmp dword ptr [L11f920], 1h
		je short L74e9a
		cmp dword ptr [L11f928], 0h
		je short L74ec7
L74e9a:
		call L8cb01
		test eax, eax
		jne short L74ec7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74ec7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	48e7h
_AIL_set_XMIDI_master_volume:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74d77
		cmp edx, 1h
		je short L74d5e
		cmp dword ptr [L11f928], 0h
		je short L74d77
L74d5e:
		call L8cb01
		test eax, eax
		jne short L74d77
		call L79a60
		test eax, eax
		je short L74d77
		mov eax, 1h
		jmp short L74d79
L74d77:
		xor eax, eax
L74d79:
		test eax, eax
		je short L74db9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2798
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L74db9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_XMIDI_master_volume
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	47e7h
_AIL_XMIDI_master_volume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74c78
		cmp edx, 1h
		je short L74c5f
		cmp dword ptr [L11f928], 0h
		je short L74c78
L74c5f:
		call L8cb01
		test eax, eax
		jne short L74c78
		call L79a60
		test eax, eax
		je short L74c78
		mov eax, 1h
		jmp short L74c7a
L74c78:
		xor eax, eax
L74c7a:
		test eax, eax
		je short L74cac
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc27c0
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L74cac:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_XMIDI_master_volume
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L74d07
		cmp dword ptr [L11f920], 1h
		je short L74cda
		cmp dword ptr [L11f928], 0h
		je short L74d07
L74cda:
		call L8cb01
		test eax, eax
		jne short L74d07
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74d07:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	46c7h
_AIL_install_MDI_driver_image:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74b57
		cmp edx, 1h
		je short L74b3e
		cmp dword ptr [L11f928], 0h
		je short L74b57
L74b3e:
		call L8cb01
		test eax, eax
		jne short L74b57
		call L79a60
		test eax, eax
		je short L74b57
		mov eax, 1h
		jmp short L74b59
L74b57:
		xor eax, eax
L74b59:
		test eax, eax
		je short L74ba7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc27e0
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L74ba7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_install_MDI_driver_image
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L74c12
		cmp dword ptr [L11f920], 1h
		je short L74be5
		cmp dword ptr [L11f928], 0h
		je short L74c12
L74be5:
		call L8cb01
		test eax, eax
		jne short L74c12
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L74c12:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	45c7h
_AIL_MDI_driver_type:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74a58
		cmp edx, 1h
		je short L74a3f
		cmp dword ptr [L11f928], 0h
		je short L74a58
L74a3f:
		call L8cb01
		test eax, eax
		jne short L74a58
		call L79a60
		test eax, eax
		je short L74a58
		mov eax, 1h
		jmp short L74a5a
L74a58:
		xor eax, eax
L74a5a:
		test eax, eax
		je short L74a8c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2810
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L74a8c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_MDI_driver_type
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L74ae7
		cmp dword ptr [L11f920], 1h
		je short L74aba
		cmp dword ptr [L11f928], 0h
		je short L74ae7
L74aba:
		call L8cb01
		test eax, eax
		jne short L74ae7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74ae7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	4517h
_AIL_set_GTL_filename_prefix:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L749a7
		cmp edx, 1h
		je short L7498e
		cmp dword ptr [L11f928], 0h
		je short L749a7
L7498e:
		call L8cb01
		test eax, eax
		jne short L749a7
		call L79a60
		test eax, eax
		je short L749a7
		mov eax, 1h
		jmp short L749a9
L749a7:
		xor eax, eax
L749a9:
		test eax, eax
		je short L749db
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc282c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L749db:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_set_GTL_filename_prefix
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	43f7h
_AIL_timbre_status:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74887
		cmp edx, 1h
		je short L7486e
		cmp dword ptr [L11f928], 0h
		je short L74887
L7486e:
		call L8cb01
		test eax, eax
		jne short L74887
		call L79a60
		test eax, eax
		je short L74887
		mov eax, 1h
		jmp short L74889
L74887:
		xor eax, eax
L74889:
		test eax, eax
		je short L748d7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2850
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L748d7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_timbre_status
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L74942
		cmp dword ptr [L11f920], 1h
		je short L74915
		cmp dword ptr [L11f928], 0h
		je short L74942
L74915:
		call L8cb01
		test eax, eax
		jne short L74942
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74942:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	42d7h
_AIL_install_timbre:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74767
		cmp edx, 1h
		je short L7474e
		cmp dword ptr [L11f928], 0h
		je short L74767
L7474e:
		call L8cb01
		test eax, eax
		jne short L74767
		call L79a60
		test eax, eax
		je short L74767
		mov eax, 1h
		jmp short L74769
L74767:
		xor eax, eax
L74769:
		test eax, eax
		je short L747b7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2870
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L747b7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_install_timbre
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L74822
		cmp dword ptr [L11f920], 1h
		je short L747f5
		cmp dword ptr [L11f928], 0h
		je short L74822
L747f5:
		call L8cb01
		test eax, eax
		jne short L74822
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74822:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	4207h
_AIL_protect_timbre:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74697
		cmp edx, 1h
		je short L7467e
		cmp dword ptr [L11f928], 0h
		je short L74697
L7467e:
		call L8cb01
		test eax, eax
		jne short L74697
		call L79a60
		test eax, eax
		je short L74697
		mov eax, 1h
		jmp short L74699
L74697:
		xor eax, eax
L74699:
		test eax, eax
		je short L746e7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2894
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L746e7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_protect_timbre
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	4137h
_AIL_unprotect_timbre:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L745c7
		cmp edx, 1h
		je short L745ae
		cmp dword ptr [L11f928], 0h
		je short L745c7
L745ae:
		call L8cb01
		test eax, eax
		jne short L745c7
		call L79a60
		test eax, eax
		je short L745c7
		mov eax, 1h
		jmp short L745c9
L745c7:
		xor eax, eax
L745c9:
		test eax, eax
		je short L74617
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc28b8
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L74617:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_unprotect_timbre
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	4037h
_AIL_active_sequence_count:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L744c8
		cmp edx, 1h
		je short L744af
		cmp dword ptr [L11f928], 0h
		je short L744c8
L744af:
		call L8cb01
		test eax, eax
		jne short L744c8
		call L79a60
		test eax, eax
		je short L744c8
		mov eax, 1h
		jmp short L744ca
L744c8:
		xor eax, eax
L744ca:
		test eax, eax
		je short L744fc
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc28dc
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L744fc:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_active_sequence_count
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L74557
		cmp dword ptr [L11f920], 1h
		je short L7452a
		cmp dword ptr [L11f928], 0h
		je short L74557
L7452a:
		call L8cb01
		test eax, eax
		jne short L74557
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74557:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3f17h
_AIL_controller_value:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L743a7
		cmp edx, 1h
		je short L7438e
		cmp dword ptr [L11f928], 0h
		je short L743a7
L7438e:
		call L8cb01
		test eax, eax
		jne short L743a7
		call L79a60
		test eax, eax
		je short L743a7
		mov eax, 1h
		jmp short L743a9
L743a7:
		xor eax, eax
L743a9:
		test eax, eax
		je short L743f7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2900
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L743f7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_controller_value
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L74462
		cmp dword ptr [L11f920], 1h
		je short L74435
		cmp dword ptr [L11f928], 0h
		je short L74462
L74435:
		call L8cb01
		test eax, eax
		jne short L74462
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L74462:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	3e07h
_AIL_channel_notes:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74298
		cmp edx, 1h
		je short L7427f
		cmp dword ptr [L11f928], 0h
		je short L74298
L7427f:
		call L8cb01
		test eax, eax
		jne short L74298
		call L79a60
		test eax, eax
		je short L74298
		mov eax, 1h
		jmp short L7429a
L74298:
		xor eax, eax
L7429a:
		test eax, eax
		je short L742da
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2924
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L742da:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_channel_notes
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7433c
		cmp dword ptr [L11f920], 1h
		je short L7430f
		cmp dword ptr [L11f928], 0h
		je short L7433c
L7430f:
		call L8cb01
		test eax, eax
		jne short L7433c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L7433c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3cc7h
_AIL_sequence_position:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 114h
		mov edi, dword ptr [esp+12ch]
		mov esi, dword ptr [esp+130h]
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74166
		cmp edx, 1h
		je short L7414d
		cmp dword ptr [L11f928], 0h
		je short L74166
L7414d:
		call L8cb01
		test eax, eax
		jne short L74166
		call L79a60
		test eax, eax
		je short L74166
		mov eax, 1h
		jmp short L74168
L74166:
		xor eax, eax
L74168:
		test eax, eax
		je short L741a8
		mov eax, dword ptr [esp+128h]
		mov dword ptr [esp+100h], eax
		mov eax, esp
		push eax
		push offset Lc2944
		push 3h
		lea eax, dword ptr [esp+10ch]
		push eax
		mov dword ptr [esp+114h], edi
		mov dword ptr [esp+118h], esi
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L741a8:
		push esi
		push edi
		mov eax, dword ptr [esp+130h]
		push eax
		call _AIL_API_sequence_position
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		test edx, edx
		je near ptr L7423e
		cmp dword ptr [L11f920], 1h
		je short L741da
		cmp dword ptr [L11f928], 0h
		je short L7423e
L741da:
		call L8cb01
		test eax, eax
		jne short L7423e
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ebp, dword ptr [L11f930]
		push ebp
		call L8cd93
		mov eax, dword ptr [edi]
		add esp, 0ch
		inc eax
		mov edx, dword ptr [esi]
		mov dword ptr [esp+110h], eax
		lea eax, dword ptr [esp+80h]
		push eax
		push offset Lc296c
		push 2h
		lea eax, dword ptr [esp+118h]
		inc edx
		push eax
		mov dword ptr [esp+11ch], edx
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+80h]
		push eax
		call L79e30
L7423e:
		dec dword ptr [L11f920]
		add esp, 114h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3c07h
_AIL_branch_index:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L74097
		cmp edx, 1h
		je short L7407e
		cmp dword ptr [L11f928], 0h
		je short L74097
L7407e:
		call L8cb01
		test eax, eax
		jne short L74097
		call L79a60
		test eax, eax
		je short L74097
		mov eax, 1h
		jmp short L74099
L74097:
		xor eax, eax
L74099:
		test eax, eax
		je short L740d9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2980
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L740d9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_branch_index
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	3af7h
_AIL_register_prefix_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73f88
		cmp edx, 1h
		je short L73f6f
		cmp dword ptr [L11f928], 0h
		je short L73f88
L73f6f:
		call L8cb01
		test eax, eax
		jne short L73f88
		call L79a60
		test eax, eax
		je short L73f88
		mov eax, 1h
		jmp short L73f8a
L73f88:
		xor eax, eax
L73f8a:
		test eax, eax
		je short L73fca
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc299c
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73fca:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_prefix_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7402c
		cmp dword ptr [L11f920], 1h
		je short L73fff
		cmp dword ptr [L11f928], 0h
		je short L7402c
L73fff:
		call L8cb01
		test eax, eax
		jne short L7402c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L7402c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	39e7h
_AIL_register_trigger_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73e78
		cmp edx, 1h
		je short L73e5f
		cmp dword ptr [L11f928], 0h
		je short L73e78
L73e5f:
		call L8cb01
		test eax, eax
		jne short L73e78
		call L79a60
		test eax, eax
		je short L73e78
		mov eax, 1h
		jmp short L73e7a
L73e78:
		xor eax, eax
L73e7a:
		test eax, eax
		je short L73eba
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc29c8
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73eba:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_trigger_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L73f1c
		cmp dword ptr [L11f920], 1h
		je short L73eef
		cmp dword ptr [L11f928], 0h
		je short L73f1c
L73eef:
		call L8cb01
		test eax, eax
		jne short L73f1c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L73f1c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	38d7h
_AIL_register_sequence_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73d68
		cmp edx, 1h
		je short L73d4f
		cmp dword ptr [L11f928], 0h
		je short L73d68
L73d4f:
		call L8cb01
		test eax, eax
		jne short L73d68
		call L79a60
		test eax, eax
		je short L73d68
		mov eax, 1h
		jmp short L73d6a
L73d68:
		xor eax, eax
L73d6a:
		test eax, eax
		je short L73daa
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc29f4
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73daa:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_sequence_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L73e0c
		cmp dword ptr [L11f920], 1h
		je short L73ddf
		cmp dword ptr [L11f928], 0h
		je short L73e0c
L73ddf:
		call L8cb01
		test eax, eax
		jne short L73e0c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L73e0c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	37c7h
_AIL_register_beat_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73c58
		cmp edx, 1h
		je short L73c3f
		cmp dword ptr [L11f928], 0h
		je short L73c58
L73c3f:
		call L8cb01
		test eax, eax
		jne short L73c58
		call L79a60
		test eax, eax
		je short L73c58
		mov eax, 1h
		jmp short L73c5a
L73c58:
		xor eax, eax
L73c5a:
		test eax, eax
		je short L73c9a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2a20
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73c9a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_beat_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L73cfc
		cmp dword ptr [L11f920], 1h
		je short L73ccf
		cmp dword ptr [L11f928], 0h
		je short L73cfc
L73ccf:
		call L8cb01
		test eax, eax
		jne short L73cfc
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L73cfc:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	36b7h
_AIL_register_event_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73b48
		cmp edx, 1h
		je short L73b2f
		cmp dword ptr [L11f928], 0h
		je short L73b48
L73b2f:
		call L8cb01
		test eax, eax
		jne short L73b48
		call L79a60
		test eax, eax
		je short L73b48
		mov eax, 1h
		jmp short L73b4a
L73b48:
		xor eax, eax
L73b4a:
		test eax, eax
		je short L73b8a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2a48
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73b8a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_event_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L73bec
		cmp dword ptr [L11f920], 1h
		je short L73bbf
		cmp dword ptr [L11f928], 0h
		je short L73bec
L73bbf:
		call L8cb01
		test eax, eax
		jne short L73bec
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L73bec:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	35a7h
_AIL_register_timbre_callback:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73a38
		cmp edx, 1h
		je short L73a1f
		cmp dword ptr [L11f928], 0h
		je short L73a38
L73a1f:
		call L8cb01
		test eax, eax
		jne short L73a38
		call L79a60
		test eax, eax
		je short L73a38
		mov eax, 1h
		jmp short L73a3a
L73a38:
		xor eax, eax
L73a3a:
		test eax, eax
		je short L73a7a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2a74
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73a7a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_register_timbre_callback
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L73adc
		cmp dword ptr [L11f920], 1h
		je short L73aaf
		cmp dword ptr [L11f928], 0h
		je short L73adc
L73aaf:
		call L8cb01
		test eax, eax
		jne short L73adc
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L73adc:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	34d7h
_AIL_set_sequence_user_data:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73967
		cmp edx, 1h
		je short L7394e
		cmp dword ptr [L11f928], 0h
		je short L73967
L7394e:
		call L8cb01
		test eax, eax
		jne short L73967
		call L79a60
		test eax, eax
		je short L73967
		mov eax, 1h
		jmp short L73969
L73967:
		xor eax, eax
L73969:
		test eax, eax
		je short L739b7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2aa0
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L739b7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sequence_user_data
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	33c7h
_AIL_sequence_user_data:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73858
		cmp edx, 1h
		je short L7383f
		cmp dword ptr [L11f928], 0h
		je short L73858
L7383f:
		call L8cb01
		test eax, eax
		jne short L73858
		call L79a60
		test eax, eax
		je short L73858
		mov eax, 1h
		jmp short L7385a
L73858:
		xor eax, eax
L7385a:
		test eax, eax
		je short L7389a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2acc
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7389a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_sequence_user_data
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L738fc
		cmp dword ptr [L11f920], 1h
		je short L738cf
		cmp dword ptr [L11f928], 0h
		je short L738fc
L738cf:
		call L8cb01
		test eax, eax
		jne short L738fc
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L738fc:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3307h
_AIL_register_ICA_array:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73797
		cmp edx, 1h
		je short L7377e
		cmp dword ptr [L11f928], 0h
		je short L73797
L7377e:
		call L8cb01
		test eax, eax
		jne short L73797
		call L79a60
		test eax, eax
		je short L73797
		mov eax, 1h
		jmp short L73799
L73797:
		xor eax, eax
L73799:
		test eax, eax
		je short L737d9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2af0
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L737d9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_register_ICA_array
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	3207h
_AIL_lock_channel:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73698
		cmp edx, 1h
		je short L7367f
		cmp dword ptr [L11f928], 0h
		je short L73698
L7367f:
		call L8cb01
		test eax, eax
		jne short L73698
		call L79a60
		test eax, eax
		je short L73698
		mov eax, 1h
		jmp short L7369a
L73698:
		xor eax, eax
L7369a:
		test eax, eax
		je short L736cc
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2b14
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L736cc:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_lock_channel
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L73727
		cmp dword ptr [L11f920], 1h
		je short L736fa
		cmp dword ptr [L11f928], 0h
		je short L73727
L736fa:
		call L8cb01
		test eax, eax
		jne short L73727
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L73727:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	3147h
_AIL_release_channel:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L735d7
		cmp edx, 1h
		je short L735be
		cmp dword ptr [L11f928], 0h
		je short L735d7
L735be:
		call L8cb01
		test eax, eax
		jne short L735d7
		call L79a60
		test eax, eax
		je short L735d7
		mov eax, 1h
		jmp short L735d9
L735d7:
		xor eax, eax
L735d9:
		test eax, eax
		je short L73619
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2b30
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73619:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_release_channel
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	3077h
_AIL_map_sequence_channel:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73507
		cmp edx, 1h
		je short L734ee
		cmp dword ptr [L11f928], 0h
		je short L73507
L734ee:
		call L8cb01
		test eax, eax
		jne short L73507
		call L79a60
		test eax, eax
		je short L73507
		mov eax, 1h
		jmp short L73509
L73507:
		xor eax, eax
L73509:
		test eax, eax
		je short L73557
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2b50
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73557:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_map_sequence_channel
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	2f67h
_AIL_true_sequence_channel:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L733f8
		cmp edx, 1h
		je short L733df
		cmp dword ptr [L11f928], 0h
		je short L733f8
L733df:
		call L8cb01
		test eax, eax
		jne short L733f8
		call L79a60
		test eax, eax
		je short L733f8
		mov eax, 1h
		jmp short L733fa
L733f8:
		xor eax, eax
L733fa:
		test eax, eax
		je short L7343a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2b78
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7343a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_true_sequence_channel
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7349c
		cmp dword ptr [L11f920], 1h
		je short L7346f
		cmp dword ptr [L11f928], 0h
		je short L7349c
L7346f:
		call L8cb01
		test eax, eax
		jne short L7349c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L7349c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	2e67h
_AIL_send_channel_voice_message:
		push ebx
		push edi
		push ebp
		sub esp, 94h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L732f7
		cmp edx, 1h
		je short L732de
		cmp dword ptr [L11f928], 0h
		je short L732f7
L732de:
		call L8cb01
		test eax, eax
		jne short L732f7
		call L79a60
		test eax, eax
		je short L732f7
		mov eax, 1h
		jmp short L732f9
L732f7:
		xor eax, eax
L732f9:
		test eax, eax
		je short L73363
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a8h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0ach]
		mov dword ptr [esp+88h], eax
		mov eax, dword ptr [esp+0b0h]
		mov dword ptr [esp+8ch], eax
		mov eax, dword ptr [esp+0b4h]
		mov dword ptr [esp+90h], eax
		mov eax, esp
		push eax
		push offset Lc2ba0
		push 5h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73363:
		mov edi, dword ptr [esp+0b4h]
		push edi
		mov ebp, dword ptr [esp+0b4h]
		push ebp
		mov eax, dword ptr [esp+0b4h]
		push eax
		mov edx, dword ptr [esp+0b4h]
		push edx
		mov ebx, dword ptr [esp+0b4h]
		push ebx
		call _AIL_API_send_channel_voice_message
		mov ecx, dword ptr [L11f920]
		dec ecx
		add esp, 14h
		mov dword ptr [L11f920], ecx
		add esp, 94h
		pop ebp
		pop edi
		pop ebx
		ret
		org	2da7h
_AIL_send_sysex_message:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73237
		cmp edx, 1h
		je short L7321e
		cmp dword ptr [L11f928], 0h
		je short L73237
L7321e:
		call L8cb01
		test eax, eax
		jne short L73237
		call L79a60
		test eax, eax
		je short L73237
		mov eax, 1h
		jmp short L73239
L73237:
		xor eax, eax
L73239:
		test eax, eax
		je short L73279
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2bdc
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73279:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_send_sysex_message
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	2c77h
_AIL_create_wave_synthesizer:
		push ebx
		push edi
		push ebp
		sub esp, 90h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73107
		cmp edx, 1h
		je short L730ee
		cmp dword ptr [L11f928], 0h
		je short L73107
L730ee:
		call L8cb01
		test eax, eax
		jne short L73107
		call L79a60
		test eax, eax
		je short L73107
		mov ebx, 1h
		jmp short L73109
L73107:
		xor ebx, ebx
L73109:
		test ebx, ebx
		je short L73165
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a8h]
		mov dword ptr [esp+88h], eax
		mov eax, dword ptr [esp+0ach]
		mov dword ptr [esp+8ch], eax
		mov eax, esp
		push eax
		push offset Lc2c00
		push 4h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L73165:
		mov edi, dword ptr [esp+0ach]
		push edi
		mov ebp, dword ptr [esp+0ach]
		push ebp
		mov eax, dword ptr [esp+0ach]
		push eax
		mov edx, dword ptr [esp+0ach]
		push edx
		call _AIL_API_create_wave_synthesizer
		mov ecx, dword ptr [L11f924]
		mov ebx, eax
		add esp, 10h
		test ecx, ecx
		je short L731d8
		cmp dword ptr [L11f920], 1h
		je short L731ab
		cmp dword ptr [L11f928], 0h
		je short L731d8
L731ab:
		call L8cb01
		test eax, eax
		jne short L731d8
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ebp, dword ptr [L11f930]
		push ebp
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L731d8:
		dec dword ptr [L11f920]
		mov eax, ebx
		add esp, 90h
		pop ebp
		pop edi
		pop ebx
		ret
		org	2bc7h
_AIL_destroy_wave_synthesizer:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L73057
		cmp edx, 1h
		je short L7303e
		cmp dword ptr [L11f928], 0h
		je short L73057
L7303e:
		call L8cb01
		test eax, eax
		jne short L73057
		call L79a60
		test eax, eax
		je short L73057
		mov eax, 1h
		jmp short L73059
L73057:
		xor eax, eax
L73059:
		test eax, eax
		je short L7308b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2c34
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7308b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_destroy_wave_synthesizer
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8dc7h
L79210:
		jmp near ptr L8cb01
		org	9a17h
L79e60:
		cmp dword ptr [Lcf9b4], 0h
		jne short L79ee0
		push offset L70450
		push offset L79e60
		call _AIL_vmm_lock_range
		add esp, 8h
		push 4h
		push offset L11f920
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11f924
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11f928
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11f930
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Lcf9b0
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11f92c
		mov ebx, 1h
		call _AIL_vmm_lock
		add esp, 8h
		mov dword ptr [Lcf9b4], ebx
L79ee0:
		ret
		org	99e7h
L79e30:
		push edi
		mov edx, dword ptr [esp+8h]
		mov edi, edx
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push edx
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		pop edi
		ret 4h
		org	9997h
L79de0:
		push ebx
		push ecx
		push edx
		push edi
		sub esp, 44h
		mov dword ptr [esp+40h], eax
		mov ecx, esp
		push ecx
		push offset Lc1bbc
		push 1h
		lea ecx, dword ptr [esp+4ch]
		push ecx
		lea edi, dword ptr [esp+10h]
		call dword ptr [Lcf9ac]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		lea ecx, dword ptr [esp+4h]
		push ecx
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		add esp, 44h
		pop edi
		pop edx
		pop ecx
		pop ebx
		ret
		org	9947h
L79d90:
		push ebx
		push ecx
		push edx
		push edi
		sub esp, 44h
		mov dword ptr [esp+40h], eax
		mov ecx, esp
		push ecx
		push offset Lc1bcc
		push 1h
		lea ecx, dword ptr [esp+4ch]
		push ecx
		lea edi, dword ptr [esp+10h]
		call dword ptr [Lcf9ac]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		lea ecx, dword ptr [esp+4h]
		push ecx
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		add esp, 44h
		pop edi
		pop edx
		pop ecx
		pop ebx
		ret
		org	98e7h
L79d30:
		push ebx
		push ecx
		push edi
		sub esp, 84h
		mov dword ptr [esp+80h], edx
		mov ecx, esp
		push ecx
		push eax
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		lea edi, dword ptr [esp+10h]
		call dword ptr [Lcf9ac]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		lea eax, dword ptr [esp+4h]
		push eax
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		add esp, 84h
		pop edi
		pop ecx
		pop ebx
		ret
		org	9887h
L79cd0:
		push ecx
		push edi
		sub esp, 88h
		mov dword ptr [esp+80h], edx
		mov edx, esp
		push edx
		push eax
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		lea edi, dword ptr [esp+10h]
		mov dword ptr [esp+94h], ebx
		call dword ptr [Lcf9ac]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		lea eax, dword ptr [esp+4h]
		push eax
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		add esp, 88h
		pop edi
		pop ecx
		ret
		org	9827h
L79c70:
		push edi
		sub esp, 8ch
		mov dword ptr [esp+80h], edx
		mov edx, esp
		push edx
		push eax
		push 3h
		lea eax, dword ptr [esp+8ch]
		lea edi, dword ptr [esp+0ch]
		push eax
		mov dword ptr [esp+94h], ebx
		mov dword ptr [esp+98h], ecx
		call dword ptr [Lcf9ac]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		lea eax, dword ptr [esp+4h]
		push eax
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		add esp, 8ch
		pop edi
		ret
		org	97b7h
L79c00:
		push edi
		sub esp, 90h
		mov dword ptr [esp+80h], edx
		mov edx, dword ptr [esp+98h]
		mov dword ptr [esp+8ch], edx
		mov edx, esp
		push edx
		push eax
		push 4h
		lea eax, dword ptr [esp+8ch]
		lea edi, dword ptr [esp+0ch]
		push eax
		mov dword ptr [esp+94h], ebx
		mov dword ptr [esp+98h], ecx
		call dword ptr [Lcf9ac]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		lea eax, dword ptr [esp+4h]
		push eax
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		add esp, 90h
		pop edi
		ret 4h
		org	9737h
L79b80:
		push edi
		sub esp, 94h
		mov dword ptr [esp+80h], edx
		mov edx, dword ptr [esp+9ch]
		mov dword ptr [esp+8ch], edx
		mov edx, dword ptr [esp+0a0h]
		mov dword ptr [esp+90h], edx
		mov edx, esp
		push edx
		push eax
		push 5h
		lea eax, dword ptr [esp+8ch]
		lea edi, dword ptr [esp+0ch]
		push eax
		mov dword ptr [esp+94h], ebx
		mov dword ptr [esp+98h], ecx
		call dword ptr [Lcf9ac]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		lea eax, dword ptr [esp+4h]
		push eax
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		add esp, 0ch
		add esp, 94h
		pop edi
		ret 8h
		org	9617h
L79a60:
		push esi
		push edi
		push ebp
		sub esp, 94h
		call L8c25e
		mov edx, dword ptr [L11f92c]
		mov ebx, eax
		sub ebx, edx
		mov ecx, 36ee80h
		mov eax, ebx
		xor edx, edx
		div ecx
		mov ecx, 0ea60h
		mov edi, eax
		xor edx, edx
		mov eax, ebx
		div ecx
		mov ecx, 3ch
		xor edx, edx
		div ecx
		mov ecx, 3e8h
		mov dword ptr [esp+90h], edx
		mov eax, ebx
		xor edx, edx
		div ecx
		mov ecx, 3ch
		xor edx, edx
		div ecx
		mov ecx, 3e8h
		mov esi, edx
		mov eax, ebx
		xor edx, edx
		div ecx
		mov ecx, dword ptr [L11f920]
		mov ebx, edx
		cmp ecx, 1h
		jne short L79b26
		xor ecx, ecx
		xor eax, eax
		xor edx, edx
		mov ax, word ptr [esp+90h]
		mov cx, di
		mov dx, si
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1bdc
		and ebx, 0ffffh
		push 4h
		lea eax, dword ptr [esp+8ch]
		mov dword ptr [esp+8ch], ecx
		push eax
		mov dword ptr [esp+98h], edx
		mov dword ptr [esp+9ch], ebx
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
		jmp short L79b4c
L79b26:
		mov edi, offset Lc1bf8
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push offset Lc1bf8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
L79b4c:
		mov edi, dword ptr [L11f920]
		cmp edi, 1h
		jbe short L79b6f
		lea eax, dword ptr [edi-1h]
		push eax
		push offset Lc1c08
		mov ebp, dword ptr [L11f930]
		push ebp
		call L8cd93
		add esp, 0ch
L79b6f:
		mov eax, 1h
		add esp, 94h
		pop ebp
		pop edi
		pop esi
		ret
		org	9547h
_AIL_shutdown:
		push ebx
		push esi
		push edi
		push ebp
		cmp dword ptr [Lcf9b0], 0h
		je near ptr L79a58
		mov ebx, dword ptr [L11f920]
		inc ebx
		mov ecx, dword ptr [L11f924]
		mov dword ptr [L11f920], ebx
		test ecx, ecx
		je short L799df
		cmp ebx, 1h
		je short L799c6
		cmp dword ptr [L11f928], 0h
		je short L799df
L799c6:
		call L8cb01
		test eax, eax
		jne short L799df
		call L79a60
		test eax, eax
		je short L799df
		mov eax, 1h
		jmp short L799e1
L799df:
		xor eax, eax
L799e1:
		test eax, eax
		je short L79a0b
		mov edi, offset Lc1c1c
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push offset Lc1c1c
		mov ebp, dword ptr [L11f930]
		push ebp
		call L8cd93
		add esp, 0ch
L79a0b:
		call L7a010
		cmp dword ptr [L11f924], 0h
		je short L79a43
		cmp dword ptr [L11f920], 1h
		je short L79a2b
		cmp dword ptr [L11f928], 0h
		je short L79a43
L79a2b:
		call L8cb01
		test eax, eax
		jne short L79a43
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8ce05
		add esp, 4h
L79a43:
		mov edi, dword ptr [L11f920]
		xor esi, esi
		dec edi
		mov dword ptr [Lcf9b0], esi
		mov dword ptr [L11f920], edi
L79a58:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9447h
_AIL_set_driver_directory:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L798d8
		cmp edx, 1h
		je short L798bf
		cmp dword ptr [L11f928], 0h
		je short L798d8
L798bf:
		call L8cb01
		test eax, eax
		jne short L798d8
		call L79a60
		test eax, eax
		je short L798d8
		mov eax, 1h
		jmp short L798da
L798d8:
		xor eax, eax
L798da:
		test eax, eax
		je short L7990c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1c30
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7990c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_set_driver_directory
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L79967
		cmp dword ptr [L11f920], 1h
		je short L7993a
		cmp dword ptr [L11f928], 0h
		je short L79967
L7993a:
		call L8cb01
		test eax, eax
		jne short L79967
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L79967:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9337h
_AIL_set_preference:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L797c8
		cmp edx, 1h
		je short L797af
		cmp dword ptr [L11f928], 0h
		je short L797c8
L797af:
		call L8cb01
		test eax, eax
		jne short L797c8
		call L79a60
		test eax, eax
		je short L797c8
		mov eax, 1h
		jmp short L797ca
L797c8:
		xor eax, eax
L797ca:
		test eax, eax
		je short L7980a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1c50
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7980a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_set_preference
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7986c
		cmp dword ptr [L11f920], 1h
		je short L7983f
		cmp dword ptr [L11f928], 0h
		je short L7986c
L7983f:
		call L8cb01
		test eax, eax
		jne short L7986c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L7986c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9217h
_AIL_get_real_vect:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L796a8
		cmp edx, 1h
		je short L7968f
		cmp dword ptr [L11f928], 0h
		je short L796a8
L7968f:
		call L8cb01
		test eax, eax
		jne short L796a8
		call L79a60
		test eax, eax
		je short L796a8
		mov eax, 1h
		jmp short L796aa
L796a8:
		xor eax, eax
L796aa:
		test eax, eax
		je short L796dc
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1c6c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L796dc:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_get_real_vect
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L79737
		cmp dword ptr [L11f920], 1h
		je short L7970a
		cmp dword ptr [L11f928], 0h
		je short L79737
L7970a:
		call L8cb01
		test eax, eax
		jne short L79737
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L79737:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9317h
L79760:
		jmp near ptr L8c250+7h
		org	9327h
L79770:
		jmp near ptr L8c250
		org	9157h
_AIL_set_real_vect:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L795e7
		cmp edx, 1h
		je short L795ce
		cmp dword ptr [L11f928], 0h
		je short L795e7
L795ce:
		call L8cb01
		test eax, eax
		jne short L795e7
		call L79a60
		test eax, eax
		je short L795e7
		mov eax, 1h
		jmp short L795e9
L795e7:
		xor eax, eax
L795e9:
		test eax, eax
		je short L79629
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1c88
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L79629:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_real_vect
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	9087h
_AIL_set_USE16_ISR:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L79517
		cmp edx, 1h
		je short L794fe
		cmp dword ptr [L11f928], 0h
		je short L79517
L794fe:
		call L8cb01
		test eax, eax
		jne short L79517
		call L79a60
		test eax, eax
		je short L79517
		mov eax, 1h
		jmp short L79519
L79517:
		xor eax, eax
L79519:
		test eax, eax
		je short L79567
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc1ca8
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L79567:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_USE16_ISR
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	8fd7h
_AIL_restore_USE16_ISR:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L79467
		cmp edx, 1h
		je short L7944e
		cmp dword ptr [L11f928], 0h
		je short L79467
L7944e:
		call L8cb01
		test eax, eax
		jne short L79467
		call L79a60
		test eax, eax
		je short L79467
		mov eax, 1h
		jmp short L79469
L79467:
		xor eax, eax
L79469:
		test eax, eax
		je short L7949b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1cc8
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7949b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_restore_USE16_ISR
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8e87h
_AIL_call_driver:
		push ebx
		push edi
		push ebp
		sub esp, 90h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L79317
		cmp edx, 1h
		je short L792fe
		cmp dword ptr [L11f928], 0h
		je short L79317
L792fe:
		call L8cb01
		test eax, eax
		jne short L79317
		call L79a60
		test eax, eax
		je short L79317
		mov ebx, 1h
		jmp short L79319
L79317:
		xor ebx, ebx
L79319:
		test ebx, ebx
		je short L79375
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a8h]
		mov dword ptr [esp+88h], eax
		mov eax, dword ptr [esp+0ach]
		mov dword ptr [esp+8ch], eax
		mov eax, esp
		push eax
		push offset Lc1ce4
		push 4h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L79375:
		mov edi, dword ptr [esp+0ach]
		push edi
		mov ebp, dword ptr [esp+0ach]
		push ebp
		mov eax, dword ptr [esp+0ach]
		push eax
		mov edx, dword ptr [esp+0ach]
		push edx
		call _AIL_API_call_driver
		mov ecx, dword ptr [L11f924]
		mov ebx, eax
		add esp, 10h
		test ecx, ecx
		je short L793e8
		cmp dword ptr [L11f920], 1h
		je short L793bb
		cmp dword ptr [L11f928], 0h
		je short L793e8
L793bb:
		call L8cb01
		test eax, eax
		jne short L793e8
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ebp, dword ptr [L11f930]
		push ebp
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L793e8:
		dec dword ptr [L11f920]
		mov eax, ebx
		add esp, 90h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8fb7h
L79400:
		mov edx, dword ptr [esp+4h]
		push edx
		call L8c9c0
		add esp, 4h
		ret
		org	8fc7h
L79410:
		jmp near ptr L8c74f+26dh
		org	8dd7h
_AIL_delay:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L79267
		cmp edx, 1h
		je short L7924e
		cmp dword ptr [L11f928], 0h
		je short L79267
L7924e:
		call L8cb01
		test eax, eax
		jne short L79267
		call L79a60
		test eax, eax
		je short L79267
		mov eax, 1h
		jmp short L79269
L79267:
		xor eax, eax
L79269:
		test eax, eax
		je short L7929b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1d0c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7929b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_delay
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8a97h
_AIL_API_read_INI:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 3a0h
		mov esi, dword ptr [esp+3b4h]
		mov edi, dword ptr [esp+3b8h]
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78f36
		cmp edx, 1h
		je short L78f1d
		cmp dword ptr [L11f928], 0h
		je short L78f36
L78f1d:
		call L8cb01
		test eax, eax
		jne short L78f36
		call L79a60
		test eax, eax
		je short L78f36
		mov eax, 1h
		jmp short L78f38
L78f36:
		xor eax, eax
L78f38:
		test eax, eax
		je short L78f74
		lea eax, dword ptr [esp+100h]
		push eax
		push offset Lc1d1c
		push 2h
		lea eax, dword ptr [esp+38ch]
		push eax
		mov dword ptr [esp+390h], esi
		mov dword ptr [esp+394h], edi
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+100h]
		push eax
		call L79e30
L78f74:
		push edi
		push esi
		call L7a5c0
		add esp, 8h
		mov edi, eax
		test eax, eax
		je near ptr L791ad
		cmp dword ptr [L11f924], 0h
		je near ptr L791f5
		cmp dword ptr [L11f920], 1h
		je short L78fab
		cmp dword ptr [L11f928], 0h
		je near ptr L791f5
L78fab:
		call L8cb01
		test eax, eax
		jne near ptr L791f5
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ebx, dword ptr [L11f930]
		push ebx
		call L8cd93
		add esp, 0ch
		lea eax, dword ptr [esi+80h]
		mov dword ptr [esp+388h], eax
		lea eax, dword ptr [esp+280h]
		push eax
		push offset Lc1d38
		push 1h
		lea eax, dword ptr [esp+394h]
		push eax
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+280h]
		push eax
		call L79e30
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, esp
		push eax
		push offset Lc1d48
		push 1h
		lea eax, dword ptr [esp+3a8h]
		push eax
		mov dword ptr [esp+3ach], esi
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ebp, dword ptr [L11f930]
		push ebp
		call L8cd93
		mov eax, dword ptr [esi+0feh]
		add esp, 0ch
		sar eax, 10h
		mov dword ptr [esp+38ch], eax
		lea eax, dword ptr [esp+180h]
		push eax
		push offset Lc1d58
		push 1h
		lea eax, dword ptr [esp+398h]
		push eax
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+180h]
		push eax
		call L79e30
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov eax, dword ptr [L11f930]
		push eax
		call L8cd93
		mov eax, dword ptr [esi+100h]
		add esp, 0ch
		sar eax, 10h
		mov dword ptr [esp+390h], eax
		lea eax, dword ptr [esp+200h]
		push eax
		push offset Lc1d68
		push 1h
		lea eax, dword ptr [esp+39ch]
		push eax
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+200h]
		push eax
		call L79e30
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edx, dword ptr [L11f930]
		push edx
		call L8cd93
		mov eax, dword ptr [esi+102h]
		add esp, 0ch
		sar eax, 10h
		mov dword ptr [esp+394h], eax
		lea eax, dword ptr [esp+80h]
		push eax
		push offset Lc1d78
		push 1h
		lea eax, dword ptr [esp+3a0h]
		push eax
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+80h]
		push eax
		call L79e30
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ebx, dword ptr [L11f930]
		push ebx
		call L8cd93
		mov eax, dword ptr [esi+104h]
		add esp, 0ch
		sar eax, 10h
		mov dword ptr [esp+398h], eax
		lea eax, dword ptr [esp+300h]
		push eax
		push offset Lc1d88
		push 1h
		lea eax, dword ptr [esp+3a4h]
		push eax
		call dword ptr [Lcf9ac]
		lea eax, dword ptr [esp+300h]
		push eax
		call L79e30
		jmp short L791f5
L791ad:
		cmp dword ptr [L11f924], 0h
		je short L791f5
		cmp dword ptr [L11f920], 1h
		je short L791c8
		cmp dword ptr [L11f928], 0h
		je short L791f5
L791c8:
		call L8cb01
		test eax, eax
		jne short L791f5
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, edi
		call L79de0
L791f5:
		mov ecx, dword ptr [L11f920]
		dec ecx
		mov eax, edi
		mov dword ptr [L11f920], ecx
		add esp, 3a0h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	8997h
_AIL_register_timer:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78e28
		cmp edx, 1h
		je short L78e0f
		cmp dword ptr [L11f928], 0h
		je short L78e28
L78e0f:
		call L8cb01
		test eax, eax
		jne short L78e28
		call L79a60
		test eax, eax
		je short L78e28
		mov eax, 1h
		jmp short L78e2a
L78e28:
		xor eax, eax
L78e2a:
		test eax, eax
		je short L78e5c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1d98
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L78e5c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_register_timer
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L78eb7
		cmp dword ptr [L11f920], 1h
		je short L78e8a
		cmp dword ptr [L11f928], 0h
		je short L78eb7
L78e8a:
		call L8cb01
		test eax, eax
		jne short L78eb7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L78eb7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	8887h
_AIL_set_timer_user:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78d18
		cmp edx, 1h
		je short L78cff
		cmp dword ptr [L11f928], 0h
		je short L78d18
L78cff:
		call L8cb01
		test eax, eax
		jne short L78d18
		call L79a60
		test eax, eax
		je short L78d18
		mov eax, 1h
		jmp short L78d1a
L78d18:
		xor eax, eax
L78d1a:
		test eax, eax
		je short L78d5a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1db4
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L78d5a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_set_timer_user
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L78dbc
		cmp dword ptr [L11f920], 1h
		je short L78d8f
		cmp dword ptr [L11f928], 0h
		je short L78dbc
L78d8f:
		call L8cb01
		test eax, eax
		jne short L78dbc
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L78dbc:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	87c7h
_AIL_set_timer_period:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78c57
		cmp edx, 1h
		je short L78c3e
		cmp dword ptr [L11f928], 0h
		je short L78c57
L78c3e:
		call L8cb01
		test eax, eax
		jne short L78c57
		call L79a60
		test eax, eax
		je short L78c57
		mov eax, 1h
		jmp short L78c59
L78c57:
		xor eax, eax
L78c59:
		test eax, eax
		je short L78c99
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1dd0
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L78c99:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_timer_period
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8707h
_AIL_set_timer_frequency:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78b97
		cmp edx, 1h
		je short L78b7e
		cmp dword ptr [L11f928], 0h
		je short L78b97
L78b7e:
		call L8cb01
		test eax, eax
		jne short L78b97
		call L79a60
		test eax, eax
		je short L78b97
		mov eax, 1h
		jmp short L78b99
L78b97:
		xor eax, eax
L78b99:
		test eax, eax
		je short L78bd9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1df0
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L78bd9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_timer_frequency
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8647h
_AIL_set_timer_divisor:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78ad7
		cmp edx, 1h
		je short L78abe
		cmp dword ptr [L11f928], 0h
		je short L78ad7
L78abe:
		call L8cb01
		test eax, eax
		jne short L78ad7
		call L79a60
		test eax, eax
		je short L78ad7
		mov eax, 1h
		jmp short L78ad9
L78ad7:
		xor eax, eax
L78ad9:
		test eax, eax
		je short L78b19
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1e14
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L78b19:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_timer_divisor
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8567h
_AIL_interrupt_divisor:
		push ebx
		push esi
		push edi
		push ebp
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L789f2
		cmp edx, 1h
		je short L789d9
		cmp dword ptr [L11f928], 0h
		je short L789f2
L789d9:
		call L8cb01
		test eax, eax
		jne short L789f2
		call L79a60
		test eax, eax
		je short L789f2
		mov eax, 1h
		jmp short L789f4
L789f2:
		xor eax, eax
L789f4:
		test eax, eax
		je short L78a1e
		mov edi, offset Lc1e34
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push offset Lc1e34
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
L78a1e:
		call _AIL_API_interrupt_divisor
		mov ebp, dword ptr [L11f924]
		mov ebx, eax
		test ebp, ebp
		je short L78a6e
		cmp dword ptr [L11f920], 1h
		je short L78a41
		cmp dword ptr [L11f928], 0h
		je short L78a6e
L78a41:
		call L8cb01
		test eax, eax
		jne short L78a6e
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L78a6e:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	84b7h
_AIL_start_timer:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78947
		cmp edx, 1h
		je short L7892e
		cmp dword ptr [L11f928], 0h
		je short L78947
L7892e:
		call L8cb01
		test eax, eax
		jne short L78947
		call L79a60
		test eax, eax
		je short L78947
		mov eax, 1h
		jmp short L78949
L78947:
		xor eax, eax
L78949:
		test eax, eax
		je short L7897b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1e50
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7897b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_start_timer
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8437h
_AIL_start_all_timers:
		push ebx
		push edi
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L788c0
		cmp edx, 1h
		je short L788a7
		cmp dword ptr [L11f928], 0h
		je short L788c0
L788a7:
		call L8cb01
		test eax, eax
		jne short L788c0
		call L79a60
		test eax, eax
		je short L788c0
		mov eax, 1h
		jmp short L788c2
L788c0:
		xor eax, eax
L788c2:
		test eax, eax
		je short L788ec
		mov edi, offset Lc1e68
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push offset Lc1e68
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
L788ec:
		call _AIL_API_start_all_timers
		dec dword ptr [L11f920]
		pop edi
		pop ebx
		ret
		org	8387h
_AIL_stop_timer:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78817
		cmp edx, 1h
		je short L787fe
		cmp dword ptr [L11f928], 0h
		je short L78817
L787fe:
		call L8cb01
		test eax, eax
		jne short L78817
		call L79a60
		test eax, eax
		je short L78817
		mov eax, 1h
		jmp short L78819
L78817:
		xor eax, eax
L78819:
		test eax, eax
		je short L7884b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1e84
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7884b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_stop_timer
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	8307h
_AIL_stop_all_timers:
		push ebx
		push edi
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78790
		cmp edx, 1h
		je short L78777
		cmp dword ptr [L11f928], 0h
		je short L78790
L78777:
		call L8cb01
		test eax, eax
		jne short L78790
		call L79a60
		test eax, eax
		je short L78790
		mov eax, 1h
		jmp short L78792
L78790:
		xor eax, eax
L78792:
		test eax, eax
		je short L787bc
		mov edi, offset Lc1e9c
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push offset Lc1e9c
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
L787bc:
		call _AIL_API_stop_all_timers
		dec dword ptr [L11f920]
		pop edi
		pop ebx
		ret
		org	8257h
_AIL_release_timer_handle:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L786e7
		cmp edx, 1h
		je short L786ce
		cmp dword ptr [L11f928], 0h
		je short L786e7
L786ce:
		call L8cb01
		test eax, eax
		jne short L786e7
		call L79a60
		test eax, eax
		je short L786e7
		mov eax, 1h
		jmp short L786e9
L786e7:
		xor eax, eax
L786e9:
		test eax, eax
		je short L7871b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1eb4
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7871b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_release_timer_handle
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	81d7h
_AIL_release_all_timers:
		push ebx
		push edi
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78660
		cmp edx, 1h
		je short L78647
		cmp dword ptr [L11f928], 0h
		je short L78660
L78647:
		call L8cb01
		test eax, eax
		jne short L78660
		call L79a60
		test eax, eax
		je short L78660
		mov eax, 1h
		jmp short L78662
L78660:
		xor eax, eax
L78662:
		test eax, eax
		je short L7868c
		mov edi, offset Lc1ed4
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		push ecx
		push offset Lc1ed4
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
L7868c:
		call _AIL_API_release_all_timers
		dec dword ptr [L11f920]
		pop edi
		pop ebx
		ret
		org	80d7h
_AIL_get_IO_environment:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78568
		cmp edx, 1h
		je short L7854f
		cmp dword ptr [L11f928], 0h
		je short L78568
L7854f:
		call L8cb01
		test eax, eax
		jne short L78568
		call L79a60
		test eax, eax
		je short L78568
		mov eax, 1h
		jmp short L7856a
L78568:
		xor eax, eax
L7856a:
		test eax, eax
		je short L7859c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1ef0
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7859c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_get_IO_environment
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L785f7
		cmp dword ptr [L11f920], 1h
		je short L785ca
		cmp dword ptr [L11f928], 0h
		je short L785f7
L785ca:
		call L8cb01
		test eax, eax
		jne short L785f7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L785f7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7fc7h
_AIL_install_driver:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78458
		cmp edx, 1h
		je short L7843f
		cmp dword ptr [L11f928], 0h
		je short L78458
L7843f:
		call L8cb01
		test eax, eax
		jne short L78458
		call L79a60
		test eax, eax
		je short L78458
		mov eax, 1h
		jmp short L7845a
L78458:
		xor eax, eax
L7845a:
		test eax, eax
		je short L7849a
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1f10
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7849a:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_install_driver
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L784fc
		cmp dword ptr [L11f920], 1h
		je short L784cf
		cmp dword ptr [L11f928], 0h
		je short L784fc
L784cf:
		call L8cb01
		test eax, eax
		jne short L784fc
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L784fc:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7f17h
_AIL_uninstall_driver:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L783a7
		cmp edx, 1h
		je short L7838e
		cmp dword ptr [L11f928], 0h
		je short L783a7
L7838e:
		call L8cb01
		test eax, eax
		jne short L783a7
		call L79a60
		test eax, eax
		je short L783a7
		mov eax, 1h
		jmp short L783a9
L783a7:
		xor eax, eax
L783a9:
		test eax, eax
		je short L783db
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1f30
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L783db:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_uninstall_driver
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	7e17h
_AIL_install_DIG_INI:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L782a8
		cmp edx, 1h
		je short L7828f
		cmp dword ptr [L11f928], 0h
		je short L782a8
L7828f:
		call L8cb01
		test eax, eax
		jne short L782a8
		call L79a60
		test eax, eax
		je short L782a8
		mov eax, 1h
		jmp short L782aa
L782a8:
		xor eax, eax
L782aa:
		test eax, eax
		je short L782dc
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1f50
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L782dc:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_install_DIG_INI
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L78337
		cmp dword ptr [L11f920], 1h
		je short L7830a
		cmp dword ptr [L11f928], 0h
		je short L78337
L7830a:
		call L8cb01
		test eax, eax
		jne short L78337
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L78337:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7d07h
_AIL_install_DIG_driver_file:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L78198
		cmp edx, 1h
		je short L7817f
		cmp dword ptr [L11f928], 0h
		je short L78198
L7817f:
		call L8cb01
		test eax, eax
		jne short L78198
		call L79a60
		test eax, eax
		je short L78198
		mov eax, 1h
		jmp short L7819a
L78198:
		xor eax, eax
L7819a:
		test eax, eax
		je short L781da
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc1f6c
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L781da:
		mov edi, dword ptr [esp+0a0h]
		push edi
		mov ebp, dword ptr [esp+0a0h]
		push ebp
		call _AIL_API_install_DIG_driver_file
		mov ebx, eax
		mov eax, dword ptr [L11f924]
		add esp, 8h
		test eax, eax
		je short L7823c
		cmp dword ptr [L11f920], 1h
		je short L7820f
		cmp dword ptr [L11f928], 0h
		je short L7823c
L7820f:
		call L8cb01
		test eax, eax
		jne short L7823c
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov esi, dword ptr [L11f930]
		push esi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L7823c:
		mov edi, dword ptr [L11f920]
		dec edi
		mov eax, ebx
		mov dword ptr [L11f920], edi
		add esp, 88h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7c57h
_AIL_uninstall_DIG_driver:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L780e7
		cmp edx, 1h
		je short L780ce
		cmp dword ptr [L11f928], 0h
		je short L780e7
L780ce:
		call L8cb01
		test eax, eax
		jne short L780e7
		call L79a60
		test eax, eax
		je short L780e7
		mov eax, 1h
		jmp short L780e9
L780e7:
		xor eax, eax
L780e9:
		test eax, eax
		je short L7811b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1f94
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7811b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_uninstall_DIG_driver
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	7b57h
_AIL_allocate_sample_handle:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77fe8
		cmp edx, 1h
		je short L77fcf
		cmp dword ptr [L11f928], 0h
		je short L77fe8
L77fcf:
		call L8cb01
		test eax, eax
		jne short L77fe8
		call L79a60
		test eax, eax
		je short L77fe8
		mov eax, 1h
		jmp short L77fea
L77fe8:
		xor eax, eax
L77fea:
		test eax, eax
		je short L7801c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc1fb8
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7801c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_allocate_sample_handle
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L78077
		cmp dword ptr [L11f920], 1h
		je short L7804a
		cmp dword ptr [L11f928], 0h
		je short L78077
L7804a:
		call L8cb01
		test eax, eax
		jne short L78077
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L78077:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	7a37h
_AIL_allocate_file_sample:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77ec7
		cmp edx, 1h
		je short L77eae
		cmp dword ptr [L11f928], 0h
		je short L77ec7
L77eae:
		call L8cb01
		test eax, eax
		jne short L77ec7
		call L79a60
		test eax, eax
		je short L77ec7
		mov eax, 1h
		jmp short L77ec9
L77ec7:
		xor eax, eax
L77ec9:
		test eax, eax
		je short L77f17
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc1fdc
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77f17:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_allocate_file_sample
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L77f82
		cmp dword ptr [L11f920], 1h
		je short L77f55
		cmp dword ptr [L11f928], 0h
		je short L77f82
L77f55:
		call L8cb01
		test eax, eax
		jne short L77f82
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79d90
L77f82:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	7987h
_AIL_release_sample_handle:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77e17
		cmp edx, 1h
		je short L77dfe
		cmp dword ptr [L11f928], 0h
		je short L77e17
L77dfe:
		call L8cb01
		test eax, eax
		jne short L77e17
		call L79a60
		test eax, eax
		je short L77e17
		mov eax, 1h
		jmp short L77e19
L77e17:
		xor eax, eax
L77e19:
		test eax, eax
		je short L77e4b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2008
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77e4b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_release_sample_handle
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	78d7h
_AIL_init_sample:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77d67
		cmp edx, 1h
		je short L77d4e
		cmp dword ptr [L11f928], 0h
		je short L77d67
L77d4e:
		call L8cb01
		test eax, eax
		jne short L77d67
		call L79a60
		test eax, eax
		je short L77d67
		mov eax, 1h
		jmp short L77d69
L77d67:
		xor eax, eax
L77d69:
		test eax, eax
		je short L77d9b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc202c
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77d9b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_init_sample
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	77b7h
_AIL_set_sample_file:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77c47
		cmp edx, 1h
		je short L77c2e
		cmp dword ptr [L11f928], 0h
		je short L77c47
L77c2e:
		call L8cb01
		test eax, eax
		jne short L77c47
		call L79a60
		test eax, eax
		je short L77c47
		mov eax, 1h
		jmp short L77c49
L77c47:
		xor eax, eax
L77c49:
		test eax, eax
		je short L77c97
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2044
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77c97:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sample_file
		mov edx, dword ptr [L11f924]
		add esp, 0ch
		mov ebx, eax
		test edx, edx
		je short L77d02
		cmp dword ptr [L11f920], 1h
		je short L77cd5
		cmp dword ptr [L11f928], 0h
		je short L77d02
L77cd5:
		call L8cb01
		test eax, eax
		jne short L77d02
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov edi, dword ptr [L11f930]
		push edi
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L77d02:
		mov ebp, dword ptr [L11f920]
		dec ebp
		mov eax, ebx
		mov dword ptr [L11f920], ebp
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	76f7h
_AIL_set_sample_adpcm_block_size:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77b87
		cmp edx, 1h
		je short L77b6e
		cmp dword ptr [L11f928], 0h
		je short L77b87
L77b6e:
		call L8cb01
		test eax, eax
		jne short L77b87
		call L79a60
		test eax, eax
		je short L77b87
		mov eax, 1h
		jmp short L77b89
L77b87:
		xor eax, eax
L77b89:
		test eax, eax
		je short L77bc9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2068
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77bc9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_sample_adpcm_block_size
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	7627h
_AIL_set_sample_address:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77ab7
		cmp edx, 1h
		je short L77a9e
		cmp dword ptr [L11f928], 0h
		je short L77ab7
L77a9e:
		call L8cb01
		test eax, eax
		jne short L77ab7
		call L79a60
		test eax, eax
		je short L77ab7
		mov eax, 1h
		jmp short L77ab9
L77ab7:
		xor eax, eax
L77ab9:
		test eax, eax
		je short L77b07
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc2094
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77b07:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sample_address
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	7557h
_AIL_set_sample_type:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L779e7
		cmp edx, 1h
		je short L779ce
		cmp dword ptr [L11f928], 0h
		je short L779e7
L779ce:
		call L8cb01
		test eax, eax
		jne short L779e7
		call L79a60
		test eax, eax
		je short L779e7
		mov eax, 1h
		jmp short L779e9
L779e7:
		xor eax, eax
L779e9:
		test eax, eax
		je short L77a37
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc20bc
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77a37:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sample_type
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	74a7h
_AIL_start_sample:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77937
		cmp edx, 1h
		je short L7791e
		cmp dword ptr [L11f928], 0h
		je short L77937
L7791e:
		call L8cb01
		test eax, eax
		jne short L77937
		call L79a60
		test eax, eax
		je short L77937
		mov eax, 1h
		jmp short L77939
L77937:
		xor eax, eax
L77939:
		test eax, eax
		je short L7796b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc20e0
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7796b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_start_sample
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	73f7h
_AIL_stop_sample:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77887
		cmp edx, 1h
		je short L7786e
		cmp dword ptr [L11f928], 0h
		je short L77887
L7786e:
		call L8cb01
		test eax, eax
		jne short L77887
		call L79a60
		test eax, eax
		je short L77887
		mov eax, 1h
		jmp short L77889
L77887:
		xor eax, eax
L77889:
		test eax, eax
		je short L778bb
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc20fc
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L778bb:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_stop_sample
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	7347h
_AIL_resume_sample:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L777d7
		cmp edx, 1h
		je short L777be
		cmp dword ptr [L11f928], 0h
		je short L777d7
L777be:
		call L8cb01
		test eax, eax
		jne short L777d7
		call L79a60
		test eax, eax
		je short L777d7
		mov eax, 1h
		jmp short L777d9
L777d7:
		xor eax, eax
L777d9:
		test eax, eax
		je short L7780b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2114
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7780b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_resume_sample
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	7297h
_AIL_end_sample:
		push ebx
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77727
		cmp edx, 1h
		je short L7770e
		cmp dword ptr [L11f928], 0h
		je short L77727
L7770e:
		call L8cb01
		test eax, eax
		jne short L77727
		call L79a60
		test eax, eax
		je short L77727
		mov eax, 1h
		jmp short L77729
L77727:
		xor eax, eax
L77729:
		test eax, eax
		je short L7775b
		mov eax, dword ptr [esp+94h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2130
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7775b:
		mov edi, dword ptr [esp+94h]
		push edi
		call _AIL_API_end_sample
		mov ebp, dword ptr [L11f920]
		dec ebp
		add esp, 4h
		mov dword ptr [L11f920], ebp
		add esp, 84h
		pop ebp
		pop edi
		pop ebx
		ret
		org	71d7h
_AIL_set_sample_playback_rate:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77667
		cmp edx, 1h
		je short L7764e
		cmp dword ptr [L11f928], 0h
		je short L77667
L7764e:
		call L8cb01
		test eax, eax
		jne short L77667
		call L79a60
		test eax, eax
		je short L77667
		mov eax, 1h
		jmp short L77669
L77667:
		xor eax, eax
L77669:
		test eax, eax
		je short L776a9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2148
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L776a9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_sample_playback_rate
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	7117h
_AIL_set_sample_volume:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L775a7
		cmp edx, 1h
		je short L7758e
		cmp dword ptr [L11f928], 0h
		je short L775a7
L7758e:
		call L8cb01
		test eax, eax
		jne short L775a7
		call L79a60
		test eax, eax
		je short L775a7
		mov eax, 1h
		jmp short L775a9
L775a7:
		xor eax, eax
L775a9:
		test eax, eax
		je short L775e9
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2170
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L775e9:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_sample_volume
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	7057h
_AIL_set_sample_pan:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L774e7
		cmp edx, 1h
		je short L774ce
		cmp dword ptr [L11f928], 0h
		je short L774e7
L774ce:
		call L8cb01
		test eax, eax
		jne short L774e7
		call L79a60
		test eax, eax
		je short L774e7
		mov eax, 1h
		jmp short L774e9
L774e7:
		xor eax, eax
L774e9:
		test eax, eax
		je short L77529
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc2194
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77529:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_sample_pan
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	6f97h
_AIL_set_sample_loop_count:
		push ebx
		push edi
		push ebp
		sub esp, 88h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77427
		cmp edx, 1h
		je short L7740e
		cmp dword ptr [L11f928], 0h
		je short L77427
L7740e:
		call L8cb01
		test eax, eax
		jne short L77427
		call L79a60
		test eax, eax
		je short L77427
		mov eax, 1h
		jmp short L77429
L77427:
		xor eax, eax
L77429:
		test eax, eax
		je short L77469
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+84h], eax
		mov eax, esp
		push eax
		push offset Lc21b4
		push 2h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L77469:
		mov edi, dword ptr [esp+9ch]
		push edi
		mov ebp, dword ptr [esp+9ch]
		push ebp
		call _AIL_API_set_sample_loop_count
		mov eax, dword ptr [L11f920]
		dec eax
		add esp, 8h
		mov dword ptr [L11f920], eax
		add esp, 88h
		pop ebp
		pop edi
		pop ebx
		ret
		org	6ec7h
_AIL_set_sample_loop_block:
		push ebx
		push edi
		push ebp
		sub esp, 8ch
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77357
		cmp edx, 1h
		je short L7733e
		cmp dword ptr [L11f928], 0h
		je short L77357
L7733e:
		call L8cb01
		test eax, eax
		jne short L77357
		call L79a60
		test eax, eax
		je short L77357
		mov eax, 1h
		jmp short L77359
L77357:
		xor eax, eax
L77359:
		test eax, eax
		je short L773a7
		mov eax, dword ptr [esp+9ch]
		mov dword ptr [esp+80h], eax
		mov eax, dword ptr [esp+0a0h]
		mov dword ptr [esp+84h], eax
		mov eax, dword ptr [esp+0a4h]
		mov dword ptr [esp+88h], eax
		mov eax, esp
		push eax
		push offset Lc21dc
		push 3h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L773a7:
		mov edi, dword ptr [esp+0a4h]
		push edi
		mov ebp, dword ptr [esp+0a4h]
		push ebp
		mov eax, dword ptr [esp+0a4h]
		push eax
		call _AIL_API_set_sample_loop_block
		mov edx, dword ptr [L11f920]
		dec edx
		add esp, 0ch
		mov dword ptr [L11f920], edx
		add esp, 8ch
		pop ebp
		pop edi
		pop ebx
		ret
		org	6dc7h
_AIL_sample_status:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77258
		cmp edx, 1h
		je short L7723f
		cmp dword ptr [L11f928], 0h
		je short L77258
L7723f:
		call L8cb01
		test eax, eax
		jne short L77258
		call L79a60
		test eax, eax
		je short L77258
		mov eax, 1h
		jmp short L7725a
L77258:
		xor eax, eax
L7725a:
		test eax, eax
		je short L7728c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2208
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7728c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sample_status
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L772e7
		cmp dword ptr [L11f920], 1h
		je short L772ba
		cmp dword ptr [L11f928], 0h
		je short L772e7
L772ba:
		call L8cb01
		test eax, eax
		jne short L772e7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L772e7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6cc7h
_AIL_sample_playback_rate:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77158
		cmp edx, 1h
		je short L7713f
		cmp dword ptr [L11f928], 0h
		je short L77158
L7713f:
		call L8cb01
		test eax, eax
		jne short L77158
		call L79a60
		test eax, eax
		je short L77158
		mov eax, 1h
		jmp short L7715a
L77158:
		xor eax, eax
L7715a:
		test eax, eax
		je short L7718c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2224
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7718c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sample_playback_rate
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L771e7
		cmp dword ptr [L11f920], 1h
		je short L771ba
		cmp dword ptr [L11f928], 0h
		je short L771e7
L771ba:
		call L8cb01
		test eax, eax
		jne short L771e7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L771e7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	6bc7h
_AIL_sample_volume:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 84h
		mov edx, dword ptr [L11f920]
		inc edx
		mov ebx, dword ptr [L11f924]
		mov dword ptr [L11f920], edx
		test ebx, ebx
		je short L77058
		cmp edx, 1h
		je short L7703f
		cmp dword ptr [L11f928], 0h
		je short L77058
L7703f:
		call L8cb01
		test eax, eax
		jne short L77058
		call L79a60
		test eax, eax
		je short L77058
		mov eax, 1h
		jmp short L7705a
L77058:
		xor eax, eax
L7705a:
		test eax, eax
		je short L7708c
		mov eax, dword ptr [esp+98h]
		mov dword ptr [esp+80h], eax
		mov eax, esp
		push eax
		push offset Lc2248
		push 1h
		lea eax, dword ptr [esp+8ch]
		push eax
		call dword ptr [Lcf9ac]
		mov eax, esp
		push eax
		call L79e30
L7708c:
		mov edi, dword ptr [esp+98h]
		push edi
		call _AIL_API_sample_volume
		mov ebp, dword ptr [L11f924]
		add esp, 4h
		mov ebx, eax
		test ebp, ebp
		je short L770e7
		cmp dword ptr [L11f920], 1h
		je short L770ba
		cmp dword ptr [L11f928], 0h
		je short L770e7
L770ba:
		call L8cb01
		test eax, eax
		jne short L770e7
		mov eax, dword ptr [L11f920]
		add eax, 0eh
		push eax
		push offset Lcf9b8
		mov ecx, dword ptr [L11f930]
		push ecx
		call L8cd93
		add esp, 0ch
		mov eax, ebx
		call L79de0
L770e7:
		mov esi, dword ptr [L11f920]
		dec esi
		mov eax, ebx
		mov dword ptr [L11f920], esi
		add esp, 84h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9b57h
_AIL_API_set_driver_directory:
		push ebx
		push esi
		push edi
		mov esi, dword ptr [esp+10h]
		test esi, esi
		jne short L79fb5
		xor bh, bh
		mov byte ptr [Lcf9d8], bh
		jmp short L79ffb
L79fb5:
		mov edi, offset Lcf9d8
		mov edx, edi
L79fbc:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L79fbc
		mov edi, offset Lcf9d8
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		test ecx, ecx
		je short L79ffb
		mov ah, byte ptr [ecx+Lcf9d7]
		cmp ah, 5ch
		je short L79ffb
		cmp ah, 3ah
		je short L79ffb
		mov dh, 5ch
		xor bl, bl
		mov byte ptr [ecx+Lcf9d8], dh
		mov byte ptr [ecx+Lcf9d9], bl
L79ffb:
		mov eax, offset Lcf9d8
		pop edi
		pop esi
		pop ebx
		ret
		org	9aa7h
L79ef0:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Lcfadc], 0h
		je short L79f73
		push offset L79ef0
		push offset L7abe0
		call _AIL_vmm_unlock_range
		add esp, 8h
		push 40h
		push offset L11f934
		call _AIL_vmm_unlock
		add esp, 8h
		push 50h
		push offset L11fa74
		call _AIL_vmm_unlock
		add esp, 8h
		push 100h
		push offset _AIL_error
		call _AIL_vmm_unlock
		add esp, 8h
		push 18h
		push offset L11fac4
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset Lcfad8
		call _AIL_vmm_unlock
		add esp, 8h
		push 4h
		push offset L11fadc
		xor ebx, ebx
		call _AIL_vmm_unlock
		add esp, 8h
		mov dword ptr [Lcfadc], ebx
L79f73:
		pop edx
		pop ecx
		pop ebx
		ret
		org	9b37h
_AIL_API_delay:
		push ebx
		mov ebx, dword ptr [esp+8h]
		shl ebx, 4h
		call L8c25e
		add ebx, eax
L79f8f:
		call L8c25e
		cmp eax, ebx
		jb short L79f8f
		pop ebx
		ret
		org	0a797h
L7abe0:
		push ebx
		push ecx
		push edx
		cmp dword ptr [Lcfadc], 0h
		jne short L7ac66
		push offset L79ef0
		push offset L7abe0
		call _AIL_vmm_lock_range
		add esp, 8h
		push 40h
		push offset L11f934
		call _AIL_vmm_lock
		add esp, 8h
		push 50h
		push offset L11fa74
		call _AIL_vmm_lock
		add esp, 8h
		push 100h
		push offset _AIL_error
		call _AIL_vmm_lock
		add esp, 8h
		push 18h
		push offset L11fac4
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset Lcfad8
		call _AIL_vmm_lock
		add esp, 8h
		push 4h
		push offset L11fadc
		mov ebx, 1h
		call _AIL_vmm_lock
		add esp, 8h
		mov dword ptr [Lcfadc], ebx
L7ac66:
		pop edx
		pop ecx
		pop ebx
		ret
		org	0a737h
L7ab80:
		push esi
		push edi
		cmp dword ptr [Lcfad8], 0h
		jne short L7abcc
		mov dword ptr [Lcfad8], 1h
		call L79410
		push 0h
		push 0h
		push 302h
		mov ecx, dword ptr [esp+18h]
		push ecx
		mov dword ptr [L11fadc], eax
		call _AIL_call_driver
		add esp, 10h
		mov esi, dword ptr [L11fadc]
		push esi
		xor edi, edi
		call L79400
		add esp, 4h
		mov dword ptr [Lcfad8], edi
L7abcc:
		pop edi
		pop esi
		ret 4h
		org	0a697h
L7aae0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 8h
		mov ebx, dword ptr [esp+20h]
		mov ecx, 1h
		mov ebp, dword ptr [esp+1ch]
		xor edx, edx
		xor esi, esi
		mov dword ptr [esp+4h], edx
		mov dword ptr [esp], ecx
		jmp short L7ab48
L7ab01:
		mov dl, byte ptr [ebp+0h]
		cmp dl, 61h
		jb short L7ab11
		cmp dl, 7ah
		ja short L7ab11
		sub dl, 20h
L7ab11:
		cmp dl, 2dh
		jne short L7ab1b
		neg dword ptr [esp]
		jmp short L7ab46
L7ab1b:
		cmp dl, 20h
		je short L7ab46
		xor eax, eax
		test ebx, ebx
		jle short L7ab42
L7ab26:
		cmp dl, byte ptr [eax+Lc323c]
		jne short L7ab3d
		mov ecx, dword ptr [esp+4h]
		imul ecx, ebx
		add ecx, eax
		mov dword ptr [esp+4h], ecx
		jmp short L7ab42
L7ab3d:
		inc eax
		cmp eax, ebx
		jl short L7ab26
L7ab42:
		cmp eax, ebx
		je short L7ab5c
L7ab46:
		inc ebp
		inc esi
L7ab48:
		mov edi, dword ptr [esp+1ch]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		cmp esi, ecx
		jb short L7ab01
L7ab5c:
		mov ebp, dword ptr [esp+24h]
		test ebp, ebp
		je short L7ab6d
		mov eax, dword ptr [esp+1ch]
		add eax, esi
		mov dword ptr [ebp+0h], eax
L7ab6d:
		mov eax, dword ptr [esp+4h]
		imul eax, dword ptr [esp]
		add esp, 8h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	0a177h
L7a5c0:
		push ebx
		push esi
		push edi
		push ebp
		sub esp, 378h
		mov ebp, dword ptr [esp+390h]
		mov ecx, 118h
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
		mov ecx, 18h
		mov al, 0ffh
		lea edi, dword ptr [esp+100h]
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
		push ebp
		call L8ccdb
		add esp, 8h
		mov dword ptr [esp+374h], eax
		cmp eax, 0ffffffffh
		jne short L7a69a
		cmp byte ptr [Lcf9d8], 0h
		jne short L7a641
		xor edi, edi
		jmp near ptr L7aa4d
L7a641:
		mov esi, offset Lcf9d8
		lea edi, dword ptr [esp+224h]
		mov edx, edi
L7a64f:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a64f
		lea edi, dword ptr [esp+224h]
		mov esi, ebp
		cld
		mov ecx, 0ffffffffh
		mov edx, edi
		xor eax, eax
		repne scasb
		dec edi
L7a66f:
		lodsb
		stosb
		test al, 0ffh
		jne short L7a66f
		push 0h
		lea eax, dword ptr [esp+228h]
		push eax
		call L8ccdb
		add esp, 8h
		mov dword ptr [esp+374h], eax
		cmp eax, 0ffffffffh
		jne short L7a69a
		xor edi, edi
		jmp near ptr L7aa4d
L7a69a:
		mov edx, 10ch
		xor ebx, ebx
		mov dword ptr [esp+118h], edx
		mov dword ptr [esp+11ch], ebx
L7a6af:
		mov ecx, 50h
		lea ebx, dword ptr [esp+324h]
		lea edx, dword ptr [esp+118h]
		mov eax, dword ptr [esp+374h]
		call L7aa60
		test eax, eax
		je near ptr L7a9da
		lea edi, dword ptr [esp+324h]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		lea edx, dword ptr [ecx-1h]
		test edx, edx
		jl short L7a708
L7a6f0:
		cmp byte ptr [esp+edx*1+324h], 20h
		jne short L7a708
		dec edx
		xor bl, bl
		mov byte ptr [esp+edx*1+325h], bl
		test edx, edx
		jge short L7a6f0
L7a708:
		xor edx, edx
		jmp short L7a717
L7a70c:
		cmp byte ptr [esp+edx*1+324h], 20h
		jne short L7a72e
		inc edx
L7a717:
		lea edi, dword ptr [esp+324h]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		cmp edx, ecx
		jb short L7a70c
L7a72e:
		lea ebx, dword ptr [esp+324h]
		add ebx, edx
		jmp short L7a744
L7a739:
		cmp byte ptr [esp+edx*1+324h], 20h
		je short L7a75b
		inc edx
L7a744:
		lea edi, dword ptr [esp+324h]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		cmp edx, ecx
		jb short L7a739
L7a75b:
		lea eax, dword ptr [esp+324h]
		lea esi, dword ptr [eax+edx*1]
		jmp short L7a772
L7a767:
		cmp byte ptr [esp+edx*1+324h], 20h
		jne short L7a789
		inc edx
L7a772:
		lea edi, dword ptr [esp+324h]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		cmp edx, ecx
		jb short L7a767
L7a789:
		lea edi, dword ptr [esp+324h]
		lea ebp, dword ptr [esp+324h]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		add ebp, edx
		cmp edx, ecx
		jae near ptr L7a6af
		mov byte ptr [esi], 0h
		cmp byte ptr [ebx], 3bh
		je near ptr L7a6af
		mov ecx, 7h
		mov esi, offset Lc3250
		mov edi, ebx
L7a7c5:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a7d3
		cmp al, 7ah
		ja short L7a7d3
		sub al, 20h
L7a7d3:
		cmp ah, 61h
		jb short L7a7e0
		cmp ah, 7ah
		ja short L7a7e0
		sub ah, 20h
L7a7e0:
		cmp al, ah
		jne short L7a7ef
		cmp al, 0h
		je short L7a7ef
		dec ecx
		je short L7a7ef
		inc esi
		inc edi
		jmp short L7a7c5
L7a7ef:
		setne al
		jbe short L7a7f6
		neg al
L7a7f6:
		test al, al
		jne short L7a814
		lea edi, dword ptr [esp+80h]
		mov esi, ebp
		mov edx, edi
L7a805:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a805
		jmp near ptr L7a6af
L7a814:
		mov ecx, 7h
		mov esi, offset Lc3258
		mov edi, ebx
L7a820:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a82e
		cmp al, 7ah
		ja short L7a82e
		sub al, 20h
L7a82e:
		cmp ah, 61h
		jb short L7a83b
		cmp ah, 7ah
		ja short L7a83b
		sub ah, 20h
L7a83b:
		cmp al, ah
		jne short L7a84a
		cmp al, 0h
		je short L7a84a
		dec ecx
		je short L7a84a
		inc esi
		inc edi
		jmp short L7a820
L7a84a:
		setne al
		jbe short L7a851
		neg al
L7a851:
		test al, al
		jne short L7a86a
		mov edi, esp
		mov esi, ebp
		mov edx, edi
L7a85b:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a85b
		jmp near ptr L7a6af
L7a86a:
		mov ecx, 8h
		mov esi, offset Lc3260
		mov edi, ebx
L7a876:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a884
		cmp al, 7ah
		ja short L7a884
		sub al, 20h
L7a884:
		cmp ah, 61h
		jb short L7a891
		cmp ah, 7ah
		ja short L7a891
		sub ah, 20h
L7a891:
		cmp al, ah
		jne short L7a8a0
		cmp al, 0h
		je short L7a8a0
		dec ecx
		je short L7a8a0
		inc esi
		inc edi
		jmp short L7a876
L7a8a0:
		setne al
		jbe short L7a8a7
		neg al
L7a8a7:
		test al, al
		jne short L7a8c5
		push 0h
		push 10h
		push ebp
		call L7aae0
		add esp, 0ch
		mov word ptr [esp+100h], ax
		jmp near ptr L7a6af
L7a8c5:
		mov ecx, 4h
		mov esi, offset Lc3268
		mov edi, ebx
L7a8d1:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a8df
		cmp al, 7ah
		ja short L7a8df
		sub al, 20h
L7a8df:
		cmp ah, 61h
		jb short L7a8ec
		cmp ah, 7ah
		ja short L7a8ec
		sub ah, 20h
L7a8ec:
		cmp al, ah
		jne short L7a8fb
		cmp al, 0h
		je short L7a8fb
		dec ecx
		je short L7a8fb
		inc esi
		inc edi
		jmp short L7a8d1
L7a8fb:
		setne al
		jbe short L7a902
		neg al
L7a902:
		test al, al
		jne short L7a920
		push 0h
		push 0ah
		push ebp
		call L7aae0
		add esp, 0ch
		mov word ptr [esp+102h], ax
		jmp near ptr L7a6af
L7a920:
		mov ecx, 0ah
		mov esi, offset Lc326c
		mov edi, ebx
L7a92c:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a93a
		cmp al, 7ah
		ja short L7a93a
		sub al, 20h
L7a93a:
		cmp ah, 61h
		jb short L7a947
		cmp ah, 7ah
		ja short L7a947
		sub ah, 20h
L7a947:
		cmp al, ah
		jne short L7a956
		cmp al, 0h
		je short L7a956
		dec ecx
		je short L7a956
		inc esi
		inc edi
		jmp short L7a92c
L7a956:
		setne al
		jbe short L7a95d
		neg al
L7a95d:
		test al, al
		jne short L7a97b
		push 0h
		push 0ah
		push ebp
		call L7aae0
		add esp, 0ch
		mov word ptr [esp+104h], ax
		jmp near ptr L7a6af
L7a97b:
		mov ecx, 0bh
		mov esi, offset Lc3278
		mov edi, ebx
L7a987:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a995
		cmp al, 7ah
		ja short L7a995
		sub al, 20h
L7a995:
		cmp ah, 61h
		jb short L7a9a2
		cmp ah, 7ah
		ja short L7a9a2
		sub ah, 20h
L7a9a2:
		cmp al, ah
		jne short L7a9b1
		cmp al, 0h
		je short L7a9b1
		dec ecx
		je short L7a9b1
		inc esi
		inc edi
		jmp short L7a987
L7a9b1:
		setne al
		jbe short L7a9b8
		neg al
L7a9b8:
		test al, al
		jne near ptr L7a6af
		push 0h
		push 0ah
		push ebp
		call L7aae0
		add esp, 0ch
		mov word ptr [esp+106h], ax
		jmp near ptr L7a6af
L7a9da:
		mov ecx, dword ptr [esp+374h]
		push ecx
		call L8ce05
		add esp, 4h
		lea edi, dword ptr [esp+80h]
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		test ecx, ecx
		je short L7aa13
		mov edi, esp
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		test ecx, ecx
		jne short L7aa38
L7aa13:
		mov esi, offset Lc3284
		mov edi, offset _AIL_error
		mov edx, edi
L7aa1f:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7aa1f
		xor edi, edi
		mov eax, edi
		add esp, 378h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7aa38:
		mov ecx, 46h
		mov edi, dword ptr [esp+38ch]
		mov esi, esp
		rep movsd
		mov edi, 1h
L7aa4d:
		mov eax, edi
		add esp, 378h
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	0a617h
L7aa60:
		push esi
		push edi
		push ebp
		sub esp, 4h
		mov dword ptr [esp], eax
		mov esi, edx
		mov edi, ebx
		mov ebp, ecx
		xor ebx, ebx
		test ecx, ecx
		jbe short L7aac7
L7aa75:
		cmp dword ptr [esi+4h], 0h
		jne short L7aa9f
		lea eax, dword ptr [esi+0ch]
		mov dword ptr [esi+8h], eax
		mov eax, dword ptr [esi]
		sub eax, 0ch
		push eax
		mov eax, dword ptr [esi+8h]
		push eax
		mov eax, dword ptr [esp+8h]
		push eax
		call L8cd51
		add esp, 0ch
		mov dword ptr [esi+4h], eax
		test eax, eax
		je short L7aac7
L7aa9f:
		mov ecx, dword ptr [esi+4h]
		dec ecx
		mov eax, dword ptr [esi+8h]
		mov dword ptr [esi+4h], ecx
		mov dl, byte ptr [eax]
		cmp dl, 0dh
		je short L7aac0
		inc ebx
		cmp dl, 0ah
		jne short L7aabc
		inc eax
		mov dword ptr [esi+8h], eax
		jmp short L7aac7
L7aabc:
		inc edi
		mov byte ptr [edi-1h], dl
L7aac0:
		inc dword ptr [esi+8h]
		cmp ebx, ebp
		jb short L7aa75
L7aac7:
		mov eax, ebx
		mov byte ptr [edi], 0h
		add esp, 4h
		pop ebp
		pop edi
		pop esi
		ret
		org	0a157h
_AIL_API_set_preference:
		push ebx
		mov eax, dword ptr [esp+8h]
		mov ebx, dword ptr [esp+0ch]
		mov edx, dword ptr [eax*4+L11fa74]
		mov dword ptr [eax*4+L11fa74], ebx
		mov eax, edx
		pop ebx
		ret
		org	0a147h
L7a590:
		mov eax, offset _AIL_error
		ret
		org	9e67h
_AIL_API_install_driver:
		push ebx
		push esi
		push edi
		push ebp
		mov esi, dword ptr [esp+18h]
		push 2ch
		call L703e0
		mov ebp, eax
		add esp, 4h
		test eax, eax
		jne short L7a2e5
		mov esi, offset Lc329c
		mov edi, offset _AIL_error
		mov edx, edi
L7a2d4:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a2d4
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7a2e5:
		add eax, 4h
		push eax
		mov ebx, ebp
		push ebx
		mov dword ptr [eax+8h], esi
		lea eax, dword ptr [ebx+8h]
		push eax
		lea eax, dword ptr [esi+0fh]
		shr eax, 4h
		push eax
		call L70320
		add esp, 10h
		test eax, eax
		jne short L7a32c
		mov esi, offset Lc32c8
		mov edi, offset _AIL_error
		mov edx, edi
L7a312:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a312
		push ebx
		call L703b0
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7a32c:
		mov ecx, esi
		mov edi, dword ptr [ebx+8h]
		mov esi, dword ptr [esp+14h]
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		mov eax, ebp
		mov edx, ebp
		mov ecx, 7h
		mov eax, dword ptr [eax+8h]
		mov esi, offset Lc32e4
		mov edi, eax
		mov dword ptr [edx+10h], eax
L7a359:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a367
		cmp al, 7ah
		ja short L7a367
		sub al, 20h
L7a367:
		cmp ah, 61h
		jb short L7a374
		cmp ah, 7ah
		ja short L7a374
		sub ah, 20h
L7a374:
		cmp al, ah
		jne short L7a383
		cmp al, 0h
		je short L7a383
		dec ecx
		je short L7a383
		inc esi
		inc edi
		jmp short L7a359
L7a383:
		setne al
		jbe short L7a38a
		neg al
L7a38a:
		test al, al
		jne short L7a39a
		mov dword ptr [edx+14h], 0h
		jmp near ptr L7a41e
L7a39a:
		mov ecx, 7h
		mov esi, offset Lc32ec
		mov edi, dword ptr [edx+10h]
L7a3a7:
		mov al, byte ptr [esi]
		mov ah, byte ptr [edi]
		cmp al, 61h
		jb short L7a3b5
		cmp al, 7ah
		ja short L7a3b5
		sub al, 20h
L7a3b5:
		cmp ah, 61h
		jb short L7a3c2
		cmp ah, 7ah
		ja short L7a3c2
		sub ah, 20h
L7a3c2:
		cmp al, ah
		jne short L7a3d1
		cmp al, 0h
		je short L7a3d1
		dec ecx
		je short L7a3d1
		inc esi
		inc edi
		jmp short L7a3a7
L7a3d1:
		setne al
		jbe short L7a3d8
		neg al
L7a3d8:
		test al, al
		je short L7a417
		mov esi, offset Lc32f4
		mov edi, offset _AIL_error
		mov edx, edi
L7a3e8:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a3e8
		mov eax, ebp
		mov ecx, dword ptr [eax+4h]
		push ecx
		mov esi, dword ptr [eax]
		push esi
		mov edi, dword ptr [eax+8h]
		push edi
		call L702e0
		add esp, 0ch
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7a417:
		mov dword ptr [edx+14h], 1h
L7a41e:
		xor edx, edx
		xor esi, esi
L7a422:
		cmp dword ptr [esi+L11f934], 0h
		jne short L7a43a
		mov dword ptr [esi+L11f934], ebp
		mov eax, dword ptr [ebp+10h]
		mov word ptr [eax+32h], dx
		jmp short L7a443
L7a43a:
		inc edx
		add esi, 4h
		cmp edx, 10h
		jb short L7a422
L7a443:
		cmp edx, 10h
		jne short L7a482
		mov esi, offset Lc330c
		mov edi, offset _AIL_error
		mov edx, edi
L7a454:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a454
		mov eax, dword ptr [ebp+4h]
		push eax
		mov edx, dword ptr [ebp+0h]
		push edx
		mov ebx, dword ptr [ebp+8h]
		push ebx
		call L702e0
		add esp, 0ch
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7a482:
		mov eax, dword ptr [ebp+10h]
		mov word ptr [eax+30h], 0h
		mov dword ptr [ebp+18h], 0h
		push 66h
		mov dword ptr [ebp+1ch], 0ffffffffh
		call _AIL_get_real_vect
		mov edx, dword ptr [ebp+10h]
		mov dword ptr [edx+36h], eax
		mov eax, dword ptr [ebp+10h]
		add esp, 4h
		mov ax, word ptr [eax+34h]
		and eax, 0ffffh
		add eax, dword ptr [ebp+0h]
		push eax
		push 66h
		call _AIL_set_real_vect
		add esp, 8h
		push 0h
		push 0h
		push 300h
		mov dword ptr [ebp+24h], 0h
		push ebp
		mov dword ptr [ebp+28h], 0h
		call _AIL_call_driver
		mov eax, dword ptr [ebp+10h]
		mov dx, word ptr [eax+2eh]
		add esp, 10h
		test dx, dx
		jg short L7a4fb
		mov dword ptr [ebp+20h], 0ffffffffh
		jmp near ptr L7a587
L7a4fb:
		push offset L7ab80
		call _AIL_register_timer
		add esp, 4h
		mov dword ptr [ebp+20h], eax
		cmp eax, 0ffffffffh
		jne short L7a55b
		mov esi, offset Lc3324
		mov edi, offset _AIL_error
		mov edx, edi
L7a51c:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		cmp al, 0h
		jne short L7a51c
		mov eax, dword ptr [ebp+10h]
		mov ebx, dword ptr [eax+36h]
		push ebx
		push 66h
		call _AIL_set_real_vect
		add esp, 8h
		mov ecx, dword ptr [ebp+4h]
		push ecx
		mov esi, dword ptr [ebp+0h]
		push esi
		mov edi, dword ptr [ebp+8h]
		push edi
		call L702e0
		add esp, 0ch
		push ebp
		call L703b0
		add esp, 4h
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7a55b:
		push ebp
		push eax
		call _AIL_set_timer_user
		mov eax, dword ptr [ebp+10h]
		mov eax, dword ptr [eax+2ch]
		add esp, 8h
		sar eax, 10h
		push eax
		mov eax, dword ptr [ebp+20h]
		push eax
		call _AIL_set_timer_frequency
		add esp, 8h
		mov edx, dword ptr [ebp+20h]
		push edx
		call _AIL_start_timer
		add esp, 4h
L7a587:
		mov eax, ebp
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9dc7h
_AIL_API_uninstall_driver:
		push ebx
		push esi
		push edi
		push ebp
		mov ebx, dword ptr [esp+14h]
		cmp dword ptr [ebx+24h], 0h
		je short L7a228
		mov ecx, dword ptr [ebx+28h]
		push ecx
		call dword ptr [ebx+24h]
		add esp, 4h
L7a228:
		mov esi, dword ptr [ebx+20h]
		cmp esi, 0ffffffffh
		je short L7a239
		push esi
		call _AIL_release_timer_handle
		add esp, 4h
L7a239:
		cmp dword ptr [ebx+18h], 0h
		je short L7a262
		mov eax, dword ptr [ebx+1ch]
		cmp eax, 0ffffffffh
		je short L7a250
		push eax
		call _AIL_restore_USE16_ISR
		add esp, 4h
L7a250:
		push 0h
		push 0h
		push 306h
		push ebx
		call _AIL_call_driver
		add esp, 10h
L7a262:
		mov eax, dword ptr [ebx+10h]
		mov ecx, dword ptr [eax+36h]
		push ecx
		push 66h
		call _AIL_set_real_vect
		add esp, 8h
		mov esi, dword ptr [ebx+4h]
		push esi
		mov edi, dword ptr [ebx]
		push edi
		mov ebp, dword ptr [ebx+8h]
		push ebp
		call L702e0
		add esp, 0ch
		push ebx
		call L703b0
		add esp, 4h
		xor eax, eax
L7a291:
		cmp ebx, dword ptr [eax+L11f934]
		jne short L7a2a1
		xor ecx, ecx
		mov dword ptr [eax+L11f934], ecx
L7a2a1:
		add eax, 4h
		cmp eax, 40h
		jne short L7a291
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9d17h
_AIL_API_get_IO_environment:
		push ebx
		push esi
		push edi
		push ebp
		mov ebp, dword ptr [esp+14h]
		mov eax, dword ptr [ebp+10h]
		mov edx, dword ptr [eax+12h]
		shr edx, 10h
		mov eax, dword ptr [eax+12h]
		shl edx, 4h
		and eax, 0ffffh
		add eax, edx
		je near ptr L7a1fe
		push eax
		call dword ptr [Lcf9a4]
		mov esi, eax
		test eax, eax
		je short L7a1fe
		mov edi, eax
		mov ecx, 0ffffffffh
		xor eax, eax
		repne scasb
		not ecx
		dec ecx
		mov edx, ecx
		cmp ecx, 7fh
		jle short L7a1ab
		mov edx, 7fh
L7a1ab:
		mov edi, dword ptr [ebp+10h]
		mov ecx, edx
		add edi, 3ah
		mov bl, cl
		shr ecx, 2h
		and bl, 3h
		rep movsd
		mov cl, bl
		rep movsb
		push 0h
		push 0h
		push 303h
		mov eax, dword ptr [ebp+10h]
		push ebp
		mov byte ptr [edx+eax*1+3ah], 0h
		call _AIL_call_driver
		add esp, 10h
		cmp eax, 0ffffffffh
		jne short L7a1e7
		xor eax, eax
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
L7a1e7:
		mov esi, dword ptr [ebp+10h]
		mov ecx, 6h
		mov edi, offset L11fae0
		lea esi, dword ptr [esi+16h]
		mov eax, offset L11fae0
		rep movsd
L7a1fe:
		pop ebp
		pop edi
		pop esi
		pop ebx
		ret
		org	9bf7h
L7a040:
		call L7abe0
		push 0c8h
		push 0h
		call _AIL_set_preference
		add esp, 8h
		push 1h
		push 1h
		call _AIL_set_preference
		add esp, 8h
		push 8000h
		push 2h
		call _AIL_set_preference
		add esp, 8h
		push 64h
		push 3h
		call _AIL_set_preference
		add esp, 8h
		push 10h
		push 4h
		call _AIL_set_preference
		add esp, 8h
		push 64h
		push 5h
		call _AIL_set_preference
		add esp, 8h
		push 28fh
		push 6h
		call _AIL_set_preference
		add esp, 8h
		push 0h
		push 7h
		call _AIL_set_preference
		add esp, 8h
		push 0h
		push 8h
		call _AIL_set_preference
		add esp, 8h
		push 1h
		push 9h
		call _AIL_set_preference
		add esp, 8h
		push 0h
		push 0ah
		call _AIL_set_preference
		add esp, 8h
		push 78h
		push 0bh
		call _AIL_set_preference
		add esp, 8h
		push 8h
		push 0ch
		call _AIL_set_preference
		add esp, 8h
		; push 0x7f
		db	6ah,7fh
		push 0dh
		call _AIL_set_preference
		add esp, 8h
		push 1h
		push 0eh
		call _AIL_set_preference
		add esp, 8h
		push 0h
		push 0fh
		call _AIL_set_preference
		add esp, 8h
		push 2h
		push 10h
		call _AIL_set_preference
		add esp, 8h
		push 1h
		push 11h
		call _AIL_set_preference
		add esp, 8h
		push 1h
		push 12h
		call _AIL_set_preference
		add esp, 8h
		push 0h
		push 13h
		call _AIL_set_preference
		add esp, 8h
		xor eax, eax
L7a140:
		add eax, 4h
		xor edx, edx
		mov dword ptr [eax+L11f930], edx
		cmp eax, 40h
		jne short L7a140
		xor ah, ah
		mov byte ptr [_AIL_error], ah
		jmp near ptr L8c312+262h
		org	9bc7h
L7a010:
		push ebx
		mov ebx, 3ch
L7a016:
		mov eax, dword ptr [ebx+L11f934]
		test eax, eax
		je short L7a029
		push eax
		call _AIL_uninstall_driver
		add esp, 4h
L7a029:
		sub ebx, 4h
		cmp ebx, 0fffffffch
		jne short L7a016
		call _AIL_release_all_timers
		call L8c68a
		pop ebx
		ret
_TEXT		ends
CONST		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Lc1bbc	label	byte
		db	52h,65h,73h,75h,6ch,74h,20h,3dh,20h,25h,64h,0dh,0ah,0h,0h,0h
Lc1bcc	label	byte
		db	52h,65h,73h,75h,6ch,74h,20h,3dh,20h,30h,78h,25h,58h,0dh,0ah,0h
Lc1bdc	label	byte
		db	5bh,25h,2eh,30h,32h,75h,3ah,25h,2eh,30h,32h,75h,3ah,25h,2eh,30h
		db	32h,75h,2eh,25h,2eh,30h,33h,75h,5dh,20h,0h,0h
Lc1bf8	label	byte
		db	20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,0h
Lc1c08	label	byte
		db	0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah
		db	0h,0h,0h,0h
Lc1c1c	label	byte
		db	41h,49h,4ch,5fh,73h,68h,75h,74h,64h,6fh,77h,6eh,28h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc1c30	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,64h,72h,69h,76h,65h,72h,5fh,64h
		db	69h,72h,65h,63h,74h,6fh,72h,79h,28h,25h,73h,29h,0dh,0ah,0h,0h
Lc1c50	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,70h,72h,65h,66h,65h,72h,65h,6eh
		db	63h,65h,28h,25h,64h,2ch,25h,64h,29h,0dh,0ah,0h
Lc1c6c	label	byte
		db	41h,49h,4ch,5fh,67h,65h,74h,5fh,72h,65h,61h,6ch,5fh,76h,65h,63h
		db	74h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc1c88	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,72h,65h,61h,6ch,5fh,76h,65h,63h
		db	74h,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h
Lc1ca8	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,55h,53h,45h,31h,36h,5fh,49h,53h
		db	52h,28h,25h,64h,2ch,30h,78h,25h,58h,2ch,25h,75h,29h,0dh,0ah,0h
Lc1cc8	label	byte
		db	41h,49h,4ch,5fh,72h,65h,73h,74h,6fh,72h,65h,5fh,55h,53h,45h,31h
		db	36h,5fh,49h,53h,52h,28h,25h,64h,29h,0dh,0ah,0h
Lc1ce4	label	byte
		db	41h,49h,4ch,5fh,63h,61h,6ch,6ch,5fh,64h,72h,69h,76h,65h,72h,28h
		db	30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc1d0c	label	byte
		db	41h,49h,4ch,5fh,64h,65h,6ch,61h,79h,28h,25h,64h,29h,0dh,0ah,0h
Lc1d1c	label	byte
		db	41h,49h,4ch,5fh,41h,50h,49h,5fh,72h,65h,61h,64h,5fh,49h,4eh,49h
		db	28h,30h,78h,25h,58h,2ch,25h,73h,29h,0dh,0ah,0h
Lc1d38	label	byte
		db	44h,72h,69h,76h,65h,72h,20h,3dh,20h,25h,73h,0dh,0ah,0h,0h,0h
Lc1d48	label	byte
		db	44h,65h,76h,69h,63h,65h,20h,3dh,20h,25h,73h,0dh,0ah,0h,0h,0h
Lc1d58	label	byte
		db	49h,4fh,20h,20h,20h,20h,20h,3dh,20h,25h,58h,0dh,0ah,0h,0h,0h
Lc1d68	label	byte
		db	49h,52h,51h,20h,20h,20h,20h,3dh,20h,25h,64h,0dh,0ah,0h,0h,0h
Lc1d78	label	byte
		db	44h,4dh,41h,5fh,38h,20h,20h,3dh,20h,25h,64h,0dh,0ah,0h,0h,0h
Lc1d88	label	byte
		db	44h,4dh,41h,5fh,31h,36h,20h,3dh,20h,25h,64h,0dh,0ah,0h,0h,0h
Lc1d98	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,74h,69h,6dh
		db	65h,72h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h
Lc1db4	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,74h,69h,6dh,65h,72h,5fh,75h,73h
		db	65h,72h,28h,25h,75h,2ch,25h,75h,29h,0dh,0ah,0h
Lc1dd0	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,74h,69h,6dh,65h,72h,5fh,70h,65h
		db	72h,69h,6fh,64h,28h,25h,75h,2ch,25h,75h,29h,0dh,0ah,0h,0h,0h
Lc1df0	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,74h,69h,6dh,65h,72h,5fh,66h,72h
		db	65h,71h,75h,65h,6eh,63h,79h,28h,25h,75h,2ch,25h,75h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc1e14	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,74h,69h,6dh,65h,72h,5fh,64h,69h
		db	76h,69h,73h,6fh,72h,28h,25h,75h,2ch,25h,75h,29h,0dh,0ah,0h,0h
Lc1e34	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,74h,65h,72h,72h,75h,70h,74h,5fh,64h,69h
		db	76h,69h,73h,6fh,72h,28h,29h,0dh,0ah,0h,0h,0h
Lc1e50	label	byte
		db	41h,49h,4ch,5fh,73h,74h,61h,72h,74h,5fh,74h,69h,6dh,65h,72h,28h
		db	25h,75h,29h,0dh,0ah,0h,0h,0h
Lc1e68	label	byte
		db	41h,49h,4ch,5fh,73h,74h,61h,72h,74h,5fh,61h,6ch,6ch,5fh,74h,69h
		db	6dh,65h,72h,73h,28h,29h,0dh,0ah,0h,0h,0h,0h
Lc1e84	label	byte
		db	41h,49h,4ch,5fh,73h,74h,6fh,70h,5fh,74h,69h,6dh,65h,72h,28h,25h
		db	75h,29h,0dh,0ah,0h,0h,0h,0h
Lc1e9c	label	byte
		db	41h,49h,4ch,5fh,73h,74h,6fh,70h,5fh,61h,6ch,6ch,5fh,74h,69h,6dh
		db	65h,72h,73h,28h,29h,0dh,0ah,0h
Lc1eb4	label	byte
		db	41h,49h,4ch,5fh,72h,65h,6ch,65h,61h,73h,65h,5fh,74h,69h,6dh,65h
		db	72h,5fh,68h,61h,6eh,64h,6ch,65h,28h,25h,75h,29h,0dh,0ah,0h,0h
Lc1ed4	label	byte
		db	41h,49h,4ch,5fh,72h,65h,6ch,65h,61h,73h,65h,5fh,61h,6ch,6ch,5fh
		db	74h,69h,6dh,65h,72h,73h,28h,29h,0dh,0ah,0h,0h
Lc1ef0	label	byte
		db	41h,49h,4ch,5fh,67h,65h,74h,5fh,49h,4fh,5fh,65h,6eh,76h,69h,72h
		db	6fh,6eh,6dh,65h,6eh,74h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h
Lc1f10	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,64h,72h,69h,76h
		db	65h,72h,28h,30h,78h,25h,58h,2ch,25h,75h,29h,0dh,0ah,0h,0h,0h
Lc1f30	label	byte
		db	41h,49h,4ch,5fh,75h,6eh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,64h,72h
		db	69h,76h,65h,72h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc1f50	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,44h,49h,47h,5fh
		db	49h,4eh,49h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc1f6c	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,44h,49h,47h,5fh
		db	64h,72h,69h,76h,65h,72h,5fh,66h,69h,6ch,65h,28h,25h,73h,2ch,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc1f94	label	byte
		db	41h,49h,4ch,5fh,75h,6eh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,44h,49h
		db	47h,5fh,64h,72h,69h,76h,65h,72h,28h,30h,78h,25h,58h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc1fb8	label	byte
		db	41h,49h,4ch,5fh,61h,6ch,6ch,6fh,63h,61h,74h,65h,5fh,73h,61h,6dh
		db	70h,6ch,65h,5fh,68h,61h,6eh,64h,6ch,65h,28h,30h,78h,25h,58h,29h
		db	0dh,0ah,0h,0h
Lc1fdc	label	byte
		db	41h,49h,4ch,5fh,61h,6ch,6ch,6fh,63h,61h,74h,65h,5fh,66h,69h,6ch
		db	65h,5fh,73h,61h,6dh,70h,6ch,65h,28h,30h,78h,25h,58h,2ch,30h,78h
		db	25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h,0h
Lc2008	label	byte
		db	41h,49h,4ch,5fh,72h,65h,6ch,65h,61h,73h,65h,5fh,73h,61h,6dh,70h
		db	6ch,65h,5fh,68h,61h,6eh,64h,6ch,65h,28h,30h,78h,25h,58h,29h,0dh
		db	0ah,0h,0h,0h
Lc202c	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,69h,74h,5fh,73h,61h,6dh,70h,6ch,65h,28h
		db	30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2044	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,66h
		db	69h,6ch,65h,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,25h,64h
		db	29h,0dh,0ah,0h
Lc2068	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,61h
		db	64h,70h,63h,6dh,5fh,62h,6ch,6fh,63h,6bh,5fh,73h,69h,7ah,65h,28h
		db	30h,78h,25h,58h,2ch,25h,75h,29h,0ah,0h,0h,0h
Lc2094	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,61h
		db	64h,64h,72h,65h,73h,73h,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h
		db	2ch,25h,75h,29h,0dh,0ah,0h,0h
Lc20bc	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,74h
		db	79h,70h,65h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h,75h,29h,0dh
		db	0ah,0h,0h,0h
Lc20e0	label	byte
		db	41h,49h,4ch,5fh,73h,74h,61h,72h,74h,5fh,73h,61h,6dh,70h,6ch,65h
		db	28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc20fc	label	byte
		db	41h,49h,4ch,5fh,73h,74h,6fh,70h,5fh,73h,61h,6dh,70h,6ch,65h,28h
		db	30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2114	label	byte
		db	41h,49h,4ch,5fh,72h,65h,73h,75h,6dh,65h,5fh,73h,61h,6dh,70h,6ch
		db	65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc2130	label	byte
		db	41h,49h,4ch,5fh,65h,6eh,64h,5fh,73h,61h,6dh,70h,6ch,65h,28h,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc2148	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,70h
		db	6ch,61h,79h,62h,61h,63h,6bh,5fh,72h,61h,74h,65h,28h,30h,78h,25h
		db	58h,2ch,25h,64h,29h,0dh,0ah,0h
Lc2170	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,76h
		db	6fh,6ch,75h,6dh,65h,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc2194	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,70h
		db	61h,6eh,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h
Lc21b4	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,6ch
		db	6fh,6fh,70h,5fh,63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h,2ch,25h
		db	64h,29h,0dh,0ah,0h,0h,0h,0h
Lc21dc	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,6ch
		db	6fh,6fh,70h,5fh,62h,6ch,6fh,63h,6bh,28h,30h,78h,25h,6ch,58h,2ch
		db	25h,6ch,64h,2ch,25h,6ch,64h,29h,0dh,0ah,0h,0h
Lc2208	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,73h,74h,61h,74h,75h
		db	73h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc2224	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,70h,6ch,61h,79h,62h
		db	61h,63h,6bh,5fh,72h,61h,74h,65h,28h,30h,78h,25h,58h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc2248	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,76h,6fh,6ch,75h,6dh
		db	65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc2264	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,70h,61h,6eh,28h,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc227c	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,6ch,6fh,6fh,70h,5fh
		db	63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc229c	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,64h,69h,67h,69h,74h,61h,6ch,5fh
		db	6dh,61h,73h,74h,65h,72h,5fh,76h,6fh,6ch,75h,6dh,65h,28h,30h,78h
		db	25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h,0h
Lc22c8	label	byte
		db	41h,49h,4ch,5fh,64h,69h,67h,69h,74h,61h,6ch,5fh,6dh,61h,73h,74h
		db	65h,72h,5fh,76h,6fh,6ch,75h,6dh,65h,28h,30h,78h,25h,58h,29h,0dh
		db	0ah,0h,0h,0h
Lc22ec	label	byte
		db	41h,49h,4ch,5fh,64h,69h,67h,69h,74h,61h,6ch,5fh,63h,6fh,6eh,66h
		db	69h,67h,75h,72h,61h,74h,69h,6fh,6eh,28h,30h,78h,25h,6ch,58h,2ch
		db	30h,78h,25h,6ch,58h,2ch,30h,78h,25h,6ch,58h,2ch,30h,78h,25h,6ch
		db	58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2324	label	byte
		db	52h,65h,73h,75h,6ch,74h,20h,3dh,20h,25h,6ch,64h,2ch,20h,25h,6ch
		db	58h,2ch,20h,25h,73h,0dh,0ah,0h
Lc233c	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,44h,49h,47h,5fh
		db	64h,72h,69h,76h,65h,72h,5fh,69h,6dh,61h,67h,65h,28h,30h,78h,25h
		db	58h,2ch,25h,75h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc236c	label	byte
		db	41h,49h,4ch,5fh,6dh,69h,6eh,69h,6dh,75h,6dh,5fh,73h,61h,6dh,70h
		db	6ch,65h,5fh,62h,75h,66h,66h,65h,72h,5fh,73h,69h,7ah,65h,28h,30h
		db	78h,25h,58h,2ch,25h,64h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h,0h
Lc239c	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,62h,75h,66h,66h,65h
		db	72h,5fh,72h,65h,61h,64h,79h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc23bc	label	byte
		db	41h,49h,4ch,5fh,6ch,6fh,61h,64h,5fh,73h,61h,6dh,70h,6ch,65h,5fh
		db	62h,75h,66h,66h,65h,72h,28h,30h,78h,25h,58h,2ch,25h,75h,2ch,30h
		db	78h,25h,58h,2ch,25h,75h,29h,0dh,0ah,0h,0h,0h
Lc23e8	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,62h,75h,66h,66h,65h
		db	72h,5fh,69h,6eh,66h,6fh,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h
		db	2ch,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,30h,78h,25h,58h,29h
		db	0dh,0ah,0h,0h
Lc241c	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,70h
		db	6fh,73h,69h,74h,69h,6fh,6eh,28h,30h,78h,25h,58h,2ch,25h,75h,29h
		db	0dh,0ah,0h,0h
Lc2440	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,70h,6fh,73h,69h,74h
		db	69h,6fh,6eh,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc245c	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,53h,4fh,42h
		db	5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h,58h,2ch,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc2484	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,45h,4fh,42h
		db	5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h,58h,2ch,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc24ac	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,45h,4fh,53h
		db	5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h,58h,2ch,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc24d4	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,45h,4fh,46h
		db	5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h,58h,2ch,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc24fc	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,61h,6dh,70h,6ch,65h,5fh,75h
		db	73h,65h,72h,5fh,64h,61h,74h,61h,28h,30h,78h,25h,58h,2ch,25h,75h
		db	2ch,25h,64h,29h,0dh,0ah,0h,0h
Lc2524	label	byte
		db	41h,49h,4ch,5fh,73h,61h,6dh,70h,6ch,65h,5fh,75h,73h,65h,72h,5fh
		db	64h,61h,74h,61h,28h,30h,78h,25h,58h,2ch,25h,75h,29h,0dh,0ah,0h
Lc2544	label	byte
		db	41h,49h,4ch,5fh,61h,63h,74h,69h,76h,65h,5fh,73h,61h,6dh,70h,6ch
		db	65h,5fh,63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2564	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,4dh,44h,49h,5fh
		db	49h,4eh,49h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2580	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,4dh,44h,49h,5fh
		db	64h,72h,69h,76h,65h,72h,5fh,66h,69h,6ch,65h,28h,25h,73h,2ch,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc25a8	label	byte
		db	41h,49h,4ch,5fh,75h,6eh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,4dh,44h
		db	49h,5fh,64h,72h,69h,76h,65h,72h,28h,30h,78h,25h,58h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc25cc	label	byte
		db	41h,49h,4ch,5fh,61h,6ch,6ch,6fh,63h,61h,74h,65h,5fh,73h,65h,71h
		db	75h,65h,6eh,63h,65h,5fh,68h,61h,6eh,64h,6ch,65h,28h,30h,78h,25h
		db	58h,29h,0dh,0ah,0h,0h,0h,0h
Lc25f4	label	byte
		db	41h,49h,4ch,5fh,72h,65h,6ch,65h,61h,73h,65h,5fh,73h,65h,71h,75h
		db	65h,6eh,63h,65h,5fh,68h,61h,6eh,64h,6ch,65h,28h,30h,78h,25h,58h
		db	29h,0dh,0ah,0h
Lc2618	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,69h,74h,5fh,73h,65h,71h,75h,65h,6eh,63h
		db	65h,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,25h,64h,29h,0dh
		db	0ah,0h,0h,0h
Lc263c	label	byte
		db	41h,49h,4ch,5fh,73h,74h,61h,72h,74h,5fh,73h,65h,71h,75h,65h,6eh
		db	63h,65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h
Lc2658	label	byte
		db	41h,49h,4ch,5fh,73h,74h,6fh,70h,5fh,73h,65h,71h,75h,65h,6eh,63h
		db	65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc2674	label	byte
		db	41h,49h,4ch,5fh,72h,65h,73h,75h,6dh,65h,5fh,73h,65h,71h,75h,65h
		db	6eh,63h,65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2690	label	byte
		db	41h,49h,4ch,5fh,65h,6eh,64h,5fh,73h,65h,71h,75h,65h,6eh,63h,65h
		db	28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc26ac	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,65h,71h,75h,65h,6eh,63h,65h
		db	5fh,74h,65h,6dh,70h,6fh,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h
		db	64h,29h,0dh,0ah,0h,0h,0h,0h
Lc26d4	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,65h,71h,75h,65h,6eh,63h,65h
		db	5fh,76h,6fh,6ch,75h,6dh,65h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch
		db	25h,64h,29h,0dh,0ah,0h,0h,0h
Lc26fc	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,65h,71h,75h,65h,6eh,63h,65h
		db	5fh,6ch,6fh,6fh,70h,5fh,63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h
		db	2ch,25h,64h,29h,0dh,0ah,0h,0h
Lc2724	label	byte
		db	41h,49h,4ch,5fh,73h,65h,71h,75h,65h,6eh,63h,65h,5fh,73h,74h,61h
		db	74h,75h,73h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2740	label	byte
		db	41h,49h,4ch,5fh,73h,65h,71h,75h,65h,6eh,63h,65h,5fh,74h,65h,6dh
		db	70h,6fh,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h
Lc275c	label	byte
		db	41h,49h,4ch,5fh,73h,65h,71h,75h,65h,6eh,63h,65h,5fh,76h,6fh,6ch
		db	75h,6dh,65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2778	label	byte
		db	41h,49h,4ch,5fh,73h,65h,71h,75h,65h,6eh,63h,65h,5fh,6ch,6fh,6fh
		db	70h,5fh,63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2798	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,58h,4dh,49h,44h,49h,5fh,6dh,61h
		db	73h,74h,65h,72h,5fh,76h,6fh,6ch,75h,6dh,65h,28h,30h,78h,25h,58h
		db	2ch,25h,64h,29h,0dh,0ah,0h,0h
Lc27c0	label	byte
		db	41h,49h,4ch,5fh,58h,4dh,49h,44h,49h,5fh,6dh,61h,73h,74h,65h,72h
		db	5fh,76h,6fh,6ch,75h,6dh,65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc27e0	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,4dh,44h,49h,5fh
		db	64h,72h,69h,76h,65h,72h,5fh,69h,6dh,61h,67h,65h,28h,30h,78h,25h
		db	58h,2ch,25h,75h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2810	label	byte
		db	41h,49h,4ch,5fh,4dh,44h,49h,5fh,64h,72h,69h,76h,65h,72h,5fh,74h
		db	79h,70h,65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc282c	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,47h,54h,4ch,5fh,66h,69h,6ch,65h
		db	6eh,61h,6dh,65h,5fh,70h,72h,65h,66h,69h,78h,28h,25h,73h,29h,0dh
		db	0ah,0h,0h,0h
Lc2850	label	byte
		db	41h,49h,4ch,5fh,74h,69h,6dh,62h,72h,65h,5fh,73h,74h,61h,74h,75h
		db	73h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h,64h,29h,0dh,0ah,0h
Lc2870	label	byte
		db	41h,49h,4ch,5fh,69h,6eh,73h,74h,61h,6ch,6ch,5fh,74h,69h,6dh,62h
		db	72h,65h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h,64h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc2894	label	byte
		db	41h,49h,4ch,5fh,70h,72h,6fh,74h,65h,63h,74h,5fh,74h,69h,6dh,62h
		db	72h,65h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h,64h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc28b8	label	byte
		db	41h,49h,4ch,5fh,75h,6eh,70h,72h,6fh,74h,65h,63h,74h,5fh,74h,69h
		db	6dh,62h,72h,65h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h,64h,29h
		db	0dh,0ah,0h,0h
Lc28dc	label	byte
		db	41h,49h,4ch,5fh,61h,63h,74h,69h,76h,65h,5fh,73h,65h,71h,75h,65h
		db	6eh,63h,65h,5fh,63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h,29h,0dh
		db	0ah,0h,0h,0h
Lc2900	label	byte
		db	41h,49h,4ch,5fh,63h,6fh,6eh,74h,72h,6fh,6ch,6ch,65h,72h,5fh,76h
		db	61h,6ch,75h,65h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h,64h,29h
		db	0dh,0ah,0h,0h
Lc2924	label	byte
		db	41h,49h,4ch,5fh,63h,68h,61h,6eh,6eh,65h,6ch,5fh,6eh,6fh,74h,65h
		db	73h,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h,0h
Lc2944	label	byte
		db	41h,49h,4ch,5fh,73h,65h,71h,75h,65h,6eh,63h,65h,5fh,70h,6fh,73h
		db	69h,74h,69h,6fh,6eh,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch
		db	30h,78h,25h,58h,29h,0dh,0ah,0h
Lc296c	label	byte
		db	52h,65h,73h,75h,6ch,74h,20h,3dh,20h,25h,64h,3ah,25h,64h,0dh,0ah
		db	0h,0h,0h,0h
Lc2980	label	byte
		db	41h,49h,4ch,5fh,62h,72h,61h,6eh,63h,68h,5fh,69h,6eh,64h,65h,78h
		db	28h,30h,78h,25h,58h,2ch,25h,75h,29h,0dh,0ah,0h
Lc299c	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,70h,72h,65h
		db	66h,69h,78h,5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h
		db	58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc29c8	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,74h,72h,69h
		db	67h,67h,65h,72h,5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h
		db	25h,58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h
Lc29f4	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,73h,65h,71h
		db	75h,65h,6eh,63h,65h,5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h
		db	78h,25h,58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2a20	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,62h,65h,61h
		db	74h,5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h,58h,2ch
		db	30h,78h,25h,58h,29h,0dh,0ah,0h
Lc2a48	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,65h,76h,65h
		db	6eh,74h,5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h,58h
		db	2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2a74	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,74h,69h,6dh
		db	62h,72h,65h,5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h
		db	58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc2aa0	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,65h,71h,75h,65h,6eh,63h,65h
		db	5fh,75h,73h,65h,72h,5fh,64h,61h,74h,61h,28h,30h,78h,25h,58h,2ch
		db	25h,75h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h,0h
Lc2acc	label	byte
		db	41h,49h,4ch,5fh,73h,65h,71h,75h,65h,6eh,63h,65h,5fh,75h,73h,65h
		db	72h,5fh,64h,61h,74h,61h,28h,30h,78h,25h,58h,2ch,25h,75h,29h,0dh
		db	0ah,0h,0h,0h
Lc2af0	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,49h,43h,41h
		db	5fh,61h,72h,72h,61h,79h,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h
		db	29h,0dh,0ah,0h
Lc2b14	label	byte
		db	41h,49h,4ch,5fh,6ch,6fh,63h,6bh,5fh,63h,68h,61h,6eh,6eh,65h,6ch
		db	28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2b30	label	byte
		db	41h,49h,4ch,5fh,72h,65h,6ch,65h,61h,73h,65h,5fh,63h,68h,61h,6eh
		db	6eh,65h,6ch,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h
Lc2b50	label	byte
		db	41h,49h,4ch,5fh,6dh,61h,70h,5fh,73h,65h,71h,75h,65h,6eh,63h,65h
		db	5fh,63h,68h,61h,6eh,6eh,65h,6ch,28h,30h,78h,25h,58h,2ch,25h,64h
		db	2ch,25h,64h,29h,0dh,0ah,0h,0h
Lc2b78	label	byte
		db	41h,49h,4ch,5fh,74h,72h,75h,65h,5fh,73h,65h,71h,75h,65h,6eh,63h
		db	65h,5fh,63h,68h,61h,6eh,6eh,65h,6ch,28h,30h,78h,25h,58h,2ch,25h
		db	64h,29h,0dh,0ah,0h,0h,0h,0h
Lc2ba0	label	byte
		db	41h,49h,4ch,5fh,73h,65h,6eh,64h,5fh,63h,68h,61h,6eh,6eh,65h,6ch
		db	5fh,76h,6fh,69h,63h,65h,5fh,6dh,65h,73h,73h,61h,67h,65h,28h,30h
		db	78h,25h,58h,2ch,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,30h,78h
		db	25h,58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h
Lc2bdc	label	byte
		db	41h,49h,4ch,5fh,73h,65h,6eh,64h,5fh,73h,79h,73h,65h,78h,5fh,6dh
		db	65h,73h,73h,61h,67h,65h,28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h
		db	29h,0dh,0ah,0h
Lc2c00	label	byte
		db	41h,49h,4ch,5fh,63h,72h,65h,61h,74h,65h,5fh,77h,61h,76h,65h,5fh
		db	73h,79h,6eh,74h,68h,65h,73h,69h,7ah,65h,72h,28h,30h,78h,25h,58h
		db	2ch,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc2c34	label	byte
		db	41h,49h,4ch,5fh,64h,65h,73h,74h,72h,6fh,79h,5fh,77h,61h,76h,65h
		db	5fh,73h,79h,6eh,74h,68h,65h,73h,69h,7ah,65h,72h,28h,30h,78h,25h
		db	58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2c5c	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,6fh,70h,65h,6eh
		db	28h,25h,6ch,64h,29h,0dh,0ah,0h
Lc2c74	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,6fh,70h,65h,6eh
		db	5fh,64h,72h,69h,76h,65h,28h,25h,63h,3ah,29h,0dh,0ah,0h,0h,0h
Lc2c94	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,63h,6ch,6fh,73h
		db	65h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h,0h
Lc2cb0	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,65h,6ah,65h,63h
		db	74h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h,0h
Lc2ccc	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,72h,65h,74h,72h
		db	61h,63h,74h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2cec	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,73h,74h,61h,74h
		db	75h,73h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h
Lc2d08	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,74h,72h,61h,63h
		db	6bh,73h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h
Lc2d24	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,74h,72h,61h,63h
		db	6bh,5fh,69h,6eh,66h,6fh,28h,30h,78h,25h,6ch,58h,2ch,20h,25h,6ch
		db	64h,2ch,20h,30h,78h,25h,6ch,58h,2ch,20h,30h,78h,25h,6ch,58h,29h
		db	0dh,0ah,0h,0h
Lc2d58	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,69h,64h,28h,30h
		db	78h,25h,6ch,58h,29h,0dh,0ah,0h
Lc2d70	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,70h,6fh,73h,69h
		db	74h,69h,6fh,6eh,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h,0h,0h
Lc2d90	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,74h,72h,61h,63h
		db	6bh,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h,0h
Lc2dac	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,70h,6ch,61h,79h
		db	28h,30h,78h,25h,6ch,58h,2ch,20h,25h,6ch,64h,2ch,20h,25h,6ch,64h
		db	29h,0dh,0ah,0h
Lc2dd0	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,73h,74h,6fh,70h
		db	28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h,0h,0h
Lc2dec	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,70h,61h,75h,73h
		db	65h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h,0h
Lc2e08	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,72h,65h,73h,75h
		db	6dh,65h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h
Lc2e24	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,76h,6fh,6ch,75h
		db	6dh,65h,28h,30h,78h,25h,6ch,58h,29h,0dh,0ah,0h
Lc2e40	label	byte
		db	41h,49h,4ch,5fh,72h,65h,64h,62h,6fh,6fh,6bh,5fh,73h,65h,74h,5fh
		db	76h,6fh,6ch,75h,6dh,65h,28h,30h,78h,25h,6ch,58h,2ch,25h,6ch,64h
		db	29h,0dh,0ah,0h
Lc2e64	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,73h,68h,75h,74h,64h,6fh
		db	77h,6eh,28h,29h,0dh,0ah,0h,0h
Lc2e7c	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,6ch,6fh,61h,64h,28h,25h
		db	73h,29h,0dh,0ah,0h,0h,0h,0h
Lc2e94	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,75h,6eh,6ch,6fh,61h,64h
		db	28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2eb0	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,75h,6eh,6ch,6fh,61h,64h
		db	28h,30h,78h,25h,58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc2ed0	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,70h,6ch,61h,79h,28h,30h
		db	78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h
Lc2eec	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,68h,61h,6ch,74h,28h,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc2f04	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,73h,74h,61h,74h,75h,73h
		db	28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2f20	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,6ch,6fh,61h,64h,5fh,61h
		db	6eh,64h,5fh,70h,6ch,61h,79h,28h,25h,73h,2ch,25h,64h,2ch,25h,64h
		db	29h,0dh,0ah,0h
Lc2f44	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,73h,65h,74h,5fh,73h,70h
		db	65h,65h,64h,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h
Lc2f64	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,73h,65h,74h,5fh,76h,6fh
		db	6ch,75h,6dh,65h,28h,30h,78h,25h,58h,2ch,25h,64h,2ch,25h,64h,29h
		db	0dh,0ah,0h,0h
Lc2f88	label	byte
		db	41h,49h,4ch,5fh,71h,75h,69h,63h,6bh,5fh,63h,6fh,70h,79h,28h,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc2fa0	label	byte
		db	41h,49h,4ch,5fh,6fh,70h,65h,6eh,5fh,73h,74h,72h,65h,61h,6dh,28h
		db	30h,78h,25h,58h,2ch,25h,73h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h
Lc2fc0	label	byte
		db	41h,49h,4ch,5fh,63h,6ch,6fh,73h,65h,5fh,73h,74h,72h,65h,61h,6dh
		db	28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc2fdc	label	byte
		db	41h,49h,4ch,5fh,73h,65h,72h,76h,69h,63h,65h,5fh,73h,74h,72h,65h
		db	61h,6dh,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h
Lc2ffc	label	byte
		db	41h,49h,4ch,5fh,73h,74h,61h,72h,74h,5fh,73h,74h,72h,65h,61h,6dh
		db	28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h,0h
Lc3018	label	byte
		db	41h,49h,4ch,5fh,70h,61h,75h,73h,65h,5fh,73h,74h,72h,65h,61h,6dh
		db	28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h
Lc3034	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,74h,72h,65h,61h,6dh,5fh,76h
		db	6fh,6ch,75h,6dh,65h,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc3058	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,74h,72h,65h,61h,6dh,5fh,70h
		db	61h,6eh,28h,30h,78h,25h,58h,2ch,25h,64h,29h,0dh,0ah,0h,0h,0h
Lc3078	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,76h,6fh,6ch,75h,6dh
		db	65h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc3094	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,70h,61h,6eh,28h,30h
		db	78h,25h,58h,29h,0dh,0ah,0h,0h
Lc30ac	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,74h,72h,65h,61h,6dh,5fh,70h
		db	6ch,61h,79h,62h,61h,63h,6bh,5fh,72h,61h,74h,65h,28h,30h,78h,25h
		db	58h,2ch,25h,64h,29h,0dh,0ah,0h
Lc30d4	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,70h,6ch,61h,79h,62h
		db	61h,63h,6bh,5fh,72h,61h,74h,65h,28h,30h,78h,25h,58h,29h,0dh,0ah
		db	0h,0h,0h,0h
Lc30f8	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,6ch,6fh,6fh,70h,5fh
		db	63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc3118	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,74h,72h,65h,61h,6dh,5fh,6ch
		db	6fh,6fh,70h,5fh,63h,6fh,75h,6eh,74h,28h,30h,78h,25h,58h,2ch,63h
		db	6fh,75h,6eh,74h,29h,0dh,0ah,0h
Lc3140	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,73h,74h,61h,74h,75h
		db	73h,28h,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc315c	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,74h,72h,65h,61h,6dh,5fh,70h
		db	6fh,73h,69h,74h,69h,6fh,6eh,28h,30h,78h,25h,58h,2ch,25h,64h,29h
		db	0dh,0ah,0h,0h
Lc3180	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,70h,6fh,73h,69h,74h
		db	69h,6fh,6eh,28h,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc319c	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,69h,6eh,66h,6fh,28h
		db	30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,30h,78h,25h,58h,2ch,30h
		db	78h,25h,58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h
Lc31c8	label	byte
		db	41h,49h,4ch,5fh,72h,65h,67h,69h,73h,74h,65h,72h,5fh,73h,74h,72h
		db	65h,61h,6dh,5fh,63h,61h,6ch,6ch,62h,61h,63h,6bh,28h,30h,78h,25h
		db	58h,2ch,30h,78h,25h,58h,29h,0dh,0ah,0h,0h,0h
Lc31f4	label	byte
		db	41h,49h,4ch,5fh,73h,65h,74h,5fh,73h,74h,72h,65h,61h,6dh,5fh,75h
		db	73h,65h,72h,5fh,64h,61h,74h,61h,28h,30h,78h,25h,58h,2ch,25h,75h
		db	2ch,25h,64h,29h,0dh,0ah,0h,0h
Lc321c	label	byte
		db	41h,49h,4ch,5fh,73h,74h,72h,65h,61h,6dh,5fh,75h,73h,65h,72h,5fh
		db	64h,61h,74h,61h,28h,30h,78h,25h,58h,2ch,25h,75h,29h,0dh,0ah,0h
Lc323c	label	byte
		db	30h,31h,32h,33h,34h,35h,36h,37h,38h,39h,41h,42h,43h,44h,45h,46h
		db	0h,0h,0h,0h
Lc3250	label	byte
		db	44h,52h,49h,56h,45h,52h,0h,0h
Lc3258	label	byte
		db	44h,45h,56h,49h,43h,45h,0h,0h
Lc3260	label	byte
		db	49h,4fh,5fh,41h,44h,44h,52h,0h
Lc3268	label	byte
		db	49h,52h,51h,0h
Lc326c	label	byte
		db	44h,4dh,41h,5fh,38h,5fh,62h,69h,74h,0h,0h,0h
Lc3278	label	byte
		db	44h,4dh,41h,5fh,31h,36h,5fh,62h,69h,74h,0h,0h
Lc3284	label	byte
		db	43h,6fh,72h,72h,75h,70h,74h,65h,64h,20h,2eh,49h,4eh,49h,20h,66h
		db	69h,6ch,65h,0ah,0h,0h,0h,0h
Lc329c	label	byte
		db	49h,6eh,73h,75h,66h,66h,69h,63h,69h,65h,6eh,74h,20h,6dh,65h,6dh
		db	6fh,72h,79h,20h,66h,6fh,72h,20h,64h,72h,69h,76h,65h,72h,20h,64h
		db	65h,73h,63h,72h,69h,70h,74h,6fh,72h,0ah,0h,0h
Lc32c8	label	byte
		db	49h,6eh,73h,75h,66h,66h,69h,63h,69h,65h,6eh,74h,20h,6ch,6fh,77h
		db	20h,6dh,65h,6dh,6fh,72h,79h,0ah,0h,0h,0h,0h
Lc32e4	label	byte
		db	41h,49h,4ch,33h,44h,49h,47h,0h
Lc32ec	label	byte
		db	41h,49h,4ch,33h,4dh,44h,49h,0h
Lc32f4	label	byte
		db	49h,6eh,76h,61h,6ch,69h,64h,20h,64h,72h,69h,76h,65h,72h,20h,74h
		db	79h,70h,65h,0ah,0h,0h,0h,0h
Lc330c	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,64h,72h,69h,76h,65h,72h,20h,68h,61h
		db	6eh,64h,6ch,65h,73h,0ah,0h,0h
Lc3324	label	byte
		db	4fh,75h,74h,20h,6fh,66h,20h,74h,69h,6dh,65h,72h,20h,68h,61h,6eh
		db	64h,6ch,65h,73h,0ah,0h,0h,0h
CONST		ends
_DATA		segment	byte public use32 'DATA'
		assume	ds:DGROUP
Lcf9a4	label	byte
		db	0h,0h,0h,0h
Lcf9a8	label	byte
		db	0h,0h,0h,0h
Lcf9ac	label	byte
		db	0h,0h,0h,0h
Lcf9b0	label	byte
		db	0h,0h,0h,0h
Lcf9b4	label	byte
		db	0h,0h,0h,0h
Lcf9b8	label	byte
		db	20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,20h,0fah
		db	0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0fah,0h,0h,0h
Lcf9d7	label	byte
		db	0h
Lcf9d8	label	byte
		db	0h
Lcf9d9	label	byte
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
		db	0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h,0h
Lcfad8	label	byte
		db	0h,0h,0h,0h
Lcfadc	label	byte
		db	0h,0h,0h,0h
_DATA		ends
_BSS		segment	byte public use32 'BSS'
		assume	ds:DGROUP
L11f920	label	byte
		db	4 dup (?)
L11f924	label	byte
		db	4 dup (?)
L11f928	label	byte
		db	4 dup (?)
L11f92c	label	byte
		db	4 dup (?)
L11f930	label	byte
		db	4 dup (?)
L11f934	label	byte
		db	64 dup (?)
_AIL_error	label	byte
		db	256 dup (?)
L11fa74	label	byte
		db	4 dup (?)
L11fa78	label	byte
		db	4 dup (?)
L11fa7c	label	byte
		db	4 dup (?)
L11fa80	label	byte
		db	4 dup (?)
L11fa84	label	byte
		db	4 dup (?)
L11fa88	label	byte
		db	4 dup (?)
L11fa8c	label	byte
		db	4 dup (?)
L11fa90	label	byte
		db	4 dup (?)
L11fa94	label	byte
		db	4 dup (?)
L11fa98	label	byte
		db	4 dup (?)
L11fa9c	label	byte
		db	4 dup (?)
L11faa0	label	byte
		db	4 dup (?)
L11faa4	label	byte
		db	4 dup (?)
L11faa8	label	byte
		db	4 dup (?)
L11faac	label	byte
		db	4 dup (?)
L11fab0	label	byte
		db	4 dup (?)
L11fab4	label	byte
		db	4 dup (?)
L11fab8	label	byte
		db	4 dup (?)
L11fabc	label	byte
		db	4 dup (?)
L11fac0	label	byte
		db	4 dup (?)
L11fac4	label	byte
		db	24 dup (?)
L11fadc	label	byte
		db	4 dup (?)
L11fae0	label	byte
		db	24 dup (?)
_BSS		ends
		end
