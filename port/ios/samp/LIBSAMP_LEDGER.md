# libsamp ledger

libsamp ba17472211ee60b211d5b564f8150a0e80367177, reimpl/src/runtime_bridge.c (48072 lines), 1112 functions in file order.
Status values: TODO, COPIED (awaiting test), TESTED, SAME, SKIPPED, NOT FOUND. Nothing below is SAME: no completed MAP yet.
Functions marked EARLIER THREAD were worked before this thread; their status was not carried here.

| line | function | status |
|---|---|---|
| 1464 | gta_stackneutral_call1_u32_compat | SKIPPED: x86 (__i386__) naked asm that calls a gta_sa.exe address (fn); only caller gta_font_call1_u32_compat 1586, whose SAMP_ADDR_FONT_* targets (23969-23985) are Windows addresses the port lacks |
| 1482 | gta_stackneutral_call1_float_compat | SKIPPED: x86 (__i386__) naked asm that calls a gta_sa.exe address (fn); only caller gta_font_call1_float_compat 1594, whose SAMP_ADDR_FONT_* targets (23978-23979) are Windows addresses the port lacks |
| 1500 | gta_stackneutral_call1_ptr_compat | TODO |
| 1518 | gta_stackneutral_call2_u32_compat | TODO |
| 1538 | gta_stackneutral_call2_float_compat | TODO |
| 1558 | gta_stackneutral_call3_float_float_ptr_compat | TODO |
| 1584 | gta_font_call1_u32_compat | TODO |
| 1592 | gta_font_call1_float_compat | TODO |
| 1600 | gta_font_call1_ptr_compat | TODO |
| 1608 | gta_font_call2_u32_compat | TODO |
| 1616 | gta_font_call2_float_compat | TODO |
| 1624 | gta_font_call3_float_float_ptr_compat | TODO |
| 3539 | runtime_trace_enabled | TODO |
| 3556 | monitor_drive_init_enabled | TODO |
| 3573 | run_game_scripts_enabled | TODO |
| 3590 | runtime_trace_file_line | TODO |
| 3654 | runtime_tracef | TODO |
| 3678 | directory_exists_or_create_compat | TODO |
| 3694 | samp_user_paths_init_compat | TODO |
| 3758 | archive_fs_trace_bridge | TODO |
| 3764 | runtime_registry_read_environment_value_compat | TODO |
| 3809 | runtime_config_value_is_disabled_compat | TODO |
| 3816 | runtime_ini_path_compat | TODO |
| 3847 | runtime_ini_read_environment_value_compat | TODO |
| 3877 | runtime_flag_enabled_default_source_compat | TODO |
| 3900 | chat_overlay_enabled_compat | TODO |
| 3917 | chat_d3d_enabled_compat | TODO |
| 3934 | chat_d3d_early_enabled_compat | TODO |
| 3952 | chat_d3d_endscene_enabled_compat | TODO |
| 3973 | chat_overlay_y_compat | TODO |
| 3995 | chat_compat_samp_color_to_argb | TODO |
| 3999 | radar_compat_color_code_to_rgba | TODO |
| 4018 | chat_compat_colorref_from_argb | TODO |
| 4022 | chat_compat_filter_invalid_chars | TODO |
| 4034 | chat_compat_is_hex_digit | TODO |
| 4038 | chat_compat_hex_value | TODO |
| 4051 | chat_compat_parse_color_tag | TODO |
| 4072 | chat_compat_strip_samp_color_tags | TODO |
| 4091 | chat_compat_append_log_line | TODO |
| 4130 | chat_compat_add_colored_line | TODO |
| 4194 | chat_compat_format_stored_line | TODO |
| 4212 | chat_compat_add_message | TODO |
| 4231 | read_game_hwnd_compat | TODO |
| 4241 | game_window_foreground_compat | TODO |
| 4252 | game_window_key_down_compat | TODO |
| 4283 | audio_stream_compat_error_code | TODO |
| 4290 | audio_stream_compat_resolve | TODO |
| 4328 | audio_stream_compat_stop | TODO |
| 4343 | audio_stream_compat_start | TODO |
| 4437 | audio_stream_compat_update_volume | TODO |
| 4492 | chat_input_enabled_compat | TODO |
| 4509 | chat_input_call_original_compat | TODO |
| 4518 | chat_input_close_compat | TODO |
| 4540 | chat_input_open_compat | TODO |
| 4557 | chat_input_append_char_compat | TODO |
| 4573 | chat_input_backspace_compat | TODO |
| 4586 | chat_input_set_buffer_compat | TODO |
| 4602 | chat_input_add_history_compat | TODO |
| 4627 | chat_input_recall_up_compat | TODO |
| 4650 | chat_input_recall_down_compat | TODO |
| 4667 | chat_input_ascii_ieq_compat | TODO |
| 4677 | chat_input_only_spaces_compat | TODO |
| 4687 | chat_input_match_local_command_compat | TODO |
| 4720 | chat_input_is_local_quit_command_compat | TODO |
| 4744 | chat_input_is_local_dl_command_compat | TODO |
| 4764 | chat_input_request_quit_compat | TODO |
| 4798 | chat_input_process_quit_after_frame_compat | TODO |
| 4829 | chat_input_toggle_vehicle_debug_labels_compat | TODO |
| 4840 | client_debug_message_compat | TODO |
| 4861 | chat_input_set_debug_level_compat | TODO |
| 4893 | gta_entity_read_heading_degrees_compat | TODO |
| 4921 | chat_input_save_position_compat | TODO |
| 5020 | chat_input_parse_long_compat | TODO |
| 5035 | chat_input_toggle_timestamp_compat | TODO |
| 5042 | chat_input_set_page_size_compat | TODO |
| 5053 | chat_input_set_font_size_compat | TODO |
| 5070 | chat_input_toggle_audio_messages_compat | TODO |
| 5077 | chat_input_toggle_url_logging_compat | TODO |
| 5084 | chat_input_show_interior_compat | TODO |
| 5099 | chat_input_raw_save_position_compat | TODO |
| 5194 | chat_input_toggle_headmove_compat | TODO |
| 5201 | chat_input_toggle_name_tag_status_compat | TODO |
| 5210 | client_fps_apply_original_gta_state_compat | TODO |
| 5239 | client_fps_restore_original_gta_state_compat | TODO |
| 5265 | client_fps_config_path_compat | TODO |
| 5297 | client_config_lower_ascii_compat | TODO |
| 5309 | client_config_find_entry_compat | TODO |
| 5324 | client_config_decode_value_compat | TODO |
| 5355 | client_config_load_compat | TODO |
| 5446 | client_config_save_compat | TODO |
| 5495 | client_fps_read_config_compat | TODO |
| 5522 | client_fps_persist_config_compat | TODO |
| 5559 | client_fps_initialize_original_compat | TODO |
| 5589 | chat_input_set_fps_limit_compat | TODO |
| 5615 | client_debug_tick_compat | TODO |
| 5678 | chat_input_submit_compat | TODO |
| 5809 | chat_input_format_draw_line_compat | TODO |
| 5828 | dialog_compat_active | TODO |
| 5832 | dialog_compat_uses_list | TODO |
| 5836 | dialog_compat_uses_input | TODO |
| 5840 | dialog_compat_has_header | TODO |
| 5844 | dialog_compat_get_line | TODO |
| 5887 | dialog_compat_get_raw_line | TODO |
| 5934 | dialog_compat_line_count | TODO |
| 5953 | dialog_compat_item_count | TODO |
| 5963 | ui_cursor_compat_set_win32_visible | TODO |
| 5997 | dialog_compat_set_mouse_mode | TODO |
| 6083 | ui_compat_release_game_mouse | TODO |
| 6119 | dialog_compat_close | TODO |
| 6150 | dialog_compat_show_help | TODO |
| 6202 | dialog_compat_measure_text | TODO |
| 6255 | dialog_compat_layout | TODO |
| 6402 | dialog_compat_point_in_rect | TODO |
| 6406 | dialog_compat_record_mouse | TODO |
| 6473 | dialog_compat_select_from_mouse | TODO |
| 6509 | dialog_compat_handle_mouse | TODO |
| 6571 | screenshot_compat_request | TODO |
| 6576 | dialog_compat_normalize_selection | TODO |
| 6606 | dialog_compat_move_selection | TODO |
| 6624 | dialog_compat_append_input_char | TODO |
| 6638 | dialog_compat_backspace_input | TODO |
| 6649 | dialog_compat_submit | TODO |
| 6705 | dialog_compat_update_from_snapshot | TODO |
| 6786 | menu_compat_row_count | TODO |
| 6800 | menu_compat_row_selectable | TODO |
| 6805 | menu_compat_first_selectable | TODO |
| 6815 | menu_compat_active | TODO |
| 6819 | menu_compat_gxt_lookup_callback | TODO |
| 6852 | menu_compat_native_item_key | TODO |
| 6867 | menu_compat_native_show | TODO |
| 6960 | menu_compat_native_hide | TODO |
| 6976 | menu_compat_update_from_snapshot | TODO |
| 7019 | menu_compat_move_selection | TODO |
| 7045 | menu_compat_submit | TODO |
| 7077 | menu_compat_quit | TODO |
| 7096 | menu_compat_process_native_panel | TODO |
| 7123 | edit_state_compat_active | TODO |
| 7127 | edit_state_compat_layout | TODO |
| 7137 | edit_state_compat_set_mouse_mode | TODO |
| 7154 | edit_state_compat_update_from_snapshot | TODO |
| 7198 | edit_state_compat_send_response | TODO |
| 7249 | edit_state_compat_apply_delta | TODO |
| 7292 | edit_state_compat_handle_key | TODO |
| 7331 | edit_state_compat_handle_mouse | TODO |
| 7362 | menu_compat_handle_key | TODO |
| 7394 | textdraw_compat_hide_slot | TODO |
| 7412 | textdraw_compat_apply_event | TODO |
| 7471 | textdraw_compat_update_from_snapshot | TODO |
| 7520 | object_compat_id_valid | TODO |
| 7524 | object_compat_model_plausible | TODO |
| 7528 | object_compat_is_samp_custom_range_model | COPIED (awaiting test), SAMPIDX_V1, SAME |
| 7532 | object_compat_is_samp_custom_low_range_model | TODO |
| 7536 | object_compat_is_samp_custom_model | COPIED (awaiting test), SAMPIDX_V1; comment 7543-7547 (PROBE_TRACE + OBSERVED_037 + TODO_VERIFY) reported, not copied |
| 7551 | object_compat_model_info_ptr | TODO |
| 7567 | object_compat_streaming_load_state_name | TODO |
| 7584 | object_compat_read_streaming_info_snapshot | TODO |
| 7615 | object_compat_capture_model_streaming_snapshot | TODO |
| 7668 | object_compat_model_info_storage_name | TODO |
| 7683 | object_compat_log_model_streaming_snapshot | TODO |
| 7732 | object_compat_model_stream_ready | TODO |
| 7740 | object_compat_model_available | COPIED (awaiting test), SAMPIDX_V1 ADAPTED: 7750-7752 VirtualQuery probe SKIPPED, 7753-7754 raw read at offset 4 -> GetHashKey() (BaseModelInfo.h:76); m_hashKey offset 4 and skin hash keys non-zero NOT CHECKED |
| 7757 | object_compat_model_col_model_ptr | TODO |
| 7769 | object_compat_model_col_model_available | TODO |
| 7781 | object_compat_decrement_pending_count | TODO |
| 7788 | object_compat_clear_pending_slot | TODO |
| 7794 | object_compat_active_count | TODO |
| 7803 | object_compat_env_u32 | TODO |
| 7830 | object_compat_active_soft_cap | TODO |
| 7837 | object_compat_create_budget | TODO |
| 7842 | gta_entry_info_pool_size_compat | TODO |
| 7847 | gta_object_pool_size_compat | TODO |
| 7852 | object_compat_recreate_delay_elapsed | TODO |
| 7862 | object_compat_log_backpressure | TODO |
| 7876 | object_compat_log_skip | TODO |
| 7905 | object_compat_skip_pending_slot | TODO |
| 7920 | object_compat_vec_plausible | TODO |
| 7926 | object_compat_rot_plausible | TODO |
| 7932 | object_compat_move_rot_requested | TODO |
| 7940 | object_compat_attachment_type_name | TODO |
| 7954 | object_compat_attachment_valid | TODO |
| 7975 | object_compat_copy_attachment | TODO |
| 7990 | object_compat_apply_attachment | TODO |
| 8099 | object_compat_process_pending_attachments | TODO |
| 8114 | object_compat_distance_3d | TODO |
| 8128 | object_compat_move_duration_ms | TODO |
| 8146 | object_compat_lerp_vec3 | TODO |
| 8160 | object_compat_apply_transform | TODO |
| 8170 | object_compat_clear_move_state | TODO |
| 8181 | object_compat_visual_fallback_enabled | TODO |
| 8199 | object_compat_tick_move_slot | TODO |
| 8245 | object_compat_tick_moves | TODO |
| 8258 | object_compat_begin_move | TODO |
| 8323 | object_compat_activate_pending_move | TODO |
| 8341 | object_compat_stop_move | TODO |
| 8361 | object_compat_activate_visual_fallback | TODO |
| 8391 | object_compat_destroy_slot | TODO |
| 8482 | object_compat_create_slot | TODO |
| 8602 | object_compat_apply_pending_slot | TODO |
| 8922 | object_compat_apply_event | TODO |
| 9077 | object_compat_can_flush_pending | TODO |
| 9096 | object_compat_post_spawn_scene_ready | TODO |
| 9101 | object_compat_class_scene_ready | TODO |
| 9109 | object_compat_scene_ready | TODO |
| 9113 | object_compat_slot_allowed_in_current_phase | TODO |
| 9124 | vehicle_compat_can_flush_pending | TODO |
| 9134 | object_compat_flush_pending | TODO |
| 9179 | object_compat_resync_lifecycle_compat | TODO |
| 9219 | object_compat_update_from_snapshot | TODO |
| 9296 | object_compat_reset_pool | TODO |
| 9324 | vehicle_compat_id_valid | TODO |
| 9328 | vehicle_compat_model_valid | TODO |
| 9332 | vehicle_compat_is_train_model | TODO |
| 9338 | vehicle_compat_vec_plausible | TODO |
| 9344 | vehicle_compat_rotation_plausible | TODO |
| 9348 | vehicle_compat_health_plausible | TODO |
| 9352 | vehicle_compat_decrement_pending_count | TODO |
| 9359 | vehicle_compat_clear_pending_slot | TODO |
| 9365 | vehicle_compat_log_skip | TODO |
| 9371 | vehicle_compat_skip_pending_slot | TODO |
| 9387 | vehicle_compat_count_mods | TODO |
| 9402 | vehicle_compat_disable_marker | TODO |
| 9420 | vehicle_compat_destroy_slot | TODO - PORT-ONLY VEHGHOST_V1 (awaiting test): server remove/replace was skipped on foot for the last used vehicle (m_pMyVehicle); skipped now only while seated; no MAP for the libsamp function, status stays TODO |
| 9544 | vehicle_compat_create_slot | TODO |
| 9615 | vehicle_compat_read_u8 | TODO |
| 9624 | vehicle_compat_read_u32 | TODO |
| 9633 | vehicle_compat_read_float | TODO |
| 9642 | vehicle_compat_trace_lifecycle_state | TODO |
| 9701 | vehicle_compat_read_live_health | TODO |
| 9705 | vehicle_compat_write_u8 | TODO |
| 9714 | vehicle_compat_write_u32 | TODO |
| 9723 | vehicle_compat_write_float | TODO |
| 9732 | vehicle_compat_read_vtable | TODO |
| 9740 | vehicle_compat_call_thiscall0 | TODO |
| 9756 | vehicle_compat_service_audio | TODO |
| 9774 | vehicle_compat_is_automobile | TODO |
| 9779 | vehicle_compat_apply_stream_in_paintjob | TODO |
| 9828 | vehicle_compat_apply_tyre_status | TODO |
| 9887 | vehicle_compat_apply_damage | TODO |
| 9945 | vehicle_compat_apply_created_state | TODO |
| 9989 | vehicle_compat_apply_pending_slot | TODO: CTORFIELDS_V1 ADAPTED (user approved): 10076-10079 door lock + dirt -> m_eDoorLockState (Vehicle.h:402) and nBodyDirtLevel (Vehicle.h:383), COPIED (awaiting test), added after bIsLocked = false in SampGame.inc; 10076 constructor_fields_ok flag and 10080-10085 trace NOT COPIED (rule 17); position/order vs 10090+ DIFFERENT; rest of function NOT MAPPED; NOT CHECKED: CreateCarForScript runs the CAutomobile ctor lock (Automobile.cpp:431-435), later code resetting the lock, default dirt level; see ledger_maps |
| 10167 | vehicle_compat_set_health | TODO - PORT-ONLY VEHHP_V1 (awaiting test, user gave go): libsamp writes the server vehicle health into the vehicle whoever drives it (10190); the port applied it only when pDriver != me (PASSENGER_V3), so a server SetVehicleHealth never reached the vehicle you drive and the incar packet sent the engine health; VEHHP_V1 applies it once per SET_HEALTH event (hdirty latch, consumed each tick) to the vehicle you drive; effect unknown until tested; NOT CHECKED: whether this is the health kick cause, SET_POS dirty flag still never consumed for a driven vehicle (stale teleport on exit), the vehicle_compat_health_plausible check (10167-10170) not copied, no MAP stored so status stays TODO; VEHGHOST_V1: SET_HEALTH no longer teleports, re-heads or stops an undriven vehicle (health only, 10190); awaiting test |
| 10202 | vehicle_compat_put_local_player | TODO |
| 10312 | vehicle_compat_defer_local_player_put | TODO |
| 10339 | vehicle_compat_apply_pending_local_player_put | TODO |
| 10389 | vehicle_compat_oldest_pending_id | TODO |
| 10422 | vehicle_compat_ensure_active | TODO |
| 10474 | vehicle_compat_clear_attach_timing | TODO |
| 10486 | vehicle_compat_clear_trailer_transition | TODO |
| 10496 | vehicle_compat_stage_trailer_transition | TODO |
| 10507 | vehicle_compat_trailer_transition_pending | TODO |
| 10514 | vehicle_compat_stage_attach_timing | TODO |
| 10542 | vehicle_compat_attach_timing_pending | TODO |
| 10576 | vehicle_compat_apply_script_event | TODO: params arms (10736-10749, 10768-10778) mapped; FREEZE_V1 ADAPTED (user approved): 0x0519 FREEZE_CAR_POSITION body (script7.cpp:797-811) COPIED (awaiting test) beside SetCarDoorLocks at SampGame.inc:760, SetCarDoorLocks kept (user's choice); lights DIFFERENT (user's choice); memcpy 10738 DIFFERENT; other arms NOT MAPPED; see ledger_maps; DOORLOCK_REMOVE_V1 (awaiting test, user asked 2026-12-24): port-only SetCarDoorLocks line removed, doors param only runs the 0519 copy (LS:10745-10747); effect unknown until tested |
| 10797 | vehicle_compat_event_has_pending_dependency | TODO |
| 10820 | vehicle_compat_apply_event | TODO |
| 10914 | vehicle_compat_flush_pending | TODO |
| 10967 | remote_player_compat_game_pool_get_at | TODO |
| 11003 | vehicle_compat_game_pool_get_at | TODO |
| 11040 | vehicle_compat_find_id_from_gta_ptr | TODO |
| 11066 | vehicle_compat_is_occupied | TODO |
| 11100 | vehicle_compat_is_local_driver | TODO |
| 11110 | vehicle_compat_set_invulnerable | TODO |
| 11136 | vehicle_compat_read_marker_position | TODO |
| 11150 | vehicle_compat_marker_position_changed | TODO |
| 11167 | vehicle_compat_near_local_ped | TODO |
| 11198 | vehicle_compat_update_scanner_marker | TODO |
| 11249 | vehicle_compat_process_markers | TODO |
| 11261 | vehicle_compat_update_from_snapshot | TODO |
| 11335 | vehicle_compat_reset_pool | TODO |
| 11360 | chat_input_uninstall_wndproc_compat | TODO |
| 11375 | game_window_try_apply_samp_title_compat | TODO |
| 11405 | chat_input_try_install_wndproc_compat | TODO |
| 11455 | video_mode_toggle_original_compat | TODO |
| 11527 | chat_compat_toggle_display_mode | TODO |
| 11551 | chat_input_wndproc_compat | TODO |
| 11873 | read_game_d3d_device_compat | TODO |
| 11878 | memory_is_readable_compat | TODO |
| 11897 | memory_is_writable_compat | TODO |
| 11922 | memory_is_executable_compat | TODO |
| 11937 | memory_is_gta_executable_compat | TODO |
| 11954 | d3d9_cursor_get_method_compat | TODO |
| 11974 | d3d9_cursor_show_compat | TODO |
| 11990 | d3d9_cursor_sync_client_compat | TODO |
| 12018 | screenshot_compat_release_unknown | TODO |
| 12033 | screenshot_compat_surface_get_desc | TODO |
| 12058 | screenshot_compat_surface_crop_is_black | TODO |
| 12173 | screenshot_compat_save_render_target_fallback | TODO |
| 12264 | screenshot_compat_next_path | TODO |
| 12306 | screenshot_compat_capture_if_requested | TODO |
| 12415 | chat_compat_draw_text_outline | TODO |
| 12429 | chat_compat_draw_text_outline_segments | TODO |
| 12471 | textdraw_compat_release_fonts | TODO |
| 12485 | dialog_compat_release_font | TODO |
| 12495 | chat_compat_release_d3dx_font | TODO |
| 12512 | chat_compat_resolve_d3dx_create_font | TODO |
| 12537 | screenshot_compat_resolve_d3dx_save_surface | TODO |
| 12562 | loading_screen_compat_resolve_d3dx_create_texture | TODO |
| 12587 | ui_cursor_compat_release_texture | TODO |
| 12596 | ui_cursor_compat_prepare_d3d | TODO |
| 12657 | ui_compat_draw_cursor | TODO |
| 12825 | chat_compat_font_size | TODO |
| 12846 | dialog_compat_ensure_font | TODO |
| 12879 | chat_compat_line_height | TODO |
| 12891 | preconnect_require_ped_compat | TODO |
| 12912 | preconnect_world_settle_ms_compat | TODO |
| 12934 | preconnect_loaded_settle_ms_compat | TODO |
| 12956 | preconnect_semantic_scene_gate_enabled_compat | TODO |
| 12966 | preconnect_scene_ready_timeout_ms_compat | TODO |
| 12988 | preconnect_remove_from_vehicle_compat | TODO |
| 13006 | preconnect_move_ped_compat | TODO |
| 13024 | chat_compat_ensure_d3dx_font | TODO |
| 13058 | chat_compat_viewport_origin | TODO |
| 13071 | chat_compat_viewport_rect | TODO |
| 13110 | chat_compat_d3dx_draw_text | TODO |
| 13129 | textdraw_compat_mta_dx_draw_text | TODO |
| 13156 | chat_compat_d3dx_draw_text_outline | TODO |
| 13175 | vehicle_debug_get_d3d9_method_compat | TODO |
| 13195 | vehicle_debug_matrix_multiply_compat | TODO |
| 13216 | vehicle_debug_project_world_compat | TODO |
| 13290 | vehicle_debug_draw_centered_line_compat | TODO |
| 13322 | vehicle_debug_labels_draw_d3dx_overlay | TODO |
| 13414 | object_compat_draw_visual_fallback_d3dx_overlay | TODO |
| 13475 | chat_compat_d3dx_draw_text_outline_segments | TODO |
| 13514 | chat_compat_d3dx_measure_raw_text_width | TODO |
| 13533 | chat_compat_d3dx_measure_space_width | TODO |
| 13547 | chat_compat_d3dx_measure_text_width | TODO |
| 13581 | dialog_compat_d3d_fill_rect | TODO |
| 13606 | dialog_compat_d3d_alpha_rect | TODO |
| 13733 | ui_compat_draw_blended_rect | TODO |
| 13760 | ui_compat_draw_glass_panel | TODO |
| 13805 | ui_compat_draw_glass_control | TODO |
| 13833 | textdraw_compat_d3d_fill_rect | TODO |
| 13850 | scoreboard_compat_connected | TODO |
| 13862 | scoreboard_compat_available | TODO |
| 13871 | scoreboard_compat_visible_latched | TODO |
| 13881 | scoreboard_compat_active | TODO |
| 13903 | scoreboard_compat_hud_owned | TODO |
| 13908 | scoreboard_compat_cursor_owned | TODO |
| 13913 | scoreboard_compat_write_hud_if_unowned | TODO |
| 13934 | scoreboard_compat_clear_mouse_mode | TODO |
| 13952 | scoreboard_compat_restore_hud | TODO |
| 13977 | scoreboard_compat_update_hud | TODO |
| 14016 | scoreboard_compat_handle_key | TODO |
| 14119 | scoreboard_compat_release_font | TODO |
| 14129 | scoreboard_compat_ensure_font | TODO |
| 14164 | death_window_compat_release_weapon_font | TODO |
| 14174 | death_window_compat_ensure_weapon_font | TODO |
| 14215 | scoreboard_compat_local_name | TODO |
| 14225 | scoreboard_compat_player_slot | TODO |
| 14232 | scoreboard_compat_player_visible | TODO |
| 14236 | scoreboard_compat_recount_visible_players | TODO |
| 14249 | scoreboard_compat_layout | TODO |
| 14313 | scoreboard_compat_hit_test | TODO |
| 14353 | scoreboard_compat_submit_click | TODO |
| 14367 | scoreboard_compat_handle_mouse | TODO |
| 14426 | scoreboard_compat_slot_name_conflicts_with_local | TODO |
| 14433 | scoreboard_compat_set_local_player_id | TODO |
| 14456 | scoreboard_compat_ensure_local_player | TODO |
| 14492 | scoreboard_compat_local_id | TODO |
| 14502 | scoreboard_compat_update_from_snapshot | TODO |
| 14634 | scoreboard_compat_draw_border | TODO |
| 14644 | menu_compat_visible_text | TODO |
| 14675 | menu_compat_draw_d3dx_overlay | TODO |
| 14810 | scoreboard_compat_draw_text_shadowed | TODO |
| 14822 | scoreboard_compat_draw_d3dx_overlay | TODO |
| 15016 | death_window_compat_clear_entries | TODO |
| 15024 | death_window_compat_scoreboard_slot | TODO |
| 15034 | death_window_compat_player_name | TODO |
| 15052 | death_window_compat_player_color | TODO |
| 15061 | death_window_compat_reason_name | TODO |
| 15162 | death_window_compat_weapon_glyph | TODO |
| 15260 | death_window_compat_weapon_color | TODO |
| 15270 | death_window_compat_name_column_width | TODO |
| 15282 | death_window_compat_draw_right_name | TODO |
| 15304 | death_window_compat_draw_left_name | TODO |
| 15318 | death_window_compat_draw_weapon | TODO |
| 15339 | death_window_compat_handle_key | TODO |
| 15354 | death_window_compat_push_event | TODO |
| 15401 | death_window_compat_update_from_snapshot | TODO |
| 15429 | death_window_compat_active | TODO |
| 15434 | death_window_compat_draw_d3dx_overlay | TODO |
| 15522 | death_window_compat_reset | TODO |
| 15527 | remote_player_compat_id_valid | TODO |
| 15531 | map_icon_compat_vec_plausible | TODO |
| 15537 | map_icon_compat_disable_slot | TODO |
| 15554 | map_icon_compat_create_opcode | TODO |
| 15571 | map_icon_compat_apply_event | TODO |
| 15638 | map_icon_compat_update_from_snapshot | TODO |
| 15666 | map_icon_compat_reset | TODO |
| 15692 | gang_zone_compat_bounds_plausible | TODO |
| 15706 | gang_zone_compat_store_bounds | TODO |
| 15713 | gang_zone_compat_decrement_active_count | TODO |
| 15720 | gang_zone_compat_apply_event | TODO |
| 15789 | gang_zone_compat_resync_from_snapshot | TODO |
| 15834 | gang_zone_compat_update_from_snapshot | TODO |
| 15882 | gang_zone_compat_reset | TODO |
| 15898 | remote_player_compat_skin_valid | TODO |
| 15902 | remote_player_compat_vec_plausible | TODO |
| 15908 | remote_player_compat_rotation_plausible | TODO |
| 15912 | remote_player_compat_is_local | TODO |
| 15917 | remote_player_compat_scene_ready | TODO |
| 15922 | remote_player_compat_decrement_pending_count | TODO |
| 15929 | remote_player_compat_clear_pending_slot | TODO |
| 15935 | remote_player_compat_scoreboard_slot | TODO |
| 15949 | remote_player_compat_disable_marker | TODO |
| 15958 | remote_player_compat_marker_color | TODO |
| 15973 | remote_player_compat_markers_enabled | TODO |
| 15983 | remote_player_compat_bootstrap_from_sync | TODO |
| 16037 | remote_player_compat_configure_actor | TODO: PROOFS_V1 ADAPTED (user approved): 16051 0x02AB (1,1,1,1,1) -> five m_nPhysicalFlags assignments (script3.cpp:668-685 true branches), COPIED (awaiting test), added after the health pin in SampGame.inc; port writes every tick, libsamp once at creation (and 22792); if/else on literal 1 reduced to the true branch DIFFERENT; 16050 0x087E, 16052 0x0446, 16053-16056 0x060B, 16057 0x03FE, 16058-16060 0x07FE, 16062-16065 failure trace NOT MAPPED (engine handlers not read); comment 16044-16049 (TODO_VERIFY) reported not copied; NOT CHECKED: whether the flags stop weapon drop; see ledger_maps; user 2026-12-16: seemed to work, no dead remote peds seen; RPUPPET_V1 (awaiting test): 16053-16056 0x060B ADAPTED to SetPedDecisionMakerType(DECISION_MAKER_PED_EMPTY) once at creation (supersedes the NOT MAPPED note for those lines); PORT-ONLY: head look-ats off, stand still default task removed, remote players forced to CJ anim group (user order); see ledger_maps/rpuppet_v1.md |
| 16068 | remote_player_compat_aim_task_abi_guard | TODO |
| 16177 | remote_player_compat_aim_task_context | TODO |
| 16248 | remote_player_compat_release_unowned_aim_task | TODO |
| 16268 | remote_player_compat_release_raw_aim_task | TODO |
| 16283 | remote_player_compat_stop_aim_task | TODO |
| 16383 | remote_player_compat_aim_target | TODO |
| 16413 | remote_player_compat_update_aim_task | TODO |
| 16584 | remote_player_compat_set_analog_key | TODO |
| 16600 | remote_player_compat_set_digital_key | TODO |
| 16616 | remote_player_compat_update_control_set | TODO; RJUMP_V1 (awaiting test): line 16660 jump ADAPTED as a jump task on key press; other control lines not mapped here; see ledger_maps/rjump_v1.md |
| 16676 | remote_player_compat_find_slot_for_gta_ped | TODO |
| 16712 | remote_player_compat_process_control_hook | TODO (hook not copied); PORT-ONLY DRVAIM_V1 (awaiting test): LS:16911 effect only, a remote driver's drive-by auto-aim runs as that driver; map ledger_maps/drvaim_v1.md; PORT-ONLY DRVAIM_V2 (awaiting test): remote driver's bone matrices refreshed before FireFromCar, crumb `drvshot:`; map ledger_maps/drvaim_v2.md |
| 16960 | remote_player_compat_install_process_control_hook | TODO |
| 17046 | remote_player_compat_uninstall_process_control_hook | TODO |
| 17139 | remote_vehicle_compat_process_hook_target | TODO |
| 17157 | remote_vehicle_compat_process_control_hook | TODO (hook not copied); PORT-ONLY VEHSTATUS_V1 (awaiting test): a driven remote car left in STATUS_PHYSICS by the ped warp is set back to STATUS_PLAYER_REMOTE; cars only in V1; PORT-ONLY VEHSTATUS_V2 (awaiting test): bikes and BMX too, with a STATUS_PLAYER_REMOTE case (held upright) added to CBike/CBmx::ProcessAI by samp_main_hooks.py; boats/heli/plane not changed; see ledger_maps/vehstatus_v1.md, vehstatus_v2.md |
| 17460 | remote_vehicle_compat_install_process_control_hooks | TODO |
| 17571 | remote_vehicle_compat_uninstall_process_control_hooks | TODO |
| 17630 | remote_player_compat_gta_player_enabled | TODO |
| 17646 | remote_player_compat_allocate_gta_slot | TODO |
| 17660 | remote_player_compat_release_gta_slot | TODO |
| 17673 | remote_player_compat_ped_identity | TODO |
| 17699 | remote_player_compat_destroy_gta_player | TODO |
| 17778 | remote_player_compat_create_gta_player | TODO |
| 17881 | remote_player_compat_destroy_slot | TODO |
| 17953 | remote_player_compat_create_slot | TESTED, REMOTEINT_V1 interior link only (18017-18018); SKINCREATE_V1 ADAPTED (awaiting test): 17976-17982 skin gate (15899) -> GetModelInfo (ModelInfo.h:100), 17991 request flags 0x06 (1087) -> RequestModel (streaming.cpp:778), 17992 -> LoadAllRequestedModels(false) (streaming.cpp:1638); PORT-ONLY skin swap to 7, ped/IMG gate, 3 s fallback and skin upgrade removed; open: gates 17960-17975 and 17983-17989 NOT COPIED, 17976 return 0 is a continue in the port loop (DIFFERENT), 17977-17980 blocked log NOT COPIED, object_compat_model_available key check 7747-7754 COPIED as SAMPIDX_V1 (gate on SampGame.inc uses it; awaiting test), 17994+ NOT MAPPED, interior source/gate DIFFERENT, 0173 heading DIFFERENT, other creation paths NOT CHECKED; see ledger_maps; PORT-ONLY REMOTESKIN_CD v2 (TESTED by user: seemed to work; no FREEZE line in session 2 of samp_crumb_62640f.log); PORT-ONLY REMOTESKIN_CD v3 (awaiting test, effect unknown until tested): skip unless ped model AND in cd image, after samp_crash_67b258.log crash in CPed::SetModelIndex via CPopulation::AddPed with skin 1 (skinscan: mi1,ped0,cd1); NOT CHECKED: what other players see for skins 1, 290-311: remote ped whose skin is not in the cd image (300-311 and 290-299 per skinscan) is skipped before RequestModel; v1 (ped-type condition) still froze on skin 299 in samp_crash_1.log; NOT CHECKED: what the player sees for such skins, 290-299 remote path, why RetryLoadFile never ends; PORT-ONLY REMOTEFALLBACK (awaiting test, user go 2026-12-16): unloadable remote skin -> 7, SampSpecialSkin restored for remote 290-299; real models for the other unloadable skins open |
| 18073 | remote_player_compat_queue_add | TODO |
| 18114 | remote_player_compat_apply_event | TODO |
| 18128 | remote_player_compat_clamp_speed_component | TODO |
| 18141 | remote_player_compat_resolve_ped | TODO |
| 18158 | remote_player_compat_apply_health_state | COPIED (awaiting test), HEALTHPIN_V1 ADAPTED (user approved): 18178-18181 pin remote ped health 100.0 (1096) and armour -> CPed::m_nHealth/m_nArmour (Ped.h:350,352), armour from samp_ios_remote_armour (samp_net_ios.cpp:775 g_rp[].armour, equivalence to slot->armour NOT CHECKED); callers 18027/19683/19904/20693 DIFFERENT: port writes every game tick for every active remote ped (SampGame.inc after SampRemoteDriveBy); guards 18163-18172 -> g_sampPed[i] check; 18174-18177 comment (TODO_VERIFY) reported not copied; a fall or hit over 100 in one frame can still kill (libsamp same); fall-death cause is the missing 02AB collision proof, see PROOFS notice; NOT CHECKED: SampGame.inc:1738 (rp->m_nHealth <= 0 now never true), death event path 18114; see ledger_maps; user 2026-12-16: seemed to work, no dead remote peds seen |
| 18184 | remote_player_compat_apply_weapon_state | TODO |
| 18255 | remote_player_compat_is_dance_action | TODO |
| 18259 | remote_player_compat_ensure_animation_loaded | TODO |
| 18280 | remote_player_compat_clear_simple_action_task | TODO |
| 18295 | gta_ped_jetpack_task_compat | TODO |
| 18360 | gta_ped_stop_jetpack_compat | TODO |
| 18386 | gta_ped_start_jetpack_compat | TODO |
| 18437 | remote_player_compat_apply_special_action_state | COPIED (awaiting test): RSPECIAL_V1 hands up and phone ADAPTED; PORT-ONLY duck (action 1); PORT-ONLY DUCKFIX_V1 (awaiting test): crouch release and task recovery, see ledger_maps/duckfix_v1.md; dances and jetpack MISSING; see ledger_maps/rspecial_v1.md; PORT-ONLY RDUCKWALK_V1 (awaiting test): duck is script controlled, crouch walk and roll, see ledger_maps/rduckwalk_v1.md |
| 18505 | remote_player_compat_apply_onfoot_target | COPIED (awaiting test): ONFOOT_TARGET ADAPTED (user approved), 0362 = script4.cpp:851-863, port SetPosition per tick removed; PORT-ONLY ONFOOT_LATCH (approved) applies once per new seq, only the newest packet per tick DIFFERENT; NOT CHECKED: engine anim overwriting move speed, ApplyMoveSpeed TODO_VERIFY mark (40037), in-vehicle gate; see ledger_maps; PORT-ONLY ONFOOT_SNAP (awaiting test, user gave go): each frame remote on-foot ped is pulled 35% toward last packet position when 0.15..8 m off; NOT CHECKED: walls, jumps, slopes, jitter; PORT-ONLY ONFOOT_SMOOTH_V1 (awaiting test, user permitted 2026-12-22): ONFOOT_SNAP pulls toward packet position + move_speed * packet age (cap 10 ticks), pull and heading blend are frame-rate independent (1 - 0.8^timestep, was 0.35 per frame), walk/run/sprint comes from packet move_speed instead of position deltas over arrival time; libsamp copy SampOnfootTarget untouched; no libsamp source; effect unknown until tested; NOT CHECKED: iOS build, 0.8 / 10 values (chosen), overshoot on sudden stop or turn, walls, surfing players, no ping lead; PORT-ONLY PINGLEAD_V1 (awaiting test, user asked 2026-12-22): remote on-foot target is led by move_speed * (their ping + my ping)/2, cap 15 ticks, x and y only; the led target also goes to SampOnfootTarget; NOT CHECKED: iOS build, ping is round trip, overshoot on stop or turn, walls, 15 is a chosen value; PORT-ONLY ONFOOT_DIR_V1 (awaiting test): on-foot PINGLEAD_V1 lead removed (stacked on ONFOOT_SMOOTH_V1 extrapolation; vehicles keep theirs); no forward walk anim when movement is more than 60 degrees off facing; see ledger_maps/onfoot_dir_v1.md; PORT-ONLY RDIRMOVE_V1 (awaiting test): remote back/left/right movement animations, see ledger_maps/rdirmove_v1.md |
| 18564 | remote_player_compat_vehicle_yaw | TODO |
| 18572 | remote_player_compat_bootstrap_from_vehicle_sync | TODO |
| 18596 | remote_player_compat_apply_aim_weapon_state | TODO |
| 18687 | remote_player_compat_observe_aim_sync | TODO |
| 18733 | remote_bullet_effect_abi_guard_compat | TODO |
| 18796 | remote_bullet_offset_plausible_compat | TODO |
| 18804 | remote_bullet_sync_plausible_compat | TODO |
| 18842 | remote_bullet_resolve_target_compat | TODO |
| 18886 | remote_bullet_target_world_compat | TODO |
| 18940 | remote_bullet_process_line_of_sight_compat | TODO |
| 19008 | remote_bullet_current_weapon_compat | TODO |
| 19048 | remote_bullet_derive_fire_vectors_compat | TODO |
| 19086 | remote_bullet_apply_effect_compat | TODO |
| 19231 | remote_player_compat_observe_bullet_sync | TODO; PORT-ONLY VEHSHOT (awaiting test, user gave go): incoming bullet sync on the locally driven vehicle applies InflictDamage or BurstTyre; NOT CHECKED: offset frame vs stock SA-MP, wheel radius 0.6, wheel order, bikes tyres; PORT-ONLY VEHGUNDMG_V1 (awaiting test, user asked): hits by the locally driven gun vehicle (M4/minigun) now send bullet sync and give damage, both were gated on firedBy/damager == local ped; see ledger_maps/vehgundmg_v1.md; PORT-ONLY VEHROCKET_V1 (awaiting test, user asked): Hunter/Hydra local driver sends key 1 while the rocket button is down, remote server Hunter/Hydra with key 1 fires unguided missiles locally; see ledger_maps/vehrocket_v1.md; PORT-ONLY DRVSHOOT_V1 (awaiting test, user asked): remote drivers with an SMG and fire keys shoot from their vehicle (sides, forward on bikes) from incar sync weapon/keys, engine FireFromCar; see ledger_maps/drvshoot_v1.md |
| 19276 | remote_vehicle_position_mode_name_compat | TODO |
| 19294 | remote_vehicle_normalize_quaternion_compat | TODO |
| 19299 | remote_vehicle_slerp_quaternion_compat | TODO |
| 19306 | remote_vehicle_live_model_compat | TODO |
| 19330 | remote_vehicle_is_train_compat | TODO |
| 19340 | remote_vehicle_entity_is_added_compat | TODO |
| 19357 | remote_vehicle_position_snap_z_compat | TODO |
| 19370 | remote_vehicle_apply_position_r5_compat | TODO |
| 19429 | remote_player_compat_apply_vehicle_sync | TODO (PASSENGER_V3 approved, one condition only: port skipped the local player's vehicle even as passenger, libsamp has no such check; now skips only when local is driver, PORT-ONLY; rest of function not mapped; PASSENGER_V3 condition passed in game (user passed 2026-12-13 on stock SA-MP and the port), row not fully mapped; see ledger_maps); VEH_ADAPT COPIED (awaiting test, user said go all): ADAPTED VEH_POS_R5 (19369-19426, header 95-144, helpers 39676, 39862, 39889), VEH_SIREN (19597-19601, gate 19586-19588 dropped), VEH_TRAIN_SKIP (19573-19580), PORT-ONLY VEH_LATCH (one apply per new packet seq); VEH_SEAT NOT DONE (question open); kept: dirty branch, SampVehSetQuat, UpdateRwFrame; NOT FOUND: added-to-world gate 19402-19407; NOT CHECKED: compile in engine, boat type, animation/physics overriding speed, stale seq after reconnect, quaternion path; see ledger_maps; PORT-ONLY VEHLEAD (awaiting test): non-train driven remote car target position is led by speed * 6 ticks before SampRemoteVehiclePositionR5 (2 lines + 1 define, tagged PORT-ONLY VEHLEAD); libsamp has no lead (NOT FOUND), open.mp wire only; effect unknown until tested; NOT CHECKED: right tick count (latency unknown, no ping in port), overshoot when braking, z, bikes/boats/air, interaction with 0.06 correction and 8 m snap; PORT-ONLY VEHKEYS (awaiting test): remote driver gas/brake/steer/handbrake applied each frame; idea from libsamp's default-off ProcessControl hook (samp.dll+0xA3100); PORT-ONLY VEHWAIT (awaiting test, user asked): server vehicle waits (no physics) until collision and IPLs load; NOT CHECKED: that fall plus RemoveFallenCars is the cause, attached trailers; PORT-ONLY OWNPOS (awaiting test, user asked): driven vehicle's stored server pos/rot follow our incar send, so a pending server update after exit no longer moves it to the old spot; NOT CHECKED: that this is the reported loss; PORT-ONLY VEHSMOOTH_V1 (awaiting test, user permitted 2026-12-22): VEHLEAD_V2 also leads z (it led x,y only, so on slopes the z error could pass the 0.5 snap); a snap-size error inside 8 + 10*horizontal speed (xy) and 3.0 (z) now moves 25% of the way per packet instead of teleporting; libsamp 19412-19418 kept, still used beyond those bounds; effect unknown until tested; NOT CHECKED: iOS build, that either caused the teleports, 10.0 / 3.0 / 0.25 values (chosen, no source), overshoot when braking, pass-through of walls while blending; PINGLEAD_V1: samp_ios_veh_lead_ms now calls samp_ios_ping_lead_ms, same car math and 25 tick cap, adds crumb ping_lead |
| 19711 | remote_edge_speed_plausible_compat | COPIED (awaiting test) |
| 19725 | remote_player_compat_trace_passenger_apply | TODO |
| 19749 | remote_player_compat_trace_passenger_lifecycle_state | TODO |
| 19837 | remote_player_compat_apply_passenger_sync | TODO |
| 20021 | vehicle_compat_apply_unoccupied_sync | COPIED (awaiting test), ADAPTED; 20098-20145 driver transition block SKIPPED; local driver excluded; see ledger_maps |
| 20271 | vehicle_compat_is_trailer_model_compat | TODO |
| 20289 | vehicle_compat_apply_trailer_sync | TODO |
| 20615 | remote_player_compat_apply_sync | TODO |
| 20721 | remote_player_compat_process_vehicle_targets | TODO; QUAT_SLERP COPIED (awaiting test, user approved): 20732-20734, 20736, 20771-20788, 20810-20811 ADAPTED (slerp 0.75 toward packet quaternion, turn speed clamp 0.02, train skip); replaces the port SampVehSetQuat(v, q) call; NOT DONE: gate 20739-20760 DIFFERENT (port gates on driven + pDriver != me, equivalence NOT SHOWN), control keys and horn 20819-20837 MISSING, trace 20789-20809 SKIPPED; kept: UpdateRwFrame; NOT CHECKED: engine physics overwriting turn speed or orientation, trains lose the port quaternion write (libsamp skips them at 20771), compile in engine, SampVehSetQuat now unused, boat/plane/heli; see ledger_maps/remote_player_compat_process_vehicle_targets.md |
| 20841 | remote_player_compat_update_marker | TODO: no stored MAP; note FARMARK (user reported far squares show), packet 208 from open.mp 2b4a69d core.hpp:1856-1910, not from libsamp; FARMARK_YELLOW_T (user reported yellow works) replaced by PORT-ONLY FARMARK_WHITE_T (awaiting test): alpha 0 colour drawn BLIP_COLOUR_WHITE; NOT CHECKED: white shade on screen, pause map; NOT CHECKED: send rate, PC drawing |
| 20872 | remote_player_compat_process_markers | TODO |
| 20880 | remote_player_compat_apply_name_tag_event | TODO |
| 20894 | remote_player_compat_update_name_tags_from_snapshot | TODO |
| 20922 | text_label_compat_id_valid | TODO |
| 20926 | text_label_compat_apply_event | TODO |
| 20994 | text_label_compat_update_from_snapshot | TODO |
| 21022 | text_label_compat_active | TODO |
| 21026 | text_label_compat_los_clear | TODO |
| 21050 | text_label_compat_resolve_world_pos | TODO |
| 21114 | text_label_compat_strip_color_tags | TODO |
| 21133 | text_label_compat_next_line | TODO |
| 21151 | text_label_compat_draw_line | TODO |
| 21176 | text_label_compat_draw_d3dx_overlay | TODO |
| 21285 | text_label_compat_reset_pool | TODO |
| 21294 | remote_player_compat_name_tags_enabled | TODO |
| 21304 | remote_player_compat_name_tags_active | TODO |
| 21315 | remote_player_compat_name_tag_los_clear | TODO |
| 21340 | remote_player_compat_release_name_tag_status_fonts | TODO |
| 21355 | remote_player_compat_ensure_name_tag_status_fonts | TODO |
| 21417 | remote_player_compat_name_tag_status_timeout | TODO |
| 21445 | remote_player_compat_name_tag_status_inactive | TODO |
| 21456 | remote_player_compat_draw_name_tag_status | TODO |
| 21511 | remote_player_compat_draw_name_tag_text | TODO |
| 21544 | remote_player_compat_draw_name_tag_bar | TODO |
| 21558 | remote_player_compat_draw_name_tags_d3dx_overlay | TODO |
| 21701 | chat_bubble_compat_reset | TODO |
| 21708 | chat_bubble_compat_update_from_snapshot | TODO |
| 21757 | chat_bubble_compat_active | TODO |
| 21761 | chat_bubble_compat_draw_d3dx_overlay | TODO |
| 21831 | remote_player_compat_flush_pending | TODO |
| 21854 | remote_player_compat_update_from_snapshot | TODO |
| 21991 | remote_edge_sync_update_from_snapshot | TODO |
| 22276 | remote_player_compat_reset_pool | TODO |
| 22336 | actor_compat_id_valid | TODO |
| 22340 | actor_compat_vec_valid | TODO |
| 22346 | actor_compat_skin_valid | TODO |
| 22351 | actor_compat_desired_write_begin | TODO |
| 22357 | actor_compat_desired_write_end | TODO |
| 22364 | actor_compat_read_desired | TODO |
| 22389 | actor_compat_copy_animation_from_event | TODO |
| 22406 | actor_compat_apply_event_logical | TODO |
| 22495 | actor_compat_apply_authoritative_state_logical | TODO |
| 22594 | actor_compat_resync_authoritative | TODO |
| 22625 | actor_compat_update_from_snapshot | TODO |
| 22688 | actor_compat_resolve_ped | TODO |
| 22707 | actor_compat_apply_health_physical | TODO |
| 22739 | actor_compat_float_from_bits | TODO |
| 22745 | actor_compat_apply_facing_physical | TODO |
| 22787 | actor_compat_apply_invulnerable_physical | TODO |
| 22797 | actor_compat_apply_position_physical | TODO |
| 22848 | actor_compat_read_task_roots | TODO |
| 22860 | actor_compat_task_roots_clear_confirmed | TODO |
| 22877 | actor_compat_clear_animations_physical | TODO |
| 22918 | actor_compat_apply_animation_physical | TODO |
| 22961 | actor_compat_destroy_physical | TODO |
| 23016 | actor_compat_model_ready | TODO |
| 23030 | actor_compat_create_physical | TODO |
| 23148 | actor_compat_apply_facing_once | TODO |
| 23194 | actor_compat_process_game_thread | TODO |
| 23410 | actor_compat_reset_pool | TODO |
| 23429 | loading_screen_compat_release_texture | TODO |
| 23437 | class_selection_compat_release_resources | TODO |
| 23451 | loading_screen_compat_active | TODO |
| 23464 | loading_screen_compat_ensure_texture | TODO |
| 23507 | loading_screen_compat_draw_d3dx_overlay | TODO |
| 23615 | textdraw_compat_abgr_to_argb | TODO |
| 23624 | textdraw_compat_abgr_has_alpha | TODO |
| 23628 | textdraw_compat_read_gta_screen | TODO |
| 23661 | textdraw_compat_gta_font_convert_enabled | TODO |
| 23678 | textdraw_compat_gta_font_ready | TODO |
| 23720 | textdraw_compat_gta_font_phase_ready | TODO |
| 23759 | textdraw_compat_gta_font_enabled | TODO |
| 23776 | textdraw_compat_gta_font_graphics_enabled | TODO |
| 23794 | textdraw_compat_gta_font_game_process_enabled | TODO |
| 23811 | textdraw_compat_mta_dx_enabled | TODO |
| 23830 | textdraw_compat_model_proxy_enabled | TODO |
| 23847 | textdraw_compat_gta_font_style | TODO |
| 23860 | textdraw_compat_prepare_gta_text | TODO (not mapped); PORT-ONLY CHATKEY_V1 shows key names for ~k~ tags in chat (user approved, awaiting test); PORT-ONLY KEYNAMES_V1 (awaiting test): 41 more action names in SampKeyName from engine default keys |
| 23906 | textdraw_compat_draw_gta_font_slot | TODO |
| 24023 | textdraw_compat_prepare_text | TODO |
| 24066 | textdraw_compat_prepare_render_text | TODO |
| 24128 | textdraw_compat_clamp_int | TODO |
| 24138 | textdraw_compat_font_pixel_height | TODO |
| 24166 | textdraw_compat_font_bucket | TODO |
| 24174 | textdraw_compat_font_height_for_bucket | TODO |
| 24179 | textdraw_compat_is_sprite_preview | TODO |
| 24183 | textdraw_compat_is_model_preview | TODO |
| 24187 | textdraw_compat_is_preview_like | TODO |
| 24191 | textdraw_compat_has_box | TODO |
| 24195 | textdraw_compat_is_box_marker_text | TODO |
| 24213 | textdraw_compat_ensure_font | TODO |
| 24261 | textdraw_compat_slot_rect | TODO |
| 24359 | textdraw_compat_latch_rendered_bounds | TODO |
| 24371 | textdraw_compat_hit_test | TODO |
| 24407 | textdraw_compat_submit_click | TODO |
| 24426 | textdraw_compat_clear_select_mode | TODO |
| 24447 | textdraw_compat_handle_mouse | TODO |
| 24484 | textdraw_compat_draw_rect_outline | TODO |
| 24494 | class_selection_compat_active | TODO |
| 24516 | class_selection_compat_request_f4 | TODO |
| 24549 | local_death_compat_process_report | TODO |
| 24618 | class_selection_compat_process_after_death_latch | TODO |
| 24707 | class_selection_compat_button_rects | TODO |
| 24758 | class_selection_compat_update_mouse_mode | TODO |
| 24786 | class_selection_compat_handle_mouse | TODO |
| 24848 | class_selection_compat_ensure_resources | TODO |
| 24949 | class_selection_compat_draw_textured_quad | TODO |
| 24977 | class_selection_compat_draw_button_skin | TODO |
| 25142 | class_selection_compat_draw_centered_text | TODO |
| 25165 | class_selection_compat_draw_d3dx_overlay | TODO |
| 25275 | textdraw_sprite_split_name_compat | TODO |
| 25307 | textdraw_sprite_file_exists_compat | TODO |
| 25327 | textdraw_sprite_ensure_txd_compat | TODO |
| 25383 | textdraw_sprite_resolve_txd_compat | TODO |
| 25425 | textdraw_sprite_release_slot_compat | TODO |
| 25446 | textdraw_sprite_prepare_compat | TODO |
| 25501 | textdraw_sprite_draw_native_compat | TODO |
| 25555 | textdraw_sprite_release_all_compat | TODO |
| 25566 | textdraw_preview_scene_member_compat | TODO |
| 25577 | textdraw_preview_release_slot_compat | TODO |
| 25610 | textdraw_preview_release_context_compat | TODO |
| 25650 | textdraw_preview_release_all_compat | TODO |
| 25659 | textdraw_preview_context_ensure_compat | TODO |
| 25750 | textdraw_preview_d3d_capture_compat | TODO |
| 25781 | textdraw_preview_d3d_restore_compat | TODO |
| 25807 | textdraw_preview_render_state_setter_compat | TODO |
| 25822 | textdraw_preview_effective_model_compat | TODO |
| 25842 | textdraw_preview_model_ready_compat | TODO |
| 25937 | textdraw_preview_destroy_instance_compat | TODO |
| 25957 | textdraw_preview_render_instance_compat | TODO |
| 25978 | textdraw_preview_vehicle_colours_apply_compat | TODO |
| 26009 | textdraw_preview_prerender_vehicle_compat | TODO |
| 26034 | textdraw_preview_vehicle_sync_matrix_compat | TODO |
| 26061 | textdraw_preview_render_vehicle_compat | TODO |
| 26084 | textdraw_preview_prepare_compat | TODO |
| 26372 | textdraw_preview_draw_texture_compat | TODO |
| 26468 | textdraw_compat_prepare_model_preview | TODO |
| 26493 | textdraw_compat_draw_cached_model_preview | TODO |
| 26540 | textdraw_compat_draw_model_preview | TODO |
| 26553 | textdraw_compat_draw_preview_placeholder | TODO |
| 26571 | textdraw_compat_preview_scale_color | TODO |
| 26589 | textdraw_compat_preview_palette_color | TODO |
| 26610 | textdraw_compat_preview_model_is_vehicle | TODO |
| 26614 | textdraw_compat_preview_model_is_skin | TODO |
| 26618 | textdraw_compat_draw_vehicle_preview_proxy | TODO |
| 26691 | textdraw_compat_draw_skin_preview_proxy | TODO |
| 26725 | textdraw_compat_draw_object_preview_proxy | TODO |
| 26758 | textdraw_compat_draw_model_preview_proxy | TODO |
| 26796 | textdraw_compat_draw_sprite_preview_placeholder | TODO |
| 26826 | textdraw_compat_color_with_rgb | TODO |
| 26834 | textdraw_compat_brighten_color | TODO |
| 26858 | textdraw_compat_parse_mta_hex_color | TODO |
| 26892 | textdraw_compat_parse_gta_token | TODO |
| 26970 | textdraw_compat_measure_render_line_width | TODO |
| 27017 | textdraw_compat_draw_text_segment | TODO |
| 27046 | textdraw_compat_draw_render_line | TODO |
| 27107 | textdraw_compat_draw_text_segments | TODO |
| 27137 | textdraw_compat_draw_slot | TODO |
| 27259 | textdraw_compat_draw_gta_font_graphics_overlay | TODO |
| 27292 | textdraw_compat_draw_gta_font_game_process_overlay | TODO |
| 27400 | game_text_compat_style_bucket | TODO |
| 27418 | game_text_compat_style_color | TODO |
| 27430 | game_text_compat_style_rect | TODO |
| 27477 | game_text_compat_style_valid | TODO |
| 27481 | game_text_compat_prepare_native_style5 | TODO |
| 27518 | game_text_compat_display_time_ms | TODO |
| 27534 | game_text_compat_clear_slot | TODO |
| 27557 | game_text_compat_clear_all | TODO |
| 27589 | game_text_compat_show_slot | TODO |
| 27633 | game_text_compat_apply_event | TODO |
| 27649 | game_text_compat_active | TODO |
| 27674 | game_text_compat_draw_gta_font_game_process_overlay | TODO |
| 27706 | game_text_compat_update_from_snapshot | TODO |
| 27746 | game_text_compat_draw_d3dx_overlay | TODO |
| 27816 | textdraw_compat_draw_d3dx_overlay | TODO |
| 27852 | dialog_compat_draw_button | TODO |
| 27876 | dialog_compat_measure_wide_text_width | TODO |
| 27888 | dialog_compat_draw_input_value | TODO |
| 27967 | dialog_compat_draw_d3dx_overlay | TODO |
| 28201 | edit_state_compat_draw_button | TODO |
| 28210 | edit_state_compat_draw_d3dx_overlay | TODO |
| 28262 | chat_compat_begin_d3dx_overlay_state | TODO |
| 28319 | chat_compat_end_d3dx_overlay_state | TODO |
| 28327 | netstats_compat_draw_d3dx_overlay | TODO |
| 28402 | chat_compat_draw_d3dx_overlay | TODO |
| 28660 | chat_compat_reset_hook | TODO |
| 28704 | client_fps_qpc_milliseconds_compat | TODO |
| 28730 | client_fps_local_ped_swimming_compat | TODO |
| 28776 | client_fps_pace_original_compat | TODO |
| 28834 | chat_compat_end_scene_hook | TODO |
| 28867 | chat_compat_try_install_d3d_hook_locked | TODO |
| 29017 | chat_compat_try_install_d3d_hook | TODO |
| 29025 | chat_compat_repair_d3d_hook | TODO |
| 29031 | chat_compat_uninstall_d3d_hook | TODO |
| 29070 | chat_compat_draw_overlay | TODO |
| 29220 | samp_exception_filter | TODO |
| 29286 | build_module_relative_path | TODO |
| 29304 | samp_asset_preflight_one_compat | TODO |
| 29346 | samp_asset_preflight_compat | TODO |
| 29354 | samp_asset_read_le16_compat | TODO |
| 29361 | samp_asset_read_le32_compat | TODO |
| 29369 | samp_asset_archive_label_compat | TODO |
| 29382 | samp_asset_ide_source_label_compat | TODO |
| 29393 | samp_asset_section_label_compat | TODO |
| 29406 | samp_asset_trim_inplace_compat | COPIED (awaiting test), SAMPIDX_V1 |
| 29423 | samp_asset_copy_name_compat | COPIED (awaiting test), SAMPIDX_V1 |
| 29445 | samp_asset_name_equal_compat | COPIED (awaiting test), SAMPIMG_V1 all lines SAME; MAP ledger_maps/samp_asset_name_equal_compat.md |
| 29464 | samp_asset_read_exact_compat | COPIED (awaiting test), SAMPIDX_V1 ADAPTED: read_file -> read(2) |
| 29482 | samp_asset_open_read_compat | COPIED (awaiting test), SAMPIDX_V1 ADAPTED: create_file_a -> open(2), path from CFileMgr root, error trace 29501-29503 NOT COPIED |
| 29513 | samp_asset_read_text_file_compat | COPIED (awaiting test), SAMPIDX_V1 ADAPTED: GetFileSize -> fstat, HeapAlloc/HeapFree -> calloc/free, 1 MB limit kept, 3 trace logs NOT COPIED |
| 29565 | samp_asset_strip_comment_compat | COPIED (awaiting test), SAMPIDX_V1 |
| 29585 | samp_asset_next_csv_token_compat | COPIED (awaiting test), SAMPIDX_V1 |
| 29610 | samp_asset_register_ide_line_compat | COPIED (awaiting test), SAMPIDX_V1, 3 trace logs NOT COPIED |
| 29698 | samp_asset_parse_ide_compat | COPIED (awaiting test), SAMPIDX_V1, summary log and line/new-model counters for it NOT COPIED |
| 29761 | samp_asset_register_img_entry_compat | COPIED (awaiting test), SAMPIMG_V1 ADAPTED: 29763, 29769, 29772, 29779, 29781 g_runtime members -> static g_sampAssetImg* (LONG -> int32_t), 44 B x 8192 = 352 KB not measured; no caller until samp_asset_parse_img_compat (29785); counter reset in 32078+ NOT COPIED; MAP ledger_maps/samp_asset_register_img_entry_compat.md |
| 29785 | samp_asset_parse_img_compat | COPIED (awaiting test), SAMPIMG_V1 ADAPTED: HANDLE -> int fd, close_handle shim -> close(2), MAX_PATH -> 1024, g_runtime members -> static g_sampAssetImg*; shim gate 29797-29799 SKIPPED; runtime_tracef 29801-29802, 29809-29810, 29823-29824, 29843-29846 NOT COPIED; also copies read_le32 (29361); VER2 layout (PROBE_TRACE, TODO_VERIFY) NOT CHECKED; no caller until index_build 32098-32100 is copied; MAP ledger_maps/samp_asset_parse_img_compat.md |
| 29850 | samp_asset_model_lookup_compat | COPIED (awaiting test), SAMPIDX_V1 |
| 29860 | samp_asset_registration_model_blocked_compat | TODO |
| 29867 | samp_asset_registration_block_model_compat | TODO |
| 29882 | samp_asset_model_is_indexed_compat | COPIED (awaiting test), SAMPIDX_V1 ADAPTED: Interlocked -> plain variable, no lock |
| 29892 | samp_asset_find_img_entry_compat | COPIED (awaiting test), SAMPIMG_V1 ADAPTED: g_runtime members -> statics, LONG -> int32_t (29893-29894, 29899-29900, 29903); libsamp callers 29937 onward not in the port yet; MAP ledger_maps/samp_asset_find_img_entry_compat.md |
| 29911 | samp_asset_make_ext_name_compat | TODO |
| 29926 | samp_asset_describe_file_compat | TODO |
| 29946 | samp_asset_custom_model_files_ready_compat | TODO |
| 30005 | samp_asset_txd_slot_for_model_compat | TODO |
| 30023 | samp_asset_count_bound_custom_col_models_compat | TODO |
| 30047 | samp_asset_log_object_readiness_compat | TODO |
| 30098 | samp_asset_custom_asset_register_enabled_compat | TODO |
| 30120 | samp_asset_model_registration_allowed_compat | TODO |
| 30143 | samp_asset_custom_render_path_compat | TODO |
| 30191 | samp_asset_custom_asset_bulk_enabled_compat | TODO |
| 30213 | samp_asset_custom_asset_bulk_limit_compat | TODO |
| 30219 | samp_asset_custom_asset_metadata_enabled_compat | TODO |
| 30236 | samp_asset_custom_asset_over_vanilla_enabled_compat | TODO |
| 30261 | samp_asset_custom_asset_dir_reload_limit_compat | TODO |
| 30267 | samp_asset_custom_low_preload_limit_compat | TODO |
| 30273 | samp_asset_request_custom_model_registration_compat | TODO |
| 30340 | samp_asset_register_streaming_image_compat | TODO |
| 30405 | samp_asset_load_streaming_directory_compat | TODO |
| 30425 | samp_asset_read_img_entry_data_compat | TODO |
| 30494 | samp_asset_load_sampcol_collision_compat | TODO |
| 30609 | samp_asset_register_streaming_archives_compat | TODO |
| 30745 | samp_asset_write_model_info_metadata_compat | TODO |
| 30768 | samp_asset_read_model_info_store_count_compat | TODO |
| 30800 | samp_asset_find_atomic_model_info_template_compat | TODO |
| 30835 | samp_asset_write_model_info_slot_compat | TODO |
| 30849 | samp_asset_reset_synthetic_model_info_compat | TODO |
| 30878 | samp_asset_apply_atomic_model_info_flags_compat | TODO |
| 30906 | samp_asset_atomic_model_store_expanded_compat | TODO |
| 30911 | samp_asset_atomic_model_store_count_addr_compat | TODO |
| 30918 | samp_asset_atomic_model_store_capacity_compat | TODO |
| 30926 | samp_asset_register_synthetic_atomic_model_info_compat | TODO |
| 31051 | samp_asset_model_info_store_has_capacity_compat | TODO |
| 31115 | samp_asset_model_info_add_addr_for_entry_compat | TODO |
| 31125 | samp_asset_model_info_kind_for_addr_compat | TODO |
| 31139 | samp_asset_model_info_add_fn_for_entry_compat | TODO |
| 31143 | samp_asset_register_model_info_entry_compat | TODO |
| 31368 | samp_asset_low_preload_source_enabled_compat | TODO |
| 31380 | samp_asset_preload_low_range_window_compat | TODO |
| 31470 | samp_asset_register_custom_model_infos_compat | TODO |
| 31569 | samp_asset_build_prearchive_bulk_plan_compat | TODO |
| 31595 | samp_asset_full_bulk_registration_configured_compat | TODO |
| 31616 | samp_asset_register_custom_model_compat | TODO |
| 31684 | samp_asset_process_pending_registrations_compat | TODO |
| 31826 | samp_asset_warm_custom_assets_compat | TODO |
| 31857 | samp_asset_custom_proxy_enabled_compat | TODO |
| 31874 | local_spawn_skin_apply_enabled_compat | TODO: mapped in ledger_maps/gta_player_ped_set_loaded_model_direct_compat.md (SKINMAP_V1), port has no env gate and behaves as the libsamp default (enabled); no code change |
| 31891 | class_selection_skin_apply_enabled_compat | TODO |
| 31908 | samp_asset_custom_proxy_model_compat | TODO |
| 31964 | samp_asset_custom_model_skip_reason_compat | TODO |
| 31982 | samp_asset_model_describe_compat | TODO |
| 32017 | samp_asset_log_interesting_models_compat | TODO |
| 32030 | samp_asset_log_custom_model_gate_compat | TODO |
| 32078 | samp_asset_index_build_compat | COPIED (awaiting test), SAMPIDX_V1 + SAMPIMG_V1 ADAPTED: IDE and IMG parse (true lines 32098-32102; the old note said 32098-32100), counters and img memset reset 32090, 32095-32096; paths SAMP/SAMP.ide, CUSTOM.ide, SAMP.img, custom.img, SAMPCOL.img (on-disk spelling) under CFileMgr root; 32091 blocked-models memset (array not in port, row 29860), summary 32104-32108 and samp_asset_log_* 32109-32110 NOT COPIED; LS tags of 7 existing lines corrected by one number; libsamp comment 32083-32087 says this index does not register models with the game; MAP ledger_maps/samp_asset_index_build_compat.md |
| 32113 | resolve_module_proc | TODO |
| 32142 | copy_cmd_token | TODO |
| 32164 | parse_u16 | TODO |
| 32187 | parse_u32 | TODO |
| 32206 | preconnect_delay_ms_compat | TODO |
| 32224 | raknet_packet_name | TODO |
| 32269 | chat_add_connect_retry_message_compat | TODO |
| 32288 | network_enter_terminal_disconnect_compat | TODO |
| 32333 | copy_runtime_token | TODO |
| 32351 | configure_raknet_join_profile_once | TODO |
| 32400 | load_settings_from_command_line | TODO |
| 32455 | resolve_initial_entry_gate | TODO |
| 32474 | read_game_entry_gate_value | TODO |
| 32478 | read_game_u8 | TODO |
| 32482 | write_game_u8 | TODO |
| 32486 | gta_apply_disable_enter_exits_compat | TODO |
| 32502 | write_game_float_compat | TODO |
| 32506 | read_game_u8_checked_compat | TODO |
| 32514 | read_game_u16_checked_compat | TODO |
| 32522 | read_game_u32_checked_compat | TODO |
| 32530 | read_game_float_checked_compat | TODO |
| 32538 | restore_post_spawn_mouse_camera_compat | TODO |
| 32587 | read_camera_mode_compat | TODO |
| 32606 | log_camera_mode_compat | TODO |
| 32619 | restore_post_spawn_camera_mode_compat | TODO |
| 32652 | patch_nop | TODO |
| 32668 | patch_copy | TODO |
| 32684 | chat_input_game_controls_apply_compat | TODO |
| 32729 | chat_input_game_controls_restore_compat | TODO |
| 32765 | dialog_game_mouse_on_game_thread_compat | TODO |
| 32785 | dialog_game_mouse_controls_apply_compat | TODO |
| 32884 | dialog_game_mouse_state_flush_compat | TODO |
| 32941 | dialog_game_mouse_controls_flush_compat | TODO |
| 32976 | dialog_game_mouse_controls_activate_compat | TODO |
| 32992 | dialog_game_mouse_controls_restore_code_compat | TODO |
| 33164 | dialog_game_mouse_controls_restore_compat | TODO |
| 33171 | dialog_game_mouse_controls_restore_shutdown_compat | TODO |
| 33184 | chat_input_game_controls_update_compat | TODO |
| 33248 | apply_wanted_level_patch_compat | TODO |
| 33290 | restore_wanted_level_patch_compat | TODO |
| 33311 | patch_copy_expected_first_byte | TODO |
| 33336 | patch_push_imm32_expected_opcode | TODO |
| 33358 | game_pointer_plausible_compat | TODO |
| 33362 | patch_write_u32 | TODO |
| 33366 | patch_write_u8 | TODO |
| 33370 | center_hwnd_cursor_compat | TODO |
| 33384 | visible_cursor_recenter_patch_apply_compat | TODO |
| 33412 | visible_cursor_recenter_patch_restore_compat | TODO |
| 33445 | apply_resolution_unlock_patches_compat | TODO |
| 33508 | apply_default_resolution_patch_compat | TODO |
| 33528 | env_flag_enabled_default_compat | TODO |
| 33537 | samp_asset_atomic_model_store_target_capacity_compat | TODO |
| 33542 | samp_asset_atomic_model_store_bytes_compat | TODO |
| 33546 | samp_asset_call_atomic_model_info_ctor_compat | TODO |
| 33567 | samp_asset_construct_atomic_model_store_compat | TODO |
| 33605 | samp_asset_atomic_model_store_patch_pointer_compat | TODO |
| 33635 | samp_asset_atomic_model_store_fix_model_ptrs_compat | TODO |
| 33669 | samp_asset_expand_atomic_model_store_compat | TODO |
| 33815 | display_mode_desktop_request_compat | TODO |
| 33848 | parse_display_mode_request_compat | TODO |
| 33883 | load_display_mode_request_compat | TODO |
| 33903 | video_mode_score_compat | TODO |
| 33926 | d3d9_display_mode_depth_compat | TODO |
| 33936 | d3d9_display_mode_format_for_depth_compat | TODO |
| 33940 | display_mode_index_is_used_compat | TODO |
| 33954 | force_display_mode_slot_compat | TODO |
| 34036 | force_startup_display_modes_compat | TODO |
| 34071 | find_best_video_mode_compat | TODO |
| 34121 | apply_startup_video_mode_compat | TODO |
| 34165 | select_device_on_call_compat | TODO |
| 34189 | write_u32_unaligned_compat | TODO |
| 34199 | build_select_device_stub_compat | TODO |
| 34254 | install_select_device_hook_compat | TODO |
| 34322 | uninstall_select_device_hook_compat | TODO |
| 34340 | patch_zero_memory | TODO |
| 34356 | relocate_scan_list_compat_once | TODO |
| 34452 | install_call_disp_hook_compat | TODO |
| 34489 | restore_call_disp_hook_compat | TODO |
| 34537 | remote_vehicle_collision_target_compat | TODO |
| 34555 | remote_vehicle_collision_should_skip_compat | TODO |
| 34589 | remote_vehicle_process_entity_collision_hook_compat | TODO |
| 34616 | remote_vehicle_camera_collision_hook_compat | TODO |
| 34642 | remote_vehicle_collision_read_call_target_compat | TODO |
| 34657 | remote_vehicle_collision_install_hooks_compat | TODO |
| 34765 | remote_vehicle_collision_uninstall_hooks_compat | TODO |
| 34862 | gang_zone_compat_read_call_target | TODO |
| 34874 | gang_zone_compat_original_callsite_matches | TODO |
| 34896 | gang_zone_compat_draw_callback | TODO |
| 34934 | gang_zone_compat_create_hook_stub | TODO |
| 34968 | gang_zone_compat_free_hook_stub | TODO |
| 34983 | gang_zone_compat_restore_owned_call | TODO |
| 35022 | gang_zone_compat_uninstall_render_hooks | TODO |
| 35032 | gang_zone_compat_install_render_hooks | TODO |
| 35095 | game_process_hook_callback_compat | TODO |
| 35138 | create_game_process_hook_stub | TODO |
| 35179 | free_game_process_hook_stub | TODO |
| 35193 | install_game_process_hook_compat | TODO |
| 35225 | uninstall_game_process_hook_compat | TODO |
| 35238 | ensure_script_gate_writable | TODO |
| 35255 | restore_script_gate_writable | TODO |
| 35267 | scripts_process_hook_compat | TODO |
| 35301 | install_scripts_process_hook_compat | TODO |
| 35322 | uninstall_scripts_process_hook_compat | TODO |
| 35334 | apply_pregame_compat_patches_once | TODO |
| 35384 | apply_ingame_compat_patches_once | TODO: VEHPOOL_V1 ADAPTED (user gave go, awaiting test): 35390,35425 vehicle_pool_patch bytes 6A 00 68 C6 02 00 00 (push 0x2C6 = 710) -> Pools.h:37 NUM_VEHICLES 110 -> 2001 (DIFFERENT from libsamp 710, user-set to match NUM_VEHICLE_STRUCTURES 2001; used by Pools.cpp:51); crash log samp_crash.log: 4 SIGSEGV in CVehicle ctor via CreateCarForScript with pools veh=109/110, 109/110, 107/110, 106/110; effect unknown until tested; NOT CHECKED: replay.h uint8 vehicle index fields (38, 175) cannot hold slots above 255, replay only; other uses of NUM_VEHICLES (Vehicle.cpp:1193,1194,1220, replay.cpp, World.cpp:108 arrays grow), memory for 2001 slots, the other pool patches of 35385-35430 not copied; SPRAY_V1 ADAPTED (user approved): 35487-35488 patch of 0x44AC75 (bytes 35389 = mov al,1) -> garages.cpp:505 call CGarages::IsCarSprayable(FindPlayerVehicle()) replaced by true, COPIED (awaiting test); effect: every vehicle sprayable (BMX, fire truck, ambulance, bus, coach too); NOT CHECKED: 0x44AC75 = garages.cpp:505 (only one caller, web posts agree, address not shown by reading), libsamp applies it only in MP session (gate NOT COPIED), engine file edited outside port/ios/samp; all other patches in the function NOT MAPPED; see ledger_maps |
| 35547 | clamp_launch_startgame_flags | TODO |
| 35569 | apply_time_passing_patch_compat | TODO |
| 35599 | restore_time_passing_patch_compat | TODO |
| 35617 | valid_world_time_compat | TODO |
| 35621 | apply_network_clock_compat | TODO |
| 35645 | apply_network_time_weather_compat | COPIED (awaiting test): PORT-ONLY WEATHERTEST_V1 (awaiting test, diagnostic, user approved 2026-12-14): one line after SampGame.inc SampApplyTimeWeather's early return maps server weather 9 (WEATHER_FOGGY_SF) to 0 (WEATHER_EXTRASUNNY_LA); libsamp copy NOT edited; remove = delete that one line; weather_apply crumb then prints id=0 so the server's 9 is not visible in it; effect unknown until tested; NOT CHECKED: that fog hides the ground, ForceWeatherNow(0) look at night. WEATHER_V1 ADAPTED (user approved 2026-12-14, items 1+2): 35646, 35660-35661 -> CWeather::OldWeatherType/NewWeatherType, 35647+35656-35658 -> CClock::SetGameClock; DIFFERENT: world_time_valid term not copied (port timeOk gate kept, equivalence not shown), port reject of id>=WEATHER_LAST kept so writes sit inside its else, weather before time (port order), writes inside existing port latches; 35662 apply_network_clock_compat SKIPPED (user chose A 2026-12-14: patch_copy of x86 code; HUD state covered by the PORT-ONLY clock block; time-passing switch 35625/35632 not covered), 35664-35669 log-once; NOT CHECKED: 0xC81320/0xC8131C = Old/New, weather.cpp:482-494 override, SetGameClock ms tick reset; see ledger_maps |
| 35672 | apply_connect_wait_flags_compat | TODO |
| 35702 | apply_startgame_flags_compat | TODO |
| 35729 | apply_session_frontend_hold_flags_compat | TODO |
| 35771 | maintain_connect_wait_state | TODO |
| 35792 | count_required_vehicle_models_compat | TODO |
| 35828 | apply_raknet_init_game_settings_compat | TODO |
| 35937 | gta_local_set_weapon_ammo_compat | TODO |
| 35978 | gta_player_ped_trace_atomic_cb_compat | TODO |
| 36016 | gta_player_ped_trace_render_clump_compat | TODO |
| 36070 | gta_player_ped_set_initial_state_compat | TODO |
| 36147 | gta_player_ped_set_loaded_model_direct_compat | TODO (SKINMAP_V1: MAP stored ledger_maps/gta_player_ped_set_loaded_model_direct_compat.md, port applies the skin through SampApplyLocalLook SampGame.inc:2671-2736; S1 follow task NOT FOUND, S2 x86 clothes guard NOT CHECKED, S3 model write redundant per Entity.cpp:149, none patched; SKINVOICE_V1: only 36328-36329 copied, see row 39583; SKINANIM_V1 PORT-ONLY in PlayerPed.cpp ProcessAnimGroups, skin anims for non-CJ local player, no libsamp source found; rest not mapped); SKINANIM_V2 PORT-ONLY (approved, awaiting test): non-CJ skin also uses model group for 2-handed weapons; SKINSPEED_V1 PORT-ONLY (approved 2026-12-13, awaiting test): non-CJ local skin walk/run/sprint/start-walk animation speed = CJ root speed / skin root speed (end keyframe Y / total time), SetRealMoveAnim in PlayerPed.cpp; NOT CHECKED: compile, runtime, X-extracting clips, remote players; SKINSPEED_V2 PORT-ONLY (user chose option 1 on 2026-12-13, TESTED: user said it works and looks clean): V1 animation-speed block removed (looked sped up), the ratio now scales m_vecCurrentVelocity in CPed::CalculateNewVelocity (Ped.cpp) for the local player only, PED_IDLE/PED_ATTACK, walk/run/sprint move state; NOT CHECKED: compile, runtime, foot slide, shooting while moving; CJWALK PORT-ONLY (user approved B, awaiting test): local player uses CJ anims when InitGame use_cj_walk=1 (open.mp 2b4a69d core.hpp:134,165; core_impl.hpp:1380), skin anims when 0; gates SKINANIM_V2 and SKINSPEED_V2; libsamp reads the field (raknet_client_adapter.cpp:2897,2987) and has no use of it found in runtime_bridge.c; remote peds NOT CHECKED; PORT-ONLY RANIMGRP_V1 (awaiting test): remote peds use ANIM_PLAYER_PED when the server sets use_cj_walk, else the model group; see ledger_maps/ranimgrp_v1.md |
| 36356 | gta_local_set_skin_compat | TODO |
| 36372 | gta_remote_player_set_skin_compat | TODO |
| 36477 | rpc_target_is_local_compat | TODO |
| 36499 | gta_apply_player_skill_compat | TODO |
| 36526 | gta_apply_default_weapon_skills_compat | TODO |
| 36545 | gta_apply_shop_name_compat | TODO |
| 36589 | gta_apply_player_drunk_compat | TODO |
| 36602 | gta_apply_widescreen_compat | TODO |
| 36611 | gta_apply_legacy_drunk_handling_compat | TODO |
| 36623 | gta_apply_player_fighting_style_compat | TODO |
| 36647 | gta_apply_player_pos_find_z_compat | COPIED (awaiting test): FINDZ_V1 teleport goes through gta_entity_teleport_compat (36663); inline in SampForcedMove, no standalone function; script failure arm unreachable in port; PORT-ONLY RequestCollision before teleport; see ledger_maps |
| 36666 | gta_apply_player_velocity_compat | TODO |
| 36676 | gta_remove_local_player_from_vehicle_compat | TODO |
| 36718 | gta_clear_player_animations_compat | TODO |
| 36743 | gta_apply_current_vehicle_velocity_compat | TODO |
| 36771 | gta_disable_checkpoint_marker_compat | TODO |
| 36778 | gta_set_race_checkpoint_compat | TODO |
| 36808 | gta_disable_race_checkpoint_compat | TODO |
| 36817 | gta_apply_pickup_event_compat | COPIED (awaiting test): PICKUPEV_V1 notify guard cleared on a new event (36827); pool-id bound same by reading; open: model load (0247/038B) DIFFERENT, event applied on the game tick through g_pick DIFFERENT; see ledger_maps |
| 36852 | gta_destroy_all_pickups_compat | TESTED via session reset; DIFFERENT: port mirror table g_pick cleared, GTA pickups removed next frame |
| 36864 | gta_pickup_collected_callback_compat | COPIED (awaiting test): PICKUPCB_V1 guard set only when send returns 0 (36901-36903), in the PICKSHOP touch stand-in; SKIPPED: x86 collect hook and pool-address math (gta_sa.exe+0x579C6); netgame_state gate DIFFERENT; see ledger_maps |
| 36914 | gta_process_pickups_compat | TESTED, PICKUP_V1-V2; open: spawn gate, collect hook (fallback path used) DIFFERENT; see ledger_maps |
| 36972 | gta_process_checkpoints_compat | TODO |
| 36998 | game_session_reset_to_preconnect_compat | TESTED; open: 265 rows NOT CHECKED, jetpack DIFFERENT, interior snapshot DIFFERENT, gamemode_restart caller not mapped (see ledger_maps) |
| 37347 | game_mode_restart_compat_update_from_snapshot | COPIED (awaiting test), GMXRESET_V1: gate 37348-37355 and caller 37859 copied; reset at 37362 ADAPTED to port tables and sequence watermarks, port back to class selection (g_step 1); PORT-ONLY spawnDone re-arm; NOT COPIED: rest of 36998 reset (dialog, menu, actors, local weapons/money/gravity/time); see ledger_maps; VEHGMX_V1 adds 37122-37124 (interior reset to 0) on restart |
| 37369 | client_control_compat_update_from_snapshot | TESTED, spectate part only; PORT-ONLY HANDSUP_CLEAR_V1 (awaiting test): special action NONE also aborts the hands-up task (libsamp 37529-37534 does not); see ledger_maps/handsup_clear_v1.md |
| 37655 | camera_rpc_seq_after | TODO |
| 37665 | camera_rpc_seq_next | TODO |
| 37673 | camera_rpc_compat_queue_from_snapshot | TODO |
| 37702 | camera_rpc_compat_apply_pending | TODO |
| 37796 | refresh_raknet_rpc_snapshot_compat | TODO |
| 38576 | maintain_online_session_state | TODO |
| 38672 | gta_code_ptr_compat | TODO |
| 38683 | gta_vtable_ptr_compat | TODO |
| 38687 | gta_find_player_ped_compat | TODO |
| 38691 | gta_script_push_i_compat | TODO |
| 38702 | gta_script_push_f_compat | TODO |
| 38713 | gta_script_push_s_compat | TODO |
| 38738 | gta_script_execute_with_locals_compat | TODO |
| 38774 | gta_script_command_va_compat | TODO |
| 38853 | gta_script_command_compat | TODO |
| 38863 | gta_script_command_condition_compat | TODO |
| 38873 | gta_streaming_request_model_compat | COPIED (awaiting test): STREAMREQ_V1 ADAPTED (user approved 2026-12-14, items A+B): 38882 via helpers 7524-7526 and 7551-7565 -> CModelInfo::GetModelInfo (ModelInfo.h:102; ms_modelInfoPtrs is private), 38874-38876 and 38889 -> CStreaming::RequestModel (streaming.cpp:778). DIFFERENT: __cdecl dropped, 7552 pointer local and 7563-7564 merged into one return, trace 38884-38886 not copied (no port logger approved). Wrapper has no callers yet (callers are separate rows). NOT CHECKED: that 0x4087E0 is CStreaming::RequestModel, compile, runtime |
| 38892 | gta_streaming_request_resource_compat | TODO |
| 38909 | gta_streaming_load_all_requested_compat | TODO |
| 38917 | gta_prepare_scene_at_compat | COPIED (awaiting test): SCENEPREP_V1, function and traces; 38952 uses CColStore::RequestCollision (script7.cpp:471-476); crumbs replace runtime_tracef; entry and game_started fields of 38956-38959 SKIPPED (Windows memory); skin and LoadAll arms (38918-38948) MISSING, ADAPTABLE, unreachable (all callers pass -1); spawn shares the call and logs reason=server_player_pos: DIFFERENT; preconnect caller NOT FOUND; see ledger_maps |
| 38962 | mp_bridge_record_script_failure | TODO |
| 38970 | gta_refresh_streaming_at_compat | TODO |
| 38982 | gta_restart_if_wasted_at_compat | TESTED (user 2026-12-14: spawn now loads correctly, A/B/C/D not isolated): ADAPTED (approved), 0x016C = index 364 COMMAND_ADD_HOSPITAL_RESTART, body script2.cpp:257-265 at SampGame.inc:3599-3607 (SPAWNFIN_V1); NOT CHECKED: restart array bound (MAX_RESTART_POINTS 10), effect on respawn point; see ledger_maps/spawn_finalize_46339.md |
| 38994 | mp_session_apply_player_play_sound_compat | TODO |
| 39013 | mp_session_animation_text_valid_compat | TODO |
| 39031 | mp_session_resolve_animation_actor_compat | TODO |
| 39062 | attached_object_compat_slot | TODO |
| 39069 | attached_object_compat_scale_plausible | TODO |
| 39076 | attached_object_compat_decrement_pending_count | TODO |
| 39083 | attached_object_compat_decrement_active_count | TODO |
| 39090 | attached_object_compat_destroy_slot | TODO |
| 39119 | attached_object_compat_destroy_player | TODO |
| 39130 | attached_object_compat_actor_position | TODO |
| 39160 | attached_object_compat_prepare_model | TODO |
| 39207 | attached_object_compat_create_slot | TODO |
| 39296 | attached_object_compat_apply_event | TODO |
| 39347 | attached_object_compat_flush_pending | TODO |
| 39370 | attached_object_compat_update_from_snapshot | TODO |
| 39407 | attached_object_compat_reset_pool | TODO |
| 39432 | gta_play_crime_report_compat | TODO |
| 39507 | crime_report_compat_update_from_snapshot | TODO |
| 39532 | mp_session_apply_animation_compat | TODO |
| 39583 | gta_reset_ped_audio_attributes_compat | COPIED (awaiting test): ADAPTED (approved), m_PedSpeechAudioEntity.Initialise after local skin SetModelIndex; spawn_finalize call 46488 COPIED (SPAWNFIN_V1, TESTED only as part of the batch, user 2026-12-14 spawn loads, not isolated, SampGame.inc:3612); 0x4E68D0 equivalence NOT CHECKED; see ledger_maps |
| 39619 | gta_ped_is_in_vehicle_compat | TODO |
| 39633 | gta_ped_read_vehicle_compat | TODO |
| 39651 | gta_entity_direct_position_compat | TODO |
| 39676 | gta_entity_write_position_preserve_speed_compat | TODO |
| 39708 | gta_remove_building_pool_compat | COPIED (awaiting test), ADAPTED: engine pools; used only for A69 doors (A69OPEN_V1), RPC 43 not ported |
| 39765 | gta_remove_building_event_compat | COPIED (awaiting test), ADAPTED: engine pools; used only for A69 doors (A69OPEN_V1), RPC 43 not ported |
| 39776 | remove_building_store_event_compat | TODO |
| 39798 | remove_building_compat_update_from_snapshot | TODO |
| 39841 | remove_building_compat_reset | TODO |
| 39862 | gta_entity_read_position_compat | TODO |
| 39889 | gta_entity_write_move_speed_compat | TODO |
| 39901 | gta_entity_write_turn_speed_compat | TODO |
| 39915 | gta_entity_write_unoccupied_axes_compat | COPIED (awaiting test), ADAPTED: inline in vehicle_compat_apply_unoccupied_sync |
| 39956 | gta_entity_write_quaternion_compat | TODO |
| 40030 | gta_entity_apply_move_speed_compat | TODO |
| 40054 | gta_entity_read_yaw_quaternion_compat | TODO |
| 40094 | gta_entity_read_full_quaternion_compat | TODO |
| 40136 | gta_entity_read_move_speed_compat | TODO |
| 40152 | gta_entity_read_turn_speed_compat | TODO |
| 40173 | gta_entity_read_unoccupied_axes_compat | TODO |
| 40213 | valid_world_position_compat | SAME-by-use: expression copied inline in 3 patches; no standalone port function |
| 40218 | gta_ped_current_weapon_slot_compat | TODO |
| 40254 | local_current_weapon_compat | TODO |
| 40298 | local_onfoot_keys_from_input_compat | TODO; PORT-ONLY WALK_V1 (awaiting test): ALT sends KEY_WALK 0x400 on foot (omp-stdlib 716125e omp_player.inc:373), engine walk clamp TaskPlayer.cpp:1279-1280 removed in samp_main_hooks.py; PORT-ONLY KEYS_V1 (awaiting test): on foot crouch 2, sprint 8, secondary 16, jump 32, aim 128 from engine pad getters (omp-stdlib 716125e omp_player.inc:361-372); PORT-ONLY KEYS_FROZEN_V1 (TESTED: user: worked in the wtls2 clothing shop): sprint 8, secondary 16, jump 32 read raw from pad NewState (ButtonCross, ButtonTriangle, ButtonSquare: Pad.cpp:1188, 848, 1167) so they reach the server while controls are script-disabled; pad Mode and bDisablePlayerEnterCar ignored, NOT CHECKED; ONFOOT_FIRE_V1 COPIED (awaiting test): 40300 fire bit ADAPTED to pad->GetWeapon, so punches and held fire are sent; see ledger_maps/onfoot_keys_v1.md |
| 40307 | local_incar_keys_from_input_compat | TODO; FIREKEY_V1 (approved, awaiting test): only 40318-40320 fire bit copied, ADAPTED to pad->GetWeapon; see ledger_maps; KEYS_V1 (awaiting test): 40332-40333 horn bit copied, ADAPTED to pad->GetHorn; PORT-ONLY secondary 16, look right 64, look left 256; PORT-ONLY KEY2 (awaiting test, user go 2026-12-16): R3 in car sends KEY_SUBMISSION 0x200; controller screen shows built-in keys |
| 40338 | local_key_down_compat | TODO |
| 40342 | local_incar_analogs_from_input_compat | TODO |
| 40365 | local_onfoot_analogs_from_input_compat | TODO |
| 40395 | local_damage_find_remote_target_with_limits_compat | TODO |
| 40484 | local_damage_find_remote_target_compat | TODO |
| 40491 | process_local_damage_compat | TODO |
| 40552 | gta_local_stream_entity_compat | TODO |
| 40568 | refresh_local_streaming_from_entity_compat | TODO; PORT-ONLY WORLDREQ_PLAYER (TESTED by user 2026-12-16: worked, interiors load too, loading is slow); PORT-ONLY LOADSPEED_V1 (awaiting test, effect unknown until tested): three extra CStreaming::LoadRequestedModels() calls per tick before SampPhase(vehicles) in SampGame.inc, user-requested test, NOT CHECKED: frame time, real speedup: AddModelsToRequestList(player pos, 0) added after the RequestCollision call of the port refresh block (SampGame.inc); libsamp 40606-40614 uses 04E4 only and says no direct scene loads, so this is not a libsamp copy; NOT CHECKED: whether the camera mode after spawn is the cause, effect on load time and memory; PORT-ONLY LOADBUDGET (awaiting test, user asked): while more than 8 models are queued, wait on reads and load up to 10 ms per tick; NOT CHECKED: frame hitch, real speedup |
| 40629 | samp_absf_compat | TODO |
| 40633 | gta_entity_teleport_compat | COPIED (awaiting test): TELEPORT_V1; entity range, vtable and code pointer checks SKIPPED; x86 gate and vtable call DIFFERENT (engine virtual Teleport); callers 36663, 36740, 40690 not mapped here; see ledger_maps |
| 40681 | gta_preconnect_position_local_player_compat | TODO |
| 40694 | gta_frontend_menu_active_compat | TODO |
| 40703 | preconnect_frontend_connect_allowed_compat | TODO |
| 40751 | gta_entity_rw_object_compat | TODO |
| 40759 | samp_object_material_entity_hash_compat | TODO |
| 40763 | samp_object_material_entity_map_lookup_compat | TODO |
| 40785 | samp_object_material_entity_map_insert_compat | TODO |
| 40820 | samp_object_material_entity_map_remove_compat | TODO |
| 40834 | samp_object_material_release_texture_compat | TODO |
| 40850 | samp_object_material_bounded_strlen_compat | TODO |
| 40862 | samp_object_material_copy_name_compat | TODO |
| 40879 | samp_object_material_free_state_compat | TODO |
| 40891 | samp_object_material_release_object_compat | TODO |
| 40918 | samp_object_material_release_all_compat | TODO |
| 40928 | samp_object_material_store_material_compat | TODO |
| 41065 | samp_object_material_store_event_compat | TODO |
| 41095 | samp_object_material_resync_object_compat | TODO |
| 41130 | samp_object_material_resync_all_compat | TODO |
| 41148 | samp_object_material_read_texture_compat | TODO |
| 41194 | samp_object_material_prepare_state_compat | TODO |
| 41387 | samp_object_material_prepare_pending_compat | TODO |
| 41436 | samp_object_material_read_geometry_snapshot_compat | TODO |
| 41479 | samp_object_material_render_save_material_compat | TODO |
| 41501 | samp_object_material_render_save_geometry_compat | TODO |
| 41522 | samp_object_material_render_material_cb_compat | TODO |
| 41574 | samp_object_material_render_atomic_cb_compat | TODO |
| 41611 | samp_object_material_render_restore_compat | TODO |
| 41633 | samp_object_material_render_hook_compat | TODO |
| 41740 | samp_object_material_install_render_hook_compat | TODO |
| 41784 | samp_object_material_uninstall_render_hook_compat | TODO |
| 41810 | samp_object_material_apply_event_compat | TODO |
| 41822 | rp_anim_blend_clump_offset_ready_compat | TODO |
| 41826 | preconnect_anim_runtime_ready_compat | TODO |
| 41840 | preconnect_ped_anim_ready_compat | TODO |
| 41860 | samp_animation_index_from_gta_anim_compat | PORT-ONLY (awaiting test): ANIMNAMES_V1 replaces the call to the copied table (SampAnimIndex kept, unused) with a lib:name lookup over 1815 names (samp_anim_names.inc), server-applied anims included; the libsamp ids are each 2 higher than the open.mp-sdk table (41860 copy, documented, libsamp not changed); NOT CHECKED: iOS build, block names in game data, flags value vs real SA-MP, server anticheat; see ledger_maps/animnames_v1.md |
| 41969 | gta_anim_assoc_read_sync_candidate_compat | TODO |
| 42005 | gta_ped_read_sync_animation_compat | TESTED (user said tested): ANIM_V3 self-link break (42060-42061); open: runtime ready and clump offset checks (42015-42018) SKIPPED, rw object read 42020 NOT CHECKED against m_pRwObject, clump_data and link walk (42025-42032) DIFFERENT (port uses RpAnimBlendClumpGetFirstAssociation), range and readability checks SKIPPED, output *out (42069) DIFFERENT (samp_ios_set_onfoot_anim); NOTED: row 41969 line 41986 isfinite(blend) MISSING in port, row 41860 table compared by reading, no MAP; see ledger_maps/gta_ped_read_sync_animation_compat.md |
| 42073 | preconnect_player_clothes_ready_compat | TODO |
| 42166 | preconnect_scene_hash_append_compat | TODO |
| 42180 | preconnect_scene_snapshot_compat | TODO |
| 42403 | preconnect_scene_semantic_ready_compat | TODO |
| 42463 | preconnect_request_game_load_once_compat | TODO |
| 42494 | preconnect_hold_world_warmup_compat | TODO |
| 42511 | apply_preconnect_frontend_compat | TODO |
| 42876 | byte_from_percent_float_compat | TODO |
| 42889 | local_weapon_valid_compat | TODO |
| 42893 | local_weapon_model_id_compat | TODO |
| 42991 | gta_local_weapon_model_loaded_compat | TODO |
| 42998 | gta_local_request_weapon_model_compat | TODO |
| 43044 | gta_local_ped_vtable_valid_compat | TODO |
| 43055 | gta_local_clear_weapons_direct_compat | TODO |
| 43081 | gta_local_give_weapon_direct_compat | TODO |
| 43115 | local_weapon_is_firearm_compat | TODO |
| 43119 | local_weapon_damage_compat | TODO |
| 43145 | gta_local_give_weapon_compat | TODO |
| 43187 | gta_entity_read_forward_compat | TODO |
| 43209 | gta_ped_read_aim_z_compat | COPIED (awaiting test): ADAPTED (1-2 approved), SampGame.inc before SampSendAim, engine accessor CPedIK::SampTorsoPitch; open: range and readability checks dropped, engine torso pitch behavior and iOS build NOT CHECKED; see ledger_maps |
| 43243 | gta_ped_read_current_weapon_ammo_compat | SKIPPED: only caller is 43529 in send_bullet_sync_compat (row 43486 SKIPPED), after the 43514 return taken when the impact hook is installed |
| 43288 | gta_weapon_uses_clip_state_compat | COPIED (awaiting test): SampGame.inc before SampSendAim, used by the ws line (LS:43295); rest of 43292 not touched; see ledger_maps |
| 43292 | gta_camera_zoom_weapon_state_compat | COPIED (awaiting test): ADAPTED (1-2 approved), SampGame.inc before SampSendAim, inline ws/zoom lines replaced (43460); open: range and readability checks dropped, iOS build and 0xB6F250 = TheCamera.Cams[0].FOV address NOT CHECKED; see ledger_maps |
| 43342 | gta_camera_read_aim_compat | COPIED (awaiting test): ADAPTED (1-4 approved), SampGame.inc before SampSendAim, inline lines replaced (43452); fallback front now reads matrix up (offset 32) as libsamp does; open: TheCamera address, no-matrix case, iOS build NOT CHECKED; see ledger_maps |
| 43400 | local_sync_interval_ms_compat | TODO (MAP stored, no code change, all rows classified, none SAME); open: no standalone function, inlined at samp_net_ios.cpp:2326-2327, 2387-2388, 2435-2436, 2461-2462, 2561-2562 DIFFERENT (double ms, no DWORD); array bound test 43403-43405 MISSING (literal indices < 6 by reading); source g_snap vs g_runtime.raknet_init_send_rates DIFFERENT, writers 35870 / 47425 vs :80 / :2842 NOT CHECKED; range test and fallbacks same by reading; `if (g_snap)` PORT-ONLY; see ledger_maps |
| 43421 | send_aim_sync_compat | TESTED, AIM_V1; open: gates, weapon source (0470), aim_z first path, rotation fallback DIFFERENT/MISSING; see ledger_maps |
| 43486 | send_bullet_sync_compat | SKIPPED: fallback poller, libsamp returns at 43514 when the impact hook is installed; port hooks CWeapon::DoBulletImpact; see ledger_maps |
| 43637 | bullet_impact_read_weapon_compat | COPIED (awaiting test): ADAPTED (1 approved), takes the hook's weapon value instead of weapon_ptr, SampGame.inc before SampBulletImpactHook; open: pointer and readability checks dropped, iOS build NOT CHECKED; see ledger_maps |
| 43651 | bullet_impact_find_actor_compat | NOT FOUND: no actor slot table or actor ped resolve found in port/ios/samp (needs actor_slots and actor_compat_resolve_ped 22688; actor rows from 22336 are TODO); callers 43806, 43893; revisit after the actor rows |
| 43667 | bullet_impact_find_remote_player_compat | TODO |
| 43685 | bullet_impact_find_object_compat | TODO |
| 43701 | bullet_impact_world_to_entity_offset_compat | TODO |
| 43747 | bullet_impact_hook_callback_compat | TESTED, BULLET_V1-V2; open: gates, remote-player test DIFFERENT; see ledger_maps |
| 43873 | actor_damage_hook_callback_compat | TODO (TYREPOP_V1 PORT-ONLY (user asked 2026-12-13, awaiting test): bTyresDontBurst forced false on every streamed vehicle so your shots on a wheel burst it on your screen via the engine's own bullet path; local only, others' clients decide what they see; NOT CHECKED: runtime, whether RPC 98 resets it, bikes; VEHDMG_V1 PORT-ONLY (user chose B 2026-12-13, awaiting test): driver reports its own vehicle's panel/door/light/tyre damage with RPC 106 when it changes (libsamp has no sender, layout open.mp 2b4a69d vehicle.hpp:278-303, server accepts only from the driver and applies to the sender's own vehicle); NOT CHECKED: send priority/reliability, echo loops, runtime; TEAM_V1 PORT-ONLY, user approved 2026-12-13, COPIED-equivalent awaiting test: libsamp has no team check, hook only handles local damager 43883-43885; port skips damage when a remote damager hits the local player and both teams were set by RPC 69 / world add and match; unset team = damage as before; no-team number NOT FOUND so not excluded; effect unknown until tested) |
| 43933 | gta_entry_hook_rel32_compat | TODO |
| 43946 | gta_entry_hook_build_jump_compat | TODO |
| 43958 | gta_entry_hook_create_trampoline_compat | TODO |
| 43989 | bullet_impact_hook_create_stub_compat | TODO |
| 44035 | actor_damage_hook_create_stub_compat | TODO |
| 44092 | gta_entry_hook_free_code_compat | TODO |
| 44104 | pickup_collect_hook_create_stub_compat | TODO |
| 44145 | menu_gxt_hook_create_stub_compat | TODO |
| 44257 | weapon_hooks_pin_module_compat | TODO |
| 44279 | install_menu_gxt_hook_compat | TODO |
| 44341 | install_pickup_collect_hook_compat | TODO |
| 44399 | install_bullet_impact_hook_compat | TODO |
| 44477 | remote_bullet_los_call_patch_compat | TODO |
| 44493 | install_remote_bullet_los_hooks_compat | TODO |
| 44592 | install_actor_damage_hook_compat | TODO |
| 44656 | uninstall_remote_bullet_los_hooks_compat | TODO |
| 44704 | uninstall_bullet_impact_hook_compat | TODO |
| 44732 | uninstall_actor_damage_hook_compat | TODO |
| 44757 | uninstall_menu_gxt_hook_compat | TODO |
| 44791 | uninstall_pickup_collect_hook_compat | TODO |
| 44823 | vehicle_compat_local_passenger_seat | TODO (MAP stored, no code change, all rows classified, none SAME); open: no standalone function, inline SampGame.inc:1546-1549 DIFFERENT; pointer range test 44831 MISSING; driver test 44832-44833 DIFFERENT (offset 1120 = pDriver 0x460 same by reading, read-failure arm no port line); readability 44836-44839 SKIPPED; slot stride 44837 NOT CHECKED (4 bytes vs port pointer size); loop bound 8 and compare 44841 same by reading; see ledger_maps |
| 44851 | ped_is_network_player_compat | TODO (MAP stored, no code change, all rows classified, none SAME); open: no standalone function, inline SampGame.inc:1424-1427 DIFFERENT; range test 44856 MISSING (port null test PORT-ONLY); slot gates active/spawned 44865-44866 and ped resolve 44867 DIFFERENT (g_sampPed writers 2934, 2942, 2952, 2990, 3013 listed, equivalence NOT SHOWN, left uncopied); readability 44871 SKIPPED; ped type offset 1432 = m_nPedType 0x598 and bound 1000 same by reading; see ledger_maps |
| 44880 | vehicle_compat_local_is_first_player_passenger | TODO (MAP stored, no code change, all rows classified, none SAME); open: port counterpart SampUnoccupied SampGame.inc:1415-1431 DIFFERENT (also sends); range tests 44888-44889 MISSING; driver test DIFFERENT (port pDriver != NULL :1417 any driver, libsamp 44889 local driver only); readability 44893-44896 SKIPPED; slot stride 44894 NOT CHECKED; net test 44898 DIFFERENT (see ped_is_network_player_compat); loop bound 8, compare 44901, seat = i + 1, first-net-player outcome same by reading; see ledger_maps |
| 44912 | local_passenger_entry_compat | TESTED (user passed 2026-12-13 on stock SA-MP and the port: passenger get in and sync): adapted to the native engine, SampLocalPassengerEntry SampGame.inc:2376-2457, call :1467-1468, wrapper samp_net_ios.cpp:2255-2262 returns the send result; G key = DPadUp edge (NewState/OldState), opcodes 01B9 / 05CA via engine handler bodies + SampGiveTask; open: 44924 gates DIFFERENT, 44948-44952 slot predicate DIFFERENT, 44978 weapon slot / server_armed arms MISSING (row 40254), 44982 no script_ok failure detection, 44994 clock DIFFERENT; PASSENGER_V2 (approved A): PORT-ONLY old enter-task RPC 26 trigger and enterVid latch line REMOVED, unused enterVid declarator left; user report: passenger desync (entered with G), no log; NOT CHECKED: touch G key button, real iOS build, FindTaskActiveByType vs Timed task; see ledger_maps; PORT-ONLY DRIVER_ENTRY_V1 (awaiting test): SampDriverEnterExit sends RPC 26 passenger=0 on the driver enter task and RPC 154 after leaving the driver seat; libsamp: no driver sender found (only 44991 passenger, 45032); wire layout open.mp 2b4a69d Shared/NetCode/vehicle.hpp:172-222; NOT CHECKED: compile, touch button uses TASK_COMPLEX_ENTER_CAR_AS_DRIVER, reconnect reset of entering/seated, any effect on the packetloss kick; PORT-ONLY PASSENGER_V4 (awaiting test, user gave go): PASSENGER_V2 removal reverted, SampLocalSend again sends RPC 26 passenger=1 as soon as the engine TASK_COMPLEX_ENTER_CAR_AS_PASSENGER is active (the normal enter button), with the enterVid latch, lines as removed in git a47ebf261; the G-key copy of 44912 stays; effect unknown until tested; NOT CHECKED: the user's earlier desync report with G, compile, touch enter button |
| 45009 | local_passenger_transition_compat | TESTED (user passed 2026-12-13 on stock SA-MP and the port: passenger get out and sync): ADAPTED (A1-A5 approved), local_passenger_transition_compat in SampGame.inc, call after SampLocalPassengerEntry; PORT-ONLY exit send in SampLocalSend removed; 36701-36709 pending clear copied to the server remove site; open: exit send gates DIFFERENT, PASSENGER_V2 removed the old enter-task sender, G is the only entry send; user report: passenger desync, no log, iOS build and in-game NOT CHECKED; see ledger_maps |
| 45055 | send_passenger_sync_compat | TESTED, last-payload order + seat bound only; DRIVEBY_V2 PORT-ONLY COPIED (awaiting test: remote passenger drive-by display; libsamp 19886 stores the bit, no libsamp code shows it, NOT FOUND; store 19882-19883 19886 19479, remote ped CTaskSimpleGangDriveBy SampGame.inc SampRemoteDriveBy, setter via tools/ios/samp_main_hooks.py, damage guard in SampDamageResponseHook REMOVED by DBIMM_V1 (user was banned, no log: the guard made the local player take no engine damage from a remote drive-by ped, removal patch of a PORT-ONLY item; effect unknown until tested; NOT CHECKED: the server's ban rule, double damage from drive-by peds that the guard was added against, TEAM_V1 same-team skip stays); open.mp 2b4a69d; NOT CHECKED: aim sync from a seated passenger, vehicle damage from the ped, fire timing; MAP ledger_maps/passenger_driveby_v2.md); DRIVEBY_V1 PORT-ONLY TESTED (user: drive by worked, no log pasted; H toggle, seat_flags bit 6 and H in vehicles not separately logged; H in vehicles: ControllerConfig.cpp Driving branch copy of 1086-1097, option B user approved, test 1 log had no key H lines; open.mp 2b4a69d, sdk 08cc69a; MAP ledger_maps/passenger_driveby_v1.md); all 95 map rows classified (MAP at 415c81b), none SAME; open: gates DIFFERENT (spawn_finalized, ped-in-vehicle, passenger seat scan 44823-44849 vs caller loop), last_valid reset 45072 DIFFERENT not copied, id lookup (SampVehIdOf vs slot scan), position source (me->GetPosition vs 39862), keys/lr SKIPPED Windows keyboard, health/armour source DIFFERENT (rounding same by reading), weapon source (local_current_weapon_compat paths MISSING); same by reading: 45083, 45114-45115, 45118, 45131; see ledger_maps; DRIVEBY_V3 PORT-ONLY (approved, awaiting test): AK47/M4 passenger drive-by, L2/R2 switches rifle and SMG, no libsamp source |
| 45167 | send_unoccupied_sync_compat | TESTED, UNOCC_V1-V4; all 106 map rows classified (MAP at e1cde1c), none SAME; open: gates DIFFERENT (spawn_finalized, ped-in-vehicle), id lookup (SampVehIdOf vs slot scan), driver field (pDriver vs vehicle+1120, offset NOT CHECKED), network-player test: control flow same by reading, remote-slot test DIFFERENT (g_sampPed scan stand-in), ped type offset NOT CHECKED, axes/position/speed/health sources DIFFERENT (GetForward and GetPosition not opened); same by reading: 45209, 45215-45226, 45228, 45231-45232, 45238; see ledger_maps; PORT-ONLY EXITSYNC_V1 (awaiting test): after the local driver leaves, the empty moving vehicle is sent as seat 0 unoccupied sync until taken or at rest 3 s; see ledger_maps/exitsync_v1.md |
| 45287 | vehicle_compat_resolve_attached_trailer | TODO (MAP stored, no code change, all rows classified, none SAME); open: no standalone function, id half samp_ios_trailer_of samp_net_ios.cpp:2283-2288 and pointer half SampGame.inc:1599 DIFFERENT (out-parameters MISSING); trailer_attached gate 45306 MISSING (port has no attached flag, `linked[i]` SampGame.inc:790 not shown equivalent); trailer_slot->active and gta_id 45311-45312 vs g_veh[t].active and g_sampVeh[t] DIFFERENT, equivalence NOT SHOWN, left uncopied; pool lookup 45315 and range tests 45316-45318 SKIPPED (x86 asm, Windows addresses); id test and trailer_id == 0 same by reading; writers 9445, 19648, 19677, 20454 NOT FOUND in the port, attach written at event time (:241) where libsamp writes after the link is applied (10712-10714) DIFFERENT; see ledger_maps |
| 45328 | send_trailer_sync_compat | COPIED (awaiting test): ADAPTED TRAILERQUAT_V1 quaternion 45360-45361 via 40094-40134 and gta_quaternion_compat.h:8-31, 41-62, engine CQuaternion::Set Quaternion.cpp:93-136, matrix pointer m_pMat Placeable.h:60, SampGame.inc call site; yaw fallback 40131-40132 and 45347 MISSING (zero quaternion on failure), ranges/readability/code pointer SKIPPED (null test stands in), result 45401 MISSING; NOT CHECKED: engine Set branch 3 (Quaternion.cpp:118-126) disagrees with the input rotation in the host check (35730 of 35786 branch samples) and whether PC 0x59C3E0 matches it, RwMatrix layout on the iOS build, real iOS build; PORT-ONLY removal: SampVehGetQuat call for the trailer (kept for in-car); otherwise TODO (MAP stored, none SAME); open: gates DIFFERENT (g_c vs raknet_client, trailer pointer range SKIPPED), slot 45344 and fallback angle 45347 MISSING, failure counter 45357 and 45405, send count 45386 and traces 45390-45411 MISSING, `now` source and DWORD wrap DIFFERENT, static last-sent state vs g_runtime.trailer_sync_last* resets 37254-37260 and 47207-47213 NOT CHECKED; same by reading: 45338-45339 id test, 45345-45346, 45362-45370, 45377-45382 compare, 45385, 45387, 45389; caller 45516-45526 DIFFERENT; helper 45287 own row; see ledger_maps |
| 45414 | send_incar_sync_compat | TESTED, trailer-arm order only; all 116 map rows classified (MAP at 08478851), none SAME; open: gates, driver check, id lookup (SampVehIdOf vs slot scan), position source, health/armour/weapon/siren sources, trailer resolve 45287 and send_trailer 45328 NOT CHECKED (own rows) DIFFERENT; quaternion: INCAR_QUAT_V1 COPIED (awaiting test) yaw-only 40054-40092 plus 45461 (matrix right x,y read in caller, fallback g_veh[vid].rot DIFFERENT: slot->rotation writers 19569, 20233, 20541 MISSING in port, 10598 applied-only vs port :221 unconditional DIFFERENT, 9594 = port :183), full 3D memcpy removed from samp_ios_send_incar (PORT-ONLY removal), SampVehGetQuat kept for caller and trailer; keys/lr 45458-45459 SKIPPED Windows keyboard, ACTION and CROUCH keys MISSING; same by reading: 45464, 45474-45480, 45484, 45498; see ledger_maps; PORT-ONLY INCARUD_V1 (awaiting test): driver up_down_keys from CPad::GetSteeringUpDown (libsamp 40361 sends 0); see ledger_maps/incarud_v1.md |
| 45549 | client_spectator_sync_compat | TESTED, SPECSYNC_V1-V2; open: input source, gates DIFFERENT; see ledger_maps |
| 45592 | local_vehicle_surfing_sync_compat | TESTED (user said tested): SURF_V3 standing pointer ped+0x568 (45604-45611) and passenger count 8 (11090); open: vehicle id lookup 45612 DIFFERENT (g_sampVeh vs slot/pool), ped and vehicle position source 45615-45619 NOT CHECKED, range and readability checks SKIPPED, write to sync->surfing_vehicle_id (45643) DIFFERENT (port goes through samp_ios_set_surf); see ledger_maps/local_vehicle_surfing_sync_compat.md; PORT-ONLY SURF (awaiting test): standing local ped takes the xy ground velocity of a remote-driven vehicle it stands on (SampVehicles, tagged PORT-ONLY SURF); libsamp NOT FOUND (45592 is the send side only, stay-on-top lives in R5 samp.dll+0x3730 and the stock game); open.mp wire format only, client behavior NOT CHECKED; effect unknown until tested; NOT CHECKED: call timing vs CPed::ProcessControl, z axis, turn-speed carry, player walking on roof, bikes/boats |
| 45647 | send_onfoot_sync_compat | IN PROGRESS: ONFOOT_V1 quaternion fallback angle source (45688-45689) TESTED; JETPACK_V1 in-vehicle guard (18325) TESTED (standing user instruction); jetpack task slot and vtable test (18338-18348) DIFFERENT; open: gates DIFFERENT, spawn-rotation fallback 45691-45693 DIFFERENT, weapon (45710): port value equals 0470 handler result for 0..46, DIFFERENT above 46 (cap and server-armed fallback MISSING, not copied), local_weapon trace MISSING, keys/analogs (45708-45709) SKIPPED: Windows keyboard input, rows 45675-45685 mapped ONFOOT_V3 (position read DIFFERENT, failure counter 45677 and 45683 TESTED (user said tested) ONFOOT_DIAG_V1, range test same by reading), 45687 ONFOOT_V3 non-finite speed zeroing (40143-40147) TESTED (user said tested), 45711-45731 ONFOOT_V4 mapped, no code change: 45718-45719, 45726, 45729-45730 same by reading, 45717 jetpack slot DIFFERENT, 45727 and 45728 DIFFERENT (plumbing to SampSurf and SampOnfootAnim, helpers 45592 and 42005 TESTED), rows 45732-45762 ONFOOT_V5 mapped, no code change: 45734 same by reading, 45733 DIFFERENT (client handle, callee is libsamp adapter built by ios-bundle.yml), 45735 and 45757-45761 DIFFERENT (g_outOnfoot, shared SampOutFail), trace 45736-45755 TESTED (user said tested) ONFOOT_DIAG_V1 (yaw source DIFFERENT), send counter 45735 and failure trace 45757-45761 COPIED beside the port-only g_outOnfoot and SampOutFail; counter resets 37241-37243 and 47194-47196 and reader 5654-5655 belong to other rows, NOT TOUCHED; all rows of this function now mapped; see ledger_maps; PORT-ONLY HYKEY_V1 sends additional key H=3, Y=1 on foot (user approved, TESTED: user: robbery started and paid out; open.mp 2b4a69d player_pool.hpp:736-747; 6-update hold copied from port N key); libsamp has no send; PORT-ONLY STICK (awaiting test, user gave go): local ped on a synced vehicle is pinned to its vehicle-local offset while no stick/jump input; NOT CHECKED: tick order vs physics, anim, walking while turning, surf send if ground lost; STICKSPD_V1 (awaiting test, user gave go): removal of the PORT-ONLY STICK line copying the vehicle m_vecMoveSpeed into the ped (SampGame.inc SampStick), so the sent on-foot move_speed is the ped's own speed as libsamp 45687; effect unknown until tested; STICKSPD_V2 (awaiting test, user gave go): V1 removal reverted because the ped fell behind the car, played the fall anim and died (reported at 120 fps), the engine speed copy in SampStick is back and the speed passed to samp_ios_set_onfoot_motion is 0 while g_sampPinned is set (PORT-ONLY, libsamp 45687 reads the ped speed); effect unknown until tested; NOT CHECKED: 120 fps behaviour, why the pin lost the car, surf=65535 cases still pinned; NOT CHECKED: jitter or ground drag with ped speed 0, server speed check; open: STICK pin ignores SampSurf gates (id 0, empty vehicle, 5 unit limit, m_pGroundPhysical null) NOT TOUCHED; PORT-ONLY ONFOOT_DUCK_V1 (awaiting test): special_action 1 while crouched (libsamp sends only jetpack or none); PORT-ONLY ONFOOT_SPECIAL_V1 (awaiting test): special_action 10 while the hands-up task runs, 11 while the phone task runs (libsamp 45717 sends only jetpack or none); see ledger_maps/onfoot_special_v1.md; PORT-ONLY ANIMFLAGS_V1 (awaiting test): animation_flags sent as 0x8004 when an anim id is sent, else 0; DIFFERENT from libsamp 45730 (GTA association flags); see ledger_maps/animflags_v1.md; PORT-ONLY STICKGATE_V1 (awaiting test): STICK pin only while the SampSurf gates pass, surf packet uses the pinned vehicle; see ledger_maps/stickgate_v1.md |
| 45765 | apply_multiplayer_session_bridge_compat | IN PROGRESS: SPAWNFIN_V1 TESTED (user 2026-12-14: everything loads correctly, items not isolated; spawn finalize 46429 A, 46441 B, 46488 C ADAPTED approved, 46513-46516 D; PORT-ONLY SPAWNFIN flag; E-I not done; see ledger_maps/spawn_finalize_46339.md); SPAWNASK_V1 COPIED (awaiting test, user ordered 2026-12-14): removal of the PORT-ONLY spawnAsked gate at samp_net_ios.cpp:2870 so a server-forced spawn (RPC 129 outcome 2, open.mp class.hpp:160-166 writes uint32 2) is accepted like libsamp spawn_ready 45858-45859 (reply flag and outcome 1 or 2, no ask test; same at 24509, 38607); g_step == 1 stays PORT-ONLY (writes: 2865 0->1, 2873 1->3 only); spawnAsked now set but unused; adapter reads RPC 129 input[0] as the outcome, 1 or 2 clears pending (raknet_client_adapter.cpp:7057-7065); NOT CHECKED: that a server-forced spawn arrives as 2 at input[0] (open.mp writes uint32 2, byte order not shown), compile, runtime; rest of spawn_finalize 46339-46527 not mapped in this patch; pos (SETPOS_V3, TESTED), interior (INTERIOR_V4, TESTED), controllable (CTLPOS_V2, TESTED), facing (FACING_V1, TESTED) parts COPIED; facing consume at 46513-46516 MISSING, pos-coupled facing PORT-ONLY; ARRIVE_V1 TESTED (user: no more kick entering interior): 46612/46627-46637 teleported test, PORT-ONLY ENEXSYNC_V1 and interior-change RequestCollision removed; 46635 MISSING; PORT-ONLY INTRPT_V1 sends RPC 118 on area change (user approved, TESTED: user: no more kick entering interior); gates not mapped; see ledger_maps |
| 46762 | phase_runtime_guard_attach | TODO |
| 46791 | phase_install_exception_filter | TODO |
| 46797 | phase_load_settings_and_paths | TODO |
| 46837 | phase_runtime_bootstrap | TODO |
| 46939 | phase_network_init | TODO |
| 46951 | launch_init_game_compat | TODO |
| 46957 | launch_start_game_compat | TODO |
| 47031 | launch_prepare_network_compat | TODO |
| 47636 | launch_do_init_stuff_compat | TODO |
| 47672 | launch_graphics_loop_hook_callback | TODO |
| 47703 | phase_hook_bridge_configure | TODO |
| 47729 | launch_monitor_thread | TODO |
| 47801 | phase_launch_monitor_start | TODO |
| 47822 | phase_launch_monitor_stop | TODO |
| 47839 | phase_network_shutdown | TODO |
| 47847 | phase_runtime_modules_shutdown | TODO |
| 47884 | phase_runtime_bootstrap_shutdown | TODO |
| 47902 | phase_exception_filter_restore | TODO |
| 47907 | phase_runtime_guard_reset | TODO |
| 47917 | rollback_from_phase | TODO |
| 47954 | process_attach | TODO |
| 47993 | process_detach | TODO |
| 48047 | thread_attach | TODO |
| 48052 | thread_detach | TODO |
| 48057 | samp_runtime_dispatch | TODO |

PORT-ONLY COLCAP (awaiting test): src/Game/Core/Pools.h:41 NUM_COLMODELS 10150 -> 32768 (was 20000 via colcap_v2), user-ordered override, no libsamp source (libsamp ba17472). effect unknown until tested. NOT CHECKED: memory use, pool-size-dependent saves/streaming.

PORT-ONLY STREAMGATE_CRUMB (awaiting test): SampGame.inc SampNetTick, 1 Hz crumb 'stream_gate:' logging IsStreamingDisabled, IsLoadingPriority, ms_bRenderOutsideTunnels, currArea, models requested. Logging only, no behavior change; no libsamp source (libsamp ba17472). NOT CHECKED: that these gates explain the missing map; compile.

PORT-ONLY WORLDDIAG_V1 (awaiting test): POOLINC_V1 adds the Building.h, Dummy.h, EntryInfoNode.h includes (first iOS build failed on incomplete types at Pool.h:27); logging only, user-approved (missing world/minimap). Crumbs sd_* from SampGame.inc; counters in CdStream.h, cdstream_linux.cpp, Streaming.h, streaming.cpp, Renderer.cpp. No libsamp source (libsamp ba17472). NOT CHECKED: iOS compile, runtime, that these data explain the holes.

PORT-ONLY CLIENTCHECK_PC_V1 (awaiting test): ios-spike.yml build step makes libsamp client_check_result (raknet_client_adapter.cpp:1596-1608, libsamp ba17472) return 0x01 for type 0x02, 0 for all others. Guessed value, user-approved 2026-12-16. open.mp 2b4a69d core.hpp:1530 gives reply format only. effect unknown until tested. NOT CHECKED: real PC value, whether this check caused the kick, ban escalation, iOS build.

PORT-ONLY INCARQUAT_V1 (awaiting test): samp_ios_send_incar sends the full vehicle quaternion (wire order from gta_entity_read_full_quaternion_compat, SampGame.inc:516, the same helper the trailer sync and the remote-vehicle slerp already use) instead of libsamp's yaw-only quaternion (runtime_bridge.c:40087-40090 via gta_entity_read_yaw_quaternion_compat; libsamp comment 40080s says full orientation is INFERRED, to be tightened). Others saw the car with no pitch or roll. libsamp ba17472 disagrees by design; its yaw-only lines are kept above the new line. effect unknown until tested. NOT CHECKED: component order of the wire quaternion (open.mp 2b4a69d Shared/NetCode/vehicle.hpp:426-435 shows the server reads a full GTAQuat, order not checked), that this explains the teleporting, iOS build.

PORT-ONLY LOADWAIT_V1 (awaiting test): SampGame.inc SampNetTick LOADBUDGET loop: the two blocking CdStreamSync calls (cdstream_linux.cpp:195-207, pthread_cond_wait with no timeout, so one slow read overran the 10 ms budget) are replaced by a wait on CdStreamGetStatus bounded by the same 10 ms (CdStream.h:15-16). Adds crumb 'tickgap: N ms' when a tick is more than 150 ms after the previous one (the old STALL crumb needs 1 s). No libsamp source (libsamp ba17472). effect unknown until tested. NOT CHECKED: iOS build, that this stall caused the teleporting, loading speed after the change, a CdStreamGetStatus error code being consumed by the extra poll (streaming.cpp:1224 also reads it).

PORT-ONLY VEHLEAD_V2 (awaiting test): samp_net_ios.cpp sends RPC 155 (empty, every 2 s) and parses the score/ping reply already stored by libsamp (raknet_client_adapter.cpp:4070-4091, libsamp ba17472); samp_ios_veh_lead_ms returns (driver ping + local ping) / 2; SampGame.inc uses lead_ticks = ms / 20 (cap 25) in place of the fixed SAMP_PORT_VEH_LEAD_TICKS 6.0 when the ping is known, else 6.0. Wire: open.mp 2b4a69d Shared/NetCode/core.hpp:1127-1173 (server caches the reply 2 s). User-ordered (remote cars of high-ping players render behind their real position). effect unknown until tested. NOT CHECKED: ms-to-tick factor 20 (GTA 50 ticks per s assumed, not read in engine), that the server answers RPC 155 outside a scoreboard open, ping meaning (server RTT assumed), passengers and on-foot not changed, iOS build.

PORT-ONLY SENDRATE_V1 (awaiting test): samp_net_ios.cpp samp_ios_send_onfoot and samp_ios_send_incar clamp the send interval to at most 15 ms after the interval crumb, whatever the server advertises. User-ordered override (others see teleporting), no libsamp source (libsamp ba17472 local_sync_interval_ms_compat 43400 uses the server rate unclamped). effect unknown until tested. NOT CHECKED: server flood limits, bandwidth, that send rate is the cause, iOS build. ONFOOT_RATE_STOCK_V1 (awaiting test): clamp removed from samp_ios_send_onfoot, on-foot uses the server rate as libsamp 43400 does (players still reported lag with the clamp); in-car clamp kept.

PORT-ONLY VEHGUN_V1 (awaiting test, user permitted 2026-12-22): GetPlaneWeaponFiringStatus read the local pad for any vehicle the local player is not in (World.cpp:4193), so remote gunships never fired and local fire could trigger them. SampVehicleFireHook (SampGame.inc, installed by samp_main_hooks.py) takes guns from the remote driver's keys & 4 for server vehicles the local player does not drive. libsamp ba17472: no vehicle gun code found in runtime_bridge.c. NOT CHECKED: that key 4 is the gun key, iOS build, damage in game, pad shake on remote fire (Vehicle.cpp FirePlaneGuns). Rockets and missiles not done.

PORT-ONLY VEHGUNR1_V1 (awaiting test, user ordered): R1 fires the guns of Hunter, Sea Sparrow, RC Baron and Rustler for the local driver (Left Ctrl already does, ControllerConfig.cpp:269), and the in-car keys carry 4 while the guns fire so VEHGUN_V1 on the other side sees it. R1 keeps its handbrake. NOT CHECKED: that PC SA-MP clients use key 4 for vehicle guns (libsamp 40310-40320 notes primary vehicle fire as 1), iOS build, in-game.

PORT-ONLY A69OPEN_V1 (awaiting test, user ordered): while in game, removes the Area 69 door and vent models 2927, 2928, 2929, 2951, 3095, 3117 within 600 of (200,1900,17) with the adapted libsamp building removal, rescanned every 750 ms (LS:610,39823-39829), and disables the SAM site (script10.cpp:2185). NOT CHECKED: which of these models are the closed entrances, the centre and radius, iOS build, in-game.

PORT-ONLY UNOCCPUSH_V1 (awaiting test, user ordered): a local driver who rams an empty server car sends unoccupied sync for it with seat 0 for 3 s (libsamp sends only from a passenger; open.mp 2b4a69d vehicle.cpp:268-285 accepts seat 0 from the closest streamed player). NOT CHECKED: that the engine records the damage entity on every ram, 3 s value, send timing of real clients, iOS build, in-game.

PORT-ONLY BUILDFIX_V1 (awaiting build): run 381 failed to compile A69OPEN_V1 / VEHGUNR1_V1 (MODEL_* undeclared, CBuilding/CDummy incomplete) because ModelIds.h, Building.h and Dummy.h were only included further down SampGame.inc; now included at the top.

PORT-ONLY GYRO_V1 (awaiting test, user ordered): PS5/PS4 touchpad click toggles controller gyro aim (off at launch); used only by the aim cameras on foot (aim, sniper, rocket, camera) and in cars, not bikes, boats or aircraft. touch_ios.mm GyroPoll / samp_ios_gyro_take, Camera.cpp edited at build by tools/ios/samp_main_hooks.py. No libsamp source (libsamp ba17472). NOT CHECKED: iOS build, axis signs, sensitivity (1:1, scaled by FOV/70), 0.02 rad/s dead zone, touchpad click reaching GameController, lock-on aim interaction.

PORT-ONLY GYRO_BUILDFIX_V1 (awaiting build): run 7 failed on GYRO_V1 (Camera.cpp: VEHICLE_TYPE_AUTOMOBILE undeclared, the enum is VEHICLE_TYPE_CAR). Fixed in tools/ios/samp_main_hooks.py.

PORT-ONLY TPAD_V1 (awaiting test, user ordered): replaces GYRO_V1 and GYRO_BUILDFIX_V1, whose code is removed. PS5/PS4 touchpad swipe moves the aim in the aim cameras on foot and in cars (not bikes, boats, aircraft); no toggle. touch_ios.mm samp_ios_tpad_take, Camera.cpp edited at build by tools/ios/samp_main_hooks.py. No libsamp source (libsamp ba17472). NOT CHECKED: iOS build, touchpad values on iOS, directions, speed (0.6/0.3 rad per axis unit, scaled by FOV/70), lock-on aim interaction.

PORT-ONLY FAIR_V1 (awaiting test, user ordered): (1) TEAM_V1 treated NO_TEAM (255) as a shared team, so remote ped damage to the local player was dropped; 255 no longer matches. (2) in-car sync sends the held weapon instead of player_armed_weapon (libsamp ba17472 45500). (3) driver drive-by fire on GetCarGunFired (includes L1) sets key 1. NOT CHECKED: iOS build, that PC clients show and apply the drive-by with key 1 (libsamp 40305 trace).

PORT-ONLY VEHPLAY_V1 (awaiting test, user ordered): replaces the VEHLEAD_V2 apply step and VEHSMOOTH_V1 blend for remote driven vehicles other than trains: packet timeline filtered against arrival jitter, slew-limited ping lead, turn-following extrapolation, per-frame reconciliation. samp_veh_playback.h, SampGame.inc, samp_ios_veh_age. SampRemoteVehiclePositionR5 (LS:19370 copy) is kept but no longer called, so the vehicle driver-sync position apply is now DIFFERENT from libsamp. Host test tests/veh_playback_test.cpp. See ledger_maps/vehplay_v1.md.
