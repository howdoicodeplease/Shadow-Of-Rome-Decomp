# Recovered-match status

This file summarises what the decompilation currently proves and what is
blocked. All figures come from `metrics.py SLES_529.50 --verify`, which rebuilds
every candidate and compares it against `SLES_529.50` word by word.

## Current result

| Metric | Value |
| --- | ---: |
| Verified byte-identical | 5,450 / 5,456 debug-derived ranges in clean C (99.8900%); plus 0 in C with inline asm (5,450 / 99.8900% with them) |
| Verified code bytes | 2,964,480 / 2,977,896 in clean C (99.5495%); plus 0 in C with inline asm (2,964,480 / 99.5495% with them) |
| Documented exceptions | 5 function(s) / 11,536 bytes (`decompress`, `shape_move_parts`, `classWATER_SURFACE::move`, `_start`, `_root`): third-party code or original hand-written assembly that no compiler we have rebuilds byte for byte; left out of the C build, not counted as clean C (config/third-party.json). Clean C plus these: 5,455 / 5,456 (99.9817%), 2,976,016 / 2,977,896 bytes (99.9369%) |
| Recovered sources | 5,450, all byte-exact; 0 of them use inline asm outside vu0.h (build/asm_audit.md) |
| Combined with assembly | 5,455 / 5,456 (99.9817%), 2,976,016 / 2,977,896 bytes (99.9369%) after deduplicating the 1011 shared ranges (`func_100218`, `analog_rad_dist_get`, `pad_read`, `open`, `make_frame_reload_packet`, `Vu0_rot_trans_pers_Zofs_Scis`, `ScissorTriangle`, `PushTriangleNodeArray`, `Cube_cross_check`, `Cylinder_segment_cross_check`, `Dir_base_get2`, `Dir_base_get`, `Dir_get_xy`, `Calc_vector_direction`, `Get_spline_value`, `Fpu_distance`, `Fpu_vector_length`, `Fpu_normalize`, `Vu0_distance`, `Vu0_vector_length`, `Vu0_rot_trans_pers_NClip_Zofs`, `Vu0_rot_trans_pers_NClip`, `Vu0_make_matrix_XYZ_ntrans`, `Vu0_make_matrix_XY`, `Vu0_make_matrix_XYZ`, `Vu0_make_matrix_ZYX`, `draw_tag_make`, `start_info_set`, `Cube_exclude_char_check`, `add_tetra_model`, `add_fence_model`, `add_cube_model`, `make_view_matF`, `make_view_mat`, `QuaternionToMatrix`, `_CpCB_Null`, `_CpCB_CmdCpSendDataIOPToSPU2`, `_CpCB_CmdCpSendWaveToSPU2`, `_CpCB_CpDelayThread`, `fps_ctrl`, `adj_scr_sub`, `core_move`, `player_after_main`, `gm_update`, `init`, `parts_tag_link`, `parts_disp_set`, `draw_entry_main`, `D_draw_capsule`, `line_touch_check`, `Adj_scr_grid_bit_get`, `Adj_scr_floor_height_check_main`, `Adj_scr_floor_height_check`, `line_grid_touch_check`, `Adj_scr_line_check`, `wall_check_pos`, `floor_check_pos`, `floor_check_pos`, `floor_check`, `cross_check`, `wall_adj`, `init_direct`, `adj_pos_calc_rot`, `adj_pos_calc_XZ`, `prim_touch_check`, `floor_check`, `wall_adj`, `touch_check`, `work_entry`, `be_flag_set`, `offset_calc`, `no_adj`, `prepare`, `Pl_move_step_dir_adjust_move`, `Pl_attack_ck_cmd_rolling`, `Pl_attack_ck_cmd_hold`, `Pl_attack_ck_cmd_item`, `Pl_hide_search_ck`, `Pl_hide_shift_ck_sub`, `pl_hide_ck_common01`, `pl_hide_ck_common00`, `Pl_drag_ck`, `Pl_crouch_ck_common`, `Pl_move_throw`, `Pl_move_ladder`, `Pl_move_crouch_stepwalk`, `Pl_move_crouch_walk`, `Pl_move_crouch`, `gnd_man_update`, `Obj_floor_check`, `cylinder_2_cube_adjust_sub`, `cylinder_2_cylinder_adjust_sub`, `Obj_cross_check_near`, `Obj_cross_check`, `old_set`, `work_pos_set`, `prepare`, `work_set`, `hit_check_main`, `hit_entry`, `world_pos_calc`, `prepare`, `hit_work_set`, `hit_work_set`, `hit_work_set`, `sight_obstruct_check`, `lockon_check_auto`, `lockon_check_manual`, `lockon_entry`, `Set_single_package_effect_param`, `Set_single_package_effect_pos`, `calc_efc_set_path_ofs`, `calc_efc_set_connect_mat`, `efc_set_path_gen_sub_move`, `efc_set_kfrm_gen_sub_move`, `efc_set_particle_init`, `efc_set_path_mass_polygon_move`, `efc_set_kfrm_mass_polygon_move`, `efc_set_pckt_gen_polygon_move`, `efc_set_generator_main_init`, `efc_set_path_gen_sub_init_event`, `efc_set_kfrm_gen_sub_init_event`, `efc_set_generator_sub_calc_event`, `efc_set_particle_move_event`, `efc_set_polygon_move_event`, `efc_set_polygon_init_event`, `efc_set_path_mass_polygon_init_event`, `efc_set_kfrm_mass_polygon_init_event`, `efc_set_pckt_gen_polygon_calc_event`, `efc_set_polyline_move_event`, `efc_set_polyline_init_event`, `efc_set_stand_init_event`, `efc_set_path_gen_sub_init_area`, `efc_set_kfrm_gen_sub_init_area`, `efc_set_generator_sub_calc_area`, `efc_set_particle_move_area`, `efc_set_polygon_move_area`, `efc_set_polygon_init_area`, `efc_set_path_mass_polygon_init_area`, `efc_set_kfrm_mass_polygon_init_area`, `efc_set_pckt_gen_polygon_calc_area`, `efc_set_polyline_move_area`, `efc_set_polyline_init_area`, `efc_set_stand_init_area`, `efc_set_path_gen_sub_init`, `efc_set_kfrm_gen_sub_init`, `efc_set_generator_sub_calc`, `efc_set_particle_move`, `efc_set_polygon_move`, `efc_set_polygon_init`, `efc_set_path_mass_polygon_init`, `efc_set_kfrm_mass_polygon_init`, `efc_set_pckt_gen_polygon_calc`, `efc_set_polyline_move`, `efc_set_polyline_init`, `efc_set_stand_init`, `move_ready`, `Set_particle`, `efc0000_particle`, `Set_mat_package_effect`, `Set_single_obj_package_effect`, `calc_efc_con_set_pos`, `efc_con_set_generator_main_move_event`, `efc_con_set_polyline_move_event`, `efc_con_set_generator_main_move_area`, `efc_con_set_polyline_move_area`, `efc_con_set_generator_main_move`, `efc_con_set_polyline_move`, `efc0510_blood_mouth3`, `efc050d_blood_whip_init`, `efc0502_blood_earth_init`, `efc0501_blood_smoke_init`, `efc0508_blood_thrust`, `efc0507_blood_pool`, `efc0506_blood_mouth`, `efc0505_blood_finish`, `efc0503_blood_pline`, `core_move`, `core_init`, `em00_damage_dead`, `em00_damage_set`, `em20_atck_stonepole_normal_h`, `em20_atck_stonepole_normal_v`, `em20_atck_hammer_normal_fake`, `em20_atck_hammer_upper`, `em00_atck_hammer_normal`, `em20_sitatuki_kick`, `em00_sitatuki_kneedrop`, `em00_atck_head_tackle`, `em00_action_plead_life`, `em20_action_rock_catch`, `scr_hit_efc_set`, `release_set`, `throw_param_set`, `fall_pos_set`, `weapon_move_break`, `weapon_move_hold`, `weapon_move_rob`, `weapon_move_fall`, `weapon_move_put`, `weapon_move_equip`, `weapon_move_wait`, `weapon_move`, `weapon_init`, `efc0800_lens_flare_entry`, `efc0709_whip_light_core`, `efc0708_whip_light_control`, `efc0702_normal_obj_blur`, `efc0701_special_weapon_blur`, `efc0700_normal_weapon_blur`, `Em01_action_plead_life`, `om02_cursor_disp`, `om02_set_ready_check`, `om02_pl_control_stone`, `om02_move02`, `om02_move04`, `om02_move00`, `om02_init`, `om05_gate_wait`, `om05_init`, `guard_se_call_main`, `hold_pos_dist_check`, `hold_pos_move_core`, `hold_pos_set`, `hold_pos_init`, `weapon_throw_spd_calc2`, `weapon_throw_spd_set`, `weapon_throw_spd_set`, `weapon_throw_spd_set`, `weapon_throw_search`, `Item_obj_set`, `com_wep_ex_motion_set`, `wait_weapon_search_near`, `weapon_equip`, `com_attack_weapon_life_set`, `com_attack_init`, `aux_trans_set`, `com_lockon_param_set`, `com_adj_offset_set`, `floor_hit_ctrl`, `Com_damage_haziki_efc_set`, `Com_damage_large_gladiator_hip_burn`, `Com_damage_drag`, `Com_damage_sleeper_hold`, `Com_damage_strangle_chain`, `Com_damage_silent_kill`, `Com_damage_spear_spit`, `Com_damage_backhold`, `Com_damage_wakeup`, `Com_damage_rob_critical`, `Com_damage_rob`, `om00_pole_fall`, `om00_move`, `om00_init`, `Set_sand_attack_efc`, `efc0901_pckt_move`, `efc0901_halbert`, `efc0901_halbert_init`, `efc0900_sandsmoke_init`, `efc0d01_cloud_piece`, `cloud_piece_init`, `efc0e02_move`, `efc0e00_move`, `Set_wep_smoke`, `Set_wep_fire_spark`, `efc0f01_pckt_toach_move`, `efc0f01_multipex_toach`, `Efc0f`, `view_camera_move`, `density_away_req_check`, `density_check_init`, `unit_change_model`, `append_pos_get`, `append_character_set`, `om_set_by_file`, `unit_set`, `character_set`, `hit_check_sub`, `hit_set`, `hit_set`, `near_act_atr_get`, `Om_explode_init`, `om03_wait`, `Com_attack_small_gladiator_lever_pull`, `Com_attack_strangle_chain`, `Com_attack_silent_kill`, `Com_attack_german_suplex`, `Com_attack_rob_critical`, `Com_attack_rob`, `Com_attack_fake`, `Com_attack_use_food`, `com_attack_equip_drop_sub`, `Com_attack_rolling`, `Com_attack_shield_tackle`, `Com_attack_issen`, `Com_attack_chop_arms`, `Com_attack_tuki`, `Com_attack_spear_spit`, `Com_attack_maul_low`, `Com_attack_maul_normal`, `Com_attack_halbert_normal`, `om04_open`, `om04_wait`, `Area_fire_set`, `area_main`, `area_init`, `vsync_callback`, `area005_scenario_move`, `entry`, `move`, `overlay_init`, `move_line8_alpha`, `move_line8`, `move_line4_alpha`, `move_line4`, `move_line2_alpha`, `move_line2`, `move_particle_alpha`, `move_particle`, `entry17_mass_packet_polygon`, `entry16_scissor_polygon`, `entry14_spline_polyline_h`, `entry13_polyline_h_stq`, `entry12_polyline_h`, `entry11_packet_line8`, `entry10_polyline_stq`, `entry0f_extra_hemisphere`, `entry0d_extra_ring_strip`, `entry0c_extra_ring`, `entry0b_packet_polygon`, `entry0a_packet_line4`, `entry09_packet_line2`, `entry08_packet_particle`, `entry07_movie_polygon`, `entry06_divide_polygon`, `entry05_spline_polyline`, `entry04_spline_blur`, `entry03_polyline`, `entry02_polygon`, `entry01_rotate`, `entry00_normal`, `vertex_interpolate_spline_blur`, `vertex_interpolate_spline`, `vertex_move`, `vertex_malloc`, `om06_gate_wait`, `Audience000`, `flower_control`, `control`, `Lock_on_cursor_disp`, `Colosseum_Ext_Cockpit`, `Call_L1`, `stun_search_near`, `talkable_search_near`, `object_search_near`, `weapon_search_near`, `key_search_all_disp`, `item_entry`, `level_disp_trans`, `entry_arrow`, `check_round_items`, `entry`, `race_mode_disp`, `noise_check`, `obstruct_entry`, `efc0602_fire`, `efc0601_fire_children`, `efc0600_torch`, `set_fire_children_efc`, `Set_Fire_ev`, `Set_torch_fire`, `update_lv`, `update_lc`, `make_mask_parts_trans`, `make_specular_parts_trans3`, `make_specular_parts_trans2`, `light_init`, `update_matrix`, `init`, `vert_color_ofs_chg_parts`, `set_local_matrix`, `entry`, `entry`, `clipping`, `get_scr_light`, `apply`, `sdt_extraction`, `vol_calculator`, `set_effect`, `WepTorch_SE_Controler`, `vertical_line_ck`, `se_call_obj_door`, `se_motionsequence_call`, `coded_func13`, `com_task_dst_pos_calc`, `task_dst_emr_node_set`, `com_task_dst_set`, `target_pos_get`, `Em_control_code_cmd_prog`, `init_pos_set`, `local_mat_change`, `fall_down`, `slope_adjust`, `hokan_matrix`, `hokan`, `move`, `set`, `move`, `hokan`, `move`, `set`, `move_sub_get`, `move_value_get`, `hokan`, `ik_local_calc`, `ik_local_calc_sub`, `ik_blend`, `ik_world_calc`, `ik_world_calc_sub`, `hermite`, `move_sub`, `move`, `blend`, `set`, `ik_init`, `Torch_SE_Controler_010`, `area010_prog`, `ladder_obj_touch_check`, `dead_chop_set`, `chop_body_set`, `around_wall_pos_get_main`, `around_wall_check_main`, `around_wall_check`, `motion_adj_neck_dir`, `neck_dir_calc`, `adj_scr_sub`, `core_move`, `model_com_init`, `Human_action_step_around_move`, `Human_action_step_around_init`, `Human_action_ladder`, `Human_action_wep_change`, `Human_dst_away_check`, `Human_move_approach_core`, `Human_task_move`, `em02_emc_preset_func`, `em02_atck_wall_kick`, `em02_atck_knife_jump10`, `em02_action_plead_life`, `em02_action_turn_wall`, `get_inclusion_cam_pos`, `hide_check`, `move_type21`, `move_type20`, `move_type1f`, `move_type1e`, `move_type1d`, `move_type1b`, `move_type19`, `move_type18`, `move_type16`, `move_type15`, `move_type14`, `move_type0b`, `move_type08`, `move_type07`, `free_move`, `Get_param`, `hit_ck`, `get_des`, `set_1on1_aux_camera`, `aux_control_move`, `move`, `reset`, `wpcd_prog_sub`, `Wpeb_prog`, `Wpe5_prog`, `Wpe0_prog`, `Wpdf_after_prog`, `Wpdf_prog`, `Wpdf_init_prog`, `Wpbc_prog`, `Wpb7_param_set`, `wpb7_prog_fall`, `Wpa8_prog`, `Wp40_prog`, `Wp1e_prog`, `Wp1d_prog`, `Wp12_after_prog`, `Wp12_prog`, `Wp12_init_prog`, `Wp10_prog`, `Wp0f_param_set`, `wp0f_break_param_set`, `Wp0e_after_prog`, `Wp0e_prog`, `Wp0e_init_prog`, `Wp0b_param_set`, `Wp0b_param_set`, `wp0b_prog_hold`, `wp0b_prog_fall`, `wp07_prog_other_fall`, `wp07_prog_break`, `Wp07_init_prog`, `Wp05_after_prog`, `Wp05_prog`, `Wp05_init_prog`, `Obstruct_floor_check`, `Obstruct_check_near`, `efc1000_fog`, `npc01_fall`, `npc01_action_fire_ready`, `area050_prog`, `efc1103_powder_smoke_screen`, `efc1102_powder_mark`, `powder_smoke_init`, `Set_powder_mark`, `Torch_SE_Controler_011_Small`, `Torch_SE_Controler_011`, `Cms_OnMemoryStream`, `Cms_BgmCommand`, `Cms_PulSendData`, `Cms_DvdMain`, `Cms_SysReset`, `pl10_move_hang`, `pl10_move_hide_crouch_shift`, `pl10_move_hide_search`, `pl10_move_hide_shift`, `escape_point_calc`, `layer_entry`, `map_entry`, `area_jump`, `unit_move`, `core_move`, `core_init`, `Emc_env_setpos_dist_calc`, `Emc_env_target_dist_calc`, `Emc_env_com_turn_end_term_set`, `dst_pos_reach_check_sub`, `Emc_env_com_move_end_check`, `Emc_env_damage_target_search`, `Emc_env_pos_get`, `Om0a_jnt_calc`, `Om0a_after_prog`, `om0a_move`, `om0a_init`, `om0e_box_wait`, `om0e_init`, `near_route_point_get`, `route_dst_pos_calc`, `Set_flame_breath`, `ctrl_move`, `ctrl_init`, `Get_Child_Door_position`, `om80_child_door_set`, `om80_door_wait`, `om80_init_normal`, `Ctrl01_route_location_calc_main`, `ctrl01_move_main`, `ctrl01_move_init`, `Torch_SE_Controler_053`, `Torch_SE_Controler_0a0`, `area0a0_main`, `area0a0_init`, `ctrl02_move_main`, `ctrl02_move_init`, `efc1301_pckt_move`, `ev_camera_sub`, `actor_move`, `get_next_node_record_point`, `set_record_point`, `near_node_dist_get`, `near_dist_calc`, `node_area_inner_check`, `near_node_get`, `near_dist_calc`, `near_dir_vector_get`, `border_rect_calc`, `entry`, `em2f_weapon_release`, `em2f_action_front_keep`, `em06_action_target_approach`, `em2f_battle_run`, `em2f_normal_run`, `em06_battle_run`, `Torch_SE_Controler_051`, `area051_prog`, `trans_clut`, `screfc_gradation_fog`, `screfc_focus`, `update_light_scattering`, `screfc_light_scattering`, `update_procedural_mist`, `screfc_procedural_mist`, `update_heat_haze`, `screfc_heat_haze`, `screfc_water`, `screfc_depth_of_field`, `update_lens_flare`, `update_directional_glow`, `screfc_directional_glow`, `screfc_thermography`, `efc1500_flower_shower`, `Set_flower_shower_tbl`, `Set_flower_shower`, `efc1601_move`, `efc1600_move`, `Set_body_steam`, `Set_white_breath`, `Torch_SE_Controler_052`, `area052_prog`, `Torch_SE_Controler_056`, `Burn_SE_Controler_054`, `Torch_SE_Controler_054`, `Torch_SE_Controler_055`, `ctrl04_move_init`, `efc17_move`, `om10_tree_wait`, `om10_init`, `om42_init`, `efc1806_blood_stick_init`, `efc1806_blood_stick`, `efc1805_blood_earth2`, `efc1804_blood_neck2_init`, `efc1803_blood_neck_init`, `efc1803_pckt_move`, `efc1802_blood_pline`, `efc1801_blood_earth_init`, `efc1800_blood_smoke`, `move_main`, `restore`, `trans`, `em09_fall`, `ctrl06_move_main`, `scr0_stencil_tag`, `wep_break_area_in_check`, `wep_break_area_entry`, `place_world`, `store_world`, `Weapon_set`, `wep_set_by_file`, `Set_pckt_smoke`, `efc1900_smoke`, `efc1900_smoke_init`, `Cms_MovieStream`, `set_cloth_om`, `om18_box_wait`, `om18_init`, `chain_to_game`, `move_init`, `om1a_move`, `Torch_SE_Controler_042`, `Prisoner_voice_control`, `area042_prog`, `om46_item_wait`, `om46_move`, `om85_move`, `om85_init`, `Torch_SE_Controler_040`, `Torch_SE_Controler_043`, `Torch_SE_Controler_0e8`, `indicate_area_entry`, `efc1a03_move`, `efc1a02_move`, `efc1a01_move`, `efc1a00_pckt_move`, `efc1a00_move`, `Set_ground_burn2`, `move_update`, `seek_frame`, `proceed_frame`, `efc1b07_move`, `efc1b06_move`, `efc1b04_move`, `efc1b02_move`, `efc1b01_move`, `efc1b00_pckt_move`, `efc1b00_move`, `efc1b01_init`, `Set_section_blood`, `Set_splash_oil`, `Set_ground_oil`, `Torch_SE_Controler_064`, `emf0_chop_wep_set`, `ctrl08_move_main01`, `ctrl08_move_main00`, `ctrl08_move_init`, `ctrl09_move_main01`, `ctrl09_move_main00`, `om21_stage_wait`, `intersect`, `update_matrix`, `update_chain_dt`, `update_chain`, `adjust`, `reset`, `avoid_check`, `entry`, `get_hit_pos`, `physics_jnt_enable`, `move`, `jnt_initialize`, `calc_friction`, `calc_mass_matrix`, `move`, `calc_velocity`, `set_posture`, `init`, `Torch_SE_Controler_0E9`, `sight_search`, `sight_search_entry`, `route_search`, `route_search_continue`, `route_search_start`, `scheduler`, `efc1c00_pckt_move`, `efc1c00_move`, `efc1d00_pckt_move`, `efc1d00_move`, `em40_calc_trajectory`, `em40_last_func`, `em40_atck_neck_bite`, `em40_atck_normal_bite`, `em40_action_homing_backstep`, `em40_action_around`, `em40_move_approach_core`, `disp_info_cursor`, `disp_info`, `continue_data_set`, `sys_save`, `save`, `load`, `area016_prog`, `area0b2_main`, `area0b4_prog`, `em03_action_plead_life`, `Torch_SE_Controler_0b7_Small`, `Torch_SE_Controler_0b7`, `efc1e00_pckt_move`, `efc1e00_move`, `Set_honey_bee`, `em22_cestvs_ck`, `em22_guard`, `em22_special`, `em22_dash_straight`, `em22_camera_ctrl`, `em22_pl_ctrl02`, `em22_pl_ctrl00`, `em22_mount_punch`, `em22_attack`, `em22_round_route`, `em22_move00`, `em22_statue_ck`, `em22_get_info`, `em22_battle_target_down`, `em22_battle_wep`, `update_mesh`, `get_water`, `set_data`, `setImpulse`, `Torch_SE_Controler_0e3_Small`, `Torch_SE_Controler_0e3`, `Torch_SE_Controler_0Ef`, `em43_dead_reaction_set`, `em43_die`, `em43_damage_set`, `em43_stabilizer`, `em43_round_point`, `em43_carry_bow`, `em43_carry_obj`, `em43_appear`, `em43_round_target`, `em43_dif_atk_rush`, `em43_dif_atk`, `em43_round_parent`, `em43_move_attack`, `em43_pos_ck`, `em43_defensive_atk_ck`, `em43_init`, `em43_move`, `Torch_SE_Controler_081`, `battle_ctrl_set`, `pl_loser_demo`, `pl_winner_demo`, `pl_appear_demo`, `em2e_search_jump_pole`, `em2e_camera_ctrl`, `em2e_fall`, `em2e_damage_set`, `em2e_jump_pole_down`, `em2e_jump_pole_up`, `em2e_jump_pole`, `em2e_escape`, `em2e_pick_up_bow`, `em2e_set_bird`, `em2e_run_sub`, `em2e_move00`, `em2e_battle_prepare`, `em2e_battle_wep_pole00`, `em2e_battle_wep00`, `em2e_pole_down_ck`, `em2e_guard_ck`, `em2e_battle_wep`, `em2e_move`, `Torch_SE_Controler_024`, `Tabans_speech_control3`, `Tabans_speech_control2`, `Tabans_speech_control1`, `area025_prog`, `Torch_SE_Controler_025`, `Torch_SE_Controler_102`, `RoundEdge_SE_Controler_102`, `weapon_supply_wood_box`, `weapon_supply_appeal`, `emf2_special_stun_powder`, `emf2_attack_summer_solt`, `emf2_attack_thrust_kick`, `emf2_attack_thrust`, `emf2_attack_step_fb_triple`, `emf2_attack_slash_thrust`, `emf2_attack_slash_h_combo`, `emf2_attack_slash_v_combo`, `search_parts_no`, `set_entry_data`, `check_blood`, `draw`, `entry`, `Torch_SE_Controler_023_Small`, `Torch_SE_Controler_023`, `Torch_SE_Controler_041`, `area041_prog`, `Torch_SE_Controler_105`, `Torch_SE_Controler_106`, `Torch_SE_Controler_103`, `Torch_SE_Controler_104`, `ctrl1c_move_main00`, `ctrl1d_near_work_search`, `ctrl1d_move_chase`, `ctrl1d_move_wait`, `ctrl1d_init`, `efc2000_pckt_move`, `efc2000_move`, `em42_last_func`, `em42_die`, `em42_damage_down`, `em42_damage_result_check`, `em42_turn_check`, `em42_attack_hold`, `em42_attack_gas`, `em42_attack_crush`, `Torch_SE_Controler_0b5`, `em30_last_func`, `em30_attack_chain`, `Torch_SE_Controler_0c5_49`, `Torch_SE_Controler_0c5`, `area0c5_move_ship`, `area0c5_main_ship`, `Torch_SE_Controler_0ba`, `Snorer_move_012`, `Torch_SE_Controler_062`, `Torch_SE_Controler_061_Small`, `Torch_SE_Controler_061`, `Torch_SE_Controler_0b3`, `om30_stage_wait`, `emf4_think_move`, `emf4_move`, `Emf4_init`, `om3a_wait`, `oma2_open`, `oma2_init`, `om39_stage_wait`, `em31_damage_wep_broken`, `em31_combi_think`, `em31_think`, `em31_special_fall`, `em31_special_inside_return`, `em31_special_terrace_run_up`, `em31_special_terrace_fall`, `em31_special_terrace_jump`, `em31_attack_double_stream`, `em31_attack_double_spin`, `em31_attack_poison_blow`, `em31_attack_hedge_go_round`, `em31_attack_strike`, `Torch_SE_Controler_0c1_49`, `om3d_wait`, `om3d_init`, `salvo_stack_check`, `Salvo_check4d`, `om49_edge_wait`, `Torch_SE_Controler_091`, `Torch_SE_Controler_092`, `emf3_escape_bird`, `emf3_escape`, `emf3_target_info_get`, `emf3_battle_no_wep`, `emf3_patient_ck`, `emf3_battle_wep`, `emf3_move`, `Torch_SE_Controler_0e7`, `Roman_Soldier_Rumor_voice_control`, `packet_scr_draw`, `packet_obj_draw`, `packet_set_light`, `shadowreflect_draw`, `shadowplanner_draw`, `shadowmap_draw`, `shadowmap_init`, `shadowpanel_draw`, `make_light_view_mat`, `om36_wait`, `om36_init`, `em0f_die`, `em0f_damage_set`, `Em0f_init`, `om4d_down`, `om4d_wait`, `om4d_init`, `Torch_SE_Controler_080`, `om53_dora_move`, `om53_wait`, `Torch_SE_Controler_082`, `RoundEdge_SE_Controler_085`, `Torch_SE_Controler_094`, `om52_wait`, `om52_init`, `om55_move`, `om56_wait`, `om56_init`, `Em47_init`, `Kill_floor_set`, `npc11_action_plead_life`, `em23_camera_control`, `em23_think`, `em23_special_fall`, `em23_special_bows_jump`, `em23_attack_bows_return`, `em23_attack_jump_slash`, `Torch_SE_Controler_0c2_49`, `Torch_SE_Controler_0c0_49`, `chain_to_game`, `Torch_SE_Controler_0c9_49`, `area0c9_update_matrix`, `Sailorman_SE_Controler_0c8`, `Torch_SE_Controler_0c7_49`, `Torch_SE_Controler_0c7`, `area0c7_parts_disp_set`, `area0c7_update_matrix`, `area0c7_main`, `Sand_trap_set`, `ctrl2f_sand_trap_check`, `om6e_init`, `area022_main`, `Om44_SE_Controler`, `om44_fall`, `om44_wait`, `om44_init`, `init`, `ctrl31_move_init`, `Sailorman_SE_Controler_0c6`, `om5f_wait2`, `om5f_wait`, `ctrl32_move_main`, `ctrl32_move_init`, `Set_all_tbl_efc_dir`, `ctrl34_move_main`, `efc2200_hot_plate_init`, `efc2200_hot_plate`, `ctrl35_move_init`, `omc3_wait`, `omc3_init`, `Torch_SE_Controler_0cd_49`, `Torch_SE_Controler_0bd`, `Set_SOR_blood`, `efc2303_dead_blood`, `efc2303_dead_blood_init`, `efc2302_scr_splash`, `efc2302_scr_splash_init`, `efc2301_splash`, `efc2301_splash_init`, `efc2300_cut_polyline`, `om54_wait`, `om29_wait`, `move_spot`, `move_point`, `move_infinite`, `move`, `omc5_pull`, `omc5_wait`, `omc5_init`, `omb0_fall`, `omb0_init`, `omc2_move`, `omc1_move10`, `RoundEdge_SE_Controler_0f5`, `Torch_SE_Controler_0F5`, `area0f5_event_check`, `area0f5_prog`, `Torch_SE_Controler_0f3_49`, `a0f4_duck_ganerator`, `om0c_init`, `emfa_search_wep`, `emfa_move_pick_up`, `emfa_move_spear_attack_kick`, `emfa_move0_attack`, `emfa_move0_normal`, `emfa_battle_wep_t`, `emfa_battle_wep_r`, `emfa_battle_no_wep`, `emfa_init`, `area05f_hokan_screfc`; 1129612 bytes; the naive manifest+assembly sum is 6,466 / 4,105,628) |
| Assembly transcription corpus | 1,016 ranges / 1,141,148 bytes, all reassembled exactly |
| Compiling C builds (not byte-exact) | 1,947 unverified ranges: 1,491 triage seeds, 453 Ghidra drafts, 3 model builds; 1,008 ranges still have no compiling build |
| Functions in error | 0 |
| Emitted types with layout assertions | 137, zero size mismatches |
| Verified-function regressions per regeneration | 0 |

The **combined** row measures verified binary coverage across all debug-derived
ranges. It is not C recovery: the first two rows are the C-only result. Assembly
ranges are byte-exact transcriptions of code proven C-impossible and live
separately in `asm-functions.json`; the union deduplicates the 30 ranges that
are present in both manifests.

```powershell
python decomp/tools/metrics.py SLES_529.50 --verify --jobs 16 --output decomp/build/retail-metrics.json
```

### Build caches

`run_matches.py`, `metrics.py --verify`, `compile_all.py` and `asm_verify.py`
keep content-addressed caches under `decomp/build/`:

- `build-cache/` - linked candidate ELFs, keyed by source SHA-256, exact
  command and every declared build input.
- `compile-cache/` - objects, keyed by source, compiler, `-O` level and the
  `decomp/src` header set.
- `asm-cache/` - verified assembly bytes, keyed by source, address/symbol/size,
  assembler and linker.

A hit still runs the byte comparison against retail; these are build caches,
not verification shortcuts. `--no-cache` forces a cold rebuild after a
toolchain change. With `--jobs 16` on the 16-logical-CPU host:

| Stage | Cold | Warm |
|---|---:|---:|
| `run_matches.py` (full manifest) | 66.3 s | 8.7 s |
| `compile_all.py` | 12.5 s | ~1.3 s |
| `asm_verify.py` (1,015 ranges) | 9.6 s | ~0.9 s |
| Full warm gate (metrics + compile + asm + remaining + family) | - | **~16 s** |

The first gate after a source or toolchain change repopulates only the changed
entries; routine gates reuse the rest. Adding one new function made the next
gate 31.8 s because only that source was cold.

The project-built `matching-cc` driver uses MWCC 3.0-011126 and adds a
pre-link scheduling and alignment pass for single-function R5900 objects.
It reproduces `salvo_disp_init` (92 bytes, `-O3`), `ctrl_env_set`
(56 bytes, `-O3`), and `emnpc_unit_quit` (56 bytes, `-O2`). All three
previously compared as partials. The manifest records the custom driver for
these builds. Of 556 previously verified stock 3.0 builds tested with the
driver at their existing settings, 555 still matched. The Ghidra pipeline
tries the driver alongside the stock compiler.

## What blocks the rest

Most remaining unverified families have been reduced to correct source and
traced to a code-generation property of the retail compiler. The tail-call
families were the exception: they were a compiler-option problem, now solved
(see below). The scheduling and switch-order cases that remain are not steerable
from source text with the stock flags.

| Retail property | Evidence | Ranges |
| --- | --- | ---: |
| 8-byte branch-target alignment (`nop` pad) | `branch-target-alignment` | 18 in corpus |
| Intra-block scheduling / temp allocation | `indexed-member-scheduling`, `guarded-value-scheduling`, `compound-guard-body-offset` | 50+ |
| `switch` case order preserved by 2.4, sorted by 3.0 | `Emc_env_*_get` family (33 ranges, 72-80 B): retail tests case 1 before case 0 and keeps two distinct zero blocks; 3.0 sorts ascending or merges the zeros into `movn` | 33 |
| Commutative operand encoding (`addu rd,rs,rt` order) | `read_adr_jump` (0x22dca0), `icon_adr_set` (0x33f330), `data_set` (0x2ef6c0): every instruction and index reload matches; 3.0 emits `addu rd,base,index` where 2.4 emits `addu rd,index,base` | few |
| Extra `nop` before `jr` after a conditional body | `bgm_resume`, `parts_disp_right_hand`, `atck_disable_time_add`, `battle_manage_after` | few |
| Branch-target pad inserted by one build and not another | `regist` (0x23af50) matches on 3.0b38/3.0.1b119 with no pad; 3.0-011126 and 2.4 insert one. `domino_count_check` (0x3af420) is one word off because retail pads the else-if test and no local build does | few |
| Final 128-bit store scheduled before `jr` instead of into its delay slot | `update_lv` (0x21ed30) and `update_lc` (0x21ed70): every instruction matches under 3.0b38 `-O2` except the last `sq`/`jr` order; `-O3` fills the slot but hoists the first `lq` above the scene-index load | 2 |
| Address materialization folded into a store | `Call_L1` (0x201fb0): the 128-bit `lq`/`sq` body matches, but retail keeps the destination in v1 and loads into a0 (`lui v1,0x50; addiu v1,-0x510; lq a0,0(a0); sq a0,0(v1)`), while 3.0b38/3.0.1 put the destination in a1 and the data in v1 (4 words). Symbol-, literal-, pointer-, local- and VEC128-parameter spellings all leave the swap, so it is an allocator tie | few |
| Register allocation: `p` in s2 vs s1 | `Em0*_chop00_init` (4 ranges, 304-312 B): the instruction sequence is identical except retail keeps `p` in s2 and `dir` in s1, while 3.0b38 assigns `p` to s1 and `dir` to s2 (15-16 words). Both two-variable and reused-`dir` spellings, and declaration reordering, leave the swap. The sibling `chop01/02` inits compile to the same allocator choice retail uses there, so this is specific to the `Dir_get`-first shape | 4 |

The 69 gp-dispatch leaves are indirect tail calls. The retail table at
`gp-31856` (`0x4b0e00`) holds six code addresses and is followed immediately by
unrelated data, with no range check, so it is a six-entry function-pointer
array indexed unchecked - not a compiler-generated switch. Retail ends in
`jr v0` with no frame; every available 3.0 build emits `jalr v0` with a stack
frame. The `.sdata` + `--gp` work covers plain data, not this call shape. See `decomp/experiments/decompme-results.md`, including the
correction of the earlier, invalid `-G8` result.

The 33 `Emc_env_*_get` accessors are the clearest switch-shaped block. Retail
emits `beq type,1,load; beq type,0,zero; b default`, keeps case 0 and default
as two separate zero blocks, and places `move v0,zero` in the `b` delay slot.
Writing the same accessors as a `switch`, an if/else-if chain, or a `goto`
chain all produce a sorted or `movn`-merged sequence under 3.0; no source
spelling reproduces the 2.4 case order.

## Tail calls: the compiler setting, not a missing compiler

The earlier conclusion that tail calls were impossible was wrong, and the cause
was a single missing flag. CodeWarrior's tail-call pass is guarded by the
`exceptions` option: the driver runs the pass only when exceptions are off. A
C++ translation unit compiled with the default settings skips it, which is why
every probe compiled as `.cp` ended in `jal`/`jr ra`.

`-Cpp_exceptions=off` enables the pass at the same `-O3` level:

```powershell
python decomp/tools/check_compiler.py decomp/build/toolchains/3.0b38-030307/mwccps2.exe
# direct j : 1   tail-call codegen: YES
```

With that flag, 3.0b38 reproduced 570 of 574 buildable corpus functions at the
time of the fingerprint (21,740 bytes), the best of every local build. The retail compiler is therefore
the compiler already in the tree, used with:

```
-O3 -Cpp_exceptions=off -opt full -sdatathreshold=0
```

`-opt full` is the second half of the setting. It enables the magic-multiply
strength reduction for division by constants (`set_bgm_volume` is the clearest
case: plain `-O3` emits `div`, `-opt full` emits the retail `0x51eb851f`
sequence) and changes allocation enough to fix families that were one to three
words off, including the 52-byte `Efc*` wrappers, `area*_prog` and the
`*_recalc`/`*_damage_*` set. Entries that need it record the flag.

206 of the recovered functions in the current corpus came from the former
assembly bucket this way, including `Search_scene_info_tbl`, `Se_kill`, `chain`,
`exit`, `Call_Keyopen_SE`, `ctrl1d_move_die`, `Dvd_CreateCmsThread`, the three
`set_*voice*` wrappers, 143 plain dispatchers, 58 state-block wrappers and 4
offset-indexed dispatchers generated by `recover_dispatchers.py`. That tool
extracts the table address and index shape from the retail words, emits the
matching C, compiles and links it with the retail ABI, and registers only
byte-identical results. Their sources are ordinary C++ and are verified
byte-for-byte. Of the 16 ranges still in the assembly corpus, one is `_start`
from `crt0.s` (original assembly, producer `Metrowerks MW GAS R5900
Assembler`); the other 17 are larger tail-call bodies awaiting C recovery.
None is a toolchain limit.

A related family was hiding in a classification gap. The old tail classifier
treated any `j` with at most six words as a "veneer", so 8-40 byte wrappers such
as `reset`, `entry_i`, `system_work_malloc` and the `target_*_check` family
were neither in the C corpus nor in the assembly corpus. They are ordinary C
wrappers ending in `j target`. `decomp/tools/recover_thunks.py` decodes the
register setup, emits an eight-register C wrapper, compiles it with the retail
ABI and registers only byte-identical results. The first runs recovered 77 of
them, including stores, argument moves and 64-bit sign-extension wrappers.

The compiler help has no alignment, padding or scheduling option: level 3 is the
lowest level that schedules at all, and `-O2` (which does not schedule) changes
register allocation so much that every verified function fails. `-O0` through
`-O4`, `-Op`, `-Os` and `-O3 -align` were all swept.

## Features added in this pass

- **gp-relative data accessors.** `build_function.py --gp ADDRESS` links with a
  script that pins `_gp` to the retail `.reginfo` value, and a source can force
  `R_MIPS_GPREL16` for any object with
  `__attribute__((section(".sdata")))`. This recovered `BS_open`,
  `BS_get_byte`, `BS_close`, `init` and `Cms_PushSendData`; the last also
  needs a real `extern` array symbol (linked with `--defsym`) so the compiler
  materialises `lui`/`addiu` instead of folding the low half into the store.
- **Cms command-queue leaves.** Seven `Cms_*` functions share one inlined
  queue body: `count++`, `cmd[wr] = N`, `wr++`, wrap at 16. Recovering it
  required a named `unsigned char wr` local (an expression that needed the
  `andi 0xff` truncation) and an `asm("nop")` pad only where the branch target
  is not already 8-byte aligned — `Cms_Stop` needs it, the setters do not.
  This recovered `Cms_Stop`, `Cms_SetStrVolume`, `Cms_SetMode`,
  `Cms_SetFadeOut`, `Cms_SetFadeIn` and `Cms_BgmStartFileID`.
- **Cms movie and filename leaves.** `Cms_DataLoadFname` is the string form of
  the already-matched `Cms_DataLoadFileID` (store the buffer pointer, copy the
  name to `CmsStrFilename`, set the status). `Cms_MovieEnd` returns
  `SifRet` after queueing a 16-byte send record; its first RPC argument is
  `0x30000`, not `3` (`lui a0,0x3` with no low half).
- **Delay-slot control.** `Cms_Pause` needs two pads: the usual one inside the
  wrap block for branch-target alignment, and one at the end of the `if` body.
  The latter is scheduled into the `b` delay slot, replacing the `ld ra` the
  compiler would otherwise hoist out of the epilogue.
- **Hoisted indexed-pointer locals.** When a store base is `member + index` and
  the guard tests the same pointer member, or the base is used more than once,
  the generator emits `TYPE* p = &member[index];` before the guard and writes
  the body through `p->field`. This reproduces retail's index-before-guard
  order and one shared pointer load. Single unguarded stores hoist only when the
  retail `addu` has `a0` first; otherwise the inline array spelling or an
  index-first byte address is emitted.
- **Post-increment fusion.** `p = p + 1; value = *p;` and `value = *p++;` are
  distinguished by how many increments and dereferences retail retained, and
  the fused form is emitted only where the words show it.
- **Opcode-derived signedness.** Widened 1- and 2-byte accesses use
  `signed char`/`short` when the function contains `lb`/`lh` at that offset,
  and `sltiu` comparisons get an `unsigned int` left operand.
- **`if`/`else` leaves.** `parse_stores` recognises the `cond_branch`,
  fall-through arm, `b end`, second arm shape, parses each arm independently,
  and emits `if (...) { } else { }`. Arm-local return values become `return`
  statements inside each arm. Two-arm leaves that do not verify differ only in
  the known `addu` operand order or the 8-byte branch-target pad.
- **Indexed stores into undescribed offsets.** Constant `sll`/`subu` chains are
  folded into a scale, so `i*180` is recognised as an array element. When the
  target offset is a recorded gap, the emitter adds a
  `_placeholder_<offset>` array member to the class; when a recorded member
  owns the bytes, the store keeps its index and writes through a typed byte
  address. Both preserve the index, which the old raw-store path dropped.
- **Pointer arrays and pointer arithmetic.** Stores into an array of pointers
  cast integer constants and integer arithmetic to the element type, and loads
  through a register holding a pointer member are spelled as typed byte reads.
- **Array-base + element index.** When a store's constant base lands inside a
  recorded array and folding the two constants changes retail's `addiu`, the
  generator emits a typed local at the array base and indexes it, which took
  `em2e_wep_supply_ck`.
- **`shape_lab.py`.** A parallel source-variant explorer for the remaining
  partials. It applies early-return, local-result, arm-swap, cast, add-order,
  pad and condition transforms, builds every variant with the manifest's
  toolchain, and ranks the results by differing words. It is an explorer only;
  the verify gate remains `metrics.py --verify`.
- **`triage.py` and parallel runners.** `triage.py` ranks partials by differing
  words, size delta and likely next transform. `run_matches.py`,
  `metrics.py --verify` and `compile_all.py` accept `--jobs`; a parallel
  rebuild verifies the full ledger in about ten seconds.
- **Compact current-results ledger.** `run_matches.py` persists only the
  current verdict per range (`best`/`retained_best`/`error`) plus the hashes
  needed to decide reuse; it no longer embeds attempt dumps or an accumulated
  history. The retail ledger fell from ~1 GB to ~5 MB. The old attempt data is
  archived under `build/history/`, and new per-attempt records are opt-in with
  `--history PATH` (JSONL), so routine gate runs never load them.
- **`compiler_matrix.py`.** Builds one recovered source with every local
  `mwccps2.exe` and reports match, word diff or licence failure, making the
  retail-compiler question measurable instead of anecdotal.
- **Regrouped strength-reduced arithmetic.** For non-exact ranges, a
  shift/add chain that is a single non-power-of-two product is written back as
  `term * N`, and `this + (index + K)` is regrouped as `(this + index) + K`.
  This took `after` at 0x237430.
- **Synthetic data symbols.** A literal address used as a base register becomes
  `_data_<address>` with a source-local `extern "C"` declaration and a linker
  `--defsym`, reproducing retail's `lui/addiu`. Addresses folded into a load
  displacement keep the literal spelling. This took `Cms_MovieBgmPlayCheck`
  at 0x30fd30.
- **Handwritten entries survive regeneration.** Manifest entries marked
  `handwritten` are kept by `reset_stores.py`, and
  `decomp/config/hand-methods.json` injects their member declarations into the
  regenerated class header. This is how `ev_se_call` stays in the corpus.

### Reconciliation of the 359 -> 406 manifest growth

`next-signatures.json` contained every added row except those from the wider
surveys. Of the first 36 new sources, 21 are straight-line indexed or
pointer-array stores, 14 are two-branch `if`/`else` leaves and one is a
one-branch leaf; 24 of those 36 verify. Seven more came from ranges whose DWARF
record has no return type: four `classCOLOSSEUM` getters, `sight_search_end`,
`weapon_break` and `TEX_HANDLE`'s accessor. All seven verify. The 128-byte
survey added `ev_camera_adj`, the 192-byte survey added `base_init` and
`ev_se_call`, and the 256-byte survey added `init__14classENEMY_MAN`.
`ev_se_call` was recovered as a hand source because its first value is read
before the second pointer advance and used after the guard; all four of these
verify. Surveys at 384 and 512 bytes add no new derivable sources. The verified
count for the 406-entry manifest was therefore 394.

A later pass added forty-three hand sources for gp-relative data accessors recovered
from `bzip2.cpp` and `c_mimeseq.cpp` (`BS_open` `0x29fc80`, `BS_get_byte`
`0x29fc90`, `BS_close` `0x29fcb0`, `init` `0x31c7f0`). Each declares its global
with `__attribute__((section(".sdata")))` and is linked with `--gp 0x4b8a70`,
which reproduces retail's `addiu`/`lw`/`sw` displacements exactly. All forty-three
verify, bringing the manifest to 474 and the verified count to 462.

Two more were added with the retail-alignment-pad idiom: `set_scene_fog_c`
(`0x223a90`, 40 bytes) and `Dir_value_get` (`0x131c60`, 32 bytes). Both need the
store/load width or a local variable to match the retail register allocation:

- `set_scene_fog_c` reads a 32-bit `unsigned int` and stores it as a 64-bit
  `unsigned long` (`lwu`, then `sd`), and indexes with `scene[idx + 0x60]`
  rather than `*(int*)(idx * 4 + base + 0x180)`. The array form gives retail's
  `addu v1,v1,a0` order and keeps the base in `a0`.
- `Dir_value_get` needs the masked angle in a local `int`, and the documented
  `asm("nop")` inside the `if` body for retail's branch-target pad; with them
  both 3.0 and 2.4 reproduce the function at `-O2` and `-O3`.

The latest pass added a set of reusable source-shape recipes, all confirmed by
byte equality:

- **A switch with an explicit empty `case 0` and `default`, and the working
  case last.** `case 0: break; default: break; case 1: ...` with a single
  `return 0;` after the switch reproduces retail's `beq`/`beqz`/`b` dispatch
  for the `Emc_env_*` state leaves where an `if`/`else` chain does not. Listing
  the working case first makes the compiler test zero first instead.
- **A local `void* pv = 0` inside the working case, returned from inside the
  case.** This produces the shared zero block and the extra epilogue jump in
  `Emc_env_indicator_wep_search` / `Emc_env_around_wep_search`.
- **An early `return 0;` before a shared return.** `Emc_env_measure_ctrl` needs
  `if (sub == 0) return 0;` rather than `if (sub != 0) { ... }` so the zero
  value is set in the branch delay and the shared zero block survives.
- **Forward every unused callee argument.** `Emc_env_wep_attr_check` only
  matches when `attr`/`cond` are passed through to the four-argument
  `flag_bit_test`; those arguments keep `a2`/`a3` live and push the loaded flag
  into `t0`, as retail does.
- **64-bit masks are the value the instructions build.** `map_able_check`'s
  mask is `0x00340000421DC020`, built from `lui 0x34; dsll32`; the apparently
  obvious `0x00000034421DC020` gives a different `li`/`dsll32` sequence.
- **GP stores use `__attribute__((section(".sdata")))` plus `--gp 0x4b8a70`.**
  `emf6_last_func` stores through `-27416(gp)`; a plain `extern` gives an
  absolute `lui`/`sw` instead.
- **A signed load for a sign-preserving copy.** `emf6_last_func` copies a
  `short` and needs `lh`/`sh`, not `lhu`/`sh`.
- **An unreachable `asm("nop")` after a `return` is still emitted.**
  `aux_control_shift_check` needs it inside the `return -1;` arm to force
  retail's branch/pad layout; the same trick fixed the `Salvo_checka5` epilogue.
- **Cast `flag_bit_test` payloads to `int`, not `short`.** Retail sign-extends
  the low 32 bits (`dsll32 ...,0` / `dsra32 ...,0`); a `short` cast produces
  shift-16 encodings and fails.
- **Float-returning switch leaves need a distinct zero.** `Emc_env_obj_rad_get`
  returns `0.0f` directly in `case 0` and again after the switch; hoisting the
  zero before the dispatch merges the two blocks and loses eight bytes.
- **Share the error return after the switch.** `Emc_env_target_wep_id_get` uses
  one final `return -1;` reached by `break`; returning `-1` at each site gives a
  larger, differently laid-out function.
- **A switch with a shared call body across two label groups.**
  `Emc_env_model_erase` needs the low group (`case 2: case 1:`) listed before
  the high group (`case 0x41: case 0x42:`) to emit `beq 0x42, 0x41, 1, 2` in
  retail's order.
- **The `om*_move` 100-byte pattern.** A `switch` on `*(unsigned char*)pOm+0x16`
  whose `case 0/1/2` call the unit's `*_wait`/`*_fall`/`*_explode`, optionally
  followed by `*(short*)(pOm+0x270)++`. Explicit empty `case 2:`/`case 3:`
  labels are needed for retail's extra dispatch tests.
- **Byte-pointer locals for state-transition stores.** `omfe_move` and
  `om34_move` only match with `unsigned char* p = (unsigned char*)pOm;` and
  `p[0x14] = ...`; direct `(char*)pOm + 0x14` casts make the compiler cache the
  field address in a temporary and store through it.
- **Force the missing `andi 0xff` with an `int` local.** In the target-lost
  checks, `int c = *(unsigned char*)target; if (... ((unsigned char)c & 8))`
  keeps the redundant narrowing mask that retail emits; an `unsigned char`
  local lets the compiler drop it.
- **The target-lost family uses a `found` flag, not an early return.**
  `found = 0; if (target == 0) found = 1; else { ... }` reproduces
  `touch`/`damage`/`sight`/`om_target_lost_check`; `character_target_erase_check`
  needs the inverted `if (target != 0) ... else found = 1` to emit
  `beq target,zero`. The weapon variants add a signed-byte type switch.
- **Salvo guard checks need a value, not a short-circuit.** `Salvo_check_trg49`
  writes `(cond30 & 0x2000) & ~(cond38 & 0x2000)`; the explicit `~` produces
  retail's `nor`/`and`, while `&&` compiles to branches.
- **The Salvo work-open id can depend on a call.** `Salvo_check_trg45` needs
  `r != 0 ? 0x46 : 0x45` to emit `movz` with retail's constant registers
  (`r == 0 ? ...` emits `movn`).
- **Check the third `salvo_check_work_open` argument.** `Salvo_check_trg8f`
  passes `pEm` (retail leaves `a2` untouched) and masks with `0x02000000`, not
  `0x200`.
- **Keep both `if (v != 0)` tests after a Salvo work-open.** `Salvo_check_trg04`
  and `trg05` need the store block and then a second `if (v != 0) return 1;`;
  merging them drops retail's redundant `beq`.
- **Salvo state machines `break` out of `case 0`.** `Salvo_check60` and
  `check03` route the state-0 arm to the shared `return 0`; returning inline
  puts `v0=0` in the state block and shifts the dispatch.
- **`lui N; dsll32` means `N << 48`.** `Salvo_checked`'s compare mask is
  `0x0004000000000000`, not `0x400000000`.
- **Switch labels go in the reverse of the emitted test order.** The
  `ctrl*_move_main` dispatchers emit `beq` tests in reverse source order, so a
  chain that tests `38,36,34,33,31` is written `case 31, 33, 34, 36, 38`. Cases
  that share one retail block must be adjacent fallthrough labels
  (`case 4: case 8: case 12: ...`) so MWCC tail-merges them.
- **The 140-byte ctrl dispatcher stub.** `if (p->m3b0 > DAT_0053e326) quit(...);`
  then `if (p->m3b0 != DAT_0053e326) table[p->m4](p);` then
  `p->m3b0 = DAT_0053e326;` with `extern FN table[] __attribute__((section(".sdata")))`
  and `--gp 0x4b8a70`. Use `>` on the member, not a cast or `<`; it gives
  `slt at, DAT, m3b0` with retail's operand order. The four `ctrl2a00/2c00/2e00/3000`
  variants add a `switch (DAT_0053e30f)` around a `quit(1, -1)` body.
- **Embedded-object dispatch keeps `p` and a derived pointer in separate saved
  registers.** In `ctrl1b_move_main` a local
  `classTEX_ANM *q = &p->m3b0;` used for the field accesses, with
  `p->m3b0.m0` used for the comparisons and the trailing store, reproduces
  retail's `s1 = p`, `s0 = p + 0x3b0`. Writing the store before
  `q->move();` fills the `jal` delay slot and keeps the loaded value in `v0`.
- **Use the exact negative `lui`/`addiu` pair.** Retail's `lui a0,0x47;
  addiu a0,a0,-4736` is `0x46ED80`, not `0x47ED80`; computing the address from
  the sign-extended displacement avoids a one-instruction base mismatch.
- **Cache a repeated global object pointer in one reused local.** `ctrl0f`'s
  framebuffer init needs `CTRL_FB *fb; fb = DAT_...; fb->m4f9 = 1;
  fb->m4fa |= 1;` repeated per object; writing `DAT_0053e364->m4f9` twice makes
  MWCC reload the global instead of keeping it in `a2` and the literal `1` in
  `a1`.
- **Hoist a state pointer above a switch.** `em06_lose_run` needs
  `EM_STATE *st = &p->m9a0;` declared before `switch (p->m73a)`; that puts
  `addiu t0,a0,2464` in the dispatch delay slot and keeps the stores as
  `16(t0)`/`22(t0)`/`34(t0)`. Declaring the pointer inside the case folds them
  into `a0` displacements.
- **A callback getter needs an `unsigned char` local.** In
  `Human_motion_play_func_move`, `unsigned char n = p->m21c->motion_no_get(0);`
  emits the `andi a1,v0,0xff` before `p->m0a1c(p, n)`; passing the call result
  inline drops the mask.
- **Pass `0.0f` as the trailing float argument.** `om0f_init`'s `Set_Fire_ev`
  takes eight integer arguments then a float in `$f12`; the compiler emits
  `mtc1 zero,$f12` only when the source ends the call with `0.0f`.
- **Vtable slot 4 needs only two declared virtuals.** MWCC places the two
  destructor entries first, so `pl03_move_demo_start`'s `lw t9,16(t9)` is the
  third user virtual after two declared ones. Declaring four makes it
  `lw t9,24(t9)`. The same function needs `int` return plus `return 0;` to get
  retail's trailing `daddu v0,zero,zero`.
- **Model a repeated `p + offset` receiver as an embedded member.** In
  `om07_init` two calls go through `p + 0x280`. Casting at each call site makes
  MWCC keep the derived pointer in the saved register; declaring
  `classADJ_OBJ mAdj;` at that offset and writing `p->mAdj.init(...)` /
  `p->mAdj.work_set(...)` makes it recompute `addiu a0,s0,640` twice with `s0`
  holding `p`, which is what retail does.
- **Reference aggregate constants through the retail address.** `om07_init`
  copies `{40.0f, 180.0f, 0.0f, 0.0f}` from `0x4375C0` with `lq`/`sq`. A local
  `float v[4] = {...}` puts the copy source in the candidate's own `.rodata`
  (six bytes off); declaring `extern V4 DAT_004375c0;` with
  `--defsym DAT_004375c0=0x4375c0` and writing `V4 v = DAT_004375c0;` reproduces
  the retail address and the `lui 0x43; lq; sq` sequence.
- **A three-parameter mangling splits as pointer-to-array types.**
  `work_set__12classADJ_OBJFPA4_fPA4_A4_fPA4_f` is
  `(float (*)[4], float (*)[4][4], float (*)[4])`, not two arguments; the call
  sets both `a2` and `a3` to zero. A two-parameter declaration fails to link.

The manifest is now 5,450 entries.

## Automated shape search: `match_lab.py`

`decomp/tools/match_lab.py` automates the manual repair loop. It takes a
candidate address and a base C/C++ translation unit, generates variants from a
library of source transforms, compiles each against the local toolchains, and
reports the best word diff (or writes the winner and a manifest entry with
`--apply`).

Transforms:

| Transform | Effect |
|---|---|
| `pad-then` / `pad-else` / `pad-return` | insert `asm("nop")` at the end of each `if` body, each `else` body, or before the last `return` |
| `addr-symbols` | rewrite `(T*)0xADDR` and `(T*)(0xADDR + ...)` as `extern unsigned char g_addr_ADDR[]` plus `--defsym`, which forces `lui`+`addiu` materialisation |
| `or-to-add` / `add-to-or` | swap `|` and `+` in lines that contain `<<` (packed byte assembly) |
| `uchar-to-int` / `schar-to-int` / `int-to-uchar` | change local declaration signedness |
| `char-to-index` | rewrite `*(T*)((char*)x + 0xN)` as `((T*)x)[N/sizeof(T)]`, the member form retail usually used |
| `split-narrowing` | materialise a narrowing store's load in a temporary so the compiler cannot widen it |
| `struct-members` | rewrite `*(T*)((char*)x + 0xN)` as `((S*)x)->mN`, with a synthesised struct; keeps the base register and uses the store displacement |
| `const-or-merge` | rewrite a block-local `x = C` as `x |= bit` when the outer value is a subset; recovers retail's `ori` |
| `unsigned-to-signed` | flip unsigned short/int/char/long accesses to signed, selecting `lh`/`lb` over `lhu`/`lbu` |
| `pad-last-if` | align the join point of the final `if` |
| toolchain matrix | 3.0, 3.0b38, 3.0.1b119, 2.4 at `-O2`/`-O3`/`-O4` |
| always | `-sdatathreshold 0` so extern globals use absolute addressing |

Example:

```powershell
python decomp/tools/match_lab.py --address 0x2aff00 --source draft.cpp
python decomp/tools/match_lab.py --address 0x2aff00 --source draft.cpp --apply
```

`decomp/tools/match_batch.py` runs the same search over a pool of candidates and
is the throughput path:

| Source pool | Flag |
|---|---|
| manifest entries that are not verified yet | `--partials` |
| Ghidra leaf drafts (`ghidra-pipeline/drafts/*.base.cpp`) | `--drafts` |
| `call_draft.py` output (with its `.defsyms` sidecars) | `--call-drafts DIR` |
| an explicit list | `--addresses 0x...,0x...` |

```powershell
python decomp/tools/match_batch.py --call-drafts decomp/build/call-pipeline/drafts-256 `
    --jobs 12 --max-subset 1 --deepen 30 --apply
```

`--deepen N` re-searches the N closest near-misses with one more transform in
the subset, which is how the one-word fixes were found without paying the cost
on all 800 candidates. `--apply` writes only exact matches and appends the
manifest entry (with the winning toolchain, optimisation level and `--defsym`
set).

`--with-transform NAME` pins a transform in every variant. Call drafts almost
always want `addr-symbols`, because their table bases are absolute literals;
pinning it halves the subset depth needed to reach a combination such as
`addr-symbols+struct-members`.

`apply_match` compiles the winning source once and records the function symbol
the object actually defines. A synthesised signature can spell a parameter
`short` where retail used `unsigned short`, which changes the mangled name; the
verifier requires the recorded symbol to exist, so the manifest has to name what
the build really defines. That check caught `mess_stream_call` (0x351060), whose
entry briefly failed with "expected one defined function symbol".

### Triage and the compiler matrix

Two tools exist to decide where the next hour goes rather than guessing.

`decomp/tools/triage.py` recompiles the winning variant of every near miss and
labels each differing word: `branch` (a branch displacement), `pad` (a `nop`
against a real instruction), `commutative` (swapped `addu` operands), `width`
(a byte/half/word load or store), `regalloc` (same opcode, different registers),
`epilogue`, or `other`. On the 29 closest small call misses:

| Category | Count |
|---|---:|
| branch | 7 |
| pad | 6 |
| commutative | 5 |
| other | 5 |
| regalloc | 4 |
| width | 2 |

That matters because the categories have different expected values. The six
`pad` misses are all 52-byte `areaNNN_prog` functions that differ only in where
the scheduler placed a `nop`; the seven `branch` cases are the dead-target pads
that no source shape has moved.

`decomp/tools/flag_probe.py` compiles one source under the whole compiler
surface: four local toolchains × ten optimisation sets (`-O1`-`-O4`,
`-opt speed|space`, `-inline off|noauto`, and the combinations). It was run on
the eight one-word and twelve two-word near misses and closed **none** of them.
That is a useful negative result: the remaining one- and two-word gaps are not
an artefact of using a different CodeWarrior build or optimisation level, so
recovering or patching the retail compiler would not help. `flag_probe` also
confirms a true match on several independent builds (for `free__12classADJ_SCR`
eight toolchain/flag combinations reproduce the retail bytes), which is a good
sanity check on the corpus.

### Beam synthesis

`decomp/tools/beam_synth.py` is a deterministic, non-AI search engine for source
variants. It parses operands, statements and blocks structurally (balanced
scanning, not regex over whole expressions), applies transformations that are
locally equivalence-preserving, compiles each variant, scores similarity and
keeps a beam. It never calls a model.

Transform families:

| Family | Rewrite |
|---|---|
| operand-order | swap both operands of `+ \| & ^ *` when each is a pure identifier/member/subscript |
| decl-placement | move a scalar declaration to just before its first use in the same block |
| ternary | `if (c) { x = A; } else { x = B; }` to `x = c ? A : B;` |
| branch-inversion | swap the arms of an `if/else` and negate the condition |
| array-pointer | `p[i]` to `*(p + (i))` and back |
| shift-forms | `x * 2^k` to `x << k` and back |
| offset-forms | `*(T*)((char*)x + 0xN)` to `((T*)x)[N/sizeof(T)]` and back |
| base-pointer | introduce one `unsigned char* base = (unsigned char*)x;` for repeated byte-offset uses |
| loop-forms | `for (init; cond; inc) { body }` to `init; while (cond) { body; inc; }` (skipped when the body uses `continue`) and `while (cond)` to `for (; cond; )` |
| return-ternary | `if (c) { return A; } return B;` to `return c ? A : B;` |
| temp-elimination | inline a pure scalar temporary read exactly once |
| matchlab | every single transform from the proven `match_lab` catalogue |

Scoring is a similarity rather than pass/fail: exact words weigh 8, matching
mnemonics 2, and the longest common run 4 per word, so a candidate that is
right in blocks outranks one with the same word count scattered. Candidates are
deduplicated by SHA-256 and compiled once per checkpoint; each function keeps a
checkpoint under `decomp/build/beam/checkpoints`, so a run is resumable and
repeat invocations only pay for new sources. `--apply` is only reachable when
the machine code matches exactly.

Benchmark (`--bench`, depth 2, beam 6):

| Run | Functions | Exact | Attempts | Elapsed |
|---|---:|---:|---:|---:|
| nearest 10 (diff 1-2) | 10 | 3 | 197 | 3.2 s |
| mixed 100 (FPU+call pool) | 100 | 4 | 1,636 | 30.3 s |

The first three wins (`free__12classADJ_OBJ`, `free__8classHIT`,
`free__11classLOCKON`) all came from `base-pointer`, a family the string
catalogue did not have. The 100-function run added `ctrl04_move_main`
(0x2efad0, 48 bytes), again on `base-pointer`; the other three exact hits were
already-verified functions reused to calibrate the run. The seven diff-1 cases
did not move, which matches the triage result: they are scheduler/pad artefacts,
not source-shape problems.

### Ghidra symbol table

`decomp/build/ghidra-scripts/DumpSymbols.java` writes every program symbol (name, address, type) to `decomp/build/ghidra-symbols.tsv` (70,239 entries). The translator uses it to declare and resolve calls that Ghidra named but DWARF does not describe, such as the PS2 SDK routines `TerminateThread` and `SignalSema`: the draft gets an `extern "C"` prototype with inferred argument kinds and a `--defsym` for the address. On the FPU+call pool this raised the compile rate from 63 to 70 of 105 drafts, and the big-function sample from 7 to 12 of 19 after the pointer-declaration and store-target fixes, and the first re-run of the beam benchmark then matched `sleep` (0x12e190, 56 bytes) on the base source.

`--sweep DIR` runs the same search over every draft in a directory, resumable,
applying exact matches as it goes. The ≤256 pool (982 drafts after the
symbol-aware translator, depth 2, beam 4, 40 attempts each) took 24,449
attempts and found 72 exact builds: 67 were already-verified functions
re-derived from their drafts (a useful self-check) and **5 were new**, adding
636 bytes. A second sweep over the same pool before the symbol fix had found a
different set of 5, which is why the engine is now the standard loop: rebuild
drafts, sweep, gate. The sweep is cheap enough to re-run after every translator
improvement rather than hand-picking candidates.

### Jump-table dispatchers

The 212 smallest unverified functions are `jr v0` dispatchers. Resolving
`&gp0xNNNN` against `_gp` (0x4b8a70) and translating the indirect call makes 9
of 11 sample drafts compile, so they are no longer blocked by the translator.
They still do not match, and the reason is structural:

```
retail:    sll v1,a2,2 ; addiu v0,gp,-27792 ; addu v0,v0,v1 ; lw v0,0(v0) ; jr v0
candidate: lui v1,0x70e0 ; addiu sp,sp,-16 ; sll v0,a2,2 ; addiu v1,v1,-30097 ...
```

Retail's sequence is a `switch` jump table addressed through `_gp`, ending in
`jr v0` (a tail jump). Reproducing it needs three things: the table at the same
GP-relative offset, the same case targets, and a compiler that emits a direct
tail jump. Ghidra failed to recover the table ("Could not recover jumptable …
Too many branches"), the targets are not in the debug data, and the available
CodeWarrior builds emit `jalr` plus a frame rather than `jr v0` (the candidate
for `0x30ccd0` starts with `addiu sp,sp,-16` and `sd ra,0(sp)`). The bucket is
therefore blocked on codegen, not on source shape.

A separate experiment confirmed that GP-relative addressing cannot be forced for
defsym-defined globals: rebuilding ten near misses with `--gp 0x4b8a70`, with and
without `-sdatathreshold 0`, produced byte-identical output in every case. The
compiler only uses `addiu gp` for objects it knows live in `.sdata`, and a
`--defsym` symbol is absolute.

### Compiler identification: 3.0b38 is the retail build

The `.comment` string `MW MIPS C Compiler (2.4.1.01)` is written by the
**linker** and is constant across CodeWarrior PS2 R3.0 through R3.04, so it does
not identify the compiler. `decomp/tools/compiler_id.py` identifies it by
behaviour instead: it compiles every verified function with each available
build, using the manifest's own flags and defsyms, and counts byte-identical
results.

Every PS2 build on decomp.me was downloaded (22 archives, 17 new) and the six
that run without a FLEXlm license were fingerprinted over the corpus:

| Build | Match | Bytes |
|---|---:|---:|
| **3.0b38-030307** | **563 / 567** | **21,528** |
| 3.0.3-020716 | 559 / 568 | 20,904 |
| 3.0.1-020123 | 554 / 568 | 20,476 |
| 3.0-011126 | 551 / 568 | 20,344 |
| 3.0.1b119-040914 | 448 / 559 | 14,480 |
| 2.4-001213 | 353 / 568 | 8,672 |

3.0b38-030307 reproduces 99.3% of everything the corpus has ever verified with
one flag set. The remaining 20 entries in a direct re-check fail for
per-function reasons (partials, special flags), not compiler identity. The
compiler question is therefore closed: **the retail build is 3.0b38**, or a
build indistinguishable from it on this corpus.

The 15 later builds (3.0.1b44 through b210, 3.0b50/b52) cannot be tested without
a FLEXlm `Win32_Plugins_MIPS_PS2` license; they refuse to compile without one.
They are not needed for identification, but they could still differ on the
remaining medium functions.

### Tail calls: superseded conclusion

An earlier pass concluded that the 644 `jr v0` / `j target` functions were
hand-written or compiler-generated thunks, because probes under `-O1`-`-O4` and
`-opt full` ended in `jal`. That conclusion was wrong: the probes were compiled
with C++ exceptions enabled, and the driver skips the tail-call pass in that
configuration. With `-Cpp_exceptions=off` the same probes end in `j`/`jr v0`.
See "Tail calls: the compiler setting, not a missing compiler" above. All but
24 of those ranges have since been recovered as C or classified as original
`crt0.s` assembly.

A final breadth pass over 256 call-containing functions of 513-1,024 bytes
produced zero exact matches in 9,224 attempts (closest 126 differing words),
confirming that the medium band is limited by translation fidelity, not search.

## Local model sweep

`tools/local_decomp.py` runs a local Ollama model over the match-triage queue.
It now asks for the **complete file** on `/api/chat` with a system message,
splices only the target function back into the pristine seed, and keeps the run
directory per sweep. Pass 1 visits every eligible function; later passes only
revisit functions that produced a compiling build (`--retry-scope built`) or a
build within 50 words (`near`).

`tools/near_misses.py` lists the closest builds from a run and prints an aligned
retail/build diff for one address:

```powershell
python -B decomp/tools/near_misses.py --limit 20
python -B decomp/tools/near_misses.py --diff 0x26be70
```

`handoff.md` in the run directory is the compact ledger (address, symbol, unit,
words off, differing PCs, source path); `handoff.json` carries the full rows.
`decomp/glass` is the primary Rust/Tauri console for the same live data, with a
byte-weighted unit/function treemap, a per-file function drawer and worker
controls; the legacy Tkinter `tools/local_decomp_dashboard.py` remains available
for the original progress view and near-miss table.

### Draft repair playbook

The `diffs-256b.json` pass reduced most of the reachable drafts to a handful of
words, and the remaining differences are now a small set of source-level levers:

| Retail shape | Draft fix |
|---|---|
| `lui rt,HI` + `addiu rt,rt,LO` for a global address | replace `(void *)0xADDR` with `&DAT_00ADDR` and add the linker symbol. `bulk_fix_addrs.py` does this in bulk and appends the defsym to the sidecar. |
| `lui rt,HI` + `ori rt,rt,LO` for an address outside the data window | keep the numeric literal; a `g_addr_`/linker symbol makes 3.0 emit `lui`+`addiu` instead (`task_init` at 0x3f84a0, 0x1c12000). |
| `lq rt,disp(base)` where retail has `addiu rt,base,disp; lq rt,0(rt)` | use `asm volatile("addiu %0,%1,disp" : "=r"(p) : "r"(base))`; plain asm is folded into the displacement (`task_dst_emr_node_set`). |
| `swc1` of a float constant where retail has `lui`+`sw` | store the integer bit pattern through an `unsigned int` lvalue, not `10.0f` (`task_dst_emr_node_set`). |
| Final threshold returns the wrong constant | read the branch targets: retail returns 12 below 4097 and 0 above, the inverse of the model's source (`calc_2n` at 0x2b97e0). |
| `char` local holding values at or above `0x80` | declare it `unsigned char`; otherwise a signed load makes the comparison cases unreachable (`com_attack_equip_exchange_sub`). |
| Switch case chain emitted in the opposite order | list the cases in reverse source order so 3.0 emits retail's compare sequence (`com_attack_equip_exchange_sub`). |
| `lb`/`lh` where retail uses `lbu`/`lhu` on table fields | make the fields `unsigned char`/`unsigned short` (`init__MISSION_DEMO_IMAGE` at 0x2ec320). |
| `-opt full` alone gives a different schedule | append a final `-O3` flag after `-opt full`; 3.0 then reproduces the 196-byte schedule (`init__MISSION_DEMO_IMAGE`). |
| `andi rt,rt,0xf0` where retail masks the aligned cursor with `0xff` | compute the aligned cursor once into a variable and test `(unsigned int)cursor & 0xff`; reloading the global lets the compiler fold `(x+0xf)&~0xf` and the byte mask into `0xf0` (`draw` at 0x137850). |
| `daddiu v1,zero,7` where retail has `li v1,7` | declare the selector as an `int` local and store it through the `unsigned char` lvalue; an `unsigned char` local makes 3.0 materialise the constants with 64-bit adds (`em44_move` at 0x29fb50). |
| `c.lt.s` + `bc1f` where retail has `c.le.s` + `bc1t` | write the float test negated (`if (!(dist <= 20.0f))`); the positive spelling inverts the branch shape (`em44_move`). |
| pool pointer in `s0` where retail loads the base into `t4` and derives the record into `s0` | use two locals: `base` for the pool (dies before the call) and `p = base + id * stride` for the record (`work_set_common` at 0x173340). |
| `lw` hoisted before a `beqz` on the count | assign the pointer inside the short-circuit condition, `if (num == 0 \|\| (base = *(void**)(self + 4)) == 0)`, so the load stays after the count test (`work_set_common`). |
| 16-byte copies folded to `lq rt,0x40(v0)` / `sq rt,0x40(v0)` instead of retail's `addiu` base + `lq/sq 0(reg)` | write the copy as one `asm volatile` block with fixed registers; plain C pointers and `asm volatile` addiu pairs are both folded (`hit_work_set` at 0x1734f0/0x173490). When a source pointer must survive the call, pass it as an asm input (`"r"(pOld0)`) so the allocator puts it in s0/s1 (`hit_work_set` at 0x173420). |
| `addi v1,zero,1` where retail has `addiu v1,zero,1` | MWCC's `li` pseudo-op assembles to `addi`; write `addiu $v1,zero,1` explicitly in asm (`sight_search` at 0x32f100). |
| final store belongs in the `jr` delay slot | make it the last asm statement and do **not** write `jr`; the compiler's own return fills its delay slot with it. An explicit `jr` adds a second unreachable return, and the gate compares the whole symbol length, so it fails as a partial (`init_pos_set` 0x23adc0, `sight_search`, `sight_search_entry`). |
| `jalr v0` where retail has `lw t9,...; lw t9,...; jalr t9` | replace the manual vtable cast with a virtual call on a class whose target sits at the same slot (`Pl_move_burn`, slot 0x10 = two virtuals before it). |
| matrix words dropped from a local initializer | use an explicit array (`unsigned int mat[4]; mat[0]=...;`) so every store is emitted (`throw_dir_x_set`). |
| `ld` flag load followed by dead `dsll32/dsra32 0x0` | declare the field `unsigned long long` and mask with a 64-bit constant (`throw_dir_x_set`). |
| `addiu base,self,off; lw` hoisted across both branches | force each load with `asm volatile("lw %0,off(%1)" : "=r"(w) : "r"(self))` (`throw_dir_x_set`). |
| `lui`+`ori` and index-first `addu` for a data table | index through the symbol: `((T *)&DAT_00ADDR)[index]` with a defsym gives `lui`+`addiu` and base-first `addu` (`weapon_equip_able_check`). |
| 64-bit mask followed by a dead `dsll32/dsra32 0x0` | compare the 64-bit `and` directly (`if ((v & mask) == 0)`) instead of casting it to `unsigned int` (`weapon_equip_able_check`). |
| a global gate that accepts two values | include both in the condition; a single `==` drops the second accepted value (`weapon_equip_able_check`). |
| a dispatch table indexed by a byte field materialises as `lui`+`ori` and index-first `addu` | address the table as an array of function pointers: `extern void (*tbl[])(); tbl[field]();` plus a defsym gives `lui`+`addiu` and base-first `addu` (`ctrl1b_move_init` at 0x38a660: 3 words to exact, 652 bytes). |
| `addu rd,index,base` instead of `addu rd,base,index` | use an array subscript (`array[index]`) or compute `offset + (int)base` explicitly. |
| `addu a0,a0,v0` while retail has `addu a0,v0,a0`, with `i`/`countp` in the wrong saved registers | hoist the byte offset into an `unsigned int` local and add the cast base: `unsigned int off = index * 116; char *rec = (char *)(off + (unsigned)this);` (`mcd_search_dir_entry` at 0x1379a0). |
| `sll rt,index,0x4` where retail has `0x2` (or `0x3` vs `0x1`) | do not add a byte offset to a typed pointer: `(unsigned int*)base + index*4` scales twice. Cast the base to `unsigned char*` and add the byte offset (`efc1b02_init`). |
| `ori rt,zero,0xfff9` where retail has `addiu rt,zero,-7` | store through a signed `short` lvalue and write `-7`, not `0xfff9` or `(unsigned short)-7` (`efc1b02_init`). |
| `srl` before `sll` in a `2*x + (x>>31)` computation | bind the doubled value to a local (`unsigned int doubled = x * 2;`) so the `sll` is scheduled first (`efc1b02_init`). |
| `addiu s0,base,0x780` with byte/int fields at +8/+12 | introduce a struct pointer at the base offset and access the fields through it. |
| `lbu` where the draft emits `lb` | change the field/local to `unsigned char`. |
| `lbu` where retail emits `lb` | use a signed `char` field; retail sign-extends it (`unit_change_model_check`). |
| `lw` where retail emits `lhu` for a global | declare the global `unsigned short`, not `unsigned int` (`unit_change_model_check`). |
| `beq` with the two arms in retail order | invert the source condition and swap the arms. |
| `dsll32`/`dsra32` sign extension | declare the callee parameter `long` (64-bit), not `int`. |
| Extra delay-slot `nop` before a call or return | add the documented `asm("nop")` pad at the matching point. |
| Swapped `s0`/`s1` saved registers | swap the declaration order of the two competing locals. |
| `jalr ra,v0` where retail has `lw t9,...; jalr ra,t9` | replace the function-pointer cast with a virtual call. CodeWarrior’s vtable has an 8-byte header, so slot offset `O` needs `O/4 - 2` virtual functions declared before the target. |
| `beq`/`bne` with the arms laid out the other way | invert the condition and swap the two arm bodies; this also fixes the call-target order in `Wp0b_prog`-style dispatch functions. |
| `addiu a0,self,K` recomputed for each call, while the draft caches `self+K` in a saved register | declare a struct at `this` with the field at `K` and pass `&hdr->field`; the compiler keeps `this` and recomputes the offset. Passing `hdr->field` (a loaded pointer) is the variant that matches `data_set` at 0x336ae0. |
| Boolean return with `beq`/`bne` and `1`/`0` in the opposite order | apply De Morgan to invert the condition, write explicit `return 1;` / `return 0;`, and use an `unsigned char` return type to keep the final `andi 0xff`. This closed `Pl_search_ck`, `pl03_check_damage_common`, `wep_search_opt02` and `Pl_check_damage_hide`. For the last one, writing `0 < x` as `x > 0` is also required so the compiler emits `blez` instead of `slt`/`beq`. |
| `lhu` where retail has `lh` | use `short`, not `unsigned short` (`Suspicion_Gauge_On`). |
| Index cached across two stores, while retail reloads it and uses index-first `addu` | inline the index expression at each use instead of a local; the aliasing store then forces a reload and the array form keeps the operand order (`icon_adr_set`). |
| Virtual call at slot `0x18` | declare four virtuals before the target (`emf8_move`); the 8-byte vtable header applies to every slot. |
| Store through a materialised `addiu r,self,K; sw v,0(r)` while retail has `sw v,K(self)` | write the store through a struct member at `K`; the compiler then uses the displacement directly (`view_camera_set`, `weapon_move_equip_reserved`). |
| `addiu s0,base,K` hoisted into a branch delay slot at `-O3` | retry at `-O2 -opt full` with the struct form; `Om3d_quit_prog` and `Om0c_quit_prog` match there, while the two-free `Om3a`/`Om18` still hoist. |
| address constant materialised with `lui`+`addiu` | symbolise it as `&DAT_00ADDR` with a `--defsym`, but only inside the data/BSS window `0x420000`-`0x570000`. Bit masks and hardware registers (`0x007f3f3f`, `0x08000400`) must stay numeric so the compiler emits `lui`+`ori` (`exit`, `chop_parts_disp_off`). `fix_draft_addresses.py` applies the range test and preserves the `(int)`/`(unsigned int)` cast. |
| `(int)(&DAT_...)` passed to an `int` parameter | preserve the cast when rewriting: `(int)(0xADDR)` becomes `(int)(&DAT_00ADDR)`, not a bare `&DAT_00ADDR`. |
| saved-register map rotates between `self` and `this` | delete the `unsigned int* self = (unsigned int*)this;` local and use `this` directly (`set`, `data_set`, `set_mastervol`). |
| two competing locals land in the opposite `s0`/`s1` | permute their declaration order; the allocator follows it (`get_left_space`, `all_area_resume`, `work_clear`). |
| `bne`/`beq` layout inverted for an `if` whose arms both survive | write the test as a `switch` with one `case`; 3.0 then lays out the taken body after the else jump (`Com_damage_female_gladiator_burn`, `Com_damage_small_gladiator_burn`, `area014_prog`, `data_set`). |
| `or`/`addu` operands or sign-extension schedule reversed | use a compound assignment (`|=`, `+=`); it changes both the evaluation order and the operand encoding (`ctrl_flag_set`, `pl_target_num_add`). |
| byte parameter compared with `!= 0` emits an extra `andi` | use the parameter directly as a boolean (`type == 0 && lock`) so the compiler tests the raw register (`throw_cursor_disp`). |
| `slti at`/`bltz` choice in a range check | write the lower bound as `x >= 0`, not `-1 < x` (`set_mastervol`). |
| `addu rd,base,index` where retail has `addu rd,index,base` | compute the index in a scoped local (`unsigned int idx = ...;`) and add the base second; the local also forces the index to be recomputed rather than CSE'd across a store (`kill`, `read_adr_jump`, `scene_kill_cnt_clear`). |
| unsigned-short store of `0xffff` materialised with `ori` | store `-1` through a `short` lvalue so retail's `addiu rt,zero,-1` is emitted (`res_man_init`). |
| branch layout chosen opposite to retail in a two-return leaf | write `if (p == 0) { return 0; } else { body; return 1; }`; the explicit else is what puts the body after the else jump (`data_set` at 0x2ef6c0). |
| redundant `b .+4` with the assignment in its delay slot | write the assignment as a ternary `x = (cond) ? A : x;`; 3.0 then emits retail's branch-plus-delay assignment (`Pl_hide_ck`). |
| `lui rt,HI` + `addiu`/`ori` for a field store where retail keeps `base` and uses a displacement | declare the parameter's real class with the field at that offset and use `p->field`; a cast to a synthetic struct can still make 3.0 materialise `&field` (`Wpc6_prog`). |
| four consecutive byte stores where retail has one word store | write the group as a single `*(unsigned int*)` store. Use `unsigned char` for a flag that retail reads with `lbu` (`frame_create`). |
| `sll`/`srl` order or a 64-bit sign-extension in magic arithmetic | give each subexpression its own local (`doubled`, `hi`) and keep the final cast close to the store; this pins the evaluation order and removes `dsll32`/`dsra32` (`Wp78_init_prog`). |
| `subu` operands reversed or a final sum left in the wrong register | keep the subtraction in Ghidra's order (`dx - sum`, not `sum - dx`) and use an in-place `term1 = term1 + term2;` followed by a new local for the final shift (`Spline`). |
| flat early-return getter with the else-if arms reversed | invert the lower branch and return the non-zero path first (`Adj_scr_man_check_cnt_get`). |
| state byte checked against one value, then a single call | write it as `switch (state) { case 0: call(); break; }`; 3.0 then emits retail's `beq state,zero` into the call with the else jump (`om9d_move`, `om3d_move`, `om53_move`, `om42_move`). |
| the same small body appears twice in retail | duplicate the body in both arms of a nested `if`/`else`; merging it into one shared else shortens the block and shifts every later branch (`Wp77_prog`). |
| flag byte read with `lb`, call, then clear | use a signed-char struct tail, an explicit `unsigned int present = (tail->flag != 0);`, and store through the struct (`recalc` at 0x24d570). |
| conjunction of two tests with a 0/1 return | write `if (a != 0 && b != 0) return 1; return 0;`; this gives retail's `beq`/`beq`/`li 1`/`b` layout (`Pr_atck_om_by_pl_check`). |
| indexed base plus intra-record field pointer | write `base = (char*)this + index * stride;` and `p = base + off;`, then use `p->field`; this puts the base in `a0` and the field pointer in `a1`, matching retail's `addiu a1,a0,0x24` and `sb ...,4(a1)` (`thread_signal`). |
| loop body loads one byte through the loop pointer, then the rest through `self + 0x500` | compute a `base = (char*)self + 0x500;` *inside* the branch after the first load; 3.0 then materialises it in the branch delay slot and keeps the counter in the loop register (`virturl_connect_check`). |
| post-call test where retail branches to the epilogue on non-zero | write `if (result != 0) return;`; the empty `if` and the `asm("nop")` forms both leave an extra pad (`Salvo_check_trg2e`). |
| nested `if` whose outer and inner arms are swapped | invert the outer test and move the `1`/`0` results with it (`pl00_check_drag`). |
| two state cases, retail tests the high case first and lays the low body first | write `if (state != A) { switch (state) { case B: bodyB; break; } goto Lend; } bodyA; Lend:`. The early guard preserves retail's `beq state,A` order, the one-case switch emits the `state==B` test, and the `goto` join makes the default path branch straight to the epilogue. This closed `Efc00`, `Efc09`, `Efc0d`, `Efc13`, `Efc16`, `om49_move`, `omaf_move`, `emf2_damage_guard` and `Wp0b_prog`. |
| two state cases whose bodies are stores, not calls | the same guard/switch/`goto` shape works with the store bodies; use `signed char` state when retail emits `lb`, `unsigned char` when it emits `lbu`. This closed `Emc_env_map_color_set`, `Emc_env_damage_point_rate_set`, `Emc_env_ctrl_attr2_set`, `Emc_env_ctrl_attr_set` and `Emc_env_manage_flag_set`. |
| two-store setter where the value is a narrowed parameter | apply the `(unsigned short)` cast at each store, not to a local; a local makes 3.0 insert an `andi` before the stores (`Emc_env_life_max_set`). |
| two state cases where the high case has no body | use the same guard/switch/`goto`, with the entire body under `case LOW`. The guard keeps the `state==HIGH` test, and the empty high path falls through to the join (`emf2_die`). |
| state increment where retail emits `addiu v0,a0,1` | write `p->state = p->state + 1`, not `p->state = 1`; the compiler must read the byte and add (`emf2_die`). |
| one state case with a call and no else | use a one-case `switch` rather than `if`; 3.0 then emits `beq state,zero,call` with the default jump, matching retail (`emfa_die`). |
| retail range ends with one or two `nop` words after the epilogue | this is alignment pad owned by the original translation unit, not the function body. Add a `static void <name>_pad()` after the function containing `asm("nop");` for each trailing word; the assembler places it immediately after the function and its nops fill the recorded range. `om3e_move` was otherwise exact and closed this way. |
| signed 16-bit angle wrapped to `0xfff`, then multiplied by a float | declare the wrapped value `short` (not `unsigned short`) and return `dir + (short)((int)((float)uVar1 * rate))`; this gives the retail `andi`/`dsll32`/`dsra32`/`slti` sequence and the `cvt.s.w`/`mul.s`/`cvt.w.s` chain (`Dir_move_rate`). |
| skipped draft with `FUN_xxxxxxxx` values passed as data/function pointers | declare the target as an `extern "C"` function and cast `(void*)FUN_x`, supply `--defsym FUN_x=0x...`; the translator's “unrewritten-call” skip is then only a drafting gap (`Npc00_init`, `controller_init`). |
| byte stores of `0xff` materialised as `li 0xff` | store through a `signed char` lvalue with `-1`; 3.0 then emits retail's `li -1` and `sb` (`controller_init`). |
| null-pointer branch with an indexed float load | compute `off`, `ptr`, then `addr = ptr + off` *before* the branch, and load through `addr + 0x10` after it. The branch then cannot be hoisted above the final `sll` and the schedule matches retail (`rad_get`). |
| 72/80-byte state getter with two zero returns | write a three-case-shaped `switch` with the low case first: `switch (state) { case 0: return 0; case 1: return expr; } return 0;`. 3.0b38 keeps retail's case-1-first tests and the two distinct zero blocks. This closed the 31 `Emc_env_*_get` accessors. |
| 64-byte state getter where case 0 and default share one zero block | write `switch (state) { case 0: break; case 1: return expr; } return 0;`; the `break` and the implicit default both fall to the common return, while the compare order stays case 1 first (`Emc_env_wep_equip_req_check`, `Emc_env_carry_check`, `Emc_env_wall_touch_check`, `Emc_env_room_gimmick_get`, `Emc_env_damage_id_get`). |
| two-case setter/call with an initialised result and an explicit default | assign the default value in both `case 0` and `default:` and return the local; this produces retail's separate low/default branches and the `b .+4` after the call block (`Emc_env_arm_enable_check`). For a store-only case use `case 0: break;` with the store under `case 1:` (`Emc_env_fracture_flag_set`, `Emc_env_wep_equip_req_set`, `Emc_env_flush_call`, `Emc_env_life_set`, `Emc_env_suspicion_level_set`). |
| accumulator set to the first flag bit | use `uVar1 = uVar1 \| 1;` rather than `uVar1 = 1;`; 3.0 then emits retail's `ori v0,v0,1` instead of `addiu v0,zero,1` (`em_mainly_attack_weapon_hold_check`). |
| build emits `lb` where retail has `lbu` | declare the byte pointer/lvalue as `unsigned char`; this flips the load and often the following register choice (`work_cnt_get`, `pl10_check_drag_shift`). |
| a two-test guard where retail branches to the body and the build branches to the else | invert to an early return: `if (cond) return;` then the body straight-line (`prepare` at 0x145f10). |
| two loaded temporaries land in the opposite registers | brute-force the declaration and assignment order; `CreatPacketLineF5` is exact with declarations `int, long, long, int` and assignments `int, long, long`. The allocator follows the first-use order of the declarations, not the load order. |
| byte table indexed by a byte from an absolute address | declare the table `extern unsigned char T[] __attribute__((section(".sdata")));`, link with `--gp 0x4b8a70` and a `--defsym T=<retail address>`; 3.0 then emits retail's `addiu rt,gp,offset` + `lbu` table access. This closed `down_time_calc` (0x249fb0) and `chain_timer_max_get` (0x3affb0), and the same gp store fixed the last four words of `area_init` (0x13c740). |
| two identical init loops reusing the same counter/pointer locals | give the second loop fresh locals and reverse the declaration pair order; `area_init` became exact with `void *pvVar2; int iVar3; int iVar2; void *pvVar1;` and separate loop bodies. |
| draft references a synthetic class type with no definition | add a forward declaration (`class CMS_HANDLE;`) and access the real struct members; this keeps retail's `4(a0)`/`2(a2)` displacements instead of materialising every address (`set_ex_parts_work`, `Cms_CloseLoadHandle`). |
| success path returns 1 while the failure path returns 0 and retail merges the exits | use a single `int r = 0;` result, set `r = 1` in the body, and one `return r;`; combined with struct member access this reproduces retail's shared zero block (`Cms_CloseLoadHandle`). |
| two-arm bit test whose bodies are simple masks/returns | write the high case as an early return (`if (bit) return high; return low;`) rather than a guard or switch; 3.0 otherwise if-converts the two arms into `movn` and drops 20 bytes (`Wep_break_able_check`). |
| mask clear where retail loads the old word before computing the mask | use a compound assignment `p->flags &= ~(1 << ctrl);`; the plain `p->flags = p->flags & ~(1 << ctrl)` evaluates the mask first and shifts the schedule (`parts_disp_change`). |
| pointer-fill loop whose last slot becomes the null terminator | write `do { *p = (unsigned int)(p + 1); p++; } while (p != end); p[-1] = 0;`; retail overwrites the final filled entry with zero using `sw zero,-4(p)` (`clear` at 0x137930). |
| guarded stores whose loaded value appears in the branch delay slot | hoist the load unconditionally inside the switch case *before* the `if`: `case 1: { unsigned int env = ...; if (flag != 0) { store type; store env; } break; }`; 3.0 then schedules `lw` into the branch delay and uses it for the later store (`Emc_env_direct_call`). |
| byte-offset table loads plus a pointer advanced by 0x60 | scale each load yourself (`*(int*)((char*)base + 4)` etc.) and advance the typed pointer with `self += 0x18;` rather than casting to `char*`; this closed `classEFC_COLOR::init` at 0x3f7410 (200 B) exactly under 3.0b38. |
| load/constant order swapped in a bit test | make the mask load volatile: `int mask = *(volatile signed char*)(self+0xc);` anchors it before the `li 1`/`sllv` chain and closed `scene_talk_disable_check` (0x1d3560). |
| fixed base plus an advancing pointer in an init loop | declare the counter locals before the pointer (`int iVar2; int iVar3; void *pvVar1;`) and compute the final index offset in a local; `classANM_SPR::init` (0x335ac0, 208 B) then matches exactly. |
| flag-guarded array decrement with a state byte | give `classEMNPC_CORE` real members (`kind` at 0x450, `flag` at 0x7c5), load `kind` unconditionally before the flag test so it lands in the branch delay, and compute `off = kind * 4` before adding `this`; this closed `live_num_remove` (0x1d2f50) and `set_num_remove` (0x1d2fd0). |
| byte state flags plus an indexed table read | give the class real byte/short members so the stores stay `0x5ed(a0)`; use `uVar1 = uVar1 \| 4` for retail's `ori`, and declare the table `extern unsigned char DAT_...[]` with `--defsym` to get `lui`+`addiu` (`quick_shot_check`, 0x1ba070). |
| EMF3 work block accessed through a base pointer | declare `EMF3_WORK` with bytes at 0x14/0x15/0x16 and bind `w = (EMF3_WORK*)((char*)pEm + 0x9a0)`; retail materialises `addiu a2,a0,0x9a0` and uses `0x14(a2)` displacements. Invert the inner test so the `0x32` path is the fallthrough, and give `s739` a real byte member at 0x739 (keep the overlapping 0x738 word raw). This closed `emf3_damage_ck` (0x3bd970) and `emf3_battle_burn` (0x3bd550). |
| indexed ring-buffer add with two parallel arrays | bind `p = self + no*0x1fc + 0x5f8`, reload the index after each aliasing store, and compute the second store through an `off2 = idx*4` local so the `addu` stays index-first. This closed `custom_add` (0x12d1c0, 80 B). |
| commutative `and` with a table word and a shifted bit | load the table word into a local first (`unsigned int ent = table[idx];`) and test `ent & bit`; an inline `bit & table[idx]` or `table[idx] & bit` makes 3.0 emit `and rd,bit,word`, while retail has `and rd,word,bit`. This closed `ctrl03_move_main` (0x2ef920, 172 B), a one-word miss. |
| binary search with a bottom-tested loop | write `do { mid = (nb + na) >> 1; if (indx >= cftab[mid]) nb = mid; else na = mid; } while (na - nb != 1);` and build with 3.0-011126: the inverted test puts retail's `nb` arm in the `bnez` target, and that build then fills the back-edge delay slot with the bound sum. The `<` form leaves the arms and the branch sense swapped. This closed `indexsintoF` (0x2a08d0, 84 B) exactly. |
| downward scan over an indexed record array | keep the table access as an indexed member expression (`m0[cnt].m0`) and return a `ret` local that starts at 1 and is set to 0 in the loop; a hoisted pointer local makes MWCC form the address above the guard instead of strength-reducing it into a loop that advances by 16. This closed `overwrite_check` (0x2f0880, 80 B), previously 19 words off. |
| two init loops where one pointer must stay at the object base | start the second loop's pointer at `this` and offset it at the call (`memset(p + 0x80, 0, 64); p += 64;`); a pointer pre-advanced by 0x80 makes MWCC fold the add into the setup and swaps `s0`/`s1`. Declaring the counter before the pointer pins the rest. This closed `classWORK_MAN::init` (0x16f670, 164 B). |
| unordered compare against a constant that feeds a branch | write the boundary as `<= N-1`, not `< N`; `frame_no_get(0) <= 20` makes 3.0b38 emit retail's `sltiu at,v0,21` + `bnez at`, while `< 21` puts the result in `v0` (same opcode and displacement, one register off). This was the last two words of `pl03_move_speed_up` (0x2ae900, 368 B). |
| `lui N; dsll32` in a 64-bit mask | the constant is `N << 48`, not `N << 32`: retail's `lui v0,0x20; dsll32 v0,v0,0` is `0x0020000000000000`, so a source mask of `0x2000000000` compiles to `li 32; dsll32` and differs in the `lui`/`li` pair (`pl03_move_speed_up`). |
| demo-state leaves with a one-case motion dispatch | the `pl03_move_*` family is a `switch (m16)` whose case 0 calls `m21c->v4(arg, size)` and falls through or breaks, with an optional 64-bit `mCondition` OR at the join. The per-function data are only the packed direction (`(m17 + 249) | 0xa00`, `(m17 + 247) | 0xa00`, `0xa00`, `0xa09`), the size (`64`, `80`), the vtable slot and the tail constants. `pl03_move_demo_lose` (0x2ae6f0, 116 B), `pl03_move_demo_win` (0x2ae770, 116 B), `pl03_move_speed_down` (0x2ae860, 156 B) and `pl03_move_wait` (0x2aea70, 128 B) all verify on 3.0b38 from that shape; the 8-byte join pad appears without an explicit `asm("nop")`. |
| `lui HI; ori LO` materialisation of a 32-bit id | write the id as `(HI << 16) \| LO`, not the folded literal: `0xa17c00` gives `lui 0xa1; ori 0x7c00`, while `(0xa17 << 16) \| 0xc00` gives retail's `lui 0xa17; ori 0xc00`. Same for the SE ids in `pl10_move_hide` (0x286750), `pl10_move_hide_crouch` (0x2856c0) and `emf5_die` (0x39f660). |
| a state-machine arm that falls through instead of breaking | retail often increments `m16` and runs the next state's body in the same call. Drop the `break` so `case 0:` falls into `case 1:`; the build then stops emitting the extra `b epilogue` (`pl10_move_run_shift` 0x284720, `Em05_die_052` 0x2f29f0, `Em07_die` 0x2e8d60). |
| an empty state case that still gets a dispatch test | write the empty arm explicitly (`case 2: break;`); omitting it removes retail's `beq m16,2,epilogue` and shifts every later offset (`emf3_die` 0x3bbd20). |
| clearing a state flag before the call that consumes it | move `pFree->flag = 0;` *before* the call; the scheduler then puts the `sb` in the `jal` delay slot as retail does, instead of swapping it with the global store (`em09_pl_ctrl` 0x3016f0, `em2b_pl_ctrl` 0x30cb50, `npc01_pl_ctrl` 0x277c10). |
| a 64-bit constant OR on a 32-bit expression | `4 << 32` is zero in `int`; use `4UL << 32` (retail `li v1,4; dsll32`) for the condition-word pins in the die family. |
| narrowing a value for a wide parameter | cast at the call (`(unsigned char)((m71e == 4) ? 21 : 20)`) so MWCC emits retail's `andi a1,v0,0xff`; passing the ternary to an `unsigned int` parameter sets `a1` directly and loses the mask (`Em05_die_052`). |
| reference address arguments must be extern symbols | `kill_set((void *)0x4e7ce0, p)` materialises as `lui v0; ori a0`; declaring `extern char DAT_004e7ce0;` with `--defsym DAT_004e7ce0=0x4e7ce0` and passing `&DAT_004e7ce0` gives retail's `lui a0; addiu a0,0x7ce0` (all six die leaves). |
| the die/pl_ctrl family shapes | the seven verified die leaves (`emf5_die` 0x39f660, `npc11_die` 0x3d21b0, `Em05_die_052` 0x2f29f0, `Em07_die` 0x2e8d60, `emf3_die` 0x3bbd20, `em23_die` 0x3d35d0, `Human_die` 0x250100) are one template: pin `4UL << 32` in `mCondition2`, a `switch (m16)` with 3-5 states, `m21c->v4(id, size)` / `m21c->v1(0)` at slots 16/12, `frame_add_set(m21c, a, b)`, `kill_set(&DAT_004e7ce0, p)`, `Set_SOR_Dead_blood(p, 0/1)` and `dead_start(p)`; only the state counts, ids, the 0x71e gate and the 0x4cd stores differ. `Human_die` additionally picks `Set_SOR_Dead_blood(1/0)` from bit 1 of the word at 0x448 and pins `16UL << 32` in state 3. The same 160-byte body with `pFree = (TYPE *)(*(unsigned int *)((char *)p + 0x584) + 0x9a0)` is `em09_pl_ctrl` / `em2b_pl_ctrl` / `npc01_pl_ctrl`, differing only in the free-block field offsets (4/3, 0/4, 8/6). |
| C++ `!` produces a bool and an extra `andi` | when retail has `slt s1,zero,v0; xori s1,s1,1`, write the complementary comparison instead of `!`: `flag = (DAT <= 0);` in one arm and `flag = (DAT > 0);` in the other. `!!`/`!` yields `bool`, so assigning it to `int` inserts a zero-extend (`andi s1,v0,0xff`) and shifts the function by 8 bytes (`em02_demo` 0x256830). |
| an id that retail ORs at the call site | keep the base id and the mask separate: `v4(id \| 0xa00, ...)` with `id = 0xe0/0xe1` reproduces `li v1,0xe0; ...; ori a1,v1,0xa00`; folding the two into `0xae0` makes MWCC materialise `a1` directly (`pl03_move_slide_attack` 0x2adcc0). |
| the emNN_demo dispatch family | `em00_demo` (0x1991c0, 540 B), `em01_demo` (0x1a91d0, 404 B), `em02_demo` (0x256830, 316 B) and `em03_demo` (0x34ab20, 348 B) share one body: `Human_damage_set_prepare(p)` then `switch (*(unsigned char *)0x55f854 & 0x7f)`. Case 2 computes `flag = (m450 == 1) ? (*(signed char *)0x55f856 <= 0) : (*(signed char *)0x55f856 > 0)`, calls `com_wep_ex_motion_set(p, 0, 0)` and dispatches motion `0xaca`/`0x10000aca`/`0x20000aca`; case 3 (or the default) issues `Human_motion_set(p, 10, 10, 80)`, and em00/em03 add the two `scene_kill_char_cnt_get` calls (id 2 vs 0) in case 3. em00/em01 also run the weapon-blow prelude gated on `m4ca`, `mpWep->m397 == 2` and bit `0x00800000` of the 64-bit equip flag. Only the motion ids, the flag polarity, the presence of the prelude and the case-3 comparison differ. |
| a 64-bit equip-flag mask | `lui 0x80` is `0x00800000`, not `0x80000000`; the latter compiles to `li v0,0x8000; dsll v0,0x10` and shifts the whole function (`em01_demo`, `em00_demo`). |
| the em30/em31 die variants | `em30_die` (0x393150, 400 B) is exactly `em23_die` without the `com_wep_ex_motion_set(p, 4, 0xb0)` call. `em31_die` (0x3a2a40, 496 B) adds `status_set(mpWep, ...)` calls on both prelude and postlude (the first uses the switch value already in `a1`), an `emr` random motion `((rng % 3) << 28) \| 0xa76` with the `0x873ca9e5` LCG at `0x4ec270`, and `m730 \|= 1` in the empty state 2, which state 1 falls into. |
| two-arm motion choice by a byte value | write it as `switch ((unsigned char)motion_no_get(0)) { case 0x7f: A; break; default: B; break; }`; the if/else form if-converts to a `bne` with the then-arm inline and loses 32 bytes (`em40_die` 0x337550). |
| the em20/em22 die variants | `em20_die` (0x34f8f0, 528 B) is a five-state leaf that sets `m7c7 = 1` at every state and pins `4UL << 32` / `16UL << 32`; state 0 picks motion `0xfff1e75`/`0xfff1e74` from `Em00_down_ud_check` when condition bit 3 is set and otherwise runs `Human_motion_set(p, 20, 10, 64)` and SE `0x100090f`, states 2→4 chain the kill/blood and set bit `0x8000` of the global `0x4ea16c`. `em22_die` (0x354570) uses `m17` as a two-phase counter, `frame_no_get(0) > 67` for the `sltiu at` form, and the value-OR `if ((m71e == 3) \| ((mCondition2 \| mCondition2_old) & 8))`. |
| a copy of a 16-byte member into another object | blocked on the `copy16_lq_sq` fold: `npc01_fall` (0x277500) and `em09_fall` (0x2ffff0), which are byte-identical in retail, need `addiu v1,s1,0x590; addiu a0,v0,0x20; lq v0,0(v1); sq v0,0(a0)` while every local build folds both displacements. Those two ranges stay open at that one block (388 B each). |
| an 8-byte local table copied from a gp global | `em22_model_ctrl` (0x354330) needs `__memcpy(jnt_tbl, DAT_004b1618, 8)` with the `DAT` declared `unsigned char[8] __attribute__((section(".sdata")))` and `--gp 0x4b8a70`. A plain qword store folds the destination to `sd v0,56(sp)`; the intrinsic materialises it in v1 (`addiu v1,sp,56`) and stores through `0(v1)` in the `jal` delay slot. `__memcpy` with a 16-byte *non-stack* destination hangs 3.0b38, so this does not unlock the copy16 family. 3.0-011126 (used by `compile_all`) has no intrinsic and crashes on it; guard the call with `#if __MWERKS__ >= 0x3001` and use the plain qword store in the `#else` arm. |
| `em22_die` near miss: the 64-bit flag set | retail materialises the two `flag = 1` assignments as `daddiu s1,zero,1` and returns through `beqz s1`; a `bool` local gives the `daddiu` but adds an `andi s1,0xff`, `long`/`unsigned long` give `li s1,1`. Three words remain (two `daddiu`, one `sb` register), so `em22_die` (0x354570, 508 B) is recorded as a near-miss. |
| `emfa_move_spear_avoid` near miss: the byte flag test | 0x403440 (456 B) is the spear avoid starter: state 0 picks motion 6/7 from 0x248830(pEm, 14, 16, 200.0f) and sets +0x4cd = 49; state 1 evaluates `pFree+8 > 650.0f`, then 0x131c80(mB2, mc, 512), and sets state 21/22/29 from the accumulated flag. Retail's flag ORs are `ori v0,s2,1; andi s2,v0,0xff` but the final test is a bare `bnez s2`; an `unsigned char` local adds `andi v0,s2,0xff` before the branch, while `unsigned int` folds the first OR to `li s2,1`, and an explicit byte cast does not restore the OR. Retail also copies pFree to v1 for the `lh a1,12(v1)` mc load (loaded before mB2). Best 452 B / 50 words; parked. |
| `emfa_move_mace_attack_jump` near miss: the inner phase flag | 0x405b20 (584 B) chains m73a state 0 into state 1, then phase m73b 0/1: phase 0 plays motion 0xa02 and increments m73b, phase 1 forces the transition (motion 0xa5a, state byte +0x738 = 7) when pFree+8 < 300.0f else calls the second spline virtual; every non-transition path runs Dir_move(mB2, mc, 80) first. The if/else-if form with the outer `break` in the transition arm (0x405c24 skips Dir_move) builds to 548 B with a different saved-register frame (extra s? and a shifted prologue); parked pending a register-pressure match. |
| `emfa_counter_ck` near miss: the caller-saved block pointer | 0x408fe0 (448 B) gates a countdown: bit 31 of `*(u64*)(m514+0x20)` seeds m1d = 10; then `m1d--`, and when `(m17 & 4) && pFree+8 < 450.0f` it clears m1d/bit 2 and switches on `emfa_wep_type_ck(pEm)` (0, 2, 3, 4/default → states 23/16/1/30). Retail keeps pFree in caller-saved **a1** across the type-check call (`sh zero,20(a1)` after the jal), because the case-3 m14 store re-derives the block; our builds promote the block pointer to s0 and add a save slot. Best 468 B / 95 words with nested failure returns; parked. |
| `classLIGHT::move` near miss: interpolation scheduling and the stack frame | 0x226400 (608 B) is three passes: (1) for each `LIGHT_ANM::pColor[i]`, pulse `frame += speed` unless DAT_004ea170 bit 0x800000 is set, clear color, then find the key pair around `frame >> 8` and linearly interpolate the 24-bit channels with `a = ((f-sf)<<8)/(ef-sf)`; (2) for each `mList.pLight[i]` and (3) `mpData->list.pLight[i]` with attr bit 2, copy `pAnm->pColor[color_no]->color`. Two positive `if (mpData != 0)` guards and no explicit `color_num == 0` return are required (the for prechecks handle zero). Our build spills `ef` to s0 and adds an 8-byte frame; retail uses only t/a/v registers. The channel multiply/shift schedule also differs (retail issues R/G/B mults early, then finishes G/R/B). Best from scratch 620 B / 155 words; parked. |
| `Set_halbert_sandsmoke` solved (historical): the call-arg move | 0x1ce5c0 (140 B) returns early when pWep is null, allocates through `classEFC_SYS_COMMON::call(DAT_004e7490, 0x40001090002UL)`, stores pWep at +0x44, rgba at +0x20 and frame at +0x90, then calls 0x1cf130(pEfc, ofs). Retail schedules the second call's `move a0,v0` in the `beqz` delay (`beqz v0,end; move a0,v0`), while MWCC hoists the move before the branch in every early-return and positive-if form tested. Size matches (140 B); 9 words remain. Parked. |
| `free_arg_get_int` near miss: the switch dispatch delay slots | 0x22d5c0 (196 B) reads two words with `*(int *)((mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth] += 4) - 4)`, which reproduces retail's slot-address/pointer roles (`a1` address, `v1` old pointer) and the shared increment; flag 0 sets `ival = id`/type 1, otherwise `read_reg(this, &ival, &fval, id)`, and the result switches 1 -> ival, 2 -> (int)fval, else 0. Only the switch probe delays differ: retail keeps `nop` after `beq v0,v1` where MWCC fills the slot with the next `li v1,1`. Parked at 5 words / 196 B. |
| `CPK_open_partial_decode` solved (historical): the switch layout and ternary | 0x29ffa0 (132 B) sets all_decompress_size = pSrc[4]-16, decompress_init = 0, reads CPK_get_type into decompress_mode, and for mode 1 zeroes the bz_stream at 0x53e050 callbacks and returns `bzDecompressInit(...) ? -1 : 0`. `case 0: break;` gives the right size, but MWCC still lowers the ternary to `sltu; negu` (retail `li -1; movz`) and schedules the 0x53e0xx lui/store pairs differently. 16 words / 132 B. |
| `ctrl26_combo_*` family near miss: the 64-bit constant and pFw role | the six combo leaves (0x3ab290..0x3ab430, 56-96 B) guard on `CTRL26_FREE` timers (720/1080), then store 4/7 into `EM31_FREE::mCombi_req` for pZed and pGed and into `CTRL26_FREE::combi_req` (+0x2a). The `guard_ret` shape reproduces the extra `b` to the epilogue (correct size), but MWCC keeps pFw in a0 instead of t0 and materialises the short constant with `li` instead of retail s `daddiu v1,zero,4`. 8 words / 56 B. |
| `Emc_env_com_turn_spd_set` near miss: the movz direction bit | 0x28e7e0 (168 B) switches on the task param byte at +0x25: state 1 copies the controller short at 0x664 to param +0x26, state 2 copies 0x666.  When the +0x28 direction byte is 2 it advances the 0x4ec270 xorshift (`((r << 1) + (r >> 31) + 1) ^ 0x873ca9e5`) and stores `(r & 1) ? 1 : 0`.  All 168 bytes reproduce except the select: 3.0b38 canonicalises `cond ? 0 : 1` to `andi` + `sltu` + `xori` (or `sltu` + `sb`), while retail uses `li v0,1; movz v0,zero,v1; sb`, after which the return 1 has to be reloaded in the `jr` delay instead of the branch delay.  Probes show 3.0b38 does use `movz` for selects with a non-boolean constant (`cond ? 0 : 2` emits `li a0,2; mov a1,zero; movz a1,a0,a2`), but the 1:0 pair is recognised and canonicalised.  The retail zero-register form is produced by 3.0.1b145+; those builds hang on a FlexLM checkout here (`LM_LICENSE_FILE`/`license.dat` absent), so the function stays open. |
| `Com_damage_guard_efc_set` 5-arg near miss: the hit mask and the reused `3<<32` | 0x1bbb10 (656 B) reads `mHit.get_hit_work_adr(index)->mB8 & 0x700000000`, switches on the 64-bit material (1..5 << 32) and per material runs `Set_hit_particle`, `Set_all_tbl_efc_pos(10/11,1024,vec)`, `guard_se_call_main(weapon->m2,0)` and a conditional `se_call(0x2490b00, pCom, vec, 0,0,0)`: case 1 `flags==1||4`, case 2 `flags==2||3`, case 3 `flags==3` with id 47, case 4 always effect 11, case 5 effect 10 on flags 1/4 else effect 11 on flags 3. The body reconstructs exactly, but MWCC loads the mask word into `a1` (retail `a2`) and the mask into `a0` (retail `a1`), and recomputes `3UL<<32` in case 5's else (`li v1,3; dsll32 v1`) instead of reusing the dispatch `a0`, giving 664 B / 37 words. Parked. |
| `set_color` near miss: the code temporary in `a0` vs `t0` | 0x3e8910 (248 B) reads `pTbl->m4` once, returns on `0x4000000`, calls `efc_col_set(0x568f50, pEfc, color/table[type], type)` with `color=0xff` or `classEFC05`'s table byte, then reloads `pTbl->m4` and byte-swaps `pEfc[0x20]`/`[0x21]` for codes `0x2000000`, 4, `0x2000005` or (`0x1000000` with `color==4`) while `0x551403` bit 5 is set. A typed `EFC_TBL_PARAM` with `int m0; int m4;` and `unsigned char color` reaches the exact 248 bytes except that MWCC loads `pTbl->m4` into `a0` and masks into `v1` (retail loads `t0` and masks into `a0`), which also swaps the `lui a0,0x57`/`move a2,t0` order in the else arm. 3.0-011126 builds 244 B with 35 words off. 9 words / 248 B, parked. |
| `em22_wep_ck` near miss: the hoisted `pEm+0x9a0` base | 0x35e1b0 (260 B) rejects unless `+0x739` is set and `+0x51c` is null, picks 500.0f/2000.0f from `+0x520`, runs `em_useful_weapon_search(pEm, dist, 17)`, and accepts a target whose `+0x4e8 & 3 == 1` and `+0x397 == 0`; it then stores the target at `pEm+0x9a0`, sets `+0x16=0x25`, clears `+0x17/+0x739/+0x4c9/+0x9cc/+0x9d5`, clamps `+0x4cd`, and decrements the `+0x9d8/+0x9d9` timers, returning 1. Retail hoists `s0 = pEm+0x9a0` into the first branch delay and uses `sw v0,0(s0)` plus a fresh `v1 = pEm+0x9a0` for the timer bytes; the natural raw-offset source hoists `pEm+0x739` instead and folds the store to `0x9a0(s1)`, giving 11 words / 260 B. Parked. |
| copy16 source block: `sight_search_entry`, `sight_search`, `init_pos_set` | 0x32f130 (60 B), 0x32f100 (48 B) and 0x23adc0 (40 B) all begin with a 16-byte `lq`/`sq` copy whose destination retail materialises as `addiu t2,a0,0x80`/`0x820` before the `sq` (rather than folding `sq t3,0x80(a0)`), and then sign-extend the short argument/fields with `dsll32`/`dsra32`. Every pure-C source tested folds the destination displacement and drops the explicit sign-extension; only the inline-asm drafts reproduce them, which the corpus forbids. Same `copy16_lq_sq` blocker as `npc01_fall`/`em09_fall`. |
| `Salvo_check5f` near miss: the materialised flag and timer result | 0x3b3490 (304 B) runs the `m2` state machine: state 0 sets timer 120 and advances; state 1 rejects a null/bit-3 target, decrements the timer, calls `Pr_atck_by_pl_check(target,1,0)` and on a `m460` bit-32 target opens work 7 and returns 1. Retail materialises the target flag into `v1` (`li v1,1` reused from the state compare, cleared only when target!=0 && bit3==0), then folds the flag and timer into a `v0 = -1/0` result tested once at the join. Best pure-C build is 272 B: the `int flag = 1; if (target && !(target->m0&8)) flag = 0;` form matches the flag constants but MWCC branches directly to `return 3` instead of through the shared -1 test, and the loop-test/return block ordering stays 32 B short. Parked. |
| `Salvo_check17` near miss: the core-result branch and post-call nops | 0x3b58a0 (312 B) advances m2 0 -> 1 -> 2, uses `salvo_check17_core(work)` at state 2, and on a positive core result with m3 > 0 opens work 7, stores 3 in `pSalvo->m720`, opens work 24 with the target at +8, sets bit 7 of `0x560730` and returns 1; otherwise it bumps m3 and returns to state 1. Best pure-C build is 288 B: retail keeps the success block inline after `beq core,1` and branches the `core != 1` case straight to the epilogue, and it leaves scheduling nops after both `FUN_003afb80` calls; MWCC inverts the core test and fills those slots. Parked. |
| `set_base_color` / `set_parts_base_color` near miss: loop rotation and the index scaling | 0x221630 (136 B) and 0x2216c0 (104 B) store `(float)(int)r/g/b` into each 0x180-byte part's +0xf0/+0xf4/+0xf8, with the part array at `p->m7c` (+0x7c) and the count at +0x68. The unsigned parameters must be converted through `(float)(int)` to get retail's plain `mtc1`/`cvt.s.w`. Retail duplicates the `(i*2+i)<<7` scaling and the `lw 0x7c` base reload for each channel, and rotates the loop (`b check; i=0; body; check`) while MWCC CSEs the offset and keeps a top test; inlining `set_parts_base_color` shrinks the gap to 128 B but changes the scaling to `(i*64-i)<<2`. 33-34 words / 128 B, parked. |
| `char_exist_check` near miss: the chunk/index register roles | 0x1739e0 (160 B) reads the chunk byte at `this+2`, uses it as both the count-array index (`((signed char*)this)[chunk]`) and the 512-byte entry-block selector (`this + (chunk<<9) + 8`), then scans 8-byte entries for a non-null pair, bit 1 at `entry[4]+2`, and an object whose `+0x450` byte equals the id, returning that object. A `long count` gives retail's `lb` + `dsll32/dsra32` and the exact 160-byte size, but MWCC assigns `chunk` to `v1`/`count` to `a3`/`i` to `a0`/entry to `a2` where retail uses `a2`/`a0`/`a2`/`a3`; declaration-order and `base+i` variants keep 30-32 words off. Parked. |
| `Weapon_Continue_Equip` near miss: the table value/destination register swap | 0x206440 (176 B) looks up `entry = DAT_00434570[id&0xff]`, returns when `entry&3 == 0`, then fills the `slot&0xf` item: the `DAT_00436170[id&0xff]` byte, a zero halfword at +0x10, and `pl + slot*4 + 0x51c` at +0x18, finishing with bit 7 of +0x29 when `slot==0 && (entry&3)==3`. Hoisting `pl` before `wid` and using a `switch (entry & 3)` with cases 1-3 reproduced retail's 3/2/1/0 dispatch and the exact 176-byte size. The last 8 words are a pure allocator swap: retail keeps the table2 value in `t0` and the destination in `a3`, MWCC the reverse. Parked. |
| `com_damage_backhold_sub00` near miss: switch padding and the early return block | 0x1c7050 (696 B) rejects targets flagged 0x200000, clears the four damage bytes, then either plays guard frame 0x10000370 (m382 >= 0) or the packed grab frame `(base\|0xa00)\|(hi<<16)` from the `m448&7` switch (base 0x76/hi 0, or base 0x73/hi 150; other states return -1), emits SE 0x100090f once, sets m30|=2/m668=5 and returns 1. Targets with `m30&0x4fe` run the grab branch: frame `(motion_no_get&0xff)\|0x300\|(frame_no_get<<16)`, the 0x4ec270 LCG offset into mB2, m244 copy, m248/2.0f, die-SE, se_call 0x0900090d, func_1b94d0(44/2,2,54), then m665 copy and m30|=4. The shared `base`/`hi` trampoline now matches (`li v1,0x76; ori v1,0xa00`), but the best build is 712 B: the `if (m20&0x200000)==0 { body } return 0;` form still emits the 0-return inline instead of retail's preloaded `move v0,zero; bnez v1,epilogue`, and the case body starts 8 bytes before retail's two-nop pad. Parked. |
| `search_SE` near miss: a pure register-permutation tie | 0x22a470 (156 B) scans 24 `VCH_MANAGER` slots for a 3-byte SE id match and returns a 24-bit mask. `(core_no & 1) * 24 + i` over `VCH_MANAGER` records at 0x2390, the mask-first byte extractions and the `ret_bit |= 1 << i` body all reproduce instruction-for-instruction; only the allocator permutes the loop/base registers (`i` in v1 vs t3, base in a2 vs a1). 34 words / 156 B. |
| `replace_malloc` near miss: the offset-accumulator schedule | 0x3b9ee0 (160 B) initialises a PARTICLE_HEADER at pMemory: pPos at +0x40, pIndex after `num * sizeof(VEC4)`, pRgba after an aligned index area and pRot after an aligned rgba area (`&pPos[num]` scaling by 16, `&pRgba[idx]` scaling by 4). The pointer values are right, but MWCC schedules the offset accumulator differently (144-152 B); retail keeps `t2 = 64; t2 += num*16; ...` and interleaves the header stores. 30+ words. |
| `EFC_PCKT_SYS::call` near miss: the a2/a3 roles | 0x1ec620 (160 B) pushes a packet on the +0x10 ring: `pBuff = (unsigned char *)(this + 1); size = mPckt_size; pckt_no = mTop_stock_no;` then relinks `mTop_stock_no`, `mBot_stock_no`, `mTop_no`, `mBot_no` and the neighbouring `Prev_no`/`Next_no` around `pBuff + size * (short)pckt_no`, returning the packet. The structure and the redundant dsll32/dsra32 short extension match; only the allocator swaps pckt_no/size between a2/a3 (retail has pckt_no in a2, size in a3). 11 words / 160 B. |
| `Rpccall_Safe_thread` is a patched stub | 0x147860 (28 B) is five zero words followed by `b 0x147860; nop`. The zeros are not reachable C code (the entry falls through nops into the self-branch), so no source form can emit them; the range is a linker/patch placeholder. |
| an aliasing member pointer cached in a local | don't cache it: write `p->mAct_atr_param->Pos0[0]` at each use. The store to another member may alias the pointer, so retail reloads it, and the structure then fits in four saved registers (80-byte frame). A local pointer costs `s4` and shifts every save slot (`pl10_move_peep` 0x2828d0). The same function needs `int atr_deg` read once at entry, the three-call `Dir_diff_get` (test + each arm, with `negu` in the `b` delay slot) and the constant `0x0810000000000080UL` (`lui a0,0x810; dsll32`), not `0x0000081000000080UL` (`li a0,0x810`). |
| a class-member va: the c_vram frame allocator | `frame_init` (0x12ffa0, 188 B) is `classVRAM::frame_init(unsigned char)`. The record scan is `while (p->Be_flg && p->Id != Frame) p++;` over ten 0x70-byte `FRAME_INFO` records; `pTex_trans_top` must be stored 0 *before* the (dead) non-zero test because MWCC does not forward the store. The CLUT clear must be raw pointer arithmetic from `this` (`*(short *)((char *)this + (p->Cf_no << 3) + 0x462) = 0;`); the array-index form emits the commuted `addu v1,v1,a0`. |
| the c_vram frame release mirror | `frame_free` (0x12feb0, 236 B) reuses the same scan and trans-list tail as `frame_init` and adds the TEX_INFO chain release: `pTi_head = p->Tex_info_head.pNext; p->Tex_info_head.pNext = 0;` then per head `Pix_num = pTi_head->Pix_num; pTex_info = pTi_head->pTex_info; pTi_head->Attribute = 0; do { pTex_info->m10 = 0; pTex_info++; } while (--Pix_num > 0);`. The `pNext = 0` store must be written *before* the `if (pTi_head != 0)` test so the scheduler puts it in the `beqz` delay slot; the inner loop must use `> 0` to get retail's `bgtz` (`!= 0` gives `bne`); and all tex-chain locals must be declared before `FRAME_INFO *p` so p stays in a2 and the head in a3. |
| a grid address bounds check | `grid_adr_calc` (0x289fe0, 128 B) is `int x0 = pLayer_info->x; int x = wpos[0]; if (x < x0 \|\| x >= x0 + pLayer_info->w) return 0;` and the same for z, then `int dz = z - z0; int row = dz * pLayer_info->w; return pLayer_info->base + row + (x - x0);`. Loading the layer coordinate into a local before the position load gives retail's `lh a3,0(a1); lw t0,0(a2)` order; comparing through `pLayer_info->x` swaps them. Inverting the test to `pLayer_info->x > x` makes MWCC use `slt at` instead of `slt v0`. The `dz`/`row` temporaries fix the multiply and final add operand order. |
| an om09 frame tick | `om09_move` (0x2764f0, 120 B) copies gp short 0x4c8b62 into `mB2`, then when `m18 != 0` does `if (pFree->mC-- != 0) return;` and on the zero tick calls `pFree->tex_pos_set(pFree->mE << 10, 0, -1)`, sets `mE = (mE + 1) & 3` and `mC = 4`. The `classTEX_FIX *pFree = &pOm->m780;` local must be declared *before* the `m18` test: MWCC then forms it in the `beqz` delay (`addiu s0,a0,0x780`) and uses 0xc/0xe(s0); declaring it after the test folds the first accesses to a0+0x78c/a0+0x78e and is 18 words off. The post-decrement gives retail's old-value branch with the `mC-1` store in the branch delay. |
| a single-case switch over a state byte | write `switch (p->mRno2) { case 0: ... break; }`; an if emits the inverted `bnez` and loses the eight-byte `beqz case0; b end` dispatch (`om40_move` 0x30e560, 160 B). Inside, `unsigned int id = p->mFree0 & 0xff;` is required: the plain byte load gives an arithmetic `sra` and drops the `andi 0xff`, changing the size. |
| a packet-heap bump allocator | `packet_malloc` (0x1e8f00, 72 B) is `pMalloc = (mMalloc + 15) & ~15; Size = pMalloc + ((Size + 15) & ~15); if (mMallocEnd < Size) return 0; mMalloc = Size; return pMalloc;` — note `Size` is reused for the rounded end. |
| the third-party bzip2 unit | `decompress.c` and the CPK bzip2 wrappers are compiled with **3.0-011126**, not the retail 3.0b38. `makeMaps_d` (0x2a1370) and `bzDecompressEnd` (0x2a12b0) match only with that toolchain; 3.0b38 strength-reduces `inUse[]` into the loop register (ten words off) and mis-schedules the struct loads. In this game's `bz_stream`, `state` is at 0x18, `bzalloc` at 0x1c, `bzfree` at 0x20 and `opaque` at 0x24; the decoder stream global is at 0x53e050 (`lui 0x54; addiu -8112`). |
| a two-case state switch without a body | `CPK_close_partial_decode` (0x2a0130, 64 B) needs `switch (g_cpkDecodeState) { case 0: break; case 1: bzDecompressEnd(&g_bzStream); break; }`; the `if (state == 1)` form loses the `beqz 0` arm, and the case order must be 0 then 1. |
| a magic-byte type probe | `CPK_get_type` (0x29ff40, 88 B) needs three separate `if (pHeader[i] != 'C'/'P'/'K') return 0xffffffff;` statements; the short-circuit `||` form lays the branches out differently. The value is `pHeader[3] - '0'`. |
| `bzDecompressInit` solved (historical): delay-slot split | 0x2a0170 (260 B) reconstructs to five words: retail schedules the small check's error path as `nop; b 0x2a025c; li v0,-2` and the verbosity check's as `b 0x2a0260; ld ra`, while every local build (3.0-011126, -O1..-O4) swaps the two. The body otherwise matches, including `s = bzalloc(opaque, 0xfda0, 1)`, `s->state = 10`, and the `ll4/ll16/tt/currBlockNo/verbosity` tail. |
| `Vu0_make_matrix_XY` near miss: the `sqc2 vf0` identity row | 0x133330 (176 B) reconstructs with `sx/sy/cx/cy` in `f6/f5/f4/f3`, the three-products-per-row body and `0x4232f0` sine table, but its fourth row is one `sqc2 vf0,48(a0)`. Scalar `m[3][0..3]` stores always materialise `1.0f` in a GPR and emit four words (`lui 0x3f80; sw x3`), making the function 192 bytes and shifting the tail. Neither `__attribute__((aligned(16)))` nor the array/typedef spellings trigger the vector store; the angle sign-extension registers also differ (`a3/a2` vs `t0/a3`). Left open at 176 B. |
| `CPK_open_partial_decode` solved (historical): the trailing return block | 0x29ffa0 (132 B) reconstructs to seven words. With `g_cpkRemain = pSrc[1] - 16; g_cpkState2 = 0; ret = CPK_get_type(pSrc); g_cpkType = ret;` and a switch that clears the three bzalloc/bzfree/opaque fields and returns the `bzDecompressInit(...) ? -1 : 0` movz, the compiler merges the trailing `return 0` block into the case-0 branch delay. Retail keeps a separate `move v0,zero` block at 0x2a0014, so the default path `b`s over it into the epilogue, and case 1 branches over it too. `case 0: return 0`, `default: return 0`, and trailing-return variants do not reproduce the unmerged block. |
| the free-work bump allocator | `free_work_malloc` (0x1e8e90, 84 B) computes `pMalloc = (mFreeWork + 15) & ~15` *before* rounding `Size = (Size + 3) & ~3`; that ordering keeps the rounded size in v0 and pMalloc's temp in v1 (`addu v1,s0,v0`). The member is then reloaded for the `overwrite_check(&g_free_man, mFreeWork)` argument because the store may alias it. |
| a free-list pop with a broken null guard | `tex_trans_wk_get` (0x12f040, 96 B) is `if (nTex == 0) return 0;` then `int i;` *before* the two pointers, `pTtrwk = mpTex_trans_wk_top; pTtrwk_top = pTtrwk;`, and `for (i = 1; i < nTex; i++) { if (pTtrwk != 0) break; pTtrwk = pTtrwk->pNext; }`. The `!= 0` guard is retail's `bnez`, and the function returns `pTtrwk_top` (the old top) while unlinking the walker, guarded by `if (pTtrwk != 0)`. Declaring `i` first is what puts the walker in a2 and i in a3. |
| a resource id table scan | `world_data_load` (0x13b970, 132 B) must write the masked id back into the parameter (`area_no = (area_no >> 4) & 0xff;`) and compare `(unsigned short)area_no`. That keeps the id in a1 for the whole loop, so the found value lands in t0 and needs `move a1,t0` before `resource_set(val, 2, 0)`; a separate `unsigned short` local moves the id to a2 and drops the move (eight bytes shorter). The table at 0x4275d0 is `{int id; int value;}` terminated by a negative id. |
| `Emc_env_carry_wep_target_lost_check` solved (historical): the shared lost block | 0x28f4d0 (192 B) decodes as a switch on `mCtrl_env_type` with `lost = 0`, failure paths for a null `mpCarry_target`, `mBe_flag == 0`, `(mBe_flag & 8) != 0`, then `jsts = mParent_jnt_status` where `jsts != 0 && (jsts != 3 \|\| mpParent != pEm)`. The best local shape (`if (mBe_flag != 0 && (mBe_flag & 8) == 0) { ... } else lost = 1;` with a nested success test) reaches 28 words: MWCC materialises two `li a1,1` sites where retail shares one, and drops the redundant `andi v0,v0,0xff` before `andi 8`. `||` chains, switches on `jsts`, and single-assignment `lost = ...` forms all land at 37-41 words. |
| an indirect task dispatch through a function table | `Human_task` (0x2560f0, 112 B) needs `TASK_FUNC table[task_id](pEm, pCtrl)` and a second `MOT_FUNC` typedef whose second parameter is **unsigned char** — that is what emits the `andi a1,v0,0xff` after `motion_no_get`. The table's `lui 0x46 / addiu -28688` is **0x458ff0**, not 0x468ff0; the naive high/low split gives the wrong address. |
| two pointers to the same tail member | `om1a_die` (0x311c60, 192 B) needs two separately named `OM_TAIL *` locals (`t1` for the f12 block, `t2` for the flag8 block). With one shared local MWCC reuses s1 for both (four words off: the s0/s1 split and a nop); with direct `pOm->tail` accesses it folds the tail address into the displacements and the whole schedule changes. The four `remove_add_model` calls take `pOf + 0/0xc/0x18/0x24` through the classADJ_SCR_MAN at 0x4c8a60; `hit_delete` uses classACT_ATR at 0x4e8080. |
| the FPU dot-product helpers are assembly | `Fpu_distance` (0x132b00, 60 B), `Fpu_vector_length` (0x132b40, 36 B) and `Fpu_normalize` (0x132b70, 56 B) use `mula.s`/`madda.s`/`madd.s` chains that MWCC 3.0b38 never emits from C: every natural spelling produces `mul.s; mul.s; adda.s; madd.s` (measured across `-O1..-O4`, `-opt full/time/space/speed/level=2/4`, and register/operand permutations). MWCC 3.0.1b119 does emit the retail chain from `sqrtf(x*x + y*y + z*z)`, but allocates f1/f2/f0 for the terms and reuses f0 for the `madd.s`/`sqrt.s` result, while retail keeps f1/f2/f3 for the terms and writes the result to f4 (sqrt f0); it also pads the symbol with two nops after `sqrt.s`. The DWARF line tables advance one line per instruction (1040-1046 for the 7-instruction length body), i.e. the original source is assembly-level. Transcribed into `decomp/src/asm/132b00.s`, `132b40.s`, `132b70.s`. |
| bulk transcription of C-impossible families | `asm_bulk.py` selects the `family-report.json` blocked rows (or an explicit `--address-file`), emits the corpus `.word` source, assembles/links/compares every range, and only with `--add` appends the manifest. The 870-range blocked union (806 `copy16_lq_sq` / 901,132 B, 125 `cop2` / 188,660 B, 25 `gp_dispatcher` / 88,828 B) was verified 870/870 and added; a further 99 `fpu_accum` ranges / 101,472 B whose retail code is entirely `mula`/`madda`/`madd` chains were verified 99/99 and added; 9 break/sync-ei/sqc2 leftovers / 6,232 B were verified 9/9 and added. The assembly corpus is now 1,015 ranges / 1,131,580 bytes, taking x to 3,003 / 5,456 (55.0403%) and 1,309,120 bytes (43.9612%). Pilot mode (`--limit N`, default) stages under `build/asm-pilot` and never edits the manifest. This is transcription, not C: C coverage is 1,992 / 177,916. |
| `em2e_area_search_ck` blocked on static-callee IPA | 0x379180 (116 B) keeps `pFree` in t0 across the `em2e_set_action` call. MWCC does this only when the callee is `static` and its body is visible (verified with a local experiment: a static callee leaves the pointer in v1 with no saved register, a non-static one spills to s0). The single-function build declares the callee extern, so it must spill. Reproducing this needs a multi-symbol linker layout the current single-function pipeline does not support. |
| `Salvo_check_trgb4` solved (historical): the post-call reload | 0x3b1e30 (180 B) is five words off: retail emits `jal; move a2,zero; nop; lbu m4; andi; or; sb`, while every local form hoists the `lbu` into the `jal` delay slot (MWCC proves `pSalvo` cannot alias the call's arguments). The `bit >> 5` must be unsigned (`srl`, not `sra`). Mask locals, byte masks and `U` suffixes do not stop the hoist. |
| the screen task-entry family | Seven 76-byte leaves share one template: zero the first four bytes of the task object through its exported address, then `while (1) { obj.main_loop(); classTASK_sleep(&DAT_004bd720, 1); }`. `Demo01_task_main` 0x21a7b0 (0x503b10), `Mission_demo_task_main` 0x2ed3c0 (0x550120), `Briefing_task_main` 0x336a90 (0x558550), `Subtitle_task_main` 0x3641e0 (0x55f810), `Battle_select_task_main` 0x3f7220 (0x568d70), `Credit_task_main` 0x3f87c0 (0x569090), `Omake_task_main` 0x3fc430 (0x569330). Only the base and the per-class `main_loop__<mangled-class>Fv` differ. Beware the bases whose low half has bit 15 set: `lui 0x56 / addiu 0x8550` resolves to 0x558550, not 0x568550. |
| a guarded work-array accessor | `get_hit_work_adr` (`classHIT` 0x173230, 80 B and `classLOCKON` 0x173660, 72 B) is `if (no >= mNum) return 0; if (mNum == 0 \|\| mBase == 0) return 0; return mBase + no * stride;`. The short-circuit `\|\|` is required: two separate `if (x == 0) return 0;` statements make MWCC invert the mNum test and split the shared return block (9+ words off). classHIT uses an int count and stride 192; classLOCKON a signed byte count (`lb`, signed compare) and stride 64. |
| the 16-byte `lq`/`sq` store-address fold | `aux_trans_set` (0x1ba130, 24 B), `Call_L1` (0x201fb0, 32 B), `init_pos_set` (0x23adc0, 40 B), `sight_search` (0x32f100, 48 B), `update_lv` (0x21ed30, 56 B) and `update_lc` (0x21ed70, 56 B) all open with `*(V16 *)((char *)this + K) = *(V16 *)m;`, and retail materialises the destination with `addiu rt,base,K` before `sq rt,0(dst)`. Every local form (`__int128`, 16-byte struct, pointer local, integer address, index, two-step, volatile, inline helper) folds the displacement into `sq rt,K(base)`; measured across `-O1..-O4`, `-opt full/space/speed/time`, and all six usable compiler builds. Same `copy16_lq_sq` blocker as `npc01_fall`, now with a store-side-only variant. `prepare` (0x1732c0, 120 B) is the loop version (copies +0x20→+0x40 and +0x30→+0x50, then doubles byte 3) and blocks the same way. The 806 blocked family members are now bulk-transcribed in the assembly corpus; this row remains the C-level compiler limitation. |
| the c_hit work-record helpers | `lockon_work_set` (0x1736f0, 104 B) reuses the `id >= mNum` guard plus the `mNum == 0 \|\| mBase == 0` short-circuit and fills the 64-byte record (byte 0 = 1, 2/0x34 = attr, 3 = prio, +8/+0xc = matrix/pos pointers, +0x30 = rad). `get_all_damage_attr` (0x1731c0, 104 B) ORs the 64-bit word at +0x78 of every live 192-byte record: `attr` must be declared *after* the guard returns (else MWCC sinks `move v0,zero` into the first branch delay), and the counter is `unsigned long` compared to `(unsigned long)mNum` (which yields the `dsll32/dsra32` and 64-bit `sltu`/`daddiu`). `all_param_clear` (0x1730b0, 128 B) is a plain `for` loop applying the param_clear field set to every record. |
| an inlined member lookup | `param_clear` (0x173130, 144 B) is `p = get_hit_work_adr(id); if (p) { clears }` with `get_hit_work_adr` declared **inline** in the class. The inline fold turns each `return 0` into `p = 0; goto join` and drops the successful path into the join, which is retail's exact branch funnel (`bnez (id<mNum) body; v1=0; b join`); writing the guards out in param_clear makes MWCC invert the first test and lose the shared join (24-35 words off). |
| a single-case switch with a non-zero case | `em09_cloth_change` (0x2fff30, 72 B) is `switch (flag) { case 0: parts_disp_change(pEm+0x50, 1, 8); pEm[0x4d2] = 0; break; }`. The switch emits retail's `beqz flag, body; b end; body:` dispatch; the equivalent `if (flag == 0)` inverts to `bnez flag, end` and loses 16 bytes. |
| a message-pointer probe | `mess_check` (0x1d7c80, 72 B) must use `unsigned char *pAp`: a `char *` makes the `*pAp != 9` test a signed `lb` instead of retail's `lbu`. |
| a gp-relative classMDR_MAN | `init` for classMOTION_QUATERNION (0x23dfd0, 72 B) reads the motion info from the gp-relative object at 0x4b1bf8. Declare `extern unsigned char DAT_004b1bf8 __attribute__((section(".sdata")))`, build with `--gp 0x4b8a70`, and take its address so MWCC emits the `addiu a0,gp,-28280`. |
| `area_init` solved (historical): the movz registers | 0x176ae0 (72 B) ends with `m40c = (r & 0x20000) ? 0 : 2;`; retail runs `a1 = 0; a0 = r & 0x20000; movz a1,v1,a0; sw a1`, while every local form swaps the destination/source roles (`a0`/`a1`) while keeping the identical instruction sequence. Four words remain; `if`/`else`, local masks, unsigned `r`, `!` and inverted ternaries do not flip the allocator. |
| more `copy16_lq_sq` variants | `old_set` (0x171ad0, 72 B), `Set_single_package_effect_pos` (0x176bc0, 72 B) and `Emc_env_pos_get` (0x2936f0, 80 B) also need materialised `addiu` source/destination addresses around their `lq`/`sq` copies; MWCC folds them (8-16 bytes shorter). |
| jump-table dispatch on a byte | `Human_move_rot_spd_get` (0x2542d0, 80 B) switches on `*(unsigned char *)(pCtrl->mB54 + 0x14)` over 11 cases with a table at 0x49fd10. The single-function link cannot place the table at that address, so the `lui/addiu` base differs — same jump-table blocker as ctrl17/ctrl18. |
| a bound test that wants `slti at` | `door_check` (0x1d7b30, 96 B) accepts the message pointer only when `pAp[1] > 7`. Writing `>= 8` makes MWCC emit `slti v1,v1,8` and reuse the value register; `pAp[1] > 7` gives retail's `slti at,v1,8` + `bnez at`. The rest of the function follows the mess_check pointer pattern (m4/m10 with the u16 flag at +4, first byte == 3). |
| `act_atr_check` epilogue funnel (solved) | both overloads verify with a single result variable and `goto done`. 0x1d7d60 (112 B) starts `r` from the button-selected `m10`/`m4`, sends the null case straight to `done`, zeros `r` in the id/type-failure block, and zeros it in place on the final attribute test; 0x1d7cd0 (136 B) starts `r` from `hit_check(pos, dir_y, flag)`, and its flag-bit-1 shortcut jumps to `done` with `r` intact. Early `return 0`s tail-merge the zero blocks (14-20 words off); a compound `if` that zeroes `r` on the null test is one word off because it routes the null case through the failure block. |
| a boolean local prints `sltu` | `Em04_pushed_check` (0x2f31d0, 80 B) starts with `lb` of a signed flag and retail normalises it with `sltu v0,zero,v0` before `bnez`. A plain `flag != 0` folds straight into `bnez` on the loaded byte; materialising the test into a local (`unsigned int present = (flag != 0);`) is what emits the `sltu`. Same idiom as `recalc` (0x14ce60), which is where the shape was recovered from. |
| `lui`+`addiu` table bases need extern symbols | `continue_condition_calc` (0x28bf70, 88 B) selects between two 16-byte-stride tables by argument: zero goes to 0x526f40, non-zero to 0x459b20. Integer-constant pointers compile to `lui`+`ori`; declaring `extern unsigned long DAT_00526f40[];` / `DAT_00459b20[]` and passing `--defsym` gives retail's `lui`+`addiu`. Writing the zero case first (`if (type == 0) ... else ...`) also reproduces retail's `bnez a2` + fall-through layout. |
| classFREE_MAN 16-byte-entry lookup | `set_free_status` (0x2f0730, 96 B), `get_free_status` (0x2f0790), `get_free_size` (0x2f07e0) and `get_free_adrs` (0x2f0830) all need the result in a local initialised to the miss value, assigned in the match arm and returned after the loop (`ret = m0[i].m8; break; return ret;`). A direct `return m0[i].m8;` inside the loop makes MWCC emit an extra branch and a second exit block (18+ words off). `set_free_status` must additionally read the status into `ret` first and then test it (`ret = m0[i].mc; if (ret == 0) { m0[i].mc = 1; ret = 1; }`); testing `m0[i].mc` in place costs 12 words. Layout: `FREE_ENTRY m0[32]` (stride 16, id at +4, size at +8, signed-char status at +0xc), `unsigned char m200` at +0x200, `int i` counter. |
| the WORLD_MAP int-to-float conversion | `local_map_grid_to_pos` (0x28a450, 160 B) and `route_point_pos_calc` (0x289970, 212 B) are straight-line grid-to-world conversions. Retail loads the integer grid coordinates with `lw`+`mtc1`+`cvt.s.w` and rematerialises `0.5f` for every axis. Every full-opt MWCC build fuses the load into `lwc1`+`cvt.s.w` and keeps one `0.5f` (112 B for the helper); `-opt level=1` restores per-axis `0.5f` and GPR conversions but either keeps `lwc1` for pointer loads or (3.0.1b119) fuses into `adda.s`/`madd.s`. Level-1 `route_point_pos_calc` also scalarises the address-taken `int gpos[3]` array (180 B); forcing it into memory reproduces stack `lw` loads but `lwc1` fuses them. No compiler build (`2.4`, `3.0`, `3.0.1b119`, `3.0.1-020123`, `3.0.3`, `matching-cc`, `3.0b38`) or level combination reproduces the retail selection. |
| tag builders fold `pSig += 2` | `Make_Bitbltbuf_Tag` (0x1e8650, 248 B) builds 32-byte GIF/DMA packets at a running `QWORD *pSig`. Retail keeps `addiu a0,a0,32` between blocks; MWCC folds every advance into displacements from the initial pointer (the recovered source builds to 236 B, 51 words off). Measured with plain pointers, a 32-byte block struct with `pSig++`, `pSig_st` updated directly, and `register`; all builds/levels fold. `Make_Clrstencil_Tag` (0x1e84c0, 400 B) shows the same retail `addiu a0,a0,32` pattern, so it is presumed blocked identically (not yet built). Any increment should be revisited only if a genuine aliasing escape is found. |
| `Adj_scr_floor_height_check` sq displacement | 0x1539e0 (68 B) copies 16 bytes from `pos0` to a stack `float pos1[4]` and overwrites `pos1[1]` with `pManager->mVertex_min[1] - 1.0f` before calling `Adj_scr_floor_height_check_main(pManager, pos0, pos1, pIs_pos, pIs_normal)`. `__int128` gives retail's `lq`/`sq`, but MWCC folds the destination to `sq v1,16(sp)` where retail materialises `addiu v1,sp,16` first (64 vs 68 B; same copy16_lq_sq store-side fold). `__memcpy` scalarises to four `lwc1`/`swc1`; references and inline helpers fold identically. |
| `entry__14classSCR_BLOOD` all-register tie | 0x3854a0 (224 B) packs a `classEFFECT` and its `EFC_PAT` into the local `SCR_BLOOD_ENTRY` and tail-calls `entry(&mEntry, type)`. The instruction sequence is identical (including `lw`/`sw` of the packed RGBA and the `move a1,a0` tail slot), but 41 of 56 words differ only in the v0/v1/a3/t0 colouring. `pPat = (EFC_PAT *)&pEfc->mpEfd[pEfc->mpEfd[1]]; pPat += *(unsigned short *)pEfc->mpSeq;` in four pointer spellings, plus the recovered statement order from the line table, all produce the same 41-word tie. |
| `calc_mass_matrix` is the mula/madd family | 0x32ddb0 (260 B) builds a 4x4 inverse-inertia matrix and uses `mula.s`/`madd.s` chains; same assembly-level family as `Fpu_distance`/`Fpu_vector_length`/`Fpu_normalize`. Leave for the assembly corpus rather than C. |
| `get_water` solved (historical): delay-slot add | 0x307c30 (80 B) checks `p` then either `m8` or `*(int *)((char *)p - 12)`, returning 0 or `value + 16`. Retail emits the success arm as `b epilogue; addiu v0,v0,16` and 16-byte-aligns the arm (a `nop` after each failure `b`/`move`), while MWCC emits `addiu v0,v0,16` *before* the `b` and merges the second arm into the epilogue (72 B). Duplicated arms, negated tests, ternaries, shared locals and `else` forms all land at 72 B with 11-13 words diff. |
| the two-list info lookup | `info_search_by_prog_id` (0x26b190, 96 B) and `info_search_by_file_id` (0x26b1f0, 96 B) are `for (i = 0; i < 2; i++) { p = m0[i]; while (p != 0) { if (p->field == id) return p; p = p->m0; } } return 0;`. The node is `{next, file_id, program_id}` (12 bytes); prog_id tests +8, file_id tests +4. The existing drafts in `src/c_em_ctrlcode_man/` already verified, so only registration was needed. |
| a float clamp with a stored result | `cheer_meter_mul` (0x1fc640, 96 B) ORs the flag byte into +0xc53, then `mC98 = (int)((float)mC98 * mul)` and clamps `if (mC98 < 0) mC98 = 0; else if (mC9c < mC98) mC98 = mC9c;`. The bound must be written `mC9c < mC98` for retail's `slt at,v0,v1`; `mC98 > mC9c` flips the operand registers. Returning the member (not a local) puts the final `lw` in the `jr` delay slot. |
| an endless DVD pump | `Dvd_task_main` (0x281e60, 88 B) is `while (1) { if (state >= 0) { DvdMain0(); if (helper(state) >= 0) { DvdMain(); helper2(state); } } tick(); }`. The 0x10ec00/0x10ed00/0x10ed30 helpers have no linkage names; declare them under `FUN_` names and bind with `--defsym`. Both `bltz` exits fall straight to the shared final tick. |
| the Palselect task entry | `Palselect_task_main` (0x32c080, 96 B) clears four separate `unsigned char` globals at 0x558460..3 (one `lui at`/`sb` pair each), then loops `flag |= 0x1000; main_loop(&obj); classTASK_sleep(&DAT_004bd720, 1);`. Base traps: 0x558460 = `lui 0x56` + `-31648`, and the flag word is **0x4ea168** (`lui 0x4f` + `-24216`), not 0x4fa168. |
| a two-step vibration base | `vib_set_large` (0x12d070, 92 B) computes `n = *(int *)((char *)this + 0xf24 + i * 60)` then `p = (char *)this + 0x538 + n * 508`, and only adds 70 inside the call argument. Writing `+ 0x57e` up front makes MWCC fold the displacement and loses retail's `addiu a1,a1,1336` / delay-slot `addiu a1,a1,70` pair. Declaring the `unsigned short` parameter and forwarding it to the callee reuses the incoming stack slot, which is why retail never copies it. |
| the small vibration call | `vib_set_small` (0x12d000, 100 B) is the same resolution with `p + 6`, then `vib_list_set(this, list, 1, 1, a2)`. The two `Uc` arguments are both 1, so MWCC emits `li a2,1` and copies `move a3,a2`. The incoming `unsigned short` is the fifth argument (the EE ABI's `t0` register, not the stack), so MWCC saves it with `move t0,a2` before overwriting a2. |
| a three-way stream status | `Dvd_load_sub_end_check` (0x281bc0, 100 B) maps null handle -> 1, negative status byte -> -1, status 3 -> 0, and only the 0 case closes the handle, clears the short at +0xa and returns 1. The status must feed one `ret` local initialised to 0 (`int ret = 0; ... if (v == 0) { ...; ret = 1; } return ret;`); returning 0 from each status arm makes MWCC duplicate the exit block. |
| an in-place bank scan | `lockon_remove` (0x176770, 104 B) picks `bank = mBank ^ 1` (signed byte at +2), scans the 8-byte slot array at `this + (bank << 9) + 8`, clears matches and returns the count. The loop bound must be the member expression `mCounts[bank]` directly; routing it through a `signed char *pCount` local flips the pointer add to `addu a2,a2,a0` (one word off). The count is reloaded each iteration because the slot clear may alias it. |
| two parallel 8-byte tables | `mess_se_call` (0x350fb0, 116 B) is `int ret = 0; if (id < 6 && DAT_004a1960[id].m0 == 1) { se_call(DAT_004a1f24[id].m0, 0xffff, 0, 0, 0, 0); ret = 1; } return ret;`. Both tables are 8-byte-stride arrays bound with `--defsym`; the `&&` chain plus the initial `ret = 0` gives retail's `move v0,zero` in the first branch delay slot and the single epilogue. `se_call__FUiUiPfUiScUc` takes six arguments, the last two in t0/t1. |
| `set_parts_base_color` near miss: three address computations | 0x2216c0 (104 B) stores three floats at `m7c + a1*384 + 240/244/248` (record `MD_PARTS_WORK`, stride 0x180). Retail recomputes `3*a1<<7` and reloads `m7c` for *each* store, clobbering a1 as the address register; every local shape (member array, float-index, explicit byte arithmetic, pointer/formula variants) makes MWCC compute the index once and reuse it, giving an 80-byte candidate with 25-26 differing words. |
| `salvo_stack_check` near miss: the 32-bit truncation | 0x3b0c10 (16 B) is `lh` of the signed short at +0xc5c, then retail inserts `addu v0,zero,v0` to zero-extend the low 32 bits before `sltu` returns `v != 0`. Every `unsigned int` local / cast / `unsigned long` return form folds the truncation away and emits the 12-byte `lh; jr; sltu`, three words short. The same fold occurs under 2.4-001213, 3.0-011126, 3.0.1b119 and 3.0.1-020123; declaring a 64-bit intermediate (`unsigned long v = mC5c; return (unsigned int)v != 0;`) emits `dsll32`/`dsrl32` pairs instead of the `addu`, so the retail truncation is a peephole difference, not a source lever. |
| stacked switch labels run backwards | `em09_model_ctrl` (0x2fff80, 108 B) is a two-case switch (9 and 12) sharing one body. `case 9: case 12:` makes MWCC emit the tests in descending order (12 then 9); listing `case 12: case 9:` gives retail's ascending `beq 9` / `beq 12` dispatch. A plain `\|\|` chain instead compiles to `beq 9` plus an inverted `bne 12` and loses one branch (100 B). |
| switch dispatch uses reverse source order | `calc_efc_set_connect_dir` (0x1776d0, 112 B) is guarded by `((x >> 2) & 3) == 3`, then switches on `x & 3`. Retail probes case 3 before case 1 but lays the bodies out case 1 first; MWCC dispatches in reverse source order, so `case 1:` must be written before `case 3:`. The guard must be the positive `== 3` form with the switch inside and one trailing `return 0`, so the false path and the switch default share retail's single zero block. Case 1 returns `q[0x58] \| (q[0x59] << 16)` (low half on the left gives retail's `lh v1,176` / `lh v0,178` order). |
| symbol addresses beat integer casts | When a constant is a data/function address, write an `extern` symbol and bind it with `--defsym`: MWCC then emits `lui`+`addiu` in the target register. `(void *)0x...` makes it materialise a scratch `lui`+`ori` pair. This is the difference between the matched `Set_lens_flare` (0x1a7050, 108 B) and `_CpEEComReceiveThread` (0x148070, 100 B) and every cast-based draft. `_CpEEComReceiveThread` also reads the emulated SPU2 base at 0x4b1bc8 through gp (`lw a1,-28328(gp)`), so that global is declared in `.sdata` and built with `--gp 0x4b8a70`; its seven-argument callback passes the middle data pointer in t2. |
| the voice twin of mess_se_call | `mess_voice_call` (0x3510a0, 116 B) uses the same enable table at 0x4a1960 but accepts ids below 184 and reads the playback id from the entry's +4 field (retail's `0x4a1964 + id*8` base). Same `ret = 0` + `&&` shape as `mess_se_call`. |
| `Get_facial_info` solved (historical): the found funnel | 0x13abd0 (112 B) scans `n` 12-byte records at `this+0x184`: key at +1, sub-key at +2, and +3 must be 0 or the third argument. Retail tests `id == 0` with `beqz` straight to the `jr` and `id == c` with `beq`, after an `andi 0xff`, and sets the returned null both at entry and in the loop tail. Early returns, `ret`/`break`, `ret` reset at loop end, `\|\|`, `else if` and a shared `goto` label all produce an extra branch funnel or invert the found tests (21-26 words off); the closest shape has the tail `move v0,zero` right but still needs a `b` before the epilogue. |
| a mask-to-pointer switch | `target_work_adr_get` (0x234980, 168 B) maps masks to work pointers: 1->+0x69c, 2->+0x6a4, 64->+0x6a8, 4->+0x6ac, 8->+0x6b0, 128->+0x6e0, 256->+0x6a0, 512->+0x6e4, default 0. Listing the cases in exactly that order makes MWCC dispatch in reverse (512 down to 1, as retail) and lay the bodies out in source order. |
| a state-byte kill request | `kill_req` (0x248e50, 136 B) rejects when either death flag (+0x74f/+0x7c6) is set, then switches on the signed byte at +0x4c8: state 0 sets both flags, state 1 sets one flag and the -1 short at +0x382, state 2 returns 0; all other states (and 0/1) return 1. Listing cases 0, 1, 2 yields retail's 2, 1, 0 dispatch and the merged `return 1` tail. |
| array subscripts force `index + base` | `remove` (0x2e60e0, 136 B) pushes two work pointers into ring buffers at +0x7400/+0x7600. Writing the store as `((void **)((char *)this + 0x7400))[n] = x` gives retail's `addu v1,v1,a0`; byte-offset arithmetic (`(char *)this + 0x7400 + n * 4`) produces the commuted `addu v1,a0,v1` (two words off). The same subscript form fixed `lockon_remove`'s count load. Each ring entry is `n = count; count = n + 1; buf[n] = item;`, then the packet's two pointers are cleared, the 0x7845 busy byte is cleared when flag 0x8000 is set, and the header is zeroed (`mc`, byte 0, short +4 with the last store in the `jr` delay slot). |
| a bit-count wait gate | `omaf_wait` (0x3f4610, 136 B) counts set bits 148-151 of the global mask table at 0x551c00+0x630, then bumps the byte at +0x781 and sets +0x14..+0x17 when it is below the count. The +0x780 base pointer must be computed before the loop (retail keeps it in t3), the loop index must be `unsigned int` (retail's `sltiu`), and the table access is written as `DAT_00551c00 + 0x630 + (bit >> 5) * 4` with the symbol bound by `--defsym` so the `lui 0x55`/`addiu 0x1c00` and the 0x630 displacement stay separate. |
| `action_end_term_check` near miss: boolean folding | 0x234820 (144 B) switches on `*(signed char *)(mB54 + 0x48)`: case 1 returns `m698 != 0`, cases 2/3 decrement `mB70` and return 0 when positive (else 1), case 0 returns 0, default -1. Every ordering (`if`/`else`, inverted tests, separate returns) reaches 128 bytes with 22 differing words: MWCC folds case 1 into `lb`+`sltu` instead of retail's `beqz`/`b` pair and inverts the `mB70` test (`blez` instead of `bgtz`). |
| a three-way sequence merge | `seq_out` (0x240460, 168 B) starts from 0, ORs `c[idx]` for flag bit 2, `b[idx]` for bit 1 and `a[idx]` for bit 0, masks with 0xffffff00, then replaces the low byte from the first non-null of c/b/a. The flags parameter is `unsigned char` (one `andi 0xff`), the mask constant is written `0xffffff00`, and the low-byte priority is an else-if chain. |
| `set_active` solved (historical): nested pointer reloads | 0x226660 (160 B) validates the work pointer at +0xc84 and the index against its +0x14 count, then either clears entry bit 0 (and, when bit 2 is set, zeroes a short through the +0xc sub-object), or sets bit 0. The work pointer is reloaded after the first store because the entry write may alias it. The straightforward nested-pointer draft reaches 136 bytes with 36 differing words; 3.0-011126 (the compiler of the other c_light entries) is worse. |
| an advancing-base reset loop | `pl_reset_sub` (0x2f1f10, 144 B) walks four 136-byte records: the first statement clears the 8-byte word at +0xa98 (that store lands in the `bnez` delay slot), then the four shorts at +0xaa0..+0xaa6 become 2048/512/1024 for i==0/i==1/else and the four bytes at +0xaa8..+0xaab clear. The base must advance by 136 (`p += 136`) rather than being indexed off `this`, and the constants are hoisted before the loop. |
| a reversed stacked switch | `Em02_down_ud_check` (0x256790, 148 B) accepts eight motion ids with one shared `return 1`. A stacked-label switch listed in *reverse* retail order (128, 142, 133, 136, 117, 137, 118, 211) produces retail's linear `beq` probes in the order 211, 118, 137, 117, 136, 133, 142, 128. A `\|\|` chain collapses 117/118 and 136/137 into range tests; eight separate `if`s emit a branch per return and no shared body. |
| a single-case guard around a state step | `Efc21` (0x38d5f0, 128 B) is wrapped in `switch (q[3]) { case 0: ... }`, which turns the mode guard into retail's `beqz mode, body; b end` with the body out of line. Inside, the `state == 0` set is a second single-case switch (so its store block lands after `b tail`), and the state pointer (`s = q + 0x2c`) is what makes MWCC materialise `addiu a2,a0,44` and use `sb ...,0(a2)`. The countdown must be `if ((*m98)-- == 0)`, which puts the decrement store in the branch delay slot and avoids a reload; the counter is unsigned, giving the final `srl`. |
| `flag_bit_test` solved (historical): branchless case bodies | 0x22df50 (128 B) is a four-way switch on `mode` over `v = a & flag` (case 0 `v == flag`, case 1 `v != flag`, case 2 `v == 0`, case 3 `v != 0`). The dispatch is byte-exact (reverse source order 3, 2, 1, 0). Retail tests the failure first and lets the success fall into `b epilogue` with v0 already 1; every return-form (`? :`, early return, inverted return, result variable with `r = 1`) makes MWCC fold the bodies into `xor` + `sltiu`/`sltu` (16 words off). |
| `continue_data_set` near miss: struct-copy unrolling | 0x33db40 (132 B) copies 310 16-byte pairs (0x2028 -> 0xca8), then 12 2-byte pairs (0x3388 -> 0x2008), then copies two dwords and tail-calls 0x125ba0(0x551c00, this+0xca8, 4960). Retail copies exactly one 16-byte pair per iteration (`ld`/`ld`/`sd`/`sd`, countdown 310); every C spelling (struct assignment, indexed or pointer loops, do-while, two explicit long stores) is unrolled 8x by MWCC and lands at 132 bytes with 31-33 differing words. |
| a two-case destination lookup | `com_task_dst_cond_get` (0x233ce0, 136 B) resolves the destination pair for mode 2 (pointer at +0xb60) or mode 3 (pointer at +0xb64 and its first word). Both cases must load the +0x20 value before the +0x30 value - writing case 2 in that order lets the second `ld` fill the `b` delay slot. The two outputs start at 0 and the switch cases are listed 2 then 3 (reverse dispatch 3, 2). The mode is a signed char (`lb`). |
| inverted enables and bit 31 | `set_effect` (0x229940, 128 B) stores a 0/1 enable at 0x4c8cc8 from `a & 0xff`, three parameter words at 0x4c8ccc/0x4c8cd0/0x4c8cd4, a second enable at 0x4c8cd8 from bit **31** (retail `lui v0,0x8000` + register AND, not `andi`), then tail-calls 0x148830(0x140000, &DAT_004c8cc0). Both enable writes need the *inverted* source condition (`if ((a & mask) == 0) DAT = 0; else DAT = 1;`) so the 1-block stays out of line. Base address trap: `lui 0x4d` + `-29496` is 0x4c8cc8, not 0x4d8cc8. |
| an alert-ladder state machine | `area0e1_alert_check` (0x3603c0, 144 B) is a three-state ladder: state 0 advances, state 1 advances and raises the global alert when 0x552526 is set, state 2 is terminal, returning -1 only for the state-1 transition. `ret` must be initialised at entry (its `move v0,zero` fills the first branch delay); a trailing `return 0` adds a second zero block. The state byte must be a class member so both stores fold to `sb ...,1(a0)`. Address traps: the enable byte is 0x552526 (`lui 0x55`), and 0x4be2f8/0x4be2f9/0x4ea16c carry the usual sign-extended hi halves. |
| a two-dimensional attribute table | `com_attr_param_set` (0x1bb190, 140 B) maps flags bits 4-5 to a mode 0/1/2, then ORs `table[DAT_004be304][mode]` into the 64-bit flags word at +0x448. Declaring the table as `unsigned long DAT_004375d0[][3]` and indexing it with two subscripts makes MWCC compute row*24 and mode*8 separately, as retail does; a flat `table[DAT*3 + mode]` factors them into `(3*row + mode) << 3`. The flags word must be a class member to keep the `1096(a0)` displacement on both `ld` and `sd`. |
| `em23_wep_supply_prog` address materialisation (solved) | 0x3d3540 (132 B) opens the weapon-supply resource (mode 2, id 35), caches `handle+4 + 0x9a0` in the gp slot at 0x4b1fe4, then clears byte +0x26 and decrements byte +0x27 when both are set. Declare the slot as a *pointer* in .sdata (`extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));`, `--gp 0x4b8a70`). Declaring it as a byte array and casting `*(void **)&DAT_004b1fe4` gives the same instructions but swaps the base and derived-pointer registers; the pointer type keeps retail's `lw v1,-27276(gp); addiu a0,v1,0x26; sb zero,0(a0)`. A local `unsigned char *s = q + 0x26; *s = 0;` plus the gp reload after the clear completes the function. |
| a gp-slot pointer used across several stores | `em23_last_func` (0x3d3430, 272 B) uses the same pointer-typed 0x4b1fe4 slot. Every access must go through `DAT_004b1fe4[...]` directly, not a cached local pointer: the stores through the pointer may alias the slot itself, so retail reloads `lw a0,-27276(gp)` after each store. A local `unsigned char *pFree` lets MWCC keep one base and is 40 bytes short (232 vs 272). The timer block is `if (*(int *)(DAT_004b1fe4+0x18) != -1) (*(int *)(DAT_004b1fe4+0x18))++;`, then `if (DAT_004b1fe4[0x1d] != 0) *(int *)(... +0x18) = 0;`, and the 20-frame timer is `if ((cond & 0x80000000UL) && !(cond & 0x200000000UL)) *(short *)(... +0x20) = 20; else if (... != 0) ...--;`. |
| `Em23_init` 16-bit zero conversion (solved) | 0x3d88e0 (304 B) is a straight-line initializer: `Human_init(pEm)`, function-pointer stores at 0x698/0x69c/0x6a0/0x6b8/0x6c8 (`em23_move` 0x3d8870, `em23_damage`, `em23_damage_set`, `em23_die`, `em23_last_func`), `ma24 = 5`, `m710 &= 0xfff7ffff`, `m448 \|= 0x77000000000UL`, `m67c = 1`, `m75e = -1`, `Human_init_last(pEm)`, `weapon_supply_init(&DAT_00567640, 1)`, the 0x567647/0x56764c/0x567654 globals, the gp-slot bytes, `m21c->m34 \|= 0x40` and `Hp_bar_init(1)`. The byte/short pair at +0x24/+0x22 must be a *chained* assignment: `DAT_004b1fe4[0x24] = *(short *)(DAT_004b1fe4 + 0x22) = 0;`. The inner assignment has type short, so the outer byte store keeps retail's `dsll32 a1,zero,0x10; dsra32 a1,a1,0x10` 16-bit zero conversion; separate statements or a literal byte fold to `sb zero` and leave the build two instructions short. The same idiom is visible in `em23_damage_guard_invite` at +0x1d/+0x1e. |
| the ctrl26 edge timers | `zedged_timer_control` (0x3ab530, 368 B) is `pFw = pCtrl->m3a4`, `pZed_free/pGed_free = (EM31_FREE *)(pFw->m8/m0c + 0x9a0)`. Flag 3 arms both edges with `pFw->m29 = 1; pFw->m28 = pFw->m24 = 0;` (chained) and two LCG calls `rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;` at 0x4ec270 into `m0f`; flag 0 disarms with `pFw->m28 = 1; pFw->m29 = pFw->m26 = 0;`. Then `m2d = flag`, `m24++` below 720, `m26++` below 1080, and `m22--` (or 480 when both `m0d` are set). The `pGed_free->m0e` store must precede `pZed_free->m0e` in both arms; swapping them is exactly two words. Verified byte-exact. |
| `em23_damage_guard_invite` state fallthrough | 0x3d3770 (344 B) arms the guard invite in state 0 (bumps `m73b`, clears the gp-slot counters, `Com_damage_guard_efc_set(pEm,1)`, `com_wep_ex_motion_set(pEm,4,189)`, the virtual motion `m4(100,64)`, `frame_add_set(m24 != 0 ? 0x180 : 0x100, 0)`, `Dir_move(pEm+0xb2, m4fe, 0x1000)`) and state 1 checks the virtual `m3(0)` then tears down. Case 0 has **no break**: it falls through into the state-1 check in the same call; adding `break;` emits a `b end; nop` pair and shifts the state-1 block by 8 bytes. `m21c` must be a real class member — raw address casts make MWCC hoist `pEm+0x21c` into a saved register and grow the frame to 0x30 (retail reloads `lw a0,0x21c(s0)` and saves only `s0`). The motion class needs only the one dummy virtual before `m3`/`m4` so the vtable offsets are 12/16, and the condition uses `!= 0 ? 0x180 : 0x100` to get `li a1,0x180; li v0,0x100; movz` instead of the inverted `movn`. Verified byte-exact. |
| `em23_damage_guard_slide` threshold and slt | 0x3d38d0 (456 B) is the invite sibling with motion id 65. Case 0 falls through as before. The teardown threshold is `int prod = (pEm->m380 / 6) * p[0x27]; int less = pEm->m382 < prod; if (less == 0) { ... }` with a local `unsigned char *p = DAT_004b1fe4`. The divisor is **6**, not 3: retail's `0x2aaaaaab` magic is the signed divide-by-6 constant. The local `p` keeps the free-block base in a3 across the RNG for the 0x27/0x09 accesses, while the final 0x2c write uses the global and reloads. The boolean local `less` is required so MWCC emits retail's `slt v1,v1,a0` (overwriting m382) instead of `slt at,...`; the direct `(m380/6)*p[0x27] <= m382` form is exactly two words off. Verified byte-exact. |
| `em23_damage_guard_normal` third float argument | 0x3d3aa0 (544 B) adds a `m500` timer (-2.0f, +0.1f per frame, clamped at 0.0f) and the shared slide teardown. The decisive detail is `Pos_set`: the retail symbol is the **three-float** `Pos_set__FP14classOBJ_MODELfff`, and the source passes the timer itself as the third argument, `Pos_set((void *)pEm, 0.0f, 0.0f, pEm->m500);`. MWCC then loads m500 into **f14** (the third float argument register) for both the call and the `if (pEm->m500 != 0.0f)` compare - retail's `lwc1 f14,0x500(s0); c.eq.s f12,f14` - while the call delay slot only copies f13 = f12 for argument 2. Declaring the helper with two floats instead of three emits `lwc1 f0` and is exactly two words off; no local-zero or boolean spelling can fix it. Verified byte-exact. |
| `emf2_last_func` unsigned timer | 0x37de60 (200 B) is the emf2 sibling of `em23_last_func`, caching pEm+0x9a0 in the `.sdata` slot at **0x4b1ee8** (gp -27528) instead of 0x4b1fe4. The `m15 == 1` body only clears slot+0x1c; the condition timer lives at slot+0xe. It must be an **`unsigned short`**: retail reloads it with `lhu v0,14(v0)` then `addiu v0,v0,-1; sh v0,0(v1)`, while a signed `short` emits `lh` and is exactly one word off. Verified byte-exact. |
| `emf2_damage_guard_slide`/`_normal` layout | 0x37dfa0 (508 B) and 0x37e1a0 (388 B) use the same slot 0x4b1ee8 and state byte m73a (+0x73a). The slide starts a -10.0f `m500` timer and clamps it with `frame_no_get(m21c,0) > 15`; the `>` form is essential: declaring frame_no_get unsigned but writing `>= 16` emits signed `slti v0` and is two words off, while `> 15` gives retail's `sltiu at,v0,16; bnez at`. The normal switches motion to 0x170ade unless `motion_no_get(m21c,0) == 222` (uchar return keeps `andi v1,v0,0xff`). Both share the condition-word teardown: **write the bit-34-set branch first** (`if ((cond & 0x400000000UL) != 0) { slot[0xc] ? 41/4353 : 40/4097 } else { 52/1026 }`) so retail lays the 52/1026 block last behind `beqz v1`; the inverse source order compiles correctly but is 21 words off. Verified byte-exact. |
| `Dir_move` 16-bit `d` allocation | 0x131f20 (128 B) rotates `*pDir` toward `tgt_dir` by `add_dir`. The distance must be `unsigned short d = ((tgt_dir - *pDir) + add_dir) & 0xfff;` with the mask folded into the initializer. A plain `int d` plus a separate `d &= 0xfff;` emits the same sequence but MWCC swaps the add/d temporaries and is exactly five words off; the sub-word declaration makes the allocator produce retail's `t0=tgt, v1=add, a3=2*add, v0=sum, v1=d` chain. `unsigned char d` steers the same allocation but folds the mask to 0xff; a separate mask after a 16-bit declaration adds truncation instructions. The expression is left-associative `(tgt - *pDir) + add_dir`. Verified byte-exact. |
| `unit_clear` member-array indexing | 0x288980 (120 B) frees the list at `mpList_tag[grp - 0x40]` and clears that head plus `mpList_last[grp - 0x40]`. The class members are the real `init` layout: `mpList_tag[16]` at 0x0 and `mpList_last[16]` at 0x40; callers pass a biased index (world_init uses 0x44), which is why the raw addresses look like this-0x100/this-0xc0. Writing the raw byte offsets lets MWCC fold one base pointer, drop the s3 save and lose 25 words. The member-array spelling keeps `this` in s3 and `grp*4` in s0, re-materialises this+index after the call and yields retail's 0x50 frame. The initial `if (pNow != 0)` plus do/while matches retail's top `beqz`/bottom `bnez`; a plain while also verifies. Verified byte-exact. |
| `Dma_tag_packing` 64-bit conversion order | 0x1338f0 (104 B) builds a DMA tag from `Length = (pMem - pBase) / 16` and the low 28 bits of `pAdr`. The first qword is `pBase->a = ((unsigned long)(Length - 1) | 0x20000000UL) | (((unsigned long)pAdr & 0x0fffffffUL) << 32);`, and the second qword is two 32-bit stores. The parenthesisation is load-bearing: converting the raw `Length-1` to 64 bits **before** the `0x20000000` OR emits retail's sign-extend (`dsll32/dsra32`) and OR chain; `(unsigned long)(qwc | 0x20000000)` does the 32-bit OR first and is seven words off. The address mask is 28 bits because the source masks before the `<<32`. Verified byte-exact. |
| `into_local` embedded-controller reset | 0x28cf30 (76 B) keeps a single `char *pCtrl = (char *)this + 0x90` across four controller calls (`target_recalc`, `thread_all_suspend`, `sensor_suspend`, `ctrl_resume`), sets `pCtrl[0x698] = 1` (scheduled into the `ctrl_resume` delay slot) and clears `pCtrl[0x63d]`. Declaring the four callees as plain pointer-taking functions is enough; modelling the full controller class is unnecessary. Verified byte-exact. |
| `com_damage_move` early return | 0x1b9580 (84 B) calls the `m678` damage callback with `this`, then `Com_damage_down_start_check(this)`, returning the callback result. The exact shape is `if (m678 != 0) { int ret = m678(this); Com_damage_down_start_check(this); return ret; } return 1;`. A shared trailing `return ret` with `if (m678 == 0) return 1;` swaps the branch and is ten words off. Verified byte-exact. |
| `Effect_ck_water` shared zero | 0x18f910 (88 B) asks `Effect_get_water_height(pos, &height)` and returns 1 only when the result is 1 and `pos[1] <= height`. The nested `if (call == 1) { if (pos[1] <= height) return 1; } return 0;` (or the equivalent `&&`) shares retail's trailing `move v0,zero` block; an `int ret = 0` result-local form inverts the first test and is fourteen words off. Verified byte-exact. |
| `CmsMpegError` external format strings | 0x30ee90 (84 B) makes two debug-print calls through 0x126f60 and returns 1. The format strings are absolute data at 0x4a0fe0/0x4a1000, so they must be external byte arrays (`extern unsigned char DAT_...[]`), not literals: a literal lands in .rodata and changes the `lui/addiu` base. The second call has three arguments; declaring the helper variadic (or splitting into two prototypes both defsym'd to 0x126f60) keeps the a1/a2 setup. Verified byte-exact. |
| `voice_start` inline-add operand order | 0x2f7590 (92 B) looks a signed short file id up by `voice_idx` in the table at 0x4665a0; a non-negative id is stored at `this + str_no*2 + 0x44` and playback starts through `bgm_play_start(str_no, 0, id, 0.0f, vol, 0)`. The store must precede the call in the source so MWCC copies it into the `jal` delay slot, avoiding saved registers (0x10 frame). The address add is a one-word trap: `str_no*2 + this` canonicalises to `addu v0,a0,v0`, but routing it through `static inline unsigned int addr_add(unsigned int off, unsigned int base) { return off + base; }` preserves retail's `addu v0,v0,a0`. Verified byte-exact. |
| `RIGIDBODY_box_init` product order | 0x32e900 (112 B) computes `m0 = x * y * z * sg * 8.0f`, `inertia = m0 * 4.0f / 12.0f`, and the three diagonal inertia terms from `y²+z²`, `z²+x²`, `x²+y²`. The volume product must be left-to-right with `8.0f` last (or the whole product parenthesised): that orders retail's `y*z, *x, *sg, *8` chain and materialises 8.0 after the product. Writing `8.0f *` or `sg * 8.0f *` first hoists the FP constants and is eight words off. Verified byte-exact. |
| `get_effect` slot scan | 0x2e6320 (112 B) scans 16 screen-effect slots of 512 bytes, optionally resuming after `pStart`: `start = pStart ? ((char *)pStart - (char *)this) / 512 + 1 : 0;`, then returns the slot whose first byte matches the id. Two details matter: the return must re-form `(SCREFC_HDR *)((char *)this + i * 512)` instead of returning the loop pointer (retail recomputes it in the return delay slot), and the compare must be written `if ((unsigned char)id == p->mId)` so the id is the left operand (`bne v1,v0`) with one hoisted `andi`. The `SCREFC_ID` enum is kept for the mangled symbol. Verified byte-exact. |
| `Get_facial_info` explicit event mask | 0x13abd0 (112 B) scans 16 facial records (12 bytes at this+0x184) with a `pFacial` result local initialised to 0 and cleared after each failed record. The event comparison must be `(pFacial->mEventNo & 0xff) == event_no`: even though the member is an unsigned char, the explicit mask is what emits retail's redundant `andi v1,v1,0xff` after the `lbu`. A plain comparison or an explicit `(unsigned char)` cast lets MWCC drop it and is two words off. Verified byte-exact. |
| `search` negative-type wildcard | 0x158660 (112 B) walks the MDR_MAN_INFO list and matches bytes +8/+9 plus byte +10 against a signed short `type`; a negative type is a wildcard. The condition must be written `pInfo->m10 == type || type < 0`, so MWCC tests equality first and then uses the sign (`bgez`) to accept the wildcard. Reversing the operands puts the `bgez` first and is four words off. Verified byte-exact. |
| `MakeQuaternion` in-place half angle | 0x1477f0 (108 B) builds a quaternion from the sine table at 0x4232f0: sine at `r & 0xfff`, cosine at `(r + 0x400) & 0xfff`, vector part scaled by the sine, q[3] = cosine. The half angle must be `r >>= 1;` on the short parameter: MWCC then emits the arithmetic shift plus the short truncation (`dsll32/dsra32`) that retail has. An `int half = r >> 1` drops the truncation and is nine words off. Verified byte-exact. |
| `jnt_parent_set` joint binding | 0x221ee0 (96 B) binds child joint `child_jnt_no` to a parent joint: `parent_jnt_no == -1` selects `pParent+0x10`, otherwise entry `parent_jnt_no` (64 bytes) of the joint table at pParent+0x90. The child part comes from `mParts[child_jnt_no]` (table pointer at this+0x80, stride 224); its joint pointer is at +0xd0, translation at +0x30, w at +0x3c, and this->mParentModel (+0x120) is set to pParent. The natural if/else with a `JNT *pJoint` local matches; the DWARF pParent_mat local is only the compiler's temporary for the else arm. Verified byte-exact. |
| `mSet_ambience_screen_effect` table base | 0x14d510 (116 B) scans the 8-byte SCENE_SET_PARAM table for the current screen-effect id at 0x4be2e8, stopping at the 0xffff terminator and falling back to entry 0, then sets m11228=1 and m1122c=entry.m4 and returns 1. The table base is **0x428f00**, not 0x438f00: retail emits `lui 0x43; addiu -0x7100`. The scan is a natural `while (pSp->m0 != 0xffff) { if (pSp->m0 == id) break; pSp++; }` plus the terminator fallback; the unsigned short parameter is unused. Verified byte-exact. |
| `emfa_wep_type_ck` flag bits and old class name | 0x401390 (120 B) classifies the right-hand WEP (pEm+0x51c, fallback left at +0x520) by 64-bit flags at WEP+0x4e8: bit 50 -> 3, bit 51 -> 4, else 2; no right-hand weapon gives 1 if the left exists, else 0. The masks are **4UL/8UL << 48** (0x4000000000000 / 0x8000000000000): retail builds them with `lui 4; dsll32`, and using 4/8 << 32 is seven words off. The symbol is the old `__FP13classEMNPC_EX`, so the class must be named `classEMNPC_EX` (not `classEMNPC_CORE`) to match the mangling. Verified byte-exact. |
| `emfa_init` pFree block and store order | 0x40a400 (116 B) clears the EMFA free block at pEm+0x9a0 (DWARF `pFree`), snapshots 0x4e6e60 into pEm+0x514, clears pEm+0x738..0x73b, seeds the 300-frame timer, then tail-calls `se_call(0x2afa0900, pEm, (float *)(pEm+0x90), 0, 0, 0)`. The store order is load-bearing: block+0x18 = 1 first, then +0x8/+0xc/+0xe, then the global/state stores, with +0x16 = 0 before the four state bytes and +0x16 = 1 after. The +0x22/+0x23 tail bytes need explicit padding; declaring all three consecutively loses a byte and changes three stores. Verified byte-exact. |
| `Omc4_prog` state dispatch | 0x3eb750 (108 B) initialises when the state byte at +0x14 is clear (set it to 1, clear +0x15..+0x17 and +0x260/+0x264/+0x268, call FUN_002222a0(pOm+0x50)), otherwise dispatches through the function table at 0x4939a0 indexed by +0x15, passing pOm. The table is a plain `void (*)(classOM *)` array; the indirect call keeps pOm in a0. Verified byte-exact. |
| `remove` pre-decrement swap-remove | 0x226980 (128 B) clears the low 3-bit flag field of a LIGHT_WORK (`pWk->mFlag = 0;` as a 3-bit bitfield gives the lbu/and/or/sb), then swap-removes the pointer from the array at this+0xc04 using the count at +0xc00. The hole fill must be `mWork[i] = mWork[--mCount];`: the pre-decrement makes the index reuse the decremented value, while `mCount--; ... mWork[mCount]` reloads the count and is six words off. A plain `mFlags &= 0xf8` is not the bitfield assignment and is 32 words off. Verified byte-exact. |
| `guard_se_call_main` unsigned-long request | 0x1b3c50 (124 B) selects one of four SE request constants from the character byte at +1 and se_mode (0x14000600/0x32000600 for mode 0, 0x16000600/0x34000600 otherwise), then tail-calls `se_call_setid_com(req, this, 4, wep_id, this+0x90, 0, 0, 0)`. `req` must be `unsigned long`: that preserves retail's 32-bit select plus the dsll32/dsra32 extension before the call; unsigned int/int is eleven words off. When reusing an existing manifest entry, its older defsym names must be used (here `retail_around_char_call__...` and `g_addr_4E7080`), otherwise metrics reports "no result". Verified byte-exact. |
| `em2e_battle_timer_ck` ternary threshold | 0x378c30 (144 B) rejects unless pEm+0x9c8 is 1 and pEm+0x16 is not 49, then decrements the short timer at pFree+0x1a (pFree = pEm+0x9a0) by `add` and clamps at zero, where `add` is 10 when pFree+0x4 > 2500.0f and 1 otherwise. The threshold must be the ternary `signed char add = (pFree->m4 > 2500.0f) ? 10 : 1;`; the if/assign form is eighteen words off. The class is named `classEMNPC_EX` to match the retail `__FP13classEMNPC_EX` mangling. Verified byte-exact. |
| `set_first_trans` indexed slot arrays | 0x2233e0 (228 B) builds the GIF/VIF and DMA tag blocks for the first-transition screen effect at pFenv, fills six per-work-buffer slot arrays, and returns `(unsigned char *)(pFt + 1)`. The 28-bit address tags are `(((unsigned long)p & 0xfffffff) << 32) | 0x30000003` (pFenv) and `... | 0x20000008` (pFt+0xa0); the first QWORD is the constant `0x1000000000008002`. Two source-shape details are decisive: write each slot as `((T **)((char *)this + K))[wb_id] = ...` rather than caching `this + wb_id * 4` (the raw form is 48 of 57 words off), and introduce `pOt_link = pFt + 0xa0` only after the 0x190/0x188 slot stores, not with the declarations. Verified byte-exact. |
| `Adj_scr_detail_model_regulate` adjacent-slot aliasing | 0x1447e0 (296 B) copies the detail adjustment manager (0x4c8a60) over the simple one (0x4c8ad0), sets `mVirtual_flag = 1` and stores the detail pointer in `mpSubstance_adr`. The two records are adjacent 112-byte slots of one global array; writing them as two separate extern globals lets MWCC prove non-aliasing and fold every access into `lui at`-relative loads (72 of 74 words off). The recovered class is 108 bytes of members with four trailing pad bytes, so the array must be a wrapper `struct ADJ_MAN_SLOT { classADJ_SCR_MAN man; unsigned int tail; };` — adding the four bytes as a class member makes the implicit copy assignment copy them too (328 B, 73 words off). Note that `lui 0x4d; addiu -30000` encodes 0x4c8ad0 (the immediate is sign-extended), not 0x4d8ad0. Verified byte-exact. |
| `em31_last_func` sibling slot address | 0x3a2900 (320 B) shares the `get_pl_work_adr`/`seq_off` prologue with `emf2_last_func` but the free-block pointer goes to the gp slot at **0x4b1f4c** (gp-27428), not the emf2 slot 0x4b1ee8 (gp-27528). The body services slot+0x4c (byte clear), +0x49 (byte timer), +0x42 (signed short), +0x46/+0x4a (unsigned shorts), +0x45 (test) and +0x20 (dword clear), then calls `seq_off(pEm->m21c, 0x80000, 0)`. Reusing the emf2 source with the wrong slot produced exactly 8 differing words - every gp access - and correcting the defsym made all 80 words match. Verified byte-exact. |
| `em2e_area_search_ck` TU-mode static callee | 0x379180 (116 B) keeps `pFree` in **t0** across the `em2e_set_action` call because the callee is static and does not clobber t0. A single-function build declares it extern and spills to s0 (27 words off). `tu_build_function.py` compiles target+callee as one TU, renames the callee's input section and places it at 0x36ffb0 with `SUBALIGN(8)`, so the `jal` encoding also matches. The branch layout requires the positive `if (pFree[0x35] != 0) { if (...) { ... return 1; } } return 0;` form; the early-return `== 0` form is 22 words off. Verified byte-exact. |
| `em2e_turn_ck` positive nested condition | 0x379200 (172 B) requires bit 0 of pFree+0x31 or pEm->m739, then a non-null pEm->m514. State 1 accepts bit 1 of pFree+0x2f; state 2 accepts bit 5 (0x20); either match calls `em2e_set_action(pEm, 6)` and returns 1. The positive nested form `if ((pFree[0x31] & 1) != 0 || pEm->m739 != 0) { if (pEm->m514 != 0) { ... } } return 0;` is required; the early-return `== 0` form is 34 words off. pFree must be unsigned char* so the state/flag loads are lbu. Verified byte-exact. |
| `em2e_bird_num_ck` truncation | 0x36f960 (172 B) counts the set bits of pEm->m19 selected by type (0 -> bits 0..2, 1 -> bit 3, 2 -> bit 4) and returns the count as signed char. The shift result must be truncated back to unsigned char before the bit test: `((unsigned char)(pEm->m19 >> i)) & 1`. Without the cast MWCC drops the redundant `andi 0xff` and the loop/back-edge is two words short (16 words off). Switch cases 0,1,2 emit retail's 2/1/0 test cascade. Verified byte-exact. |
| `em2e_search_target` positive pEm2 test | 0x376000 (136 B) selects state 1 when `pEm->m9a4 < 800.0f + pEm->m9a8`; otherwise it follows the pointer at pFree+0x48: null -> state 0, bit 3 of the pointed object's +0x30 word -> state 2, otherwise state 1. The pEm2 test must be the positive `if (pEm2 != 0) { ... } else { ... }` form; writing `if (pEm2 == 0)` first inverts the beqz/bnez and the layout is 16 words off. m514 must be `void*` because it stores both the player and the followed object. Always returns 0. Verified byte-exact. |
| `em2e_run` return-vs-break epilogue | 0x3757b0 (256 B) sets `m20 |= 0xa`; with no target it calls `frame_add_set(m21c, 0, 0)` and sets `m739 = 1`. Otherwise the `m17` switch seeds `m270 = 180` and `pFree[0x31] = 6` in case 0 and falls into case 1, which calls `em2e_run_sub(pEm, m514+0x90, 180.0f, 0)`; a completed turn under 121 frames sets `m739` and returns, otherwise `m270--` (or `m739 = 1` at zero). The final if/else must use `return;` in **both** branches, not `break;`: the returns route through the shared epilogue and leave the `b`/store delay slots that pad it to 16 bytes, while the `break;` form falls through, shortens the function by 8 bytes and shifts every exit branch (11 words off). `frame_add_set` is a member of `classMOTION_SPLINE`, not a free function. Verified byte-exact. |
| `em2e_bird_suplly_ck` inverted cold block | 0x378880 (288 B) runs the pFree+0x1e timer and up to three `em2e_set_bird(pEm, 0)` attempts (while pFree+0x38 is positive), sets pFree+0x1e to 900/120, then mirrors the timer with pFree+0x20 and `em2e_set_bird(pEm, 2)`. The first branch must be written inverted: `if (em2e_bird_num_ck(pEm, 0) == 0) { large chain } else { pFree[0x1e] = 900; }`. The positive form puts the small 900 block inline and branches to the large chain (60 words off). The success-flag test must be `if (result)`, not `if (result != 0)`: the latter masks the unsigned char with `andi` and shifts the cold block by two words (39 words off). Declare the callees `int` so the return tests use `bnez`/`beqz` directly. Verified byte-exact. |
| `em2e_guard` vtable header and spline slots | 0x372920 (256 B) drives the guard state machine: case 0 bumps m17, sets pFree[0x31] = 4, calls `com_wep_ex_motion_set(this, 4, 106)`, then the motion-spline virtual at vtable+16 with (2780, 64); case 1 adds the signed-short `Calc_homing_dir_y(pEm+0x90, m514+0x90, mB2, 20)` result to mB2 and calls the virtual at vtable+12 with 0, clearing m4c9/setting m739 and returning on nonzero. The case-0 write must be `m17++`, the motion call's third argument is the literal 106 (not pFree), and the final flag is `m20 \|= 0x20000000` (lui/or), not 0x2000 (ori). MWCC's vtable carries an 8-byte header, so retail offsets 16/12 are virtual methods 2/1 (`f2(int,int)`/`f1(int)`); declaring methods 4/3 lands 6 words off. Verified byte-exact. |
| `em2e_wait` early-return exits | 0x375ba0 (1,016 B) is the wait state machine. Case 0 starts `com_wep_ex_motion_set(this, 4, 111)` and selects motion 0xa0e/0xa0f from the 0x4ec270 LCG. Case 10 counts m272 down, then aims at m514 with `atan2f(dx, dz) * 651.8986f`, `Dir_ck(pEm->mB2, dir, 200)` and action 0xa07/0xa08 for positive/negative results. The common tail sets bit 0 of m20, calls the vtable+12 test and plays 0xa0e/0xa0f or decrements m270. Case 11 sets bit 1 and calls `frame_add_set`; case 20 calls `em_com_attack_horming(pEm, m514, 64)`, plays 0xa0f or counts m270 and sets bit 1. Four shapes are decisive: the m272 test is inverted (`if (m272 == 0) { large } else { m272--; }`, the positive form is 16 words off); `Dir_ck` takes `(mB2, dir, 200)`, not `(dir, mB2)` (2 words); the case-10 tail and case 11 use early returns so each exit gets its own `b epilogue` with the store in the delay slot (a trailing shared return is 4 words off); and case 20 returns after `f2(0xa0f, 80)` and falls through to `m20 \|= 2` after the timer branch (keeping the bit set inside the branch is 10 words off). Case 7's store order is `pFree[0x31]`, `m270`, `m17`, `mot_no`; the scheduler hoists the constant between the first store and m270. Verified byte-exact. |
| `em2e_battle_no_wep` near miss: switch order and TU/static callee | 0x377bb0 (1,136 B) is reconstructed through the timer, 7-entry 0x473280 weapon-slot scan, bird/jump-pole calls and the 0x4732d0/e0/f0 action tables. The switch cases must be written **4, 3, 2, 1, 0**, matching the DWARF line order, so the bodies land in retail's 4/3/1-2/0 order; the ascending form is 33 words off. The 0x473280/e0/f0 bases must be link-time extern symbols (`lui/addiu`), not integer casts (`lui/ori`). Building the target as a TU with **static `em2e_set_action`** is decisive: IPA lets the LCGs use retail's a2=rng / a0=0x873c / a1=result / v1=table roles, cutting the diff from 119 to **55 words**. The remaining ties are the `set_no_work_get` loop (`&&` vs explicit boolean: retail keeps a0=1 in the beqz delay and a separate `bgtz`/`move a0,0` block) and the m9de tail flag (retail uses v1 and a separate null-join `move v1,0`). The tail must be one shared `found` flag with a single action-0 call. Not registered. |
| `info_get_mot_event` solved (historical): null-join cross-jump | 0x1586d0 (144 B) is the MDR_MAN_INFO walk for group 22 / id 1, with `short ev = event_no` and the `m10 == ev \|\| ev < 0` wildcard. The loop body and all 9 branches match `search` exactly; the best source is 20 words off. Retail keeps an explicit `pInfo = 0` block on the null-head join (`move a2,zero`) followed by a second `bnez`/`move v0,zero` return check, while MWCC cross-jumps the null path directly into a shortened 116-124 B return. Tried while/for/do-while, outer-if, explicit labels/goto, `mHead`-tested and `pInfo`-tested forms; `motevL` reaches 144 B but puts the loop out of line (24 words off). Not registered. |
| `set_parts_base_color` optimization-level anomaly | 0x2216c0 (104 B) stores three `(float)(int)` colors into `mParts[parts_no]` at +0xf0/+0xf4/+0xf8 (element size 0x180). The unsigned parameter casts must go through `int`, otherwise MWCC emits its branchy unsigned-to-float correction instead of `mtc1`/`cvt.s.w`. At `-O3 -opt full` MWCC CSEs the `parts_no * 384` index and produces 80 B; at `-O1` (no `-opt full`) it produces the retail 104 B but stores sequentially, whereas retail hoists all three index calculations and conversions. Best is 23-26 differing words. This unit may need a per-function scheduler setting without level-2 CSE. Not registered. |
| `emf3_battle_mode_ck` split free-block bases | 0x3bdaf0 (216 B) returns 0 when m16 is 51; with +0x51c non-null it acts only for byte +0x738 == 2 (state 0x101), and with +0x51c null only for +0x738 == 1 (state 0x102). Both actions copy m16 to free+0x15 when free+0x14 is already 1 (else 0), set free+0x14 = 1, clear m16/m17/m739 and return 1. The load of free+0x14 must use the pEm base (`p + 0x9b4`) while the stores use a separate `w = p + 0x9a0`; declaring w up front makes MWCC load through w and hoist the addiu, while introducing w only for the stores puts `addiu a2,a0,2464` in the branch delay at 3bdb30/3bdb80. The f14 test must be the negative form `if (f14 != 1) f15 = 0; else f15 = s16;`. The +0x738 byte compare and 32-bit 0x101/0x102 store alias one address, so use explicit casts. Verified byte-exact. |
| `emf3_battle_wep00`/`wep01` duplicated action tails | 0x3bddb0 and 0x3bdbd0 (480 B each) select an action from free+8 > 1000/800 (0x484b20), > 650 (0x484b00), else 0x484ae0, index the table with the 0x4ec270 LCG & 0x1f, then apply the f14/f15/m16 update. The action tail must be **duplicated inside each of the three threshold branches with an explicit return**. Hoisting it into one shared tail lets MWCC cross-jump the three identical copies and the function shrinks to 400 B; the duplicated form is the retail 480. The f14 test is the negative form (`if (f14 != 1) f15 = action/0; else f15 = s16;`); the positive form swaps the beq/bne paths. The action tables are link-time extern symbols. wep01 differs only by the 800.0 first threshold. Both verified byte-exact. |
| `Emf3_init` straight-line initialiser | 0x3be210 (324 B) installs five function pointers at +0x698/+0x69c/+0x6c8/+0x6a0/+0x6ac (0x3be150, 0x3bbfa0, 0x3bc0d0, 0x3bbd20, 0x3bbba0), ORs 0x00051200 into +0x710 and 0x77000000000 into the 64-bit word at +0x448, sets pEm+0x15..0x17 = 1/0/0, runs `weapon_equip(pEm, 191, 0, 0, 8, 0, -1)`, `(pEm, 192, 0, 0, 9, 0, -1)` and `(pEm, 0, 0, 0, 0, 0, -1)`, then clears free+4/+8/+12/+16/+14/+0x12/+0x13/+0x16/+0x19, ORs 0x90 into motion+0x34 and sets pEm+0x75e = -1. The first three byte stores are at pEm+0x15..0x17, not the free block. The function-pointer stores must be link-time extern symbols (`lui/addiu`), not integer casts (`lui/ori`). Verified byte-exact. |
| `emf3_guard_ck` near miss: register roles | 0x3bd7b0 (440 B) is decoded: require m514, seed the free+0x0c timer to 20 when target+0x20 has bit 31, decrement the timer, require target+0x514 == pEm, clear and return 0 for m16 48/14/13, then select action 48 when free+8 < 300.0 or 14/13 from the 0x4ec270 LCG (rng & 1), with three duplicated f14/f15/m16 action tails. Best source is exact size 440 but **99 differing words**, purely register roles: retail keeps pEm2 in a1 and pFree in t1, while MWCC assigns a2/v1. Reordering the pFree/pEm2 declarations, removing the p alias, and changing pointer types did not move the allocation. Not registered. |
| `emf3_damage_panic` switch dispatch | 0x3bbfe0 (228 B) is a two-state reaction on the signed byte at +0x668. Case 0 sets bit 0 of the +0x30 word, calls motion f2(2726,64), seeds +0x270 = 4, increments +0x668 and calls `Call_dmg_se(pCom, 0x0b00090d, 0)`. Case 1 calls motion f1(0), then `frame_add_set(0,0)` and returns 1 on success. All paths OR 0x40 into +0x30 and return the flag. The dispatch must be a **switch**: the goto form lets MWCC put case 0 inline and shrinks the function to 212 B. `pCom->m668++` must precede `Call_dmg_se` in source so MWCC computes it early and puts the byte store in the jal delay slot. Verified byte-exact. |
| `emf3_atck_combo_kick` intentional case-0 fallthrough | 0x3bd170 (232 B) ORs 0x80000000 into the +0x20 word, calls `com_attack_param_init(0,0)`, `com_wep_ex_motion_set(0,0)`, motion `f2(0x00040333,64)`, increments m17, then **falls through into state 1**: OR the same bit, call motion f1(0), and on success `frame_add_set(0,0)` plus m739 = 1. Every path ends with `com_attack_param_set()`. The missing `break` after case 0 is load-bearing: retail has no branch between the m17 store at 3bd1f4 and the state-1 load at 3bd1f8. Adding a break emits `b end` and shifts state 1 by one word; a goto form shrinks the function to 212 B. Verified byte-exact. |
| `emf3_guard` sibling of em2e_guard | 0x3bccc0 (264 B) is the EMF3 guard update. State 0 tests the pointer at +0x51c: non-null selects `com_wep_ex_motion_set(1,0)`, motion f2(2783,64) and m4c9 = 1; null selects `com_wep_ex_motion_set(4,106)`, f2(2780,64) and m4c9 = 0. It then increments m17. State 1 adds the signed-short `Calc_homing_dir_y(pEm+0x90, m514+0x90, mB2, 20)` result to mB2 and calls motion f1(0), clearing m4c9 and setting m739 on success. This is the verified em2e_guard shape with only the +0x51c branch and action pairs changed; reuse the same vtable slots, mB2 add and switch layout. Verified byte-exact. |
| `emf3_burn_run` fallthrough sibling | 0x3bc440 (204 B) state 0 calls `com_wep_ex_motion_set(0,0)`, motion f2(2727,64), `motion_adj_neck_dir(pEm,-1)`, sets the short at +0x750 = 1 and increments m17. It then **falls through into state 1**: motion f1(0), and on success `frame_add_set(0,0)` plus m739 = 1. Every path ends with `m20 |= 8`. The missing break after case 0 is load-bearing, as in emf3_atck_combo_kick; a goto form changes the dispatch layout. Verified byte-exact. |
| `emf3_fall` motion-case reversal | 0x3bbba0 (384 B) is a two-stage fall. State 0 sets free+0x14 = 6, tests bit 0x14 of the +0x38 word (mask 0x1400000000), and either runs `Human_damage_set_prepare` + `com_damage_init(9,1,0,6,0)` + m17=0, or takes `motion_no_get(m21c,0)` and runs `com_damage_init(10,1,0,6,0)` for motion numbers 117/134/133/143 (otherwise 10,0,0,6,0) + m17=1. It increments m16 and falls into state 1: `com_damage_move`; if zero exit, else `damage_quit(1)` for m17==0 or `+0x71e = 5` + `die_start(1)`. Two shapes matter: the mask test is written inverted so MWCC branches to the set path and lays the clear path inline; and the four motion cases must be listed **143, 133, 134, 117** so MWCC reverses them into retail's 117,134,133,143 chain. Verified byte-exact. |
| `PHYSICS_get_total_vertex_num` in-loop group pointer | 0x32c0e0 (120 B) scans the `count` parts at model+0x68, testing bit 0x80 of each part's +0x28 byte and matching `(*(byte *)(*(ptr *)(*(ptr *)(group+0x14)) + 0x10)) >> 2` against the joint number; a match returns the ushort at the object base. The group pointer must be initialized **inside** the loop as `pModel->mGroups + parts_no * 0x180`: MWCC then hoists the base load into the loop preheader (after the initial `sltu`/`beqz`) and strength-reduces it to the retail 0x180 induction pointer. Declaring pGroup_tbl before the loop hoists the load above the guard (9 words off); do-while and early-return forms shrink the function to 112 B. Verified byte-exact. |
| `Pl_stepwalk_ck` solved (historical): shared exit labels | 0x15e920 (152 B) requires bit 0x10000 of +0x7ec, speed > 2.0, then `(m448 & 0xc0) == 0` -> 1, `(m7ec & 0x400000) == 0` -> 1, `m520 == 0` -> 2, and the m520+0x4e8 bit 0x80000000 test -> 1/2. The goto/ret1/ret2/ret0 source reaches 144 B and 24 words off; retail additionally hoists the `m520` load before the float test and shares `ret1`/`ret2`/`ret0` at 0x15e998/0x15e9a0/0x15e9a8. A `pTarget` local does not reproduce the hoist. Not registered. |
| `Pl_guard_ck` solved (historical): hoisted m520 load | 0x15ea60 (136 B) checks `(m448 & 0xc0) == 0`, `(m7ec & 0x01000000) != 0`, the m51c+0x4e8 bit 0x400000000 test, `m520 != 0`, and the m520+0x4e8 bit 0x20000000 test, returning 1 only on the guard bits. Exact size but 29 words off; retail hoists the `m520` load into the first branch delay, while MWCC keeps it later. Not registered. |
| `set_base_color` loop-shape anomaly | 0x221630 (136 B) is the loop sibling of `set_parts_base_color`: it walks every part (count at model+0x68) and writes three `(float)(int)` colors at part+0xf0/+0xf4/+0xf8, element size 0x180. A natural for loop with direct member indexing builds to 120 B and 34 words off; MWCC hoists the count test and CSEs the 0x180 index, while retail reloads the count at the loop top and computes `3*parts << 7` separately for each store. Same optimization-level anomaly as the non-loop setter. Not registered. |
| jump-table placement constraint | `emf3_move00` (0x3bd290, 364 B) and `Human_move_rot_spd_get` (0x2542d0, 80 B) dispatch through 15/11-entry tables at 0x4aed50 and 0x4afd10. The current wrapper pins only the function section; MWCC's generated table lands elsewhere, so these are placement-bound rather than source-bound. They need a table-placement mechanism before they can be matched. |
| `Npc04_init` straight-line init | 0x27a2c0 (96 B) runs `Human_init(p)`, reads byte +0x10, calls `code_adr_get(*(void **)(p+0xa00), 0, byte \| 0x00010100)`, installs the motion entry at 0x27a0b0 via `Human_motion_set_func_entry`, then seeds p+0x15..+0x17 to 1/0/0. The motion entry is a link-time symbol (lui/addiu), not an integer cast. Verified byte-exact. |
| `classCAMERA::init` matrix reset | 0x147590 (168 B) writes the +0x40 4x4 block, then the +0x00 block, then clears the three shorts at +0x20/+0x22/+0x24. It computes `+0x3c = 224.0f / g_11f798(0.4101524f)` and finishes with `set(0)`. The divisor constant is **0x43600000 = 224.0f**, not 360.0f; the store order is load-bearing. Verified byte-exact. |
| `Om_jnt_make_matrix` duplicated restore | 0x1d95e0 (100 B) saves the floats at +0x30/+0x34/+0x38, calls `Vu0_make_matrix_ZYX(p, p+0xc0)`, then restores the three floats **twice**: retail stores the same values in two consecutive triples after the call, and MWCC keeps both. The duplicate stores are intentional. Verified byte-exact. |
| `MakeQuaternionF` explicit halving | 0x147760 (132 B) computes `half = angle / 2.0f`, `s = sinf(half)`, `q[0..2] = v[0..2] * s`, `q[3] = cosf(half)`. The halving must be two statements (`float half = angle; half = half / 2.0f;`): the one-expression divide lets MWCC fuse the copy into `div.s` and drops retail's `mov.s f20,f12`, shrinking the function to 128 B. sinf/cosf are the 0x11f6b0/0x11f410 helpers. Verified byte-exact. |
| `om29_init` subobject local | 0x3f1450 (172 B) sets m14/m15=1, m16/m17=0, clears +0x270, runs `parts_disp_change(sub,0,21)` on the +0x50 subobject, sets +0x304=10, adds 2000.0f to sub+0x44, then calls `Set_all_tbl_efc_obj(72,p,0,0,129,1024)` and `se_call(0x00290b00,p,p+0x90,0,0,0)`. An explicit `sub = q + 0x50` local is required: inline q+0x50 lets MWCC drop s1 and shrink the frame to 160 B. The se_call request is 0x00290b00. Verified byte-exact. |
| `Emf6_init` sibling initialiser | 0x3af340 (224 B) runs Human_init, installs pointers at +0x698/+0x69c/+0x6c8/+0x6b8 (0x3af2f0, 0x3ace90, 0x3acee0, 0x3ace40), runs the two weapon_equip calls (191/8 and 192/9), masks +0x710 with 0xfff7ffff, sets +0x4d3 = 3, ORs 0x3600 back, ORs 0x77000000000 into +0x448, sets +0x75e = -1, then Human_init_last. The three middle pointers encode as 0x3b + negative addiu (0x3acexx), not 0x3bcexx. Verified byte-exact. |
| `Em43_init` pointer-install sibling | 0x36a0d0 (212 B) runs Human_init, installs six pointers at +0x698/+0x69c/+0x6c8/+0x6a0/+0x6d0/+0x6dc (0x369f30, 0x364a90, 0x364af0, 0x364750, 0x3642f0, 0x3644d0), ORs 0x1041000a into +0x710, sets +0x720 = 0x08000000, clears +0x71e, ORs 0x48 into m21c+0x34, then calls motion f2(0x1e01,80) and frame_add_set(0x100,0). The first pointer is 0x369f30 (lui 0x37 + negative addiu), not 0x379f30. Verified byte-exact. |
| `c_mdr_man` inlined search | The four accessors (`info_get_mot_event` 144 B, `info_get_mot` 128 B, `info_get_d` 168 B, `info_get` 200 B) each contain an inlined copy of `search`. The member must be declared `inline` (or the TU built with `-inline all`); otherwise MWCC emits a call and the accessor shrinks to 56 B. The null return must be the statement form `if (pInfo == 0) return 0; return pInfo->m4;`. The equivalent ternary merges the null branch into the epilogue, and retail's extra `nop` before `jr ra` disappears (140 B, four words off). `info_get` must also re-read the object bytes after the search (`q[8] = q[1]` etc.), not reuse the search arguments. Verified as a family. |
| `c_mdr_man` list maintenance | `info_delete` 172 B and `info_create` 236 B use the same class layout and global `classHEAP` at 0x4bd6c0. `info_delete` needs `pInfo` declared before `prev`: the reverse order puts `prev` in the `beqz` delay slot and changes sixteen words. `info_create` allocates with `(32,16)` and clears 32 bytes through `retail_memset` 0x125d58. `entry` 324 B needs `switch (group) { case 0xc0: ... default: ... }`: an `if (group == 0xc0)` lays the arms out the other way round (16 B short, 27 words off). The `info_create` call is linked at 0x158960 so the `jal` displacement matches. |
| `emf0` chop-init template | Six of the fourteen `Em0N_chopXY_init` functions share one template: rotate `mB2` by ±1024, update the shared RNG (`(rng<<1)+(rng>>31)+1 ^ 0x873ca9e5`), add `((rng&0x3f)-31)<<4`, call `Dir_base_get`, `com_damage_init(p,DMG,flag,0,-1,0)`, store `mB2`/`m306`/`m46e`, then seed `{16,0,2,1}` through `Set_blood_neck`/`Set_blood_neck2`. Em00 passes no `m11` guard; Em01/02/03 wrap the blood calls in `if (m11 == 0)`. Six variants verified from the same template (296/304 B each, 1,808 B). The `chop00` four use `Dir_get(p+0x90,p+0x98,c0,c1)`, `<<5` jitter and a zero vector, but are blocked by the s1/s2 allocation swap in the table above. |
| `emf0` chop-move switch | The four `Em0N_chop03_move` functions (160 B each) are identical except `Set_SOR_Dead_blood(p,0)` vs `(p,1)` for Em00. The body must be `switch (q[0x738]) { case 0: ... case 1: ... }` in that source order: the state-0 arm is laid out first and the state-1 arm after it. An early-return if/else puts the state-1 arm first and loses sixteen bytes. `move_com_damage` (144 B) is the same machine without the `Set_SOR_Dead_blood` call. Verified as a family (784 B). |
| `init_param_adj_scr_init` local result | 0x24ee70 (108 B) initialises the cylinder at this+0x3b0 from `EM_ADJ_SCR_INIT_TBL` and returns 1. The early-return form (`if (tbl == 0) return 0; ... return 1;`) schedules `move v0,zero` after the register saves and differs by 26 words. The local-result form `int result = 0; if (tbl != 0) { ...; result = 1; } return result;` matches. |
| `last_com_init` signed-char alias | 0x24ebb0 (344 B) clears the combat fields, installs the dead/attack-result/damage-result callbacks, stores the `Get_area_gimmick` result and 0.2f, scans the 20-byte table at 0x43bdc0 for `m2`, and initialises the sharing block at +0x870. The m710 test is `0x60000`, not 6. The m4d3 flag needs a separate `signed char *sq = (signed char *)this` base: casting the unsigned `q` at each store lets MWCC hoist the byte address into `a0` and differs by four words. Verified byte-exact. |
| `Pl_equip_back_status_get` comparison spelling | 0x159bd0 (160 B) builds a two-bit status from `mpWeapon[0..3]`. The `m4cc` test must be `> 1`: `>= 2` and `2 <= m4cc` make MWCC put the `slti` result in `v1` instead of `at`, two words off. The `goto` labels preserve retail block order. Verified byte-exact. |
| `Pl_move_guard_haziki` state machine | 0x161950 (160 B) reuses the `Pl_move_equip_*` state-0/1 switch: `g_player_motion_flags = 2`, state 0 calls `com_damage_init(p,15,mRno3,0,0,0)` and advances, state 1 waits on `com_damage_move` then calls `Pl_wait_param_set(p,0)` and returns 1. Verified byte-exact. |
| `Pl_move_damage_*` state machines | `fall` 0x1607d0 (240 B) and `crouch` 0x1609c0 (216 B) use the same state-0/1 switch. Fall optionally calls `ladder_fall_adjust`, then `com_damage_init(p,9,mRno3,0,10,0)`; crouch uses `(p,7,0,60,10,0)`. State 1 branches on `m382 >= 0`: fall calls `Pl_wait_param_set`, crouch adds `0x200` to m14; both use `+0x02004400` otherwise. Verified as a pair. The `hide` sibling is blocked by the `Pos_set` address lifetime (extra `s2`, 16-byte larger frame). |
| `Pl_move_equip_*` template | `hand`/`back` (296 B each) parameterise to `drop` (184 B) and `exchange` (152 B) from the same state-0/1 switch. State 0 clears m624, copies mRno3 to m621 (drop masks 0x7f; exchange does not) and clears m6cc; state 1 calls the matching `Com_attack_equip_*`. `mRno3` must be read unsigned (`lbu`). In drop, keep the `Pl_wait_param_set(p,0)` call in the fall-through: writing `if (bit) store; else call;` inverts the test and is 16 words off. |
| `height_pos_calc` guarded floor test | 0x1a2d40 (112 B) skips the floor test when `m397 == 2` and the m384 work byte at +0x4c8 is set, storing `0xff7fffff` through the out pointer and returning 0; otherwise it calls `classADJ_SCR_LINE::floor_check_pos` on the +0x3f0 subobject and returns 1 on success. Verified byte-exact. |
| `Em01_lever_check_pos_get` member offset | 0x1adde0 (108 B) runs `vsub(v,p+0x90,m+0x90)`, `vnorm(v,v)`, `vscale(v,v,10.0f)`, `vadd(v,v,m+0x90)` and returns 0. The `m+0x90` arguments must be spelled as a member at offset 0x90 (`m->m90`); the `(float*)((char*)m+0x90)` cast lets MWCC hoist the sum into s0 and is three words off. Verified byte-exact. |
| `pl00_move_pull_lever` break | 0x16d3b0 (160 B) clears m624 and advances in state 0, but must **break** there: retail returns with result 0 instead of falling into state 1. State 1 calls `Com_attack_lever_pull`, then either `Pl_wait_param_set(p,0)` with result 1 or ORs 0x20 into m28c. Falling through is 8 bytes short. Verified byte-exact. |
| `pl00_attack_*` named members | Six 120 B wrappers (`rolling`/`appeal`/`german`/`fake`/`sitatuki`/`kick`) differ only in the `com_attack_init` mode (26/25/40/36/21/15). Raw 0x6c5/0x6cc casts force a second saved pointer (48-byte frame, 29 words off); the named `mAttack_rno1` and `mAttack_ctrl_flag` members keep p in s0. Verified as a family (720 B). |
| `pl00_attack_tuki`/`special` weapon modes | `tuki` (0x16c750, 232 B) picks `com_attack_init` mode 1/2/0 from `mAttack_ctrl_flag & 1` and `mpWeapon[0]`/`mpWeapon[1]`, always with base 14; `special` (0x16bcb0, 224 B) uses 23/22 when ctrl bit 0 and `mpWeapon[0]->mWep_equip_flag & 0x0008000000000000` are set, else 24. Both must load the weapon pointers *before* the `mAttack_rno1` test to match retail scheduling. Verified as a pair (456 B). |
| `pl00_move_tread_switch` and `Pl00_main` | `tread_switch` (0x16d310, 160 B) is the `pull_lever` template with `Com_attack_switch_tread`. `Pl00_main` (0x16dc20, 168 B) is a three-table dispatcher: `g_main_tbl1[mRno1]` when `mRno2 != 0`, always `g_main_tbl2[mRno1]`, then when `mAttack_ctrl_flag & 3`, OR `0x40000000` into the u64 at +0x20 and call `g_main_tbl3[mAttack_rno0]`. Tables at 0x429130/0x429250/0x429370. Verified. |
| `Salvo_check99` / `Salvo_check25` | `check99` (0x3b2b60, 264 B) tests mCondition2 bit 55, motion 0x6b/0x82 and mCondition bit 0x200000; `check25` (0x3b51d0, 280 B) is a two-state work machine with motion 0x78/0x7c/0x79/0x7b. **For switches, MWCC emits the compare chain in the reverse of the source label order**: listing `case 0x7b, 0x79, 0x7c, 0x78` produced retail's ascending 0x78, 0x7c, 0x79, 0x7b. `check99` also needs the explicit `asm("nop")` after `salvo_check_work_open` and `timer0 > 1` (not `>= 2`) for the `slti at` form. Verified (544 B). |
| `data_set_heap*` / `anime_*_data_set` cluster | The heap data setters always allocate 16-aligned, test the member, copy the source **into the allocated block** (the copy destination, not the object), then `anm_data_set(object, block)` and `tex_data_set(object, get_tex_handle(..., mode, line))`. `data_set_heap2`/`data_set_heap` (0x140440/0x140500, 184 B each), PALSELECT (0x32be70, 184 B), BRIEFING_MEMO (0x350d90, 192 B), and the seven COCKPIT `anime_*` setters (0x208d00-0x2091a0, 200-248 B) all verify. The COCKPIT 248 B forms first allocate a separate 4012-byte ANM block from 0x4bd6c0. **Named embedded members are required**: raw `(char*)this + off` used twice is CSE-hoisted into a saved register, adding a frame slot and turning an 80-byte frame into 96 bytes. Verified (1,928 B). |
| `level_disp_move` | 0x208ac0 (180 B): checks `m4434 & 0xf000`, stores the move target at +0x444c, type 7 (low byte) sets +0x4440 and the +0x4471 digit bucket (20/10/0), then +0x443c/+0x4444 = 300, copies 0x4ff574 to +0x4496, and arg4 to +0x4450. Always stores arg1/arg3/arg5 and returns 0. Verified. |
| `Title_task_main` / `pl_weapon_backup` | `Title_task_main` (0x1405c0, 200 B) clears 0x4c4570..0x4c4573 and bit 30 of **0x4ea16c**, then loops dispatching 0 → task_init, 1 → task_move, else task_exit, followed by `func_12e190(0x4bd720, 1)`. `pl_weapon_backup` (0x140b60, 172 B) walks the 0x4e69e0 list and writes slot `mPad_no` of the table at **0x4be200** (slots at +0x138, stride 0x88); using a symbol for the table rather than a literal address is what produces retail's `lui/addiu` pair. Verified (372 B). |
| Small unit batch (area/efc/pl10/task) | `area_resume`/`area_suspend` (0x297b90/0x297bf0, 96 B each) resolve map+route info and clear/set byte +6; `classLOCKON_MAN::area_init` (0x176ae0, 72 B) points +0x408 at 0x4c8ad0 and derives +0x40c from `Get_area_gimmick() & 0x20000`; the two `efc_con_set_*_polygon_move` wrappers (0x191160/0x1911c0, 96 B each) call `calc_efc_con_set_pos` and then the polygon setter; `Set_hot_plate_efc` (0x3e9cf0, 96 B) needs the assignment-in-condition form; `ctrl3a_move` (0x400290, 88 B); `pl10_check_into_vase` (0x286fb0, 112 B); `classWORK_MAN::update` (0x16eb70, 116 B) copies 16 slots of 32 B; `weapon_move_kill` (0x1a3e70, 116 B) needs the raw Rno word store; `classSALVO_LIST::main` (0x3edb70, 116 B); `Human_wep_action_move` (0x24fad0, 100 B) — the class is **classEMNPC_EX** (the symbol's trailing P is the next pointer prefix), and the inline cast is required for retail s0/s1 allocation. Verified (1,144 B). |
| `pl10_attack_*` wrappers | `whistle`/`normal_r` (0x281ec0/0x282590, 120 B each) are the pl00 one-shot template with `com_attack_init(p,29,mode,0)` (mode 0/2). `normal_l` (0x2824b0, 224 B) selects mode 3 for `mWep_motion_id_wep_lh == 225`, else weapon[1] id 199 → 1, 198 → -1; a **switch (case 225/default)** is required for retail's branch layout. Verified (464 B). |
| `coded_func` team-battle family | `0b`/`05`/`04` (0x2321c0/0x232650/0x2326d0, 124 B each) dispatch on `Emc_env_char_group_get(c->mpCtrl_env_class)` with `team_battle_*` getters/setters; `14` (132 B) and `06` (152 B) are switch wrappers; `0c` (172 B) needs a positive `if`; `11` (188 B) uses a float position buffer; `0d` (204 B) needs the positive conjunction; `0f` (208 B) needs `goto ret0` and mask `0x0020000000000000`; `10`/`0a` (220 B each) reuse the target setup tail but the local pointer must be **uninitialized**; `09` (248 B) validates through `indicate_area_model_get`. Verified (2,252 B). |
| `Set_tbl_efc*` trio | 0x3e8a10/0x3e8ce0/0x3e8e90 (168/184/176 B): index the EFC table at 0x4935c0 by `(a&0xffff)*8`, then the data array by `(b&0xffff)*4`; kind `0x02000000` entries are skipped only when 0x551403 bit 0 is set. Dispatch to `Set_single_package_effect` (or `_pos`/`_obj`) and `set_color`. The `_obj` kind needs `classOBJ_MODEL` in the signature. Assignment-in-condition is required. Verified (528 B). |
| `color_animation` family | 0x1788d0/0x178aa0/0x178b20/0x179d70 (120 B each) and 0x177830 (124 B): call `set_efc_set_color_animation(self, anm, sys ushort, flag byte, rgba)`, store the result in +0x20, then OR the base alpha from +0x90[8] or copy it when zero. The **first argument is `self`**, not the +0x90 pointer. Getters pass `self+0x98` and rgba 0; the particle getter uses sys +0x22 / flag +0xa9, generator-main +0x36/+0xa5; the setters use sys +0x2e / flag +0x95. `GENERATOR_SUB` reads sys/alpha from the MAIN object and copies `MAIN+0x20` in the zero case. Verified (604 B). |
| `EFFANIM::trans` / `DISPLAY_LIST::trans` | `EFFANIM` (0x3e5080, 248 B) gates on 0x4ea170 bit 28, then walks three 0x2c work slots calling `blt(i)` and running the m1c/m20 timer state machine (bit 23 aborts). `DISPLAY_LIST` (0x21eb10, 136 B) programs VIF1: `func_10ef60(0)`, `func_1024d8(0x10009000,0,0)`, clears 0x10009020, sets 0x1000e010=2, stores `this + no*0x150` to 0x10009030 and 453 to 0x10009000. The 0x150 stride reproduces MWCC's 8n/7n/28n/21n/336n chain. Verified (384 B). |
| gp-relative `.sdata` idiom | Declaring a global as `extern unsigned int DAT_004b1f54 __attribute__((section(".sdata")));` with `--defsym DAT_004b1f54=0x4b1f54 --gp 0x4b8a70` makes MWCC emit the retail `addiu reg,gp,offset` form. Unlocked `set_down_efc` (0x1b45e0, 112 B), `Set_chain_efc` (0x1cdf60, 172 B) and `main` (0x133670, 76 B). Buffers that must sit at a specific stack slot need the full declared size (16 bytes) even when only one byte is read. Verified (360 B). |
| gp tables and motion inits | `local_weapon_info_get` (0x28bfd0, 156 B) scans the six-entry `.sdata` byte table `DAT_004b0dd8` and calls `weapon_equip(w+2,w+3,w+4,table_byte)`; the table must be declared as an **array** (`extern signed char DAT_004b0dd8[]`) for the gp-relative `lb`. `MOTION_SPLINE::init` (0x243410, 188 B) uses `DAT_004b1bf8`; the float stores must be ordered 150/100/-100 so MWCC assigns `a2/a1/a0` as retail. Verified (344 B). |
| boolean returns need `opt_rebuild` off | `#pragma opt_rebuildconditionals off` plus `#pragma opt_rebuildlogicals off` stops MWCC collapsing `if (cond) return 1; return 0;` into a branchless `xor`/`sltu`. Write the failing cases as `break` so they share one trailing `return 0`: `flag_bit_test` (0x22df50, 128 B) and `coded_func08` (0x232420, 112 B). Verified (240 B). |
| DWARF line tables as source skeletons | The legacy `.line` tables are per-procedure and map every instruction back to the original source line; the DWARF 1 subprogram records give parameter names/types and local register numbers. `decomp/build/tmp/dwarf_lookup.py ADDR` prints both. For `set_base_color` this proved the body is exactly three one-line colour stores and that the original loop counter `i` lived in `t3`, so the remaining mismatch is an allocator tie, not a wrong statement shape. |
| `set_base_color` / `set_parts_base_color` near miss | 0x221630/0x2216c0 (136/104 B): `#pragma opt_common_subs off` reproduces the exact retail instruction multiset (three recomputed `(no*3)<<7` addresses and in-loop `cvt.s.w`), but the allocator puts `i` in `t4` (retail `t3`) and `r` in `f0` (retail `f2`); 22 words differ at the exact size. Every working compiler build, store order and `opt_*` perturbation lands on the same allocation. |
| EFC colour scaling / pl_common return placement | `Set_down_efc` (0x1ce230, 244 B) emits the correct signed `cvt.s.w` once the byte is cast through `(int)`, but MWCC folds away retail's four redundant `andi 0xff` masks (16 bytes short). `Pl_lockon_param_set` (0x159c70, 128 B) reaches 120 B/diff 10 and `Pl_lockon_ck` (0x15eaf0, 128 B) 128 B/diff 21 because the compiler hoists the failing path's `move v0,zero` into the first branch delay slot instead of retail's separate tail block; every `opt_*` perturbation leaves the layout unchanged. |
| `func_100218` clone synthesis | 0x100218 (8 B) is a tail-call thunk identical in shape to the verified `func_100290` except the callee (0x1002d0 -> 0x119458). `clone_synth.py` copies the seed source, applies `--replace`/`--defsym`, builds through the placement wrapper and reports the diff. The target is only 8-aligned while MWCC sections default to 16, so `SUBALIGN(8)` is required; the clone then matches exactly and adds C coverage. The range was already an asm `_exit` transcription, so the combined union does not grow. Verified byte-exact. |
| a bit mask to equip-id switch | `equip_weapon_id_get` (0x28c070, 160 B) returns -1 unless bit `idx` of the 16-bit mask at +0xcac is set, then maps indices 0/1/6/7/10/11 to the bytes at +0xcae/+0xcb1/+0xcb4/+0xcb7/+0xcba/+0xcbd. The bit test is `mask & (1 << idx)` (`sllv`). Cases are listed in ascending order so the reverse dispatcher emits retail's 11, 10, 7, 6, 1, 0 chain; a trailing `return -1` covers the default. |
| a turn gate with a shared zero | `Pl_turn_ck` (0x15e880, 160 B) rejects on a clear turn flag at +0x5d8, then on bit 0x10000 of +0x7ec or speed <= 2.0, then classifies the +0xb2 angle into 768-unit windows (second offset by +0x6bc and 2304). The first rejection keeps its own `b jr` (v0 already zero); the bit and float rejections must share a `ret0` label so the float test becomes `bc1t ret0` with `li v0,1` in the delay. Plain `return 0` statements duplicate the zero blocks (21-31 words off). Free function taking `classPLAYER *`. |
| a step gate with the same shared zero | `Pl_step_ck` (0x15e9c0, 152 B) accepts state 28 or clear 0xc0 bits, then requires bit 0x10000, forbids bits 0x00c00000 (note: `lui v0,0xc0` = 0x00c00000, not 0xc0000000), the byte at +0x4ca and state 3 at +0x4cc, and returns 1 only when +0x6b0 > 2.0. Same `ret0` label recipe as Pl_turn_ck, with the first rejection left inline. |
| lock-on / guard / stepwalk checks | The same shared-label recipe extends across the sibling checks. `Pl_lockon_ck` (0x15eaf0, 128 B): first rejection `goto ret0`, weapon failures share `ret1`/`ret2`. `Pl_guard_ck` (0x15ea60, 136 B): first `mAttribute & 0xc0` rejection stays inline, both weapon pointers are declared before the first test so their loads fill the branch shadow. `Pl_stepwalk_ck` (0x15e920, 152 B): adds the `mInput_move.Spd <= 2.0f` gate. `Pl_lockon_param_set` (0x159c70, 128 B): `goto ret0` after the flag==0 word store, shift-first operands `(rno << 8) + mRno0`. Verified (544 B). |
| attack dispatcher and kick/tuki commands | `Pl_attack_ck` (0x15e5f0, 252 B) switches on `mId`: the return variable must be **uninitialized** with `default: ret = 0;` (initialising it up front moves the dispatch and costs 16 B); case groups listed low-to-high (0-6, 3/10, 16-23) give retail's descending 23..16, 10/3, 6..0 chain. `cmd_kick` (0x15e110, 224 B) is one short-circuit `if (Spd < 9.0f || ABS(Dir_value_get(mDir - Dir_y)) < 1024) return 0;` with an `ABS` macro that evaluates the call three times; mask 0x60000. `cmd_tuki` (0x15e1f0, 228 B) is the same with `> 1024`, mask 0x20000 and weapon flag 0x2000000. The `Pl_lockon_param_set` call leaves a3 untouched, so a 3-argument alias bound to 0x159cf0 reproduces the call exactly. Verified (704 B). |
| run-state gate | `Pl_run_ck` (0x15eb70, 384 B) combines the mode-dependent vitals test (`mRno1 == 23 ? mVital <= 0 : mVital < mVital_max/2`), the `Spd <= 9.0f` and `mPad_on & 0xc00000` rejections, and two `ABS(Dir_value_get(mDir - Dir_y + 2048))` checks (first `>= 1024` returns 1, second `< 257` returns 2, otherwise ret0). The `+2048` belongs inside the call argument, and the `ABS` macro again gives the triple `jal` per check. Verified (384 B). |
| area-index table scan | `get_area_index` (0x1e6580, 96 B) probes `DAT_004603b0[0].id` through the absolute array symbol, so MWCC emits `lui at; lw` and only materialises the loop pointer after that compare. The loop walks the 8-byte struct with `q++`; `if (i == 256 \|\| q->id == 0xffff)` produces one shared `ret = -1` block. Keeping `area` direct (no `int a` local) keeps it in `a2`; writing `area == q->id` gives retail's `bne a2,a1`. Verified (96 B). |
| gold/item decrement | `item_sub` (0x219da0, 132 B) is member-array code, not pointer math: DWARF gives `int mGold[4]` at 0 and `unsigned char mItem[4][256]` at 16. Writing `if ((unsigned int)mGold[admn_id] >= num) mGold[admn_id] -= num; else mGold[admn_id] = 0;` fixes the unsigned `sltu` compare and retail's block order (`bnez` to the zero store, subtract in the delay slot). The member form also makes MWCC reuse the masked `admn_id` in `t0` in both branches and the shared `mItem[admn_id][no]` return. Verified (132 B). |
| gold/item increment | `item_add` (0x219e30, 252 B) is the sibling: `no == 3` adds `num` to `mGold[admn_id]`, `no == 4` adds `num * 16`, both capped at 99999 (0x1869f); otherwise it adds `num` to `mItem[admn_id][no]` and clamps to `Item.mItemAttribute[(unsigned char)no].Max_num` (global classITEM at 0x4bda00, 8-byte ITEM_ATTRIBUTE records). The unsigned-char cast on the table index is what emits the `andi ...0xff` before the *8 stride. Verified (252 B). |
| two-expression work allocations | `classTEX_FIX::init` (0x2767e0, 112 B) and `classTEX_ANM::init` (0x2e86b0, 128 B) allocate from the global classHEAP `Heap` at 0x4bd6c0 and clear with `Clear_mem`. Writing the malloc size as a shift/literal (`work_num << 4`, `work_num * 12`) but the clear end as `work_num * sizeof(TEX_FIX_WORK)` / `sizeof(TEX_ANM_WORK)` stops MWCC from CSE-ing the two sizes: it keeps the raw `work_num` in `s0` across the malloc call and recomputes the second size, which is exactly retail's `sll a1,s0,4` / `sll v0,s0,4` (and the *12 pair for TEX_ANM). classTEX_ANM embeds classTEX_FIX at offset 0, so its init first calls `mTex.init(pModel, work_num)`. Verified (240 B). |
| virtual-slot state leaves | `emf4_move_r2_wait` (0x39e700), `emf4_move_r2_rot` (0x39e5d0) and `emf4_move_r2_wep_wait` (0x39e470) are 128 B each and identical except the state-0 motion id (3101 / 3098 / 3089). They switch on `classEMNPC_EX::mRno3` (+0x17); state 0 calls `mpMotion_spline` (classMOTION_SPLINE* at +0x21c) slot **+0x10** with `(id, 0)` and increments the state, state 1 calls slot **+0xc** with `(0)`. CodeWarrior's vtable puts the first virtual at +0x8, so a three-virtual class (`v0(); v1(int); v2(int,int);`) gives retail's `lw t9,0xc/0x10(t9)` exactly. Listing the two virtuals as 5 slots overshoots by 8 bytes. The same recipe covers `emf4_move_r2_run` (0x39e650) and `emf4_move_r2_wep_run` (0x39e3c0), which first call `Dir_get`/`Dir_move` on the +0x90/+0x98/+0x9a0/+0x9a8 floats and +0xb2 short, then issue id 3105/3088 with arg 64; `emf4_move_r2_wep_free` (0x39e320) uses id 3090 with arg 0x40040 and sets bit 1 of the +0x20 64-bit word when its state-1 virtual returns non-zero; `emf4_move_r2_down` (0x39e4f0) adds a four-state ladder (id 2253 then 3118 with 0x40040). `emf4_think_return` (0x39e780) extends the same unit with a four-state bow-return machine: state 0 seeds the target floats 97250.0f/102390.0f, state 1 runs `Dir_get`/`Dir_move` and tests the `Dir_move` result against 16 (always true), state 2/3 compare `Vu0_distance(&em->m90, &free->m0) < 10.0f` and reseed 97250.0f/103500.0f or clear the state. The +0x90/+0x98 floats have a 4-byte hole between them. Verified (1,436 B total for the emf4 set). |
| durability scaling | `Emnpc_damage_durability_calc` (0x24b230, 152 B) returns `dmg` unchanged unless `classEMNPC_CORE::mGroup` (+1) is 1 or 2 and `mpDurability_tbl` (+0x7e0) is non-zero. The weapon type is the low nibble of the top byte of the 64-bit `mDamage_ex_attr` (+0x460); the mask must be written before the shift (`(attr & 0x0f00000000000000UL) >> 56`), or MWCC emits the shift first. The result scales `dmg * durability[wep_type - 1] / 100` (durability[] at +4 of the 20-byte EM_WEP_DURABILITY_TBL, so the source index is `wep_type - 1`). The group test is ordered 2 then 1. Verified (152 B). |
| bow-supply gate with a rematerialised free pointer | `em43_bow_supply_ck` (0x3688a0, 160 B) reads `EM43_FREE` from `classEMNPC_EX::mEmnpc_free` (+0x9a0): `atk_ban_timer` (+0x38) decrements when set; bit 2 of `reaction_allow_flag` (+0x50), bit 1 of `pParent->mFree2` (+0x1a) and a non-zero `mpWeapon[0]` (+0x51c) are required. The three failures must share one `ret0` (goto), or MWCC emits three `move v0,zero` blocks. The `old_rno1` (+0x46) load is `lbu` off `pEm` directly, while the `old_rno2` (+0x47) stores use a second pointer local `pFree2` assigned after the checks; that is what puts retail's `addiu a1,a0,2464` in the `beq` delay slot. Success stores old_rno1=1, action_flag(+0x45)=0 and rno0..rno3 (+0x738..+0x73b) = 9/0/0/0. Verified (160 B). |
| parent free-bit scan | `em43_parent_ck` (0x364230, 192 B) returns the first position whose bit is **clear** in `pParent->mFree1` (+0x19), or -1. The range comes from `mSub_type` (+0x11): 0..2, 3..3 or 4..4, with the same `daddiu` narrow-local switch as `em2e_bird_num_ck`. `pParent` is assigned before the switch so its load fills the first branch delay. Null parent, empty range and loop exhaustion share one `ret: return -1;`; separate returns duplicate the `li -1`. The loop continues while the bit is set (`bnez` to the increment) and returns `(signed char)i` on `bit == 0`; the `(unsigned char)` cast on the shift keeps retail's redundant `andi 0xff`. Verified (192 B). |
| com-damage death step | `Emf3_damage_com_damage` (0x3bbf20, 120 B) switches on `m17` (+0x17). State 0 calls `com_damage_move(pEm)`; when non-zero it calls `frame_add_set(mpMotion_spline(+0x21c), 0, 0)`, clears `m4cd` (+0x4cd) and `m4c9` (+0x4c9), then calls `damage_quit(pEm, 0)`. Both byte clears must precede `damage_quit`; retail schedules +0x4c9 into the `jal` delay slot and +0x4cd just before the argument setup. State 1 is empty. Verified (120 B). |
| bit-table move gate | `em0f_move` (0x3c83a0, 136 B) tests bit `mSub_type(+0x11) + 0x58` of the global bit table at 0x552230. Set: clears `mMuteki_flag` (+0x4cd) from -1 to 0 and ORs 1 into the 64-bit `mCondition` (+0x20). Clear: `mMuteki_flag = -1` and `mCondition |= 0x20000000`. The load and mask must be separate 32-bit locals (`unsigned int word = DAT[idx >> 5]; unsigned int mask = 1 << (idx & 31);`), which gives retail's `lw` + `sllv` and keeps them in v1/a1; a combined expression reorders, and `1UL` turns it into `dsllv`/`lwu`. Verified (136 B). |
| battle-select tier scan | `get_battle_select_num` (0x3f7060, 136 B) counts `Configdata.mRank_data[ii][id].mClear` over `battle_select_tbl` (0x494250, `_BATTLE_SELECT_TBL[30]`, negative-id sentinel) for the four tiers. The tier test is `difficulty != ii && difficulty >= 0` (continue): the compiler compares the sign-extended difficulty against the ii counter in a3, so `difficulty == ii` selects that tier and a negative difficulty scans all four. `Configdata` is at 0x551400; `mRank_data` is `_RANK_DAT[4][48]` at +0x20 (8-byte elements, `mClear` at +5). Verified (136 B). |
| PRNG character timer | `omc1_move00` (0x3fc910, 152 B) advances `mRno3` and draws `mTimer0 = (r & 0x1f) + 0x30` from the 32-bit LCG/XOR state at 0x4ec270: `r = ((x << 1) + (x >> 31) + 1) ^ 0x873ca9e5; x = r;`. The local `r` is required for store forwarding - re-reading the global makes MWCC reload it - and `<< 1` (not `* 2`) gives retail's `sll`-then-`srl` order. State 1 post-decrements `mTimer0` and, on zero, sets `mRno2 = 1` and `mRno3 = 0`. Verified (152 B). |
| repeat-rate scan | `classPAD::repeat_read` (0x12d320, 152 B) scans bits 0..23 of `PAD_DATA::On`/`Trg`. On clear: `PAD_REPEAT::Timer[i] = Start`; on+trg: `rep |= mask`; on-only: `Timer[i]--` and on zero `Timer[i] = Next`, `rep |= mask`. Writing the positive `if (on & mask) { ... } else { Timer = Start; }` puts the Start path out of line (retail's `beqz` to 0x12d390) and keeps the loop counter in a3; the inverted `(on & mask) == 0` form rotates the branches and costs 21 words. The timer decrement must be a reload (`Timer[i]--; if (Timer[i] == 0)`) so MWCC emits the second `lbu`. Verified (152 B). |
| custom input remap | `classPAD::custom_read` (0x12d270, 172 B) saves `pCustom->Old = pCustom->On`, then for each of `PAD_CUSTOM_INFO::Regist_num` entries ORs `Output[i]` into the out_on/out_trg/out_rep/out_chg accumulators whenever the corresponding `Data.On/Trg/Rep/Chg` bit is set in `Input[i]`, and writes the four results back to `PAD_CUSTOM::On/Trg/Rep/Chg`. Load Input before Output (retail's a1 then a2 in the branch delay); the four in_* masks are hoisted before the loop. PAD_WORK places Data at 0xc0, Custom at 0xe4, Custom_info at 0xf8; PAD_CUSTOM_INFO is Output[32], Input[32], Regist_num at 0x100. Verified (172 B). |
| pad init | `classPAD::init` (0x12e010, 208 B) calls `scePadInit(0)`; anything but 1 prints the retail string at 0x498af0 (`"\nscePadInit() failed !!!\n"`) and returns. Otherwise it zeroes five 508-byte `PAD_WORK` records at +0x500, then sixteen 60-byte `VIRTUAL_PAD_WORK` records at +0xeec: PAD_DATA (36 B) and PAD_CUSTOM (20 B) zeroed, analog centres Rx/Ry/Lx/Ly (+0x14..+0x17) set to 0x80. Referencing the failure string through the retail symbol (`DAT_00498af0=0x498af0`, `lui 0x4a` + `addiu -0x7510`) is what fills the beq delay. Verified (208 B). |
| vibration list fill | `classPAD::vib_list_set` (0x12cf00, 248 B) fills one of eight `PAD_VIB_LIST` records (8 B: Be_flag, padding, Value, Add, Timer). `start = start_value << 8`, `end = end_value << 8`, `add = time ? (end - start) / time : 0`. First pass takes the first `Be_flag == 0` slot; otherwise a second pass picks the smallest `Timer` (min starts at 32767, min_no at -1) and overwrites it. Two ordering details: each fill writes Value, Timer, then Add (Add lands in the branch delay), and the second pass assigns `pList = pList_top` before min/min_no so the move precedes the `daddiu`/`li` pair. Verified (248 B). |
| spline attribute prepare | `classMOTION_SPLINE::prepare` (0x242860, 156 B) clears bit 3 of `SPLINE_MOTION_WORK::Attr` (+0x2dc) for each of `mMotion_work_num` (+0x1f4) works, then bit 0 of `IK_WORK::Attr` (+0xe0) for each of `mIk_num` (+0x1f5) 256-byte IK records, and finally bit 2 of `classMOTION_BASE::mCommon_attr` (+0x34). Do not add an outer `if (mMotion_work_num != 0)`: the for-loop precheck is the only entry test and an extra if duplicates it as beqz/sltu. Struct sizes are load-bearing: SPLINE_MOTION_WORK is 816 bytes (t1 += 0x330) and IK_WORK is 256 (t0 += 0x100). Verified (156 B). |
| ctrl33 list lookup | `ctrl33_move_init` (0x3e8850, 112 B) calls `DAT_004e69e0.list_search(2, 46, 0, 0)` and stores the result's +4 word (or 0) into `classCTRL::mFree[0]` (+0x3b0), then increments `mRno1` (+0x15). `pFree` must be computed before the call: that keeps 0x3b0 live across it, so MWCC saves s0/s1 and puts `addiu s0,s1,0x3b0` in the jal delay. Computing it after the call folds it into a0 and gives 100 bytes. Verified (112 B). |
| jump-table getter | `Human_move_rot_spd_get` (0x2542d0, 80 B) switches on `classEM_CONTROLLER::mpParam->m14` (+0xb54, +0x14): `{0,2,3,4,5,6,10}` return m664 (+0x664), `{1,7,8}` return m666 (+0x666), `{9,default}` return 0. The case bodies are compiler-generated jump-table labels; retail's table is at 0x49fd10, so the build must pin `.rodata` there (`build_function.py --rodata 0x49fd10`, also passed through `register_function.py`). Without it MWCC emits the table after `.text` and the two base-address words differ. Verified (80 B). |
| analog dead-zone scaling | `classPAD::analog_get_sub` (0x12cd40, 360 B) reads the left (Lx/Ly, +0x16/+0x17) or right (Rx/Ry, +0x14/+0x15) pair of `mPad_work_virtual[no]` (+0xeec, 60-byte stride) and recentres at 128. Each axis then scales through the dead zone `free`: `x > free -> dankai*(x-free)/(127-free)`, `x < -free -> dankai*(x+free)/(128-free)`, else 0. The 127/128 asymmetry is retail's; the three-way test with `short` parameters reproduces the beqz-delay threshold load and the per-arm `dankai` rematerialisation. Verified (360 B). |
| pad input accumulator | `classPAD::input_data` (0x12c830, 392 B) adds/subtracts `add_num` while `key_ck & up_key`/`down_key`, then clamps or wraps into [num_min, num_max]: underflow uses `num_max + (now-num_min)` and overflow `num_min + (now-num_max-1)` when flag bit 0x10 is set, else the respective bound; flag bit 1 clamps. `key_ck` is `Data`/`Custom` `On`/`Trg`/`Rep` selected by flag bits 0 and 2..3; both third cases are **Rep** (Data +0x10, Custom +0xc). Direct `mPad_work_virtual[pad_id]` indexing per arm is required - a shared pointer local CSEs the pad_id*60 computation, while retail re-materialises it in each branch delay. Verified (392 B). |
| raw pad frame decode | `classPAD::data_read` (0x12d3c0, 652 B) reads a 256-byte frame through 0x275630 (`Socket_no >> 2`, `Socket_no & 3`) and fills `PAD_DATA`. `on = (rdata[3] << 8) | rdata[2]` is complemented unconditionally (`^0xffff`) after the frame is read; Ability bit 0 + Input_attr bit 0 clear selects analog decoding from rdata[4..7], with direction bits 0x01000000/0x00400000 (Rx), 0x00200000/0x00800000 (Ry), 0x00100000/0x00040000 (Lx), 0x00020000/0x00080000 (Ly) set when the axis leaves `128 -/+ Analog_cross_free`; otherwise Rx..Ly are centred at 0x80. Ability bit 2 + Input_attr bit 2 clear copies rdata[8..19] into Lr..R2, else zeroes those twelve bytes. Finally `Trg = on & ~old`, `Chg = on ^ old`, `On = on`, `Old = old`. The dead-zone thresholds must stay inline: MWCC CSEs `128 - cross_free` before the first test (a3) and rematerialises `cross_free + 128` into every branch delay (t0 = the loaded byte); naming either as a local swaps t0/a3 and costs 10 words. A failed read memsets Data/Custom, centres the analog bytes and returns. Verified (652 B). |
| vibration list service | `classPAD::pad_vib` (0x12d650, 396 B) services `PAD_WORK::Vib` (+0x38) when Ability bit 1 is set and Input_attr bit 1 is clear. It sets `profile_data` (0x4b1b80) = 3, then walks the eight `List_small` (+6) and `List_large` (+0x46) records: `Timer--`, clear `Be_flag` at zero, `Value += Add`, remember the largest `Value`; writes `calc_data[0/1]` (0x4b1b84) as `max >> 8`. For the primary pad (`Virtual_pad_no == 0`) it shifts `vib_now` (0x4b1b90) into `vib_old` (0x4b1b98), loads the new values, zeroes `calc_data[1]` when `vib_old[0] != vib_now[0]`, copies to `vib_data` (0x4b1b88) and calls the actuator writer 0x275d48. The five statics are gp-relative and need `--gp 0x4b8a70`. Locals must be created pointer-first (`PAD_VIB_LIST *p` before `max` and `i`); other orders rotate three loop temporaries and cost 32-45 words. Verified (396 B). |
| follow-up-hit gate | `emfa_oiuchi_ck` (0x408e90, 168 B) requires mEmnpc_free[0x16] (pEm+0x9b6) set, `EMFA_FREE::m14` zero, the +0x514 snapshot non-null and bit 3 of its +0x30 word set. It then clears the flag, writes state {31,0,0,0} at +0x738..+0x73b, and reloads m14 from the 0x4ec270 LCG/XOR (`r = ((x << 1) + (x >> 31) + 1) ^ 0x873ca9e5; m14 = r % 180 + 240`), returning 1. The guards are one short-circuit `&&` chain: four separate early returns make MWCC emit a private match-zero block per guard (200 B). mEmnpc_free is `unsigned char[96]` at +0x9a0 (retail uses lbu) while m14 goes through the EMFA_FREE cast. Verified (168 B). |
| turn gate | `emfa_turn_ck` (0x408f40, 156 B) calls 0x131c80(pEm+0xb2 short, pFree->mc, 512) after checking the +0x514 snapshot. When the 16-bit result is non-zero and pFree->m17 (+0x17) has bit 1, it clears that bit, clears mEmnpc_free[0x16] and sets state {3,0,0,0}, returning 1. The m514 check is a separate early return; result and flag tests share a `&&` failure block. EMFA_FREE::m17 must be declared to keep m18 at +0x18. Verified (156 B). |
| weapon durability gate | `emfa_wepdd_ck` (0x4012b0, 212 B) requires pEm->mpWep (+0x51c) non-null with type byte +2 == 221, then sets a bool result from either `m382 <= m380 / 2` (mode byte 0x4be304 == 3) or `m382 < 7681` (otherwise). A true result returns early when mLife (+0x382) <= 10, else calls 0x1a20c0(pWep, 1, 10); false calls it with mLife_max (+0x380). The mode dispatch must be a switch (retail's beq/`b` layout) and result must be `bool` (daddiu assignments, beqz test); the early-out must read `<= 10` so slti writes at. Verified (212 B). |
| weapon change state | `emfa_wep_chg_ck` (0x409500, 264 B) advances mEmnpc_free[0x19] from the low two bits of the 64-bit weapon word at +0x4e8: state 0 maps 1->state1 and 3->state2; state 1 maps 3->state2 (and null weapon->state0 with result 1); state 2 maps 1->state1 (null weapon->state0). The outer dispatch is a switch listing cases 0,1,2: MWCC probes 2,1,0 and places bodies ascending, matching retail (an if-chain probes the same but inlines every body, 40 B shorter). State 0 and 2 inner tests are switches too; state 1 stays an if (a switch there costs 280 B). pFree must be declared before pWep so it lands in t0. Verified (264 B). |
| two-state move starter | `emfa_move_step` (0x4088b0, 304 B) sets condition bit 1 at +0x20, then state m73a==0 clears pFree->m17, picks motion 6/7/8 from m739 via a switch, runs 0x1b6aa0/0x1b6e60, plays `mot_no | 0xa00` with blend 64 through the third spline virtual (+0x10) and advances m73a; state 1 returns 1 when the second virtual (+0xc) is non-zero. Otherwise Dir_move(&mB2, pFree->mc, 96) runs and 0 is returned. Verified (304 B). |
| shield tackle starter | `emfa_move_shield_attack_tackle` (0x403010, 292 B) sets condition bit 0x40000000 and byte +0x651. State 0 clears pFree->m17, sets bit 31 of the condition, calls 0x1b9b10(pEm, 2, 10) and 0x1b6e60(pEm, 4, 183), plays motion 0xaff blend 64, advances m73a. State 1 returns 1 on a non-zero second virtual. Otherwise 0x1b9920 runs, and Dir_move(&mB2, mc, 96) runs unless bit 23 of 0x23e470(spline, 0) is set. The two condition bits intentionally differ: 0x40000000 is a 32-bit lui+or, 0x80000000UL is li 0x8000 + dsll 16. Verified (292 B). |
| spear rush starter | `emfa_move_spear_attack_rush` (0x403800, 316 B) is the same template with 0x1b9b10(pEm, 1, 13), the 0x1b6aa0/0x1b6e60 pair feeding the next state, motion 0xa58 blend 64, Dir_move blend 64, and an extra 0x23e230(spline, 0, 0) on the state-1 success path before returning 1. Verified (316 B). |
| turn starter | `emfa_move_turn` (0x407b70, 312 B) sets condition bits 0x40000000 and 1 in two separate statements (retail keeps two ld/sd pairs). State m73a==0 picks motion 6 when pFree+8 < 500.0f else 5, runs the 0x1b6aa0/0x1b6e60 pair, plays `mot_no | 0xa00` blend 64 and advances m73a; state 1 returns 1 on a non-zero second spline virtual. Otherwise Dir_move(&mB2, mc, 96) runs unless bit 23 of 0x23e470(spline, 0) is set. Verified (312 B). |
| avoid starter | `emfa_move_avoid` (0x4079d0, 404 B) sets condition bit 1, then state 0 clears pFree->m17 and dispatches m739 0..3: 0 draws the 0x4ec270 LCG/XOR and when the low bit is set calls se_call(0x28fa0900, pEm, pEm+0x90, 0, 0, 0), then sets +0x4cd = 20 and motion 226; 1/2/3 select 6/7/8. The 0x1b6aa0/0x1b6e60 pair runs, motion `|0xa00` blend 64 plays and m73a advances. State 1 calls 0x23e230 and returns 1 on a non-zero second virtual. `mot_no = 226` must precede the se_call so its li fills the beqz delay and the m4cd store fills the closing b delay. Verified (404 B). |
| demo font setter | `Colosseum_demo_font_set` (0x400210, 120 B) allocates a classCTRL through the WORK_MAN at 0x4e69e0 (type 12, id 58) and fills id (+0x18 byte), time (+0x270 short) and arg0 (+0x3b0 word) before returning it. The WORK_MAN address must be passed as a symbol (`(unsigned int)DAT_004e69e0`), not the literal: MWCC emits retail's `lui a0,0x4e; addiu a0,a0,0x69e0` and the zero-argument moves schedule into the prologue slots. Verified (120 B). |
| light active flag | `classLIGHT::set_active` (0x226660, 160 B) takes `(unsigned int no, bool f)` (the retail symbol ends FUib; `if (f)` tests a2 directly while `unsigned char`/`f != 0` adds an andi 0xff). With mpData (this+0xc84) non-null and `no < mpData->list.num`, the true arm clears bit 0 of `list.pLight[no]->attr` and, when bit 2 is set, uses `color_no` to reach `pAnm->pColor[color_no]` and zero the short at +8; the false arm sets bit 0. No local caches mpData; retail reloads it after each flag store. Verified (160 B). |
| light record create | `classLIGHT::create` (0x226a00, 196 B) scans the 32 96-byte `LIGHT_WORK` records for a zero id, memsets it, assigns `id`/`pri` and appends it to `mList.pLight` at the old count (`mList.num++`). The byte at +0 is a **3/5-bit bitfield pair** (`unsigned char id : 3; unsigned char group : 5;`) — DWARF lists both members at offset 0. `p->id != 0` then gives `lbu`+`andi 7` and `p->id = id` gives retail's exact lbu/`li -8`/`andi 7`/and/or/sb store; a manual `(group & ~7) | (id & 7)` leaves a four-word register permutation, and testing `group` adds the dsll32/dsrl32 high-bit extraction. Verified (196 B). |
| motion-set dispatchers | `em29_mot_set` (0x314d70), `em22_mot_set` (0x35fd70) and `em47_mot_set` (0x3d0e80), 140 B each, share one body: `0x23e2d0(mpMotion_spline, 0)`, then a switch on id with cases 0..24 (em29) or 0..28 (em22/em47) where only case 0 plays `hfrm << 8` with `attr` through the third spline virtual (+0x10). MWCC emits a 25/29-entry jump table; each must be pinned at its retail address (`--rodata 0x4a1080 / 0x4a1f90 / 0x4aef40`). All three verified (140 B each). |
| BGM volume setter | `Cms_SetBgmVolume` (0x27da90, 140 B) stores vol at 0x5246ba, takes the 0x524668 lock, retries `0x112c28(&DAT_00526960, 0x50000, 0, &DAT_00524670, 76, 0, 0, 0, 0)` up to five times (stopping on a zero result), then releases the lock. The buffer addresses must be symbols for retail's lui/addiu pairs; the 9th argument becomes `sd zero,0(sp)` in the jal delay. Verified (140 B). |
| display-list reset | `classDISPLAY_LIST::reset` (0x21ec60, 140 B) runs `Dma_ot_init` over the selected 336-byte QWORD OT (21 entries) and points the 20 `mpEntry_point` slots at consecutive QWORDs. `mDisplay_list` is `QWORD[2][21]` with a 16-byte QWORD (declared as two 64-bit words); using 64-bit halves makes the wb_id stride 168 instead of 336. The `for (i = 0; i < 20; i++)` loop is unrolled five-wide. Verified (140 B); c_display_list.cpp is now complete. |
| particle primitive entry | `classPARTICLE::prim_entry` (0x3b9e50, 140 B) ignores headers whose num (+0xc) is zero, clears the two link words, appends the header to the this+4/this+8 list, sets dspl_lv (+9) = 12, calls 0x3ba1b0(this, pHeader, 1), sets type bit 7 (+8) and stores depth at +0x38. Verified (140 B). |
| snow effect setter | `Set_snow` (0x2b2070, 136 B) allocates through `classEFC_SYS_COMMON::call(DAT_004e7490, 0x100140003UL)`, then sets +0x90 = flag, +0x10 |= 0x21, +0x20 = 0x5f4f4f4f, clears +0x12/+0x13/+0x2c and +0x24, and returns 1 (0 on allocation failure). The positive `if (pEfc != 0) { ...; return 1; } return 0;` form is required; an early `if (pEfc == 0) return 0;` bnez-es around the body and loses 8 bytes. The request is a 64-bit constant (li 1 + dsll32, lui/ori 0x140003, or). Verified (136 B). |
| code address lookup | `classEM_CTRLCODE::code_adr_get` (0x2318b0, 136 B) looks up an EMC_INFO through the global `classEM_CTRLCODE_MAN` at 0x523bd0: type != 0 calls info_search_by_prog_id, type == 0 calls info_search_by_file_id. On success it copies info+0x14..0x20 into this+0x14..0x20 and returns 1; otherwise 0. The manager global must be a symbol so the member call's this is lui/addiu. Verified (136 B). |
| EMC read tick | `classEM_CTRLCODE::emc_read` (0x231480, 136 B) switches on `0x22e890(this)`: status 0 processes the current EMC_THREAD_WORK (+0x5c4); a non-zero read_depth (+5) decrements a positive depth, sets status (+4) = 4 and returns 3; a zero depth clears status and returns 0. Status 1 and all others return unchanged. The depth test needs a local `int depth` plus `(signed char)depth > 0` to reproduce retail's redundant dsll32/dsra32 pair; the signed-char member alone compares without the extension (128 B). Cases 0 and 1 make MWCC probe 1 then 0 with the zero arm out of line. Verified (136 B). |
| data table lookup | `classEM_CTRLCODE::data_table_head_adr_get` (0x22d820, 176 B) resolves a table pointer from `mpEmc_code_adr[3]` (prog_id == -1) or `info_search_by_prog_id(prog_id)->pCode_adr[3]`, reads the count word and scans 16-byte `EMC_DATA_TABLE_HEAD` entries for a matching u16 id. The scan is `if (table_num-- != 0) { do { ... } while (table_num-- != 0); }`; the post-decrement test is what puts the countdown in the precheck's beqz delay and the `move v1,a0` copy before the branch. Verified (176 B). |
| EMC init tick | `classEM_CTRLCODE::emc_init_exec` (0x2317d0, 200 B) returns -1 when `mpEmc_code_adr[0]` is null; otherwise it points mpCurrent_thread at the inline `mEmc_thread_work`, clears status/read_depth/sleep_timer, chains `pCode_top_adr = pRead_adr[0] = mpEmc_code_adr[0]`, zeroes the thread_id union and sets read_program_id = -1, then runs emc_read's status switch. Do not keep a `pTh` local: direct `mEmc_thread_work` member accesses put `move s0,a0` in the bnez delay and the addiu after the branch; a pTh local keeps the block address in a1. Verified (200 B). |
| EMC main loop | `classEM_CTRLCODE::emc_main_exec` (0x231720, 172 B) adds the per-frame deltas m628/m62a into m624/m626, clears m5cb, calls `ext_00231510(this, 0)` when m63b is clear (else clears m25), then runs up to 256 iterations of `ext_00231510(this, m5c8)`. A non-2 result clears m63b and returns that status; exhausting the loop clears m63b and returns -1. `loop_cnt = 256` is scheduled into the first bnez delay; the `while (loop_cnt != 0) ... loop_cnt--` form reproduces the bnez loop and the -1 tail. Verified (172 B). |
| model work set | `classEM_CTRLCODE::model_work_set` (0x22dd60, 204 B) allocates a classOBJ_MODEL through the WORK_MAN at 0x4e69e0 from the core bytes +1..+4, copies free0..free3 into +0x18..+0x1b, calls 0x16e8e0(WORK_MAN, pObj, pTbl), and for type 1/2 stores ctrl_type (+0x1c) as a byte at +0x10 and ctrl_attr (+0x20) at +0x710. The type test must be `switch (m1) { case 1: case 2: ... }` (two `beq`s to the shared body); `m1 == 2 \|\| m1 == 1` short-circuits with a `bne` and loses the closing branch. The WORK_MAN must be passed as the symbol pointer, not an int cast, so it is rematerialised per call instead of cached in s2. Verified (204 B). |
| EMC data get | `classEM_CTRLCODE::data_get` (0x22d690, 392 B) resolves the data base from `mpEmc_code_adr[3]`/`info_search_by_prog_id(prog_id)->pCode_adr[3]`, calls the table scan, bounds-checks `data_id < entry->size` (+4) and returns the byte at base+entry->offset (+8) or a signed short. The helper must be defined in-class so MWCC inlines it without emitting a second function ahead of `data_get`; after the type test the pointer advances in place (`pData += data_id; return *pData;` / `pData += data_id * 2; return *(short *)pData;`), and the `pData = pDat_adr + pHead->offset` temporary must sit before the size check so the offset load is hoisted and the add fills the bnez delay. Verified (392 B). |
| EMC main core | `classEM_CTRLCODE::emc_main_exec_core` (0x231510, 496 B) gates on `mpEmc_code_adr[1]`, `thread_id < 8` and the thread mask, then runs the per-thread status machine (0 init, 1 sleep timer, 2 return 1, 3 resume, 4 clear) followed by the shared `0x22e890` status switch. Case 1 needs a 32-bit `sleep` temp (`sleep--; pTh->sleep_timer = sleep; if ((short)sleep != 0) return 1;`) so MWCC reuses the value with the dsll32/dsra32 short re-extension instead of reloading. Verified (496 B). |
| long value size test | `classEM_CTRLCODE::value_size_test(long, long, int)` (0x22e140, 344 B) normalises v0/v1 by term bits 0x80/0x40 and compares on term & 0x3f (==, !=, >, >=, <, <=, bitmask tests). The negates must be ternaries (`v0 = v0 < 0 ? -v0 : v0;`); the nested if form loses the out-of-line `b join; dnegu; join: nop`. Each case is `if (cond) return 1; break;` with a shared trailing `return 0`; the dense jump table is pinned at 0x49f440 with `--rodata`. Verified (344 B). |
| float value calc | `classEM_CTRLCODE::value_calc(float, float, int)` (0x22e3c0, 232 B) is +, -, *, / for ope 0..3, 0.0f for 4..8, |v0| for 9, (v0*v1)/100.0f for 10 and (v0*(100.0f-v1))/100.0f for 11. Cases 4..8 must be explicit labels on a shared `return 0.0f;` so MWCC emits the dense 12-entry table (pinned at 0x49f4a0) instead of a compare chain. Verified (232 B). |
| long value calc | `classEM_CTRLCODE::value_calc(long, long, int)` (0x22e4b0, 348 B) is the integer twin (+,-,*,/,&,|,^,~v0,v0&~v1,|v0|,(v0*v1)/100,(v0*(100-v1))/100) with every result truncated to the int return type; the 64-bit multiply/divide go through `__muldi3` (0x129ae0) and `__divdi3` (0x129b58). Case 9 needs the ternary form; the dense table is pinned at 0x49f4d0. Verified (348 B). |
| reg value size test | `classEM_CTRLCODE::reg_value_size_test` (0x22dfd0, 360 B) reads two registers with `read_reg(this, &ival, &fval, reg)` and dispatches to the long or float `value_size_test` overload by the returned type pair. Both float calls target 0x22e2a0 (the float overload), not value_calc; `(float)ival` uses `__floatdisf` at 0x12b410. Verified (360 B). |
| float value size test | `classEM_CTRLCODE::value_size_test(float, float, int)` (0x22e2a0, 280 B) mirrors the long comparison table with c.eq.s/c.le.s/c.lt.s. Cases 6..9 must be empty `break;` labels: they extend the table span to 10 while pointing at the trailing `return 0` (a `return 0;` body creates a second zero block; omitting them shrinks the bound to 6). Table pinned at 0x49f470. Verified (280 B). |
| register write | `classEM_CTRLCODE::write_reg` (0x22e610, 244 B) is the 42-entry jump table (`0x49f500`) writing ival/fval into the 16 integer and 16 float free registers at +0x5e4, the result/timer/function-result fields, the message-disable byte and the resume flags; 33/34 are no-ops and other ids call `mpReg_write_prog_adr` (+0xc). The float store needs a raw byte address: `int n = id - 16; *(float *)((char *)mFree_reg.f + n * 4) = fval;`; array indexing folds the offset into the dispatch's scaled id and `id & 0x0f` emits andi. Case 41 needs a `&mEmc_thread_work[mEmc_run_thread]` pointer local so the final address is `addu a0,v1`. Verified (244 B). |
| register read | `classEM_CTRLCODE::read_reg` (0x22e710, 372 B) is the 41-entry twin (`0x49f5b0`): 16 int and 16 float free registers, the result register, a pseudo-random case 33, the timer/result shorts and the message-disable byte, returning 1 for int and 2 for float. The float load needs `int n = id - 16; *pFbuff = mFree_reg.f[n];` to block the fold. Case 33 is a chained assignment `*pIbuff = DAT_004ec270 = ((seed << 1) + (seed >> 31) + 1) ^ 0x873ca9e5;` so the stored value is reused instead of reloaded. Verified (372 B). |
| ladder check | `Pl_check_ladder` (0x167010, 108 B) returns 0 unless the player state byte at +0x16 is 2 or 3 and the +0x7f4 word has bit 0x200000; on success it rewrites the +0x14 state word as `low_byte + 0x1003d00` and calls `Pl_damage_result_check_sub(pPl, -1)`. The guard must be `v > 1 && v < 4` with an int temp: `v >= 2` shifts the byte to v1 and the predicate to v0. Verified (108 B). |
| lockon bow wait | `Human_wait_lockon_bow` (0x255ba0, 112 B) asks `com_task_dst_pos_calc` for the target position and, on status 1, sets pEm->m4f5, computes `Dir_get(pEm->m90, pEm->m98, tg_pos[0], tg_pos[2])` and calls `Dir_move(&pEm->mB2, (short)tdir, 128)`. The guard must be `switch (call()) { case 1: ... }`; the early-return form inverts the branch. Verified (112 B). |
| em02 knife jump30 | `em02_atck_knife_jump30` (0x259c40, 116 B) calls the second virtual method of pEm->mpMotion (+0x21c) with 0; on non-zero it runs `frame_add_set(0,0)`, increments pCtrl->m631 and calls `Human_action_end`. A real two-virtual class is needed: MWCC places the first virtual at vtable+8 and the second at +0xc, which is retail s `lw t9,0(a0); lw t9,12(t9); jalr t9`. Verified (116 B). |
| fade check | `classFADE_TASK::fade_check` (0x21e8e0, 104 B) returns 0 unless the fade system at 0x4bd720 answers mode 3 and m8 bit 0 is set, then returns `(m8 & 2) ? 0 : 1` (branchless sltu/xori/andi). Both guards are early returns. Verified (104 B). |
| motion event init | `classMOTION_EVENT::init` (0x23d7b0, 136 B) stores the gp-relative MDR_MAN lookup in the base mpLmq (+0x38), runs base_init(), clears the 64-word derived work array and sets the 1.0f rate reversals and the init flag. The clear loop needs `unsigned int i` for `sltiu`; the MDR_MAN global is declared in .sdata and passed as a defsym plus `--gp 0x4b8a70`. Verified (136 B). |
| area010 weapon set | `Area010_wep_set` (0x2434d0, 136 B) indexes the 0x458e60/0x458e70 tables with `DAT_004be2e0 - base` and for each non-0xff entry calls `Pl_wep_set(0, slot, wep_id)` with slot 0/1. Verified (136 B). |
| em05 preset func | `em05_emc_preset_func` (0x2f2b20, 124 B) forwards ids 0 and 128 to `Em01_emc_preset_func(pEmc, id, arg0, arg1)` and sets bit 0x800 in 0x552230 for id 240. The switch needs an explicit `default: break;` before the trailing `return 0;`; without it MWCC interleaves the shared return with the OR block. Verified (124 B). |
| dead set check | `classEMNPC_CORE::dead_set_check` (0x24eb20, 136 B) gates on +0x710 bit 0x800000, sets the die type/term, calls `die_start(0)`, the global `ENEMY_MAN::kill_set(this)` and the +0x694 callback indexed by the +0x15 byte. The positive guard with `rep = 0` gives the beqz layout; `m77c = 0;` must precede the kill_set call so the address materialisation stays ahead of the jal. Verified (136 B). |
| mimeseq update | `classMIMESEQ::update` (0x31b8c0, 124 B) gates on m7c and the 0x4ea198 bit 0x20, flags m74 when m1d is set, and otherwise calls `mpModel->shape_move_parts(entry[1])` at `mpData + *(mpData+8) + m1c*12`. The final pointer needs its own local so the last addu encodes as `addu v0,a2,v0`. Verified (124 B). |
| motion rate set | `classCHARACTER::com_motion_rate_set` (0x1babb0, 132 B) clamps rate to [0.0f, 1.0f], forwards it to `mpMotion->blend_rate_set(rate, attr)` (0x23e6f0) and to the second virtual method (vtable+0xc) with attr. Verified (132 B). |
| damage guard reaction | `damage_guard_reaction` (0x2b2a50, 136 B) starts the guard reaction with `com_damage_init(29, m73b, 0, 0, 0)`, m4cd=-1 and m739++, then on `com_damage_move()` masks m71d with 0x3f, clears m4cd and calls `move_start(1)`. `m4cd = 0;` must precede the move_start call so it fills the jal delay. Verified (136 B). |
| sound sequence call | `classCHARACTER::snd_seq_call` (0x1b4d10, 140 B) skips everything for m2 == 240, plays spline sequence 0 through `snd_seq_call_main`, then when `attr_get(0)` has bit 0 set plays sequence 1 if it differs from sequence 0. Verified (140 B). |
| dead blood gate | `Set_SOR_Dead_blood` (0x3ef1f0, 140 B) returns 0 when `Configdata.mAge_limit` (0x551400 + 3) has bit 0 set; otherwise allocates an EFC through `classEFC_SYS_COMMON::call` with request 0x400003230001, runs `efc2303_dead_blood_init` and returns 1. Request value and absolute Configdata access are both required. Verified (140 B). |
| halbert sand smoke | `Set_halbert_sandsmoke` (0x1ce5c0, 140 B) bails on a null weapon, allocates request 0x40001090002, stores the weapon at +0x44, rgba at +0x20 and zero-extended frame at +0x90, then calls `efc0901_halbert_init(ofs)` (float* parameter, not float). The allocation must use the assignment-in-condition form so `move a0,v0` fills the `beqz` delay. Verified (140 B). |
| bgm audio mode | `classBGM_TASK::set_bgm_audio_mode` (0x2f73f0, 104 B) applies audio mode 0x1000, or 0x8000 when mode is 0, to the four stream handles at +8. The zero test must be `if (!mode)`: `if (mode == 0)` makes MWCC zero-extend the unsigned short parameter with `andi` and shifts the prologue. Verified (104 B). |
| damage blood type | `Emnpc_damage_blood_type_get` (0x24b2d0, 144 B) maps damage ids 0..25 to blood types 1,2,3,3,3,4,3 at 15, 3 at 25 and -1 otherwise, then forces 0 when bit 32 of the HIT_WORK +0x78 word is set. The switch must list every label 0..25 so MWCC emits the 26-entry jump table pinned at 0x49fbf0; empty groups for the -1 ids and repeated assignments for 2/3/4 are required. Verified (144 B). |
| dvd main | `Cms_DvdMain0` (0x281000, 144 B) takes the 0x524668 lock, retries the nine-argument 0x112c28 call (request 0x40000, receive buffer 0x5248c0, 96 bytes) up to five times, releases the lock and sets byte 0x524667. Verified (144 B). |
| ctrl35 move main | `ctrl35_move_main` (0x3ea720, 144 B) switches the repeat numbers to (2,0,0) when hit work 0 has bit 63 of its +0x78 word set, clears the hit parameters, then repeats the switch when `--pCtrl->mTimer0` reaches zero. The pre-decrement form is required; a separate decrement emits an extra `lh`. Verified (144 B). |
| ctrl03 move init | `ctrl03_move_init` (0x2ef9d0, 144 B) builds two float[4] offsets from the CTRL03_FREE sizes at +0xc/+0x10/+0x14 (ofs0 negates x and z), calls `add_cube_model` on `Adj_scr_man` (0x4c8a60) with the +0x90 position and +0xb2 short, then sets the repeat numbers to (1,0,0). The ninth argument lands on the stack. Verified (144 B). |
| screen point check | `Pos_screen_in_check` (0x130f00, 148 B) runs the clip/perspective helper into int[4] and a float, converts x/y with `(v >> 4) - 1792 / 1936`, and tests the 513x225 screen window. The early-return `\|\|` chain with `> 512` and `> 224` is required; the `<`/`>=` conjunct form inverts the last branch. Verified (148 B). |
| point for line | `Calc_point_for_line` (0x131890, 148 B) projects point onto (vert1, vert2) through five DWARF-less vector helpers: subtract, normalize, subtract, dot, scale-add and add. The scale-add float goes in f12. Verified (148 B). |
| hit check direct | `classACT_ATR::hit_check_direct` (0x1d7a80, 148 B) resolves the parameter with `data_get(id, type, kind)` and returns it when `hit_check_sub` reports a positive distance. The test must be the combined `if (pAp != 0 && hit_check_sub(...) > 0.0f)` form; early returns move the success block. Verified (148 B). |
| em06 speed up | `em06_action_speed_up` (0x2b46e0, 148 B) runs `action_speed_up_core` in state 0, then marks the action end, sets mCondition bit 0, requests spline frame-add (2560, 64) through the third virtual and bumps mTask_rno1; state 1 and default fall through. Verified (148 B). |
| em00 move | `em00_move` (0x1a0b50, 152 B) clears the helmet-nobreak flag after setting bit 36 and clearing bit 32 of the extra weapon's mWep_equip_flag, then starts the demo when `Colosseum.end_demo_check()` is non-zero. The weapon must go through the mpWep member; a raw cast CSEs the field address into an extra addiu. Verified (152 B). |
| em01 talk sit | `em01_talk_main_sit` (0x1a8f00, 152 B) queues `Message.set(mMsg_no, list_no, 0)` with list_no 4, or 1 when `Configdata.mMess_type` is zero, then falls through into state 1 which clears the neck-adj flag when the 0x4f5742 counter is zero. The ternary is `mMess_type ? 4 : 1`; the `== 0` form emits movn instead of movz. Verified (152 B). |
| om03 move | `om03_move` (0x1d9d40, 152 B) waits in state 0 and explodes in state 2, increments the +0x270 timer, then sets hit work 0's be_flag to 0 when mMuteki_flag is set and 1 otherwise. Both stores must use the direct call-to-member form. Verified (152 B). |
| config mess lang | `classCONFIG::mess_lang` (0x2fac00, 152 B) guards on region != 2 and bits 2/3 of the input word at 0x4bd318, plays se 0x3000400, and refreshes `Configdata.mMess_type` from `Pad.input_data(mMess_type, 4, 8, 1, 0, 1, 0, 0)`. Reading the input word into a local before the test lifts the load above the region branch, matching retail. Verified (152 B). |
| cp exchange buffer | `CpExchangeTransBuffer` (0x148f40, 116 B) publishes the uncached `gEEStat` address as `gTransJSLCOM.arg_1`, asks the IOP sound driver (command 0x40000) for the transfer address into `gAdrIOPStat`, then DMA-transfers 128 bytes there. The failure string at 0x49dec0 must be a symbol to get retail's `lui 0x4a; addiu -8512` pair, and gAdrIOPStat is gp-relative. Verified (116 B). |
| emf8 damage | `emf8_damage` (0x3c9c60, 84 B) zeroes a one-entry local function-pointer table and calls entry `mEmnpc_rno0` with the enemy. The `{0}` initializer reproduces MWCC's inline byte-memset loop with its dead null check, and the dispatch is `lw v0,28(sp + idx*4); jalr v0`. Verified (84 B). |
| d utod | `_d_utod` (0x100230, 84 B) is the soft-float unsigned-int-to-double wrapper: zero-extend ui, convert n when positive, otherwise convert `(n >> 1) \| (n & 1)` and add it to itself. The "double" travels in the 64-bit GPR, so the body is written with `unsigned long long`; a 64-bit local is required or MWCC extends into v0 and re-extends into a0. Verified (84 B). |
| shop data load | `classSHOP::data_load` (0x30b860, 152 B) clears bit 15 of the 0x4ea168 word, frees and re-inits VRAM frame 9, loads subscreen resource 3, fetches texture handle (8, 803) and hands it to the ANM_SPR. The real linkage is `data_load__9classSHOPFi`; the int parameter is unused. Verified (152 B). |
| area escape disable | `classWORLD_ROUTE::area_escape_disable` (0x297630, 152 B) walks the id string, resolves each id through `World_map.local_map_info_get`/`local_route_area_info_get` and sets route-area byte +7. A failed map lookup resets the result and **continues** with the next id, and the id is an `unsigned int` masked with 0xff so MWCC keeps the condition byte and the promoted id in separate registers. Verified (152 B). |
| sndatr id | `Get_sndatr_id` (0x3ac2d0, 152 B) asks `Snd_atr.get_sndatr_id` and, when `Scr_blood.check_blood(pos, 1)` returns 1, shifts the four-id history and stores 11 while ret < 4. The parameter is a pointer-to-array (PA4_Uc), and one positive if with a single return is required to share the epilogue. Verified (152 B). |
| emf3 damage ex | `Emf3_damage_com_damage_ex` (0x3bbe80, 152 B) calls the one-entry damage table by the free-record selector, then `frame_add_set(0,0)`, clears m4cd and m4c9, and runs `damage_quit(0)`. The local table initializer needs the gp-relative constant pool: `-sdatathreshold=8` with gp 0x4b8a70 and a pinned `.sdata` at 0x4b1878 reproduces `lwc1/swc1 -29176(gp)`. Both field clears must precede `damage_quit` so the scheduler fills the jal delay with m4c9. Verified (152 B); `build_function.py`, `tu_build_function.py` and `register_function.py` now accept `--sdata`. |
| pl10 drag walk | `pl10_check_drag_walk` (0x287ed0, 160 B) adds a drag-frame delta to the word at +0x14 when `Pl_drag_ck` hits, when `Pl_drag_walk_ck` misses, or when mpHold is null. The read is the mRno0 byte (lbu) but the store is 32-bit, so the int store is written through the address. Verified (160 B). |
| pl10 drag | `pl10_check_drag` (0x287f70, 160 B) is the same accumulation with the middle arm on `Pl_drag_walk_ck` success and 0xA00 instead of 0x900. Verified (160 B). |
| mcd sys check | `classMEMCARD::mcd_sys_check` (0x138a30, 160 B) walks the 116-byte MCD_INFO at +0x220. With polling_busy clear it runs `sceMcGetInfo(port, slot, &type, 0, 0)` and marks busy; `sceMcSync(1, &cmd, &result)` then either returns 1 or clears busy and returns result. The sync test must be the positive `== 0 return 1` form. Verified (160 B). |
| weapon damage check | `classWEAPON::damage_check` (0x1a3dd0, 160 B) reads hit work `id` from the classHIT at +0x4b0 and reports damage_result when damage_attr has bit 63 (or bits 34..39 with flag 0), then all_param_clear. 64-bit attr tests use the pcpyld mask idiom. Verified (160 B). |
| weapon move vanish | `classWEAPON::weapon_move_vanish` (0x1a3ef0, 160 B) fades all parts by `(mTimer0 << 32) | 0x64`, and on the post-decrement reaching zero releases/detaches mpObj, resets joint parents, sets the +0x14 word to 2 and ORs 0x400000000 into mCondition2. Member access (mModel/mpObj) is required; raw casts CSE both addresses into callee-saved registers (45 words off). Verified (160 B). |
| ctrl29 move main | `ctrl29_move_main` (0x3d1ed0, 160 B) runs `ctrl29_hit_check` for groups 0..2 in kind 0, and in kind 1 frees the control when the +0x270 timer has run out or the parent status bit 3 is set, then decrements the timer. The guard is a `\|\|` with the timer first (blez to call, beqz to skip). Verified (160 B). |
| enemy unit free | `classENEMY_MAN::unit_free` (0x1d2db0, 160 B) resolves area -1 to the 0x4be2e8 word and walks the world unit list, quitting units whose be flag lacks bit 3, whose +0x44 matches the area and whose group bit is in char_grp_bit. The while loop must advance pList right after reading pUnit; a for-loop increment lands the pNext load in the bottom branch delay (168 B). Verified (160 B). |
| com damage panic | `Com_damage_panic` (0x1c91e0, 164 B) state 0 requests spline frame-add (2777, 64), bumps the damage rno and falls through into state 1, which pre-decrements mCom_damage_timer and sets the result when negative; every path ORs 0x40 into mCondition2. Verified (164 B). |
| efc18 dispatch | `Efc18` (0x2f5e80, 164 B) dispatches states 0..6 on the classEFC18 byte at +3 to the seven blood-effect bodies. MWCC emits the dense 7-entry jump table pinned at 0x4a0b20. Verified (164 B). |
| status main | `classSTATUS::main` (0x2ff530, 164 B) nested state dispatch: sub-state 0 runs normal_mode or detail_mode (sub-rno1 0/1), sub-state 1 returns -1, and every path bumps mCount. Verified (164 B). |
| biography main | `classBIOGRAPHY::main` (0x3e4290, 164 B) mirrors the status dispatch with its state bytes at 0xfac/0xfad: sub-state 0 runs menu_mode or profile_mode, sub-state 1 returns -1, and every path increments the 32-bit mCount at 0xfb0. Verified (164 B). |
| pl10 main | `Pl10_main` (0x288010, 168 B) makes three table dispatches: the move table indexed by mRno1 only when mRno2 is set, the check table indexed by mRno1 always, and the attack table indexed by mAttack_rno0 when mAttack_ctrl_flag has bits 0/1, after OR-ing bit 30 into mCondition. The tables are defsym'd arrays at 0x4598a0/0x4599c0/0x459af0. Verified (168 B). |
| com damage dog | `Com_damage_dog` (0x1bc650, 172 B) state 0 requests spline frame-add (2568, 64), ORs bit 0 into mCondition2 and bumps the damage rno, then falls into state 1 which probes the second virtual with 0; every path ORs bit 1 into mCondition2. Verified (172 B). |
| cms call rpc | `Cms_CallRpcIOPServer` (0x27e560, 192 B) takes the 0x524668 lock, retries the nine-argument 0x112c28 RPC call (command, send/recv buffers and sizes) up to five times, and releases the lock. Verified (192 B). |
| all table efc pos | `Set_all_tbl_efc_pos` (0x3e8da0, 228 B) looks up the 8-byte EFC_TBL_PARAM at 0x4935c0, skips the age gate (col_type 0x02000000 with Configdata.mAge_limit bit 0), then walks the eset pointer array and passes each non-null `Set_single_package_effect_pos` result to `set_color` with the index. The eset load must precede the age test, and the call must use assignment-in-condition so `move s1,v0` fills the branch delay. Verified (228 B). |
| all table efc obj | `Set_all_tbl_efc_obj` (0x3e8bc0, 280 B) is the object sibling of `Set_all_tbl_efc_pos`: same 0x4935c0 lookup and age gate, then the eset walk calling `Set_single_obj_package_effect(pEset[type], pObj, ofs, mat_no, calc_flag, attr)` and `set_color` per non-null result. Same two source-order requirements (eset load before the age test, assignment-in-condition call). Verified (280 B). |
| pl00 drag motion | `Pl00_drag_motion_set` (0x16bc00, 172 B) switches on the low three bits of the 64-bit PL00_WORK condition at +0x448 and requests spline frame 0xa3c (0), 0xab7 (1/3) or 0xa39 (2) with blend 64 through the third virtual at +0x10. Verified (172 B). |
| snddrv data slot | `classSNDDRV::data_slot_ck` (0x227160, 172 B) walks `mSe_entry_num` SEREQ_ENTRYs at 0xd90 (80-byte stride), and for active entries with G_I_T_R != -1 scans the 48 72-byte SLOT_MANAGERs for a matching 24-bit Group/Id/Type, storing pSlot, the mpSdt_adr value and Slot_ID; unmatched entries are deactivated. Two details: the comparison masks to 24 bits with `(unsigned long)id & 0xffffff`, and the table must be the member array `mTable[i]` so the index add stays `addu v1,v1,a0`. Verified (172 B). |
| npc01 wait talk | `npc01_action_wait_talk` (0x279070, 172 B) state 0 requests frame `0xa00 | (task byte ? 0x41 : 0x40)` with blend 64 and advances, falling into state 1 which probes the spline check and sets the +0x698 flag. The ternary must be written `(byte != 0) ? 65 : 64` to get retail `movz v0,a2,v1`, and case 2 must be an explicit empty case so MWCC tests it first. Verified (172 B). |
| emnpc unit tasks | `unit_task_motion` (0x28c900) and `unit_task_turn` (0x28caa0), 172 B each, are the EMNPC controller state machines: motion resets the unit shorts to 0x82 and clears bit 0 of +0xca4 when +0x63d is set, then state 0 calls the motion end-term set (0x28e200) and state 1 the check (0x28e1f0); turn clears +0x63d, arms turn speed/end-term (0x28e7e0/0x28e610) in state 0 and runs the check (0x28e340) plus the 0x82 reset in state 1 before state 2. Verified (172 B each). |
| emc around lock | `Emc_env_around_lock_char_search` (0x28fba0, 172 B) state 1 calls `lock_char_search_around` with the global LOCKON_MAN at 0x4e7080, the +0x640 model, a position pointer built from the model +0xe0 address plus the two-level 0x432c40 table byte (+0xa <<6) and 0x30, group +0x452 & 0x3f, the incoming group as lock_group and the +0x648 object +0x71 part id as a seventh argument in t1. States 0/default share the return 0. Verified (172 B). |
| em40 play mot | `em40_play_mot` (0x33b870, 172 B) id 2 (when +0x2 is 0x4b) initialises attack params (0x1b9b10, 0, 4), clears HIT_WORK bytes 1..count-1 and sets the +0x63d-selected byte; id 17 is an explicit empty case that must be listed before id 2 so MWCC tests 2 first. Verified (172 B). |
| om05 move | `om05_move` (0x1b3000, 176 B) dispatches the gate state byte +0x16 to the wait/open/explode leaves (0x1b29d0/0x1b2640/0x1b2420), bumps the +0x270 short and sets hit-work byte 0 of the classHIT subobject at +0x430 to 0 when +0x4cd is set, else 1. Verified (176 B). |
| demo trans | `classDEMO01_TASK::demo_trans` (0x219f60, 168 B) allocates a 0xc0 SPRT_UV from the SYSTEM at 0x4ea140, fills the tag/attribute/sprite fields and submits it through `classPRIM_OT::entry` at 0x4f07f0 with depth 5. The R/G/B/A quad, the U/V and X/Y short pairs and the W/H pair must be written as 32-bit word stores, otherwise MWCC emits four `sb` and four `sh` (192 B). Verified (168 B). |
| emnpc into world | `classEMNPC_UNIT::into_world` (0x28cf80, 212 B): a single-case `switch (mC90)` on 16<<32 (0x1000000000) bumps the +0x14 byte; the switch form (not an `if`) is required to keep the out-of-line branch-over layout. Then `m20 = m28 = mC88; m30 = m38 = mC90;` (chained assignments, one load each), `target_recalc` on the +0x90 controller, the 0x82/0x3c bar resets (0x3c only when signed +0x698 is clear), and `m63d = 0`. Verified (212 B). |
| chain work size | `classCHAIN::get_work_size` (0x328020, 200 B) is a static member: magic +0x2 must be 5, and when the +0x5 flag is clear it relocates the +0xc offset and the +0x10 offset array plus each node's +0x20 array, then sets +0x5 and returns 0x840 (bad magic returns 0). Three source details: add through `(unsigned int)((char *)phdr + offset)` so the addu keeps the base in a0, re-derive `phdr->mpNode[i]` in the inner loop so MWCC reloads it after the store, and keep a single shared `return 0x840` by putting the work under `if (m5 == 0)`. Verified (200 B). |
| weapon offset id | `Wep_offset_id_get` (0x1b3660, 176 B) switches on `attr & 7UL` (unsigned long, giving the dsll32/dsrl32 zero-extension): cases 0-3 return 0/1, 2/3, 4/5 or 6/7 depending on mode, cases 5/6 return 8/9, default 0. The mode cases must assign a ret variable returned after the switch and the default must assign ret = 0, so case 4 and the default share one zeroing block. The compiler jump table is pinned in .rodata at 0x49e660 (`--rodata`). Verified (176 B). |
| em30 normal wait | `em30_ele_normal_wait` (0x395180, 176 B) calls `classWORK_MAN::get_pl_work_adr` on the 0x4e69e0 instance (needs absolute .data addressing, not gp) and then runs the two-state wait: state 0 increments +0x73b, sets the +8 byte of the gp-relative GAME_STATE at 0x4b1f14 (`.sdata`, `-sdatathreshold=8`, gp 0x4b8a70), calls `com_wep_ex_motion_set(this, 0, 0)` and requests spline frame 0xa00 blend 80; state 1 calls `Dir_move` on the +0xb2 short with GAME_STATE +0x14 and 64, then clears the +8 byte. Verified (176 B). |
| calc vector | `Calc_vector` (0x1320d0, 180 B) builds a matrix (0x103328), wraps the 12-bit angle with `if (a > 2048) a -= 4096;` (this exact form puts the slti in at), scales by 2*pi/4096 (0x3ac90fdb), rotates in place (0x103518), then transforms (spd_x,spd_y,spd_z,0) into ret (0x103000). Verified (180 B). |
| message print size | `classMESSAGE::get_print_size` (0x218320, 176 B): indexes `mData[list_no].mppMess_list[mess_no]` (classMESSDATA is 52 bytes at +0x4c64), calls `print_move_sub` (0x216a80) with positions 0, `flag | 0x01000000`, list_no and alpha 0x60, then fills size[0..3] with the +0x4f92/+0x4f96 minima and their +0x4f94/+0x4f98 extents and returns 1. First-build exact. |
| message reset | `classMESSAGE::reset` (0x218eb0, 172 B) clears bit 19 of the 0x4ea16c global, zeroes +0x4efd/+0x4efe/+0x4f12, memsets +0x3fd8 (0x80) and +0x4c58 (8), stores the +0x3fd8 address in +0x4e6c/+0x4e70, calls default_data_init (0x2169e0), resets the +0x4f04..+0x4f8c fields and returns 0. First-build exact. |
| water move | `classWATER::move` (0x307b80, 176 B) drains the mpMemory_release list (saving pNext before `pHeap->free` and the 0x126f60 call on 0x4a0e60), clears the list, runs memory_release_check on mpMemory/mpWater_surface and moves each WATER_SURFACE at pMcb+0x10. The 0x4a0e60 global needs `.data` (addiu, not ori), and pNext must be declared before pMcb for the s0/s1 assignment. Verified (176 B). |
| normal cam type | `classCAMERA_CTRL::get_normal_cam_type` (0x25be90, 176 B): the signed 0x4e6e70 byte > 1 gives type 5, otherwise type 7 for 0x4be2e8 in {0x30,0x33,0x34,0x36,0x37} and 6 otherwise; the +0x182 byte gets bit 5 for 0xc1/0xcf and clears it otherwise. The 5-case must be the `then` branch and the test written `> 1` so slti lands in at. Verified (176 B). |
| noise spot move | `classNOISE_SPOT_MAN::move` (0x212820, 172 B) walks the mpSpot_work_tag list; each NOISE_SPOT_WORK with a nonzero +0xc timer is decremented, otherwise it is unlinked (updating the +0/+4 head/tail) and freed through the classHEAP at 0x4bd6c0. The test must be `timer == 0` so the removal stays inline and the decrement goes out-of-line. Verified (172 B). |
| emnpc attack horming | `classEMNPC_CORE::em_com_attack_horming` (0x248440, 176 B) sets the +0x4f5 flag, and when bit 0 of +0x710 is clear reads the spline `seq_get(0)` and keeps bit 0x800000; the temporary must be `unsigned long` to get the dsll32/dsrl32 zero-extension. A set bit, a null pObj, or the flag return early; otherwise it computes the heading with `Dir_get` (0x132190) from the +0x90/+0x98 positions and calls `Dir_move` on +0xb2. Verified (176 B). |
| emnpc attack ctrl | `classEMNPC_CORE::em_com_attack_ctrl` (0x2484f0, 180 B) reads mpTarget (+0x514) before `com_attack_move` (0x1b9f00), sets +0x4f5, and when bit 0 of +0x710 is clear keeps the spline `seq_get(0)` bit 0x800000 in an `unsigned long` temp; on success it computes `Dir_get` from the +0x90/+0x98 positions and calls `Dir_move` on +0xb2 with 0x80. `int rep;` must precede pObj so rep lands in s1 and pObj in s0, and a single `goto done`/return shares the epilogue. Verified (180 B). |
| adj cylinder init | `classADJ_SCR_CYLINDER::init` (0x1579c0, 172 B) stores the manager/parent and the two `float (*)[4]` position pointers into the classADJ_SCR base, zeroes mForm_work_num/mForm_entry_num/mpForm_work (mForm_entry_num twice, which MWCC keeps), allocates work_num*80 bytes from the 0x4bd6c0 heap with align 16, memsets it and records work_num (or leaves 0 on failure), then clears mpBreak_parent and sets mFloor_check_ratio to 1.0f. Verified (172 B). |
| cms mpeg nodata | `CmsMpegNodata` (0x30ede0, 168 B) clears the DMA flag (+0x104) and, while the +0x108 buff-full bit for the +0x105 send buffer is clear, locks 0x524658, calls `Cms_DvdMain`, unlocks and breaks when the +0xa status has 0x18; the tail calls `Cms_MovieDMA4Req`. The condition flag must be a C++ `bool`; an int local adds `andi 0xff` before the entry branch. Verified (168 B). |
| anm spr work kill | `classANM_SPR::work_kill` (0x3354f0, 136 B) clamps `work_no` to `[-1,32)`, clears the +0 flag of every listed 0x3c-stride work slot, and returns the count. Byte-exact shape: `end_i = ...; stt_i = ...;` assignment order in every branch (so `end_i` coalesces with the incoming `work_no`/`a1` and `stt_i` goes to `a3`) plus a dedicated `unsigned char *pFlag` local for the store (which frees `a2` for the `li/move` pair). Verified (136 B). |
| efc overlay single set | `classEFC_SYS_COMMON::overlay_single_set` (0x1ebd60, 168 B) selects `mpOverlay_set_data_buff`/`mpExtra_set_data_buff` by `Buff_type`, packages 112-byte slot `No` (payload at +16) through `Set_single_package_effect` or `Set_single_obj_package_effect`, and stores `No` at +0x2b of the result. Byte-exact lever: write the address pointer-first, `(char *)(No * 112) + (unsigned int)pBuff + 16`; the natural `pBuff + No * 112 + 16` spelling emits `addu v0,a0,v0` (2 words off), while the pointer-first form emits retail `addu v0,v0,a0` + `addiu a0,v0,16` and keeps the computation duplicated inside each arm. Verified (168 B). |
| mimeseq init length | `classMIMESEQ::init_length` (0x31b460, 192 B) takes the last eye key-frame length from the FCE header when mMode (+0x1d) is set, then the maximum over the mime_num mime headers; otherwise it reads the `mSeq_no`-th 12-byte entry after the header +8 offset and stores it at +0x2c. Two exact levers: the eye lookup is a `unsigned short` subscript on the `pPointer - 4` base (`((unsigned short *)((char *)pPointer - 4))[k * 2]`) so the commutative add encodes `addu v1,v1,a1`; the byte expression `pPointer + k*4 - 4` is one word off. The else arm must accumulate on a byte pointer (`p += *(unsigned int *)(p + 8)`), which reuses `a3`; using `pFceHeader` keeps the intermediate in `a1` (two words off). Verified (192 B). |
| em42 special roar | `em42_special_roar` (0x38f5f0, 192 B) calls `get_pl_work_adr` on the 0x4e69e0 instance, then runs the two-state roar: state 0 advances `m73b`, sets the state pointer +8 byte, calls `com_wep_ex_motion_set(pEm, 0, 0)` and requests frame 0xa10 with blend 64 through the third motion virtual; state 1 calls the second motion virtual with 0 and clears the +8 byte when it returns nonzero. The state pointer is the gp-relative global at **0x4b1f0c** (`lw -27492(gp)`), not the 0x4b1f14 pointer used by `em30_ele_normal_wait`; reusing the seed symbol is two words off. The `m8 = 1` store must precede the call so it lands in the jal delay slot, and the switch stays in source order 0 then 1. Verified (192 B). |
| em42 normal standup | `em42_normal_standup` (0x391280, 240 B) is the same skeleton as `em42_special_roar`; state 0 sets the 0x4b1f0c pointer +8 byte, calls `com_wep_ex_motion_set`, then picks frame 0xa48 or 0xa49 (blend 64) from the state's +0x28 byte; state 1 is identical to the special-roar state 1. Verified (240 B). |
| emf6 normal dash | `emf6_normal_dash` (0x3aeb40, 220 B) uses the same skeleton with the state pointer at **0x4b1f58**, requests frame 0xa02, calls `Dir_move(&pEm->mB2, state->m14, 64)` before the second motion virtual in state 1, and ORs 2 into the 64-bit word at `pEm+0x20` in every exit path. Verified (220 B). |
| em42 special faint | `em42_special_faint` (0x38f840, 248 B) uses the 0x4b1f0c state with a countdown short at +4: state 0 sets +8 and +4 = 360, calls `com_wep_ex_motion_set` (the +4 store lands in the jal delay slot) and requests frame 0xa0b with blend 64; state 1 decrements +4, calls the second motion virtual, and clears +8 only when that returns nonzero **and** +4 has reached 0. Verified (248 B). |
| emc target set player | `Emc_env_target_set_player` (0x291750, 220 B) runs `target_search_around` from state 1 with the 0x4e7080 LOCKON_MAN, the model +0x640, the +0xe0 + 0x432c40-table(+0xa << 6) + 0x30 position, radius 3.4028235e38f, group/obs 1 and the +0x648 part id; on a hit ORs 1 into +0x704/+0x708 and stores the result at +0x69c. Verified (220 B). |
| emc near char search | `Emc_env_near_char_search` (0x28fad0, 204 B) is the same search with radius 0.0f, obs_flag 0 and group = (grp == -1) ? model->m452 : 1 << grp; it returns the search result. Byte-exact lever: build `pos = (float *)(mE0 + (table << 6))` and pass `pos + 12`, so the +0x30 addiu stays after the group test and `addu v1,v1,a0` fills the branch delay. Verified (204 B). |
| emc target set near character | `Emc_env_target_set_near_character` (0x291660, 228 B) is `Emc_env_target_set_player` with group = model +0x452 & 0x3f instead of 1. Verified (228 B). |
| emc sight lock char search | `Emc_env_sight_lock_char_search` (0x28fc50, 236 B) calls `lock_char_search_sight` with radius +0x64c, sight angles +0x656/+0x654, group = model +0x452 & 0x3f, lock_group = the incoming group, parts_id = `neck_dir_calc(model, -1)` and sight_dir = -1 on the stack. The table byte must load into a local before the neck call (kept in s3) and the position must be `pos = (float *)(mE0 + (idx << 6))` passed as `pos + 12`; that puts retail's `andi` before the jal and `addiu a2,v1,0x30` in its delay slot. Verified (236 B). |
| emc indicator char search | `Emc_env_indicator_char_search` (0x2909d0, 260 B) runs `target_search_indicator` with the +0x640 model, the +0xe0 + 0x432c40-table(+0xa << 6) + 0x30 position, id/type, group from a three-arm selector (`-1` -> m452, `128` -> 15, else `1 << grp`), parts_id from +0x648/+0x71, search_opt/search_arg and the +0xba8|+0xba9 flag on the stack. The selector switch must list `case -1` before `case 128`; the opposite order swaps the constants/arms (four words). Verified (260 B). |
| emc sight wep search | `Emc_env_sight_wep_search` (0x290500, 220 B) rejects a positive model +0x7c0 short, builds oc_flag = !(controller +0xbaf & 2), gets sight_dir from `neck_dir_calc(model, -1)` and calls `em_useful_weapon_sight_search` with radius +0x64c, angles +0x656/+0x654, equip_type/search_opt/search_arg, sight_dir and oc_flag. Byte-exact lever: a case-local `int ret = 0;` overwritten by the call and returned through `return ret;`, which gives retail's v1 load and delay-slot `move v0,zero`. Verified (220 B). |
| emc around carry wep search | `Emc_env_around_carry_wep_search` (0x290190, 208 B) calls `em_useful_weapon_search(rad, 20)`, returns 0 on a null result, then `Obstruct_check(model, (float *)(sub + 0x90), mE0 + table<<6 + 0x30, 261)` and returns 0 when that is nonzero, else the sub pointer. Both failures must be plain `break`s with a single final `return 0`; writing `return 0` directly creates two zero paths (16-27 words). Verified (208 B). |
| emc sight presearch | `Emc_env_sight_presearch` (0x290e40, 244 B) runs `target_sight_presearch` with the presearch list at controller+0x710, limit 32, the +0x640 model, the +0xe0 + 0x432c40-table(+0xa << 6) + 0x30 position, radius +0x64c, angles +0x656/+0x654, the +0x648 part id and `neck_dir_calc(model, -1)` on the stack. Verified (244 B). |
| emc sight carry wep search | `Emc_env_sight_carry_wep_search` (0x290260, 236 B) runs `em_useful_weapon_search(rad, 20)`, returns 0 on null, then `em_sight_check` (model, pos, model+0xb2 dir, sub+0x90, rad, angles +0x656/+0x654, type 0, near_chkoff 0) and returns 0 when that returns 0, else the sub pointer. Both failures are break guards with one final `return 0`. Verified (236 B). |
| emc sight om search | `Emc_env_sight_om_search` (0x2903a0, 156 B) runs `classEMNPC_CORE::em_om_sight_search` from state 1 with radius +0x64c, angles +0x656/+0x654, the incoming search_opt/search_arg and `neck_dir_calc(model, -1)`; the plain switch/return shape reproduces retail's single return funnel. Verified (156 B). |
| emc target wep distance get | `Emc_env_target_wep_distance_get` (0x291ce0, 196 B) dispatches on the target +1 type: 0/1/2 -> classCHARACTER::weapon_base_distance_get, 0x40/0x41/0x42 -> classEMNPC_UNIT::weapon_base_distance_get, both only when bit 2 of the +0 byte is set, else 0.0f (null target also 0.0f). Verified (196 B). |
| emc target wep equip type get | `Emc_env_target_wep_equip_type_get` (0x291bf0, 240 B) returns a 64-bit equip flag masked with 3: characters read the +0x51c parts-indexed pointer array -> +0x4e8 qword; 0x40/0x41/0x42 use `EMNPC_UNIT::equip_weapon_id_get(parts)` -> the 0x434570 qword table (id -1 rejected). The character address must be built as `*(CHAR_SUB **)((char *)(parts * 4) + (unsigned int)pTarget + 0x51c)` so the add encodes index-first. Verified (240 B). |
| emc wep life ratio get | `Emc_env_wep_life_ratio_get` (0x291ae0, 268 B) returns `cur(+0x382)*100/max(+0x380)` for characters (via the same +0x51c array) and 100 when the NPC weapon id is not -1, gated by bit 2 of the target +0 byte. Verified (268 B). |
| emc target layer get | `Emc_env_target_layer_get` (0x291890, 212 B) maps the target through `classWORLD_MAP::local_map_grid_calc` (character types: wpos, -1, target+0x90; 0x40/0x41/0x42: wpos, target+0x44, target+0x50) and then `layer_no_get(info, wpos[1], 0)`, returning -1 for a null target and 0 for a null info. `wpos` must be a 16-byte int[4] local: that places the info pointer at sp+8 and the array at sp+0x10; int[2] shifts both by eight bytes (three words). Verified (212 B). |
| emc com action end term set | `Emc_env_com_action_end_term_set` (0x28e260, 224 B) switches on the signed +0x48 byte of the work pointer at controller+0xb54: type 2 stores the +0x4c int in +0xb70; type 3 runs `classEM_CTRLCODE::read_reg` with a long/float buffer and the +0x4c id, then stores 0 / the long low half / the converted float for results 0/1/2. Types 0/1 fall through; outer default returns 0, every other path 1. Verified (224 B). |
| emc com wait end term set | `Emc_env_com_wait_end_term_set` (0x28f050, 224 B) is the same body with the unsigned type byte at work+1 and the value/id at work+4; case 0 alone falls through, cases 1/2 store the value, case 3 runs `read_reg`. Verified (224 B). |
| wait end term check sub | `env_com_wait_end_term_check_sub` (0x28ef20, 280 B) loads the +0x640 model up front, then switches on id: 0 returns 1; 1/3 decrement the +0xb70 timer or clear +0x634 when it is already <= 0; 2 checks state +0x63c (0: +0xca4 bit 0, 1: second motion virtual) then decrements +0xb70, clearing +0x634 at 0; default returns 0. The 1/3 arm is written `if (mB70 <= 0) clear; else mB70--;` so MWCC emits retail's bgtz into the decrement path. Verified (280 B). |
| emc target condition check | `Emc_env_target_condition_check` (0x291460, 288 B) builds an override cascade from the pChr +0x20 qword flags and the model +0x294|+0x296 mask: 0xa -> 7; 0x04000000 -> 2 (1 when pChr+0x4c9 is nonzero) plus 8 on bit 3; 0x20000000 -> 1; type 0 with mask bit 0 or type 2 with bit 2 -> 6; 0xc0000000 -> 3; +0x30 bits 0x4fe -> 4 and 0x18 -> 5. The mask is 0x04000000 (`lui 0x400`), not 0x400; the model/flags/mask loads stay inside case 1, and the 2/1 choice uses `result = 2; if (m4c9) result = 1;` so the 2 lands in the beqz delay (a `?:` if-converts to movz). Verified (288 B). |
| emc touch target search | `Emc_env_touch_target_search` (0x28fe40, 376 B) looks for a touch target on the +0x640 model from four sources: a +0x4c4 bit 0x40 gated +0x790 work of type 8; +0x2a8 when the +0x294|+0x296 mask has bit 3; +0x29c when the +0x452 type and mask both have bit 0; and +0x2a4/+0x2a0 when the mask has bit 2/1, the type includes `1 << work->m450` and controller +0xba9 is zero. On a hit it ORs 8 into +0x706, then (unless +0x708 already has 8) ORs 8 into +0x704 and stores the found pointer at +0x6b0. The check must be `type & (1 << work->m450)` for retail's `and` operand order. Verified (376 B). |
| emc around char search | `Emc_env_around_char_search` (0x290ae0, 356 B) builds the model position and group (128 -> 15, -1 -> m452, else 1 << grp) and picks `target_search_around_ex_br` when the global byte at 0x55f855 is 1 or 4, else `target_search_around_ex`; both calls take the model, position, rad, group&0x3f, obs 0, parts_id, search_opt/search_arg and the +0xba8|+0xba9 flag. The mode test needs the boolean form `(x == 1) != 0 || (x == 4) != 0` (xori/sltiu pairs), and the br path is an explicit `goto` so the ex arm stays inline and br lands after it. Verified (356 B). |
| emf2 normal sit down | `emf2_normal_sit_down` (0x381800, 236 B) uses the em42/emf6 skeleton with the state pointer at **0x4b1ee8** (gp −27528): state 0 sets its +8 byte, calls `com_wep_ex_motion_set` and requests frame 0xa1e with blend 64; state 1 runs `Dir_move` with the state +0x14 short, then the second motion virtual, and on success sets state +9 = 44 and the int at pEm+0x738 to 5121. Every exit ORs 0x80 into the pEm+0x20 qword. Verified (236 B). |
| em42 normal wait | `em42_normal_wait` (0x391690, 248 B) uses the 0x4b1f0c state: state 0 sets +8, calls `com_wep_ex_motion_set` and, when `motion_no_get(0)` is nonzero, requests frame 0x1400 with blend 64; state 1 clears +8 when the second motion virtual is nonzero or the state +0x10 float is below 730.0f. Verified (248 B). |
| emf2 special guard wait | `emf2_special_guard_wait` (0x37fe10, 248 B) uses the 0x4b1ee8 state: state 0 sets +8, clears pEm+0x4c9 to 49, calls `com_wep_ex_motion_set(pEm, 1, 0)` and requests frame 0xade/blend 64; state 1 runs `Dir_move`, then the second virtual, and only when that is nonzero and state +0xe is zero clears +8 and pEm+0x4c9. Every exit ORs 0x20000000 into pEm+0x20. The pEm+0x4c9 store must precede the call so it lands in the jal delay, and the second call argument is 1 (reusing the compare constant), not 0. Verified (248 B). |
| emf2 normal sit wait | `emf2_normal_sit_wait` (0x381a60, 284 B) is the sit-down wait: state 0 sets the 0x4b1ee8 +8 byte, calls `com_wep_ex_motion_set` and requests frame 0xa1f unless `motion_no_get(0)` is 31; state 1 runs `Dir_move`, then the second virtual, clearing +8 when that is nonzero or the state +0x10 float is below 300.0f. Every exit ORs 0x80 into pEm+0x20. Verified (284 B). |
| emf2 normal dash | `emf2_normal_dash` (0x381e40, 276 B) sets state +8 and +4 = 120, calls `com_wep_ex_motion_set` and requests frame 0xa02/blend 64; state 1 runs `Dir_move` with blend 32, decrements +4, and clears +8 when the state +0x10 float is below 400.0f or +4 is 0. Every exit ORs 0x10 into pEm+0x20. The +4 store must precede the call so it lands in the jal delay. Verified (276 B). |
| emf2 normal sit walk | `emf2_normal_sit_walk` (0x3818f0, 364 B) advances m73b, sets the 0x4b1ee8 +8 byte, calls `com_wep_ex_motion_set` and switches on m73a: 0/3 request table 0x473990[m73a] | 0xa00 blend 64, 1/2 request it | 0x310a00 blend 192; state 1 runs `Dir_move` and clears +8 on a nonzero second virtual. Every exit ORs 0x80 into pEm+0x20. Verified (364 B). |
| emf6 normal walk | `emf6_normal_walk` (0x3aed20, 364 B) is the same body with the state at 0x4b1f58, the frame table at 0x4843f0c and `pEm+0x20 |= 2`. Verified (364 B). |
| em42 normal turn | `em42_normal_turn` (0x391510, 384 B) sets the 0x4b1f0c +8 byte, calls `com_wep_ex_motion_set` and selects frame 0x1404/0x1403/0x1406/0x1405 for m73a 0/1/2/3 (blend 64); state 1 calls the second motion virtual, then on success clears +8, sets pEm+0x750 = 1, calls `motion_adj_neck_dir(11)` and requests frame 0x3c00/blend 64. Verified (384 B). |
| emf2 normal stand up | `emf2_normal_stand_up` (0x381b80, 236 B) sets the 0x4b1ee8 +8 byte before `com_wep_ex_motion_set`, puts state->m10 = 0 in the jal delay slot and requests frame 0x160a1e with blend 192; state 1 runs `Dir_move` and clears +8 on a nonzero second virtual. Every exit ORs 1 into pEm+0x20. Verified (236 B); closed by `mutate.py` with the `store-before-call` lever. |
| Pos_set2 | `Pos_set2` (0x1321f0, 196 B) is `Calc_vector` plus a 16-byte output vector: `func_103000` writes the transformed `(spd_x, spd_y, spd_z, 0)` vector to the local, then `func_103220(pos, pos, local)` applies it. The extra local grows the frame from 144 to 160 bytes. Verified (196 B). |
| npc01 action dmg low | `Npc01_action_dmg_low` (0x278130, 208 B) requests frame 2566 with blend 64 in state 0, then falls through into state 1, which calls the second motion virtual, requests frame 1280, sets `mAction_end_flag` and advances. Every exit ORs 2 into `pNpc+0x30`. Verified (208 B); the switch must be written in case order 0,1,2 with no break after case 0. |
| npc01 action shrink powder | `npc01_action_shrink_powder` (0x278310, 208 B) is the same body with the case-0 frame changed from 2566 to 2601; the two retail functions differ by exactly that immediate. Verified (208 B). |
| CpCB send data | `_CpCB_CmdCpSendDataIOPToSPU2` (0x1480f0, 28 B) clears bit 1 of the word at `data` and then executes `sync`/`ei`. Previously assembly-only; inline `asm("sync")`/`asm("ei")` reproduces it byte-exactly. Verified as C (28 B); x is unchanged because the range is now shared with the assembly corpus. |
| CpCB send wave | `_CpCB_CmdCpSendWaveToSPU2` (0x148110, 28 B) is the same body with bit 0 cleared (~1u). Verified as C (28 B); now shared with the assembly corpus. |
| em09 action pair | `em09_action_stretch` (0x3024d0) and `em09_action_call_soldier` (0x302b70), 204 B each, are the same state machine: pEm+0x775 = 1; state 0 calls `func_1b6f40` and requests frame 2769/2757 with blend 64 before falling through; state 1 calls the second motion virtual, `func_23e230` and `func_253ba0`. Verified both (204 B). |
| Human action wep pair | `Human_action_wep_hand` (0x252f30) and `Human_action_wep_back` (0x253010), 212 B each: state 0 calls `func_1b9f40(pEm,31/30,pCtrl->mpB54[57],0)` and `func_22da80`; state 1 calls `func_1b9f00`, then `func_22da60`, sets `mAction_end_flag` and calls `func_250fd0(pEm,0,10,80)`. Case 2 is an explicit empty exit. Verified both (212 B). |
| em4c watch/pick body pair | `em4c_action_watch_out` (0x3c96f0) and `em4c_action_pick_body` (0x3c97d0), 224 B each: pEm+0x775 = 1; state 0 calls `func_1b6e60`, requests frame 2569/2568, calls `motion_adj_neck_dir(pEm,-1)`, clears pEm+0x750 and falls through; state 1 calls `func_23e230` and `func_253ba0`. Verified both (224 B). |
| em4c pick / em49 bark pair | `em4c_action_pick` (0x3c98b0) and `em49_action_bark` (0x3cbc90), 224 B each, are the same template with frame 2567/2566. Verified both (224 B). |
| em00/em40 action pair | `em00_action_burn_end` (0x19fee0) and `em40_action_roar` (0x33a9f0), 224 B each: the same state machine as the em4c pair without the pEm+0x775 store, frame 2728/2611. Verified both (224 B). |
| em01 attack pair (great sword/halbert) | `em01_atck_great_sword_low` (0x1abd90) and `em01_atck_halbert_normal` (0x1aca30), 236 B each: guard `func_250e30`, state 0 calls `func_2485c0(pEm,13/6,0,0)`, `func_1d3e20(&DAT_004e7ce0,pEm,1,180)` and `func_22da80`, state 1 calls `func_2485b0`, `func_2484f0`, `func_23e230`, `func_253ba0`. Verified both (236 B). |
| em01 attack pair (halbert/maul) | `em01_atck_halbert_low` (0x1abe80) and `em01_atck_maul_low` (0x1abf80), 244 B each: same template with `func_2485c0(pEm,7/9,0,0)`, `func_1d3e20(&DAT_004e7ce0,pEm,0,60)` and an extra `func_1b6f40` in state 1. Verified both (244 B). |
| appeal pair | `Em01_action_appeal` (0x1adcf0) and `npc11_action_appeal` (0x3d2970), 240 B each: state 0 calls `func_1b6e60`, requests frame 2602/2647, calls `func_22da80` and `motion_adj_neck_dir(pEm,-1)`, sets pEm+0x750 = 1 and falls through; state 1 calls `func_23e230` and `func_253ba0`. Verified both (240 B). |
| EFC polygon move pair | `efc_con_set_polygon_move_event` (0x191650) and `efc_con_set_polygon_move_area` (0x192f20), 256 B each: guard `mp40`, call `func_190e90(this,m94,m95,&m50)`; on failure set m10 bit 15 and return, otherwise switch on `(m95>>2)&3 == 3` and `m95&3` (case 1 uses mp40+0xb0/0xb2, case 3 uses +0x48/+0x4a) to sum into m48/m4a, clear m2d and tail-call `func_17cc90`/`func_183f50`. Verified both (256 B). |
| em09 sword-fake pair | `em09_action_sword_fake` (0x302d30) and `em09_action_drive_away` (0x302ff0), 264 B each: cache pCtrl->mpCharacter_target, state 0 calls func_1b6f40 and requests frame 2753/2750; state 1 calls `Dir_move(&pEm+0xb2, (short)Dir_get(pEm+0x90,pEm+0x98,target+0x90,target+0x98),128)` when the target is non-null, then requests frame 2560 and calls func_253ba0 on a nonzero second virtual. Verified both (264 B). |
| em31 normal pair | `em31_normal_step` (0x3a9fe0) and `em31_normal_walk` (0x3aa110), 296 B each: state 0 sets the 0x4b1f4c +8 byte and requests table 0x483360/0x483350[m73a] | 0xa00 with blend 64; state 1 runs Dir_move, func_3a42c0 (on success sets state+9=60 and pEm+0x738=3074 and returns) and clears state+8 on a nonzero second virtual. Verified both (296 B). |
| em30 attack pair | `em30_attack_dive` (0x396140) and `em30_attack_rise` (0x396250), 264 B each: state 0 clears pEm+0x71d, sets the 0x4b1f14 +8 byte, calls func_1b9b10(pEm,1,13/12), com_wep_ex_motion_set and frame 2633/2632; state 1 tests func_23e470 bit 23, runs Dir_move, func_1b9920 and clears state+8 on a nonzero second virtual. Verified both (264 B). |
| Com damage crash pair | `Com_damage_female_gladiator_crash` (0x1bfbc0) and `Com_damage_small_gladiator_crash` (0x1c1460), 360 B each: state 0 ORs 1 into +0x30, chooses frame 397/389 with blend 2112 from m665, calls func_1bbf10 and optionally func_22ba60; state 1 calls func_1b3fe0(m46f); state 2 calls func_23e230 and func_1b94d0(pCom,52/44,4,-1), flips m665 and clears m4cd. Verified both (360 B). |
| Com damage fall pair | `Com_damage_female_gladiator_fall` (0x1bf3d0) and `Com_damage_small_gladiator_fall` (0x1c1040), 464 B each: state 0 requests frame 465 and sets m244/m270/m4c8; state 1 handles the m270/m382 fallback (frame 467, m665=2, part 52/44) or frame 466, and runs func_1322c0 on the m4c8 path; state 2 reports the second virtual. Verified both (464 B). |
| em31 attack pair | `em31_attack_hedge_thrust` (0x3a94a0) and `em31_attack_upper` (0x3a9800), 312 B each: state 0 clears pEm+0x71d, sets state+8=1, calls func_1b9b10(pEm,1,14/12), com_wep_ex_motion_set and requests frame 2628/2630, then ORs 0x80000000 into pEm+0x20 and breaks; state 1 tests func_23e470 bit 23, runs Dir_move, func_1b9920, clears state+8/+13/+12 on a nonzero second virtual, then ORs 0x40000000. Verified both (312 B). |
| em23 attack pair | `em23_attack_invite_counter` (0x3d7510) and `em23_attack_step_into_thrust` (0x3d7c30), 328 B each: state 0 sets state+8=1, calls func_1b9b10(pEm,1,6/4), com_wep_ex_motion_set(pEm,4,189) and func_23e230 with 384/256 selected by state+0x24, requests frame 1381/2640 and ORs 0x80000000 before falling into state 1. State 1 tests func_23e470 bit 23, runs Dir_move with blend 48, func_1b9920, clears state+8 on a nonzero second virtual and ORs 0x40000000. Verified both (328 B). |
| em20/em00 sword pair | `em20_atck_sword_straight` (0x19daf0) and `em00_atck_sword_normal` (0x19e190), 364 B each: pEm+0x51c == 0 uses the func_250fd0/func_253ba0 early path; otherwise state 0 ORs 0x80000000, calls func_1b9b10(pEm,1,18/10), com_wep_ex_motion_set(pEm,-1,0), frame 2615/2611, func_1d3e20, masks m71d and func_22da80; state 1 runs func_1b6f40, func_23e230 and func_253ba0 on the second virtual; the tail runs func_1b9920/func_248440 and sets pCtrl+0xbae when m71d has 0x30. Verified both (364 B). |
| em20 hammer pair | `em20_atck_hammer_shaft` (0x19d220) and `em20_atck_hammer_lower` (0x19d370), 332 B each: the sword template without the m71d mask/tail flag. State 0 calls func_1b9b10(pEm,1,15/14), com_wep_ex_motion_set(pEm,-1,0), frame 2615/2614 and func_1d3e20(&DAT_004e7ce0,pEm,1,120/180); state 1 runs func_1b6f40, func_23e230 and func_253ba0 on the second virtual; the tail runs func_1b9920 and func_248440. Verified both (332 B). |
| EFC blood pair | `efc050d_blood_whip` (0x196fb0) and `efc0501_blood_smoke` (0x198180), 312 B each: classEFC05 state machine with m24 += 4/8, a 0x4ec270 seed advance (`seed*2 + (unsigned)seed>>31 + 1`, xor 0x873ca9e5), m90 reload from seed&0xf + 1, m70/m80 scaled by 0.97f, and the final m23/m10 expiry path. Verified both (312 B). |
| EFC polygon move clone | `efc_con_set_polygon_move` (0x1947f0, 256 B) was cloned byte-exactly from `efc_con_set_polygon_move_event` (0x191650); the body is identical and only the method name/tail symbol differ. Verified (256 B). |
| em01 maul normal clone | `em01_atck_maul_normal` (0x1acb20, 236 B) was cloned byte-exactly from `em01_atck_great_sword_low` (0x1abd90); same body and constants, only the function name differs. Verified (236 B). |
| Em01 burn end clone | `Em01_action_burn_end` (0x1ae730, 224 B) was cloned byte-exactly from `em00_action_burn_end` (0x19fee0); same body and constants, only the function name differs. Verified (224 B). |
| em49 smell clone | `em49_action_smell` (0x3cbbb0, 224 B) was cloned byte-exactly from `em49_action_bark` (0x3cbc90); same body and constants, only the function name differs. Verified (224 B). |
| em02 burn end clone | `em02_action_burn_end` (0x25add0, 224 B) cloned byte-exactly from `em00_action_burn_end` (0x19fee0); only the name differs. Verified (224 B). |
| EFC blood normal | `efc0500_blood_normal` (0x1982c0, 312 B) rebuilt from `efc050d_blood_whip`: same body with `m24 += 1`; the clone tool had shrunk `float m70[4]`/`m80[4]` to `[1]`, which had to be restored. Verified (312 B). |
| em40 stand up | `em40_action_stand_up` (0x339410, 240 B) derived from `Em01_action_appeal`: frame 0x70a7a/64, `motion_adj_neck_dir(pEm,10)`, `thread_mask(pCtrl,0)`, `m750=0`. Moving the `m750` store before the call put it in the `jal` delay slot and made the function exact. Verified (240 B). |
| em23 roll slash clone | `em23_attack_roll_slash` (0x3d7d80, 328 B) cloned byte-exactly from `em23_attack_invite_counter` (0x3d7510); needs `--gp 0x4b8a70`. Verified (328 B). |
| em23 left middle kick | `em23_attack_left_middle_kick` (0x3d6c30, 328 B) is the invite-counter sibling with `func_1b9b10(pEm,0,1)` instead of `(pEm,1,6)`; that also flips the switch constant into `a2`. Verified (328 B). |
| em09 say wait end clone | `em09_action_say_wait_end` (0x303100, 264 B) cloned byte-exactly from `em09_action_sword_fake` (0x302d30); only the name differs. Verified (264 B). |
| Em01 torch | `Em01_atck_torch` (0x1ac1a0, 236 B) is the great-sword-low sibling with `func_250e30(...,1)`, `func_1d3e20(...,0,60)` and state set to 2 after case 1. Verified (236 B). |
| burn start pair | `Em01_action_burn_start` (0x1ae810, 232 B) and `em02_action_burn_start` (0x25aeb0, 232 B) built from the appeal shape: frame 2726/64, `motion_adj_neck_dir(pEm,-1)`, `m750=1`, state++ then the motion check; Em01 adds `m70f=1`. Both verified (232 B each). |
| em00 burn start | `em00_action_burn_start` (0x19ffc0, 256 B) uses a different topology: case 0 increments and falls into the case 1 start body (frame 2721/64), which increments again and breaks; case 2 runs the motion check. Verified (256 B). |
| Com damage crash | `Com_damage_crash` (0x1ca100, 352 B) from `Com_damage_female_gladiator_crash`: `func_1b94d0(pCom,2,4,54)` and no m665 flip. Verified (352 B). |
| em23 right roll kick | `em23_attack_right_roll_kick` (0x3d6d80, 328 B) from `em23_attack_left_middle_kick`: `func_1b9b10(pEm,0,0)`. Verified (328 B). |
| em31 uppercut | `em31_attack_unarmed_uppercut` (0x3a7440, 312 B) from `em31_attack_hedge_thrust`: `func_1b9b10(pEm,0,1)` and `com_wep_ex_motion_set(pEm,1,0)`. Verified (312 B). |
| em23 normal step | `em23_normal_step` (0x3d8150, 296 B) from `em31_normal_step`: `com_wep_ex_motion_set(pEm,4,189)` and frame blend 64. Verified (296 B). |
| em49 sit wait end | `em49_action_sit_wait_end` (0x3cb940, 232 B): m775=1 at entry, frame 0xfff0a02/192, `motion_adj_neck_dir(pEm,-1)`, m750=0; case 1 checks the motion. Verified (232 B). |
| large gladiator fall | `Com_damage_large_gladiator_fall` (0x1c2f60, 464 B) from the female fall: state 2, m665=0, `func_1b94d0(pCom,36,3,-1)`, m66b=0, OR 2; both stores before the tail call keep the schedule. Verified (464 B). |
| em09 say wait | `em09_action_say_wait` (0x303210, 256 B) from `em09_action_say_wait_end`: the second frame request is `func_23e230(motion,0,0)`. Verified (256 B). |
| emf6 one-hand combo | `emf6_attack_onehand_combo` (0x3ae9f0, 296 B) from `em31_attack_hedge_thrust`: `func_1b9b10(pEm,1,0)`, `com_wep_ex_motion_set(pEm,4,97)`, Dir_move when bit 23 is clear, only m8 cleared. Verified (296 B). |
| emf6 roll kick | `emf6_attack_roll_kick` (0x3ae130, 304 B): `func_1b9b10(pEm,0,5)`, Dir_move when bit 23 is clear; the seed GAME_STATE pad had m14 at 0x1e, corrected to 0x14. Verified (304 B). |
| em31 flying knee | `em31_attack_unarmed_flying_knee` (0x3a71b0, 320 B): `func_1b9b10(pEm,0,3)`, `com_wep_ex_motion_set(pEm,1,0)`, Dir_move when bit 23 is set, clears m8/m13/m12. Verified (320 B). |
| em01 sling | `em01_atck_sling` (0x1ac290, 212 B) from `Em01_atck_torch`: no `func_1d3e20`/m632 store, `func_2485c0(...,20,0,0)`. Verified (212 B). |
| Efc1b dispatcher | `Efc1b` (0x31f9b0, 180 B): Efc18 plus the case 7 block calling `efc1b07_move`; switch table pinned at 0x4a1120 via `--rodata`. Verified (180 B). |
| MISSION_DEMO entry | `entry` (0x2ec160, 212 B): ten-case dispatch on m0; cases 3-7 all call `img_entry_03`; table at 0x4a0960. Verified (212 B). |
| MISSION_DEMO move | `move` (0x2ec240, 212 B): ten-case dispatch on m0 to `img_move_00`..`img_move_09`; table at 0x4a0990. Verified (212 B). |
| em2a mot set | `em2a_mot_set` (0x36a430, 204 B): 29-case dispatcher where case 0 plays hfrm<<8/attr and cases 22/23 play 242/243; table at 0x4a2130. Verified (204 B). |
| Pl check guard | `Pl_check_guard` (0x1686e0, 256 B) from `Pl_attack_ck`: the three sub-checks are called with a literal 0 and the result is bool-normalized (`sltu`). Verified (256 B). |
| npc01 sneeze | `npc01_action_sneeze` (0x2783e0, 216 B): state 0 runs `motion_adj_neck_dir(pNpc,-1)`, m750=0, frame 2600/64; state 1 plays 1280/64, sets m698, advances; tail ORs 2 into +0x30. Verified (216 B). |
| Em01 use food | `Em01_action_use_food` (0x1ae2d0, 212 B): failed `func_250e30(...,1)` tail-calls `func_253ba0`; state 0 plays 34 with thread_mask; state 1 waits on `func_1b9f00`. Verified (212 B). |
| em31 hold kick | `em31_attack_unarmed_hold_kick` (0x3a72f0, 336 B) from the flying knee: frame 2634/64 plus `func_23e230(motion,224,0)`. Verified (336 B). |
| emf6 left-low kick | `emf6_attack_left_low_kick` (0x3ae5a0, 368 B): frame 2613/64, `(pEm,0,2)`; when `m71d & 0x10` and `func_23e530` returns 38, stores m738=2817 and state+9=43 and skips the tail OR. Verified (368 B). |
| emf6 left-high kick | `emf6_attack_left_high_kick` (0x3ae880, 368 B): same shape with frame 2611/64 and `(pEm,0,0)`. Verified (368 B). |
| emf6 turn kick | `emf6_attack_turn_kick` (0x3ae260, 368 B): frame 311/64 and `(pEm,0,4)`; early exit on result 50 with m738=3329/state+9=45. Verified (368 B). |
| emf6 left-middle kick | `emf6_attack_left_middle_kick` (0x3ae710, 360 B): frame 2612/64 and `(pEm,0,1)` sharing the switch constant. Verified (360 B). |
| emf6 right-high kick | `emf6_attack_right_high_kick` (0x3ae3d0, 456 B): conditional frame 0x40336/64 for `func_23e590` results 51..53 before the frame 2614/64, and an early exit on result 15 with m738=3073/state+9=44. Verified (456 B). |
| em30 slash | `em30_attack_slash` (0x396520, 368 B): no OR tail; state 0 plays frame 2630/64; state 1 runs Dir_move on bit 23, then plays frame 2631/64 when bit 18 and m71d bit 4 are set. Verified (368 B). |
| em30 roll | `em30_attack_roll` (0x396360, 448 B): four states, frames 2640/2641/2642 with 64, state 1 falls into the state-2 body, state 3 clears m8. Verified (448 B). |
| em30 dash | `em30_attack_dash` (0x395f30, 520 B): state 0 double param-init (1,0)/(1,16) and frame 2634; state 1 plays 2653 with blend 0x40040 and falls into the state-2 body, which spawns sandsmoke when arriving from state 1 and later plays 2636; state 3 clears m8. Verified (520 B). |
| emf2 slash-H | `emf2_attack_slash_h` (0x381420, 344 B): frame 2612/64 with param 24; clears m8 when bit 16 with state+0xe set and again on the second virtual. Verified (344 B). |
| npc01 pour | `npc01_action_pour` (0x278a30, 196 B): state 0 plays frame 2680/64, state 1 calls func_23e230/func_253ba0 and advances; no OR tail. Verified (196 B). |
| em31 unarmed punch | `em31_attack_unarmed_punch` (0x3a7580, 480 B): frame 2640/64; on frame 45 with m71d bit 4 it sets state+9=45, m738=0x1001101 and plays frame 0xf0a51/64 before the OR. Verified (480 B). |
| em42 attack tail | `em42_attack_tail` (0x3905e0, 328 B): frame 2589/64 with param 4; state 1 plays param 5 on bit 18 and spawns the tail effect through `se_call_setid_com` at mE0+0x530. Verified (328 B). |
| em42 attack toss | `em42_attack_toss` (0x390db0, 336 B): frame 5140/64 with param 2; state 1 runs Dir_move with blend 2 and spawns the effect at mE0+0x730. Verified (336 B). |
| em42 attack trunk | `em42_attack_trunk` (0x390c20, 392 B): state 0 chooses param 8/frame 5138 or param 7/frame 5139 from m73a and calls com_wep first; state 1 mirrors toss. Verified (392 B). |
| em02 back roll | `em02_action_back_roll` (0x25b350, 204 B): OR 2 and m4c9=0 at entry; state 0 plays frame 2576/64; state 1 calls func_253ba0 before func_23e230 and advances. Verified (204 B). |
| em09 stand-up chair | `em09_action_standup_chair` (0x3020c0, 228 B): OR 1, m4cd=1 and m730|=6 at entry; state 0 plays frame 1482/64 with com_wep_motion_set and thread_mask; state 1 advances after the motion. Verified (228 B). |
| em01 damage fake attack | `em01_damage_fake_attack` (0x1aa870, 212 B): state 0 calls func_2485c0(36) and the DAT_004e7ce0 effect; state 1 runs com_wep_motion_set/func_23e230/damage_quit/ctrl_resume. Verified (212 B). |
| em23 leave jump | `em23_special_leave_jump` (0x3d5ef0, 256 B): frame 2786/64 with com_wep(4,176) and func_23e230(384/256 from state+0x24); state 1 sets m4cd on bit 22 and clears m8. Verified (256 B). |
| em31 guard wait | `em31_special_guard_wait` (0x3a4bf0, 288 B): state 0 chooses m4c9=33/com_wep(0,0) or m4c9=16/com_wep(1,0) from m51c and plays frame 2780/64; state 1 runs Dir_move and clears m8/m4c9; tail ORs 0x20000000. Verified (288 B). |
| Human weapon drop | `Human_action_wep_drop` (0x2535b0, 300 B): selects a slot from table 0x4590d0 by controller+0xb54->+0x39; empty slot unmasks the thread, sets m698 and plays Human_motion_set(0,10,80); occupied slot calls com_attack_init(33,sel,0) and masks the thread. Verified (300 B). |
| Em01 nuance | `Em01_action_nuance` (0x1ae1b0, 280 B): frame 0xaca with bit 28 when the selection byte is zero, thread_mask, neck -1, m750=1; state 1 advances before func_253ba0; tail ORs 1 and calls em_com_attack_horming(pEm,m69c,64). Verified (280 B). |
| Pl damage hide | `Pl_move_damage_hide` (0x1608c0, 256 B): writes 2 to 0x5233a4; state 0 runs com_damage_init(8,...,10), bumps and clears m66f, applies Pos_set(0,0,45) when m17 is clear and advances; state 1 adds 0xc00 or 0x1004400 to the low byte of +0x14 by the sign of m382. Verified (256 B). |
| Em00 nuance | `Em00_action_nuance` (0x19fa10, 272 B): same two-state layout as Em01 with com_wep(0,0) and frame 0xaca | (sel<<28); state 1 advances before func_253ba0; tail ORs 1 and calls em_com_attack_horming. Verified (272 B). |
| em01 attack fake | `em01_atck_fake` (0x1abcc0, 196 B): state 0 calls func_2485c0(36), the DAT_004e7ce0 effect and clears m632; state 1 runs com_wep_motion_set/func_23e230/ctrl_resume and sets state 2. Verified (196 B). |
| em09 look around | `em09_action_look_around` (0x302c40, 228 B): OR 1 and m775=1 at entry; neck -1, m750=0 before com_wep_motion_set, frame 2756/64; state 1 plays 2560/64 and calls func_253ba0. Verified (228 B). |
| em23 invite start | `em23_special_invite_start` (0x3d66f0, 264 B): frame 2658/64, com_wep(4,189), m4c9=49, state+0x1d=1 and state+0x1e=0; func_23e230 picks 384/256 from state+0x24; state 1 runs Dir_move with blend 48 and clears m8. Verified (264 B). |
| em31 rear somersault | `em31_special_rear_somersault` (0x3a7080, 264 B): frame 2567/64; state 1 runs em31_avoid_check on bit 17 and, when successful, stores state+9=60 and m738=3074 before breaking. Verified (264 B). |
| em2e burn run | `em2e_burn_run` (0x372850, 204 B): state 0 clears pEm+0x9d1, plays frame 2727/64, applies neck -1 and m750=1 and advances; state 1 plays func_23e230 and sets m739=1; tail ORs 8. Verified (204 B). |
| Pl move lockon | `Pl_move_lockon` (0x164600, 252 B): writes 16 to 0x5233a4; state 0 gets the frame from com_wep_ex_motion_calc(pPl,1), selects 195/48 by m4ca, plays it with blend 64/80 from m4e0/m4e1 and calls func_23e230(256); tail ORs 0x4000001. Verified (252 B). |
| female gladiator sitatuki | `Com_damage_female_gladiator_sitatuki` (0x1bf640, 312 B): frames 373/372 with blend 64, func_1bbf10(0x900090d), state 1 func_1b3fe0(m46f), state 2 func_23e230 and func_1b94d0(52,4,-1); tail ORs 0x18. The state increment is emitted before func_1bbf10. Verified (312 B). |
| small gladiator sitatuki | `Com_damage_small_gladiator_sitatuki` (0x1c19b0, 312 B): same as the female variant but the increment follows func_1bbf10 and the tail call is func_1b94d0(44,4,-1). Verified (312 B). |
| generic sitatuki | `Com_damage_sitatuki` (0x1c9fb0, 336 B): frames 372/373 with blend 0x40040; state 2 calls func_1b94d0(2,4,54) when the motion ends or when mId==2 and m666 is negative; tail ORs 0x18. Verified (336 B). |
| em23 invite wait | `em23_special_invite_wait` (0x3d65e0, 264 B): state 0 bumps state+0x1e, plays com_wep(4,189) with m4c9=49 and frame 2659/64 plus func_23e230(384/256) unless func_23e590 returns 99; state 1 runs Dir_move with blend 48 and clears m8. Verified (264 B). |
| weapon blow | `Com_damage_weapon_blow` (0x1c8b90, 236 B): OR 1, weapon_blow_auto_set(m665), m665&=3, frame 0x370|(m665<<28) blend 64 and mB2=(m468+table[0x4b0b48][m665])&0xfff; state 1 returns 1 at the motion end; tail ORs 2. Verified (236 B). |
| damage duck | `Com_damage_duck` (0x1bcc00, 244 B): frames 2576/2577 by m665, Set_all_tbl_efc_pos(59,2048,mE0+48), OR 1 and advance; state 1 returns 1 when the motion ends; tail OR 2. Verified (244 B). |
| Em49 init | `Em49_init` (0x3cbf10, 224 B): installs six callbacks and two 0x3cb750/0x3cb790 handlers, a24=5, m710|=0x10, m714|=8, runs func_256490 and writes 300.0 into the m43c node. The callback addresses are `%hi/%lo` symbol references. Verified (224 B). |
| Em4c init | `Em4c_init` (0x3c9b50, 240 B): installs callbacks 0x3c9a10/0x3c99e0/0x3c9990/0x3c94c0/0x3c94b0 and handlers 0x3c92d0/0x3c9310/0x3c91f0, a24=5, m710|=0x10, m714|=0x0c, copies m664 to m666, writes 300.0 into the m43c node and runs func_256490 last. Verified (240 B). |
| Em35 init | `Em35_init` (0x362320, 216 B): runs Em03_init, installs handler 0x362140, sets m710 bits 0x3200 and clears 0x100000, equips weapons 191/192 unless the 0x4be2e8 area code is 16/18/22/100, writes m75e=-1 and runs Hp_bar_init(1). The area test is an ascending switch. Verified (216 B). |
| Em30 init | `Em30_init` (0x397250, 264 B): installs handlers 0x397200/0x3937f0/0x393840/0x393d80/0x393150/0x392fe0, clears m710 bit 19, sets the work pointer to pEm+0x9a0 with m0a=1 and m18=set_no_work_get(2,0), then m50|=0x8000, m730|=1, m710|=0x88, m448|=0x77000000000, m67c=1 and m75e=-1 twice (the second volatile store reproduces retail's duplicate delay-slot store). Verified (264 B). |
| em03 high kick | `em03_atck_high_kick` (0x34e420, 252 B): state 0 ORs 0x80000000, calls func_1b9b10(0,3), com_wep(0,0), frame 2614/64 and thread_mask; state 1 runs func_23e230/func_253ba0; tail always runs func_1b9920 and em_com_attack_horming(m69c,64). Verified (252 B). |
| Human move step | `Human_action_move_step` (0x253920, 236 B): OR 2 and m4c9=0; state 0 picks motion 17/16 from controller+0xb54->+0x39 and calls Human_motion_set(...,10,64) plus thread_mask; state 1 runs thread_unmask, m698=1 and func_23e230. The `(unsigned char)` cast on the ternary reproduces retail's movz/andi. Verified (236 B). |
| em20 jump kick | `em20_atck_jump_kick` (0x19e800, 292 B): OR 0x80000000, func_1b9b10(0,4), com_wep(0,0), frame 2617/64, the DAT_004e7ce0 effect (1,120) and thread_mask; state 1 runs func_23e230/func_253ba0; tail runs func_1b9920, em_com_attack_horming(m69c,64) and sets motion+0x34 bit 3. Verified (292 B). |
| em00 lariat | `em00_atck_lariat` (0x19f860, 340 B): if Human_hand_attack_possible_check(pEm,pCtrl,1) is zero it runs func_23e230/func_253ba0 and returns; otherwise the OR 0x80000000 setup with func_1b9b10(0,2), frame 2670/64 and the effect; state 1 runs the motion pair; tail runs func_1b9920 and em_com_attack_horming. Verified (340 B). |
| em02 knife thrust | `em02_atck_knife_thrust` (0x259ff0, 344 B): with pEm+0x520 clear it plays Human_motion_set(10,15,64) and returns; otherwise func_1b9b10(2,14), thread_mask, com_wep_motion_set, frame 2617/64 and m71d&=0xcf; state 1 advances; the em_com_attack_horming tail is skipped when m69c is zero. Verified (344 B). |
| morningstar | `Em01_atck_morningstar_normal` (0x1ac8c0, 356 B): func_2485c0(5), DAT_004e7ce0 effect (1,180), thread_mask and m270 seeded from controller+0xb54->+0x3c; state 1 runs func_2485b0 and the m64f==1/m270>0 block that ORs 0x20000 into m630, clears m71d bits 4-5, calls atck_disable_time_add(30) and decrements m270, then advances after func_2484f0. Verified (356 B). |
| em40 right punch | `em40_atck_right_punch` (0x339290, 292 B): OR 0x80000000, func_1b9b10(0,0), com_wep(0,0), frame 2612/64, neck 10, the effect (0,60) with m750=0 filling the call delay and thread_mask; state 1 runs the motion pair; tail horming blend 32. Verified (292 B). |
| em09 tackle | `em09_atck_tackle` (0x301df0, 276 B): OR 0x80000000, func_1b9b10(0,0), com_wep(0,0), frame 2631/64 and thread_mask; state 1 runs com_wep_motion_set, Human_motion_set(10,15,64) and func_253ba0; tail runs func_1b9920 and horming. Verified (276 B). |
| npc01 revenge punch | `npc01_atck_revenge_punch` (0x277e10, 244 B): OR 0x80000000, func_1b9b10(0,1), com_wep(0,0), frame 2610/64; state 1 plays Human_motion_set(10,10,0) and sets m698; tail runs func_1b9920 and horming. Verified (244 B). |
| npc01 punch-R | `npc01_atck_punch_r` (0x277f10, 244 B): the revenge-punch twin with frame 2619/64. Verified (244 B). |
| em02 punch-L | `em02_atck_punch_l` (0x259950, 320 B): Human_hand_attack_possible_check(pEm,pCtrl,1) zero calls func_253ba0 and returns; otherwise OR 0x80000000, func_1b9b10(0,0), thread_mask, com_wep_motion_set and frame 2622/64; state 1 advances; the horming tail is skipped when m69c is zero. Verified (320 B). |
| em02 kick-R | `em02_atck_kick_r` (0x259820, 296 B): OR 0x80000000, func_1b9b10(0,1), thread_mask, com_wep_motion_set and frame 2623/64; state 1 runs the motion pair; tail runs func_1b9920, the conditional horming call and motion+0x34 bit 3. Verified (296 B). |
| knife down-attack | `em02_atck_knife_downatck` (0x259b60, 196 B): m520 clear plays Human_motion_set(10,15,64); bit 55 of +0x4e8 set plays (10,10,64); otherwise table 0x459300 dispatches by state and func_1b9920 runs. Verified (196 B). |
| knife jump | `em02_atck_knife_jump` (0x259f30, 188 B): same guards with bit 24 of +0x4e8 (0x1000000) and table 0x4592e0. Verified (188 B). |
| em02 attack fake | `em02_atck_fake` (0x258d40, 252 B): OR 0x80000000, func_1b9b10(2,1), com_wep_motion_set, frame 2625/64 and m71d&=0xcf with thread_mask; state 1 runs func_23e230, ctrl_resume and thread_unmask then sets state 2. Verified (252 B). |
| npc01 punch-L | `npc01_atck_punch_l` (0x278010, 252 B): OR 0x80000000, func_1b9b10(0,0), com_wep(0,0) and frame 2618/64; state 1 plays Human_motion_set(10,10,0) and sets m698; tail runs func_1b9920 and horming. Verified (252 B). |
| em03 roll kick | `em03_atck_roll_kick` (0x34e170, 276 B): OR 0x80000000, func_1b9b10(0,8), com_wep(0,0), frame 2632/64, m71d&=0xcf and thread_mask, then state=1; state 1 runs the motion pair; tail runs func_1b9920 and horming. Verified (276 B). |
| em03 sitatuki | `em03_atck_sitatuki` (0x34e290, 388 B): OR 0x80000000, func_1b9b10(0,6), com_wep(0,0), frame 2622/64, m71d&=0xcf and thread_mask; state 1 clears m71d bits 4-5 on a nonzero high nibble and, when frame_no_get > 30, requests (frame<<16)|0x13f; state 2 runs the motion pair; tail func_1b9920 and horming. The `> 30` comparison form is what puts the mask test in `at`. Verified (388 B). |
| em30 ele provoke | `em30_ele_provoke` (0x394ac0, 364 B): state 0 sets m8, com_wep(0,0), frame 0x10000aca/64 and the se_call_setid_com(0x2a30090c,mE0+0x2b0) effect; state 1 plays frame 2560/80 when the work+0x18 target byte 0x9a9 is 36, otherwise clears m8; state 2 clears m8 unless the byte is 36. Verified (364 B). |
| large gladiator kirimomi | `Com_damage_large_gladiator_kirimomi` (0x1c3570, 368 B): state 0 picks frame 908/907 and mB2 offset 2432/1664 by m665, ORs 1, advances and calls func_1bbf10(0x900090d); state 1 calls func_1b3fe0(m46f,0,m665); state 2 sets m665/m66b and calls func_1b94d0(36,4,-1); tail ORs 4. The empty case 3 is needed for the 3/2/1/0 dispatch chain. Verified (368 B). |
| em23 notice slash | `em23_attack_notice_slash` (0x3d73a0, 368 B): state 0 advances, clears m71d, sets m8, calls func_1b9b10(1,8), com_wep(4,189), frame 2665/64, func_23e230(384/256), ORs 0x80000000 and spawns se_call_setid_com(0x2a230900,mE0+0x2b0); state 1 runs Dir_move blend 48, func_1b9920, clears m8 and ORs 0x40000000. Verified (368 B). |
| em23 triple slash | `em23_attack_triple_slash` (0x3d7ed0, 608 B): state 0 setup with frame 2628/64; states 1-3 share the Dir_move(48)/func_1b9920 block and, on bit 18 with m71d bit 4, advance and play frame 1349 (param 1) for m73b==2 or 1350 (param 2) with func_23e230 before returning; otherwise clear m8 and OR 0x40000000. The default is a `goto done` label. Verified (608 B). |
| em23 double kick | `em23_attack_double_kick` (0x3d69b0, 640 B): state 0 setup with frame 2643/64; state 1 runs Dir_move blend 96, func_1b9920 and the frame-55/m71d-bit-4 block that advances and plays frame 2632/64 with Dir_move blend 4096 before OR 0x80000000; state 2 repeats the Dir_move/func_1b9920/OR-0x40000000 tail. Verified (640 B). |
| em30 ele laugh | `em30_ele_laugh` (0x394930, 392 B): state 0 sets m8, com_wep(0,0), frame 0x20000aca/64 and spawns se_call_setid_com(0x2230090a, mE0+0x2b0); state 1 on motion end plays frame 2560/80 when work+0x30 bit 3 is set, else clears m8; state 2 clears m8 unless bit 3 is set. Verified (392 B). |
| stonepole break | `em20_atck_stonepole_break` (0x19c4a0, 364 B): OR 0x80000000, com_wep(-1,0), frame 0x10000aca/64, func_1b9b10(0,7) and thread_mask; state 1 plays frame 3897/64 once the frame is above 139; state 2 runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920, horming and m7c7=1. Verified (364 B). |
| double axe handle | `em00_atck_double_axe_handle` (0x19f680, 476 B): state 0 rejects via a shared short-circuit condition over both `func_250f10` checks and m51c/m520, else ORs 0x80000000, calls func_1b9b10(0,3), com_wep(0,0), frame 2669/64, func_1d3e20(1,120), thread_mask, advances and masks m71d with 0xcf, then falls into state 1: on motion end runs func_23e230/func_253ba0, and on frame 104 with m71d bits 4-5 spawns se_call_setid_com(0x2200090a, p+0x90); tail runs func_1b9920 and horming. Verified (476 B). |
| em31 back to back | `em31_normal_back_to_back` (0x3aa3c0, 332 B): state 0 sets m8, com_wep(0,0) and plays frame 2608/64 unless motion_no_get(0) is 48, then falls into state 1: Dir_move toward Dir_get(p+m90,p+m98,DAT->m1c+m90/+m98) plus 2048 masked to 0xfff, clearing m8 when the motion ends, m10 < 300.0f or m12 is set; tail ORs 1. Verified (332 B). |
| em01 spear normal | `em01_atck_spear_normal` (0x1ac6f0, 464 B): attack-possible guard; mTask 0 runs ctrl_init(10,0,0), func_1d3e20(1,180), thread_mask, advances and clears m632, then falls into state 1: attack_prepare, then on m64f==1 a switch over work+0x39 (case 0 checks m71d bits 4-7, case 2 checks frame > 22) ORs 0x20000, masks m71d with 0xcf and calls atck_disable_time_add(60); when em_com_attack_ctrl reports done it runs func_23e230/func_253ba0 and advances. Verified (464 B). |
| em01 axe normal | `Em01_atck_axe_normal` (0x1acee0, 464 B): same skeleton as spear normal with ctrl_init(4,0,0), func_1d3e20(0,60), disable time 30 and the case-2 frame threshold above 60. Verified (464 B). |
| em31 normal wait | `em31_normal_wait` (0x3aa660, 336 B): state 0 sets m8, com_wep(0,0) and plays frame 2608/64 unless motion_no_get(0) is 48, then falls into state 1: Dir_move to m14 with blend 64, func_3a42c0 success sets m9=60 and m738=3074 and returns before the tail, else clears m8 when the motion ends, m10 < 300.0f or m12 is set; tail ORs 1. Verified (336 B). |
| em31 spear roll | `em31_attack_spear_roll` (0x3a7b10, 568 B): state 0 advances, clears m71d, sets m8, func_1b9b10(1,19), com_wep(0,0), frame 2616/64, ORs 0x80000000 and spawns se_call_setid_com(0x2c31090b,2,p[2],mE0+0x2b0); state 1 Dir_move to m14/64 then on motion end sets m4=120, com_wep and frame 313/64; state 2 Dir_move, func_1b9920 and decrements m4 or advances with frame 2618/64 before OR 0x40000000; state 3 clears m13/m12/m8 on motion end. Verified (568 B). |
| em31 thrust | `em31_attack_thrust` (0x3a9940, 728 B): state 0 advances, clears m71d, sets m8, func_1b9b10(1,10), com_wep(0,0), frame 2625/64 and ORs 0x80000000; state 1 Dir_move on bit 23, func_1b9920, then on bit 18 with m71d bit 4 advances, clears m71d, com_wep and plays frame 66/64, else clears m8 on motion end and ORs 0x40000000; state 2 Dir_move then on motion end advances with func_1b9b10(1,11), com_wep and frame 67/64; state 3 Dir_move, func_1b9920, then on motion end clears m8/m13/m12; both later states OR 0x40000000. Verified (728 B). |
| em01 gladius normal | `Em01_atck_gladius_normal` (0x1ad460, 480 B): guard failure calls func_253ba0 and returns; mTask 0 runs ctrl_init(2,0,0), func_1d3e20(0,60), thread_mask and advances; state 1 on m64f==1 switches over work+0x39 (case 0 checks m71d bits 4-7, case 2 checks frame > 42), ORs 0x20000, masks m71d and calls atck_disable_time_add(30); the attack ctrl tail runs func_23e230/func_253ba0 and advances. Verified (480 B). |
| em09 gladius fix | `em09_atck_gladius_normal_fix` (0x301890, 472 B): gladius skeleton with ctrl_init(2,1,0); the constant-1 live across the dispatch selects the retail register split. Verified (472 B). |
| em01 great sword | `em01_atck_great_sword_normal` (0x1acc10, 720 B): guard failure calls func_253ba0 and returns; mTask 0 runs ctrl_init(12,0,0), func_1d3e20(0,60), thread_mask and advances; state 1 splits on work+0x39: when zero, m64f cases 1 and 3 check frame > 35/45 plus m71d bits 4-7; otherwise they check s0 >= 2/3 and frame > 35/45; each trigger ORs 0x20000, masks m71d and calls atck_disable_time_add(30); the attack ctrl tail runs func_23e230/func_253ba0 and advances. Verified (720 B). |
| em01 scimitar normal | `Em01_atck_scimitar_normal` (0x1ad0b0, 944 B): guard failure calls func_253ba0 and returns; mTask 0 runs ctrl_init(3,0,0), func_1d3e20(0,60), thread_mask and advances; state 1 splits on work+0x39: when zero, m64f cases 5/3/1 check frame > 32/32/28 plus m71d bits 4-7; otherwise the same cases check s0 >= 4/3/2 and frame > 32/32/28; triggers OR 0x20000, mask m71d and call atck_disable_time_add(30); the attack ctrl tail runs func_23e230/func_253ba0 and advances. Verified (944 B). |
| em03 sword normal | `em03_atck_sword_normal` (0x34df80, 492 B): when m51c is zero runs func_250fd0(10,15,64) and func_253ba0 then returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(1,21), com_wep_motion_set, frame 2636/64, masks m71d and advances; state 1 above frame 114 triggers when (work+0x39==0 and m71d bits 4-7) or work+0x39==2, masking m71d and playing frame 1357/64 with func_1b9b10(1,22), then advances; state 2 on motion end runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920 and horming. Verified (492 B). |
| em03 knife normal | `em03_atck_knife_normal` (0x34d8e0, 344 B): when m520 is zero runs func_250fd0(10,15,64) and func_253ba0 then returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(2,17), com_wep_ex_motion_set(1,0), frame 2620/64, masks m71d and advances; state 1 on motion end runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920 and horming. Verified (344 B). |
| em03 sword fast | `em03_atck_sword_fast_normal` (0x34dce0, 660 B): m51c-zero guard; state 0 ORs 0x80000000, thread_mask, func_1b9b10(1,23), com_wep_motion_set, frame 2617/64, masks m71d and advances; state 1 above frame 25 either triggers (work39==0 with m71d bits or work39>=2) with func_1b9b10(1,24) and frame 1338/64 and advances, or sets state 3; state 2 above frame 24 triggers when work39==0 with m71d bits or work39>=3 with func_1b9b10(1,25) and frame 1339/64, then advances; state 3 on motion end runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920 and horming. Verified (660 B). |
| em07 attack normal | `em07_atck_normal` (0x2e9480, 420 B): state 0 ORs 0x80000000, func_1b9b10(0,0), frame 2611/64, masks m71d and advances; state 1 above frame 30 triggers when (work+0x39==0 and m71d bits 4-7) or work+0x39==2, masking m71d, playing frame 2612/64 and advancing; state 2 on motion end runs func_250fd0(10,10,0) and sets m698; tail runs func_1b9920 and horming. Verified (420 B). |
| em02 sword normal | `em02_atck_sword_normal` (0x258e40, 492 B): when m51c is zero runs func_23e230/func_253ba0 then returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(1,19), com_wep_motion_set, frame 2628/64, masks m71d and advances; state 1 above frame 103 triggers when (work+0x39==0 and m71d bits 4-7) or work+0x39==2, masking m71d, playing frame 1349/64 with func_1b9b10(1,20) and advancing; state 2 on motion end runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920 and horming. Verified (492 B). |
| em02 knife normal | `em02_atck_knife_normal` (0x25a150, 932 B): m520-zero guard runs func_250fd0(10,15,64)/func_253ba0 and returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(2,11), com_wep_motion_set, frame 2611/64, masks m71d and copies work+0x3c into the m270 short with a zero fallback to 1; state 1 on motion end plays frame 308 and advances; state 2 on motion end splits on work+0x39 (zero: frame 309/state 20; else frame 310/OR 0x80000000/func_1b9b10(2,12)/mask/state 10); state 10 decrements m270 and either replays frame 1332/state 2, plays frame 312 with func_1b9b10(2,13) for work39>1, or frame 311/state 20 via the shared `goto frame311` label; state 20 on motion end runs func_23e230/func_253ba0; tail runs func_1b9920 and horming. Verified (932 B). |
| em03 sword tuki | `em03_atck_sword_tuki` (0x34db90, 336 B): when m51c is zero runs func_250fd0(10,15,64) and func_253ba0 then returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(1,26), com_wep_motion_set, frame 2627/64, masks m71d and advances; state 1 on motion end runs com_wep_motion_set/func_23e230/func_253ba0; tail runs func_1b9920 and horming. Verified (336 B). |
| em23 normal wait | `em23_normal_wait` (0x3d86f0, 344 B): state 0 advances m73b, sets m8, com_wep(4,189), and unless motion_no_get(0) is 48 plays frame 2608/64 with func_23e230(384/256 by m24), then falls into state 1: Dir_move to m14 with blend 48; a nonzero em23_avoid_check returns after em23_avoid_think(avoid_no), else clears m8 when the motion ends or m10 < 220.0f; tail ORs 1. Verified (344 B). |
| pl10 damage high | `pl10_move_damage_high_common` (0x2827b0, 280 B): sets 0x5233a4=2; state 0 picks damage_init(6, m665, 60,10,0) for m15==58 via a single-case switch, else damage_init(2, Dir_base_get(mE0,m468)^1, 60,-1,0), clears m66f and advances; state 1 on damage_move success either Pl_wait_param_set(0) when m382 >= 0 or adds 0x02004400 to the m14 byte as a 32-bit overlapping store, clears m66f and returns 1; otherwise 0. Verified (280 B). |
| em23 normal walk | `em23_normal_walk` (0x3d8280, 472 B): state 0 advances, sets m8 and com_wep(4,189), then a grouped m73a switch (0/3: DAT_00485720[m73a]|0xa00 with blend 64; 1/2: |0x5e0a00 with blend 192) plays the frame and func_23e230(384/256 by m24); state 1 Dir_move to m14 with blend 48, a nonzero em23_avoid_check returns after em23_avoid_think, else clears m8 on motion end; tail ORs 2. The 1/2 group must be declared before 0/3 to get retail's 2/1/3/0 compare order. Verified (472 B). |
| npc01 head swim | `Npc01_action_head_swim` (0x278740, 272 B): a local HEAD_SWIM pointer at pNpc+0x9a0 is hoisted before the switch; state 0 plays frame 0x000f0a25 (or 0xa24 when +4 is zero) with blend 64 and advances; state 1 on motion end runs func_23e230/func_253ba0 and advances; state 2 falls to the tail; tail ORs 2 into pNpc+0x30. Verified (272 B). |
| em31 normal turn | `em31_normal_turn` (0x3aa240, 384 B): state 0 advances, sets m8, and unless motion_no_get(0) is 48 runs com_wep(0,0) and frame 2608/64; state 1 Dir_move to m14 with blend 64 and falls into state 2: func_3a42c0 success sets m9=60 and m738=3074 and returns before the tail; otherwise on motion end a frame-3 result sets m750=3, motion_adj_neck_dir(-1), com_wep(0,0) and frame 2608/64, then clears m8; tail ORs 1. Verified (384 B). |
| em31 go around | `em31_normal_go_around` (0x3a9da0, 568 B): state 0 advances, sets m8/mE, stores emr_near_node_get into m28; a line-check failure sets m9=36/m738=1025 and returns; when Vu0_distance < 100 it advances to the next (mF==0) or previous node; com_wep(0,0) and frame 2562/64. State 1 recomputes m14 from Dir_get against node+0x20/+0x28, Dir_move blend 64, then mC==7 returns after clearing m8, distance < 100 clears m8, func_3a42c0 success sets m9=60/m738=3074 and returns, else em31_around_attack_check. Verified (568 B). |
| em23 avoid step | `em23_special_avoid_step` (0x3d6420, 436 B): state 0 advances, sets m8, com_wep(4,189) and plays DAT_004857c0[m73a]|0xa00 with blend 64; state 1 Dir_move to m14 with blend 48, then a motion_no_get switch (5: Pos_set(0,0,5), 6: (0,0,-5), 7: (3,0,0), 8: (-3,0,0)); clears m8 on motion end; tail ORs 2. Verified (436 B). |
| em23 fire barrel | `em23_special_fire_barrel` (0x3d57d0, 420 B): state 0 advances, sets m8, m4cd=-1, com_wep(4,189), m4=180 and frame 5322/0; state 1 on motion end advances, clears m2d/m2e, sets m26=1, com_wep(4,189) and frame 2560/0; state 2 decrements m4 or, when zero, scans the 0x4e69f0 list for data+2==44 and on none sets m26=0, m9=39 and m738=1793; tail ORs 7 into the signed m730. Verified (420 B). |
| em23 berserk | `em23_special_berserk` (0x3d55a0, 552 B): state 0 sets m8, m24=1 and m22=1800, advances, com_wep(4,176), frame 2788/64, creates a SCREFC effect (id 22) into m28; when present clears record+3, clears its 10-byte array at +0x34 except index 4, stores 0x00202064 at +0x48 and 150 at +0x4d. State 1 spawns se_call_setid_com 0x32230900 at frame 114 and 0x31230900 at frame 298, sets record+3=1 at frame 300, and clears m8 on motion end. Verified (552 B). |
| em30 normal avoid | `em30_normal_avoid` (0x3966b0, 412 B): state 0 advances, sets m8, com_wep(0,0), plays DAT_0047e8a0[m73a]|0xa00 with blend 64 and func_23e230(320,0); state 1 Dir_move to m14 with blend 16, then a motion switch (14: Pos_set(-6,0,0), 15: (6,0,0), 16: (0,0,-6)) with cases declared 16/15/14 to get the 14/15/16 chain; clears m8 on motion end; tail ORs 2. Verified (412 B). |
| emf2 normal avoid | `emf2_normal_avoid` (0x381c70, 452 B): same avoid skeleton with DAT_004b1ee8, table 0x473980, func_23e230(288,0), Dir_move blend 64, and motion cases 5/6/7/8 mapped to (0,0,5)/(0,0,-5)/(6,0,0)/(-6,0,0). Verified (452 B). |
| em30 normal step | `em30_normal_step` (0x396850, 452 B): same avoid skeleton with table 0x47e890, func_23e230(320,0), Dir_move blend 64, and motion cases 5/6/7/8 mapped to (0,0,4)/(0,0,-4)/(4,0,0)/(-4,0,0). Verified (452 B). |
| em05 whistle call | `em05_action_whistle_call` (0x2f2cb0, 228 B): ORs 1 into m20 then a 2-state task; state 0 runs motion_adj_neck_dir(-1), clears m750, thread_mask, com_wep(4,41), frame 2795/64 and sets state 1; state 1 on motion end runs func_23e230(128,0)/func_253ba0 and advances. Verified (228 B). |
| em00 action caution | `Em00_action_caution` (0x1a09d0, 300 B): a nonzero m4ca calls func_253ba0 and returns before the tail; state 0 runs com_wep(0,0), picks frame 2600 (work+0x39==0) or 2601 with blend 80, motion_adj_neck_dir(-1) and advances; state 1 on motion end runs func_23e230(0,0), advances and calls func_253ba0; tail ORs 1 into m20. Verified (300 B). |
| em01 arrow shot | `Em01_atck_arrow_shot` (0x1ac080, 284 B): attack-possible guard with parts=1; sets m812=1; state 0 either (m6e8&3)!=3 runs Human_motion_set(10,10,80)/func_253ba0 and sets state 2, or initializes ctrl 19, thread_mask, advances and clears m632; state 1 runs attack_prepare and on attack ctrl completion func_23e230/func_253ba0 and state 2. Verified (284 B). |
| large gladiator crash | `Com_damage_large_gladiator_crash` (0x1c32a0, 328 B): state 0 plays frame 901/64, ORs 1 into m30, advances, calls Call_dmg_se(0x0900090d) and on m460 bit 0 spawns se_call(0x4530b00, pCom, pCom+0x90); state 1 runs hit_stop_init(m46f,0,m665) and falls into state 2, which on motion end runs func_23e230, sets m665=1, m66b=2 and com_damage_change(36,4,-1); case 3 breaks to the tail, which ORs 8 into m30 and returns 0. Verified (328 B). |
| em05 whistle call | `em05_action_whistle_call` (0x2f2cb0, 228 B): ORs 1 into m20 then a 2-state task; state 0 runs motion_adj_neck_dir(-1), clears m750, thread_mask, com_wep(4,41), frame 2795/64 and sets state 1; state 1 on motion end runs func_23e230(128,0)/func_253ba0 and advances. Verified (228 B). |
| em00 action caution | `Em00_action_caution` (0x1a09d0, 300 B): a nonzero m4ca calls func_253ba0 and returns before the tail; state 0 runs com_wep(0,0), picks frame 2600 (work+0x39==0) or 2601 with blend 80, motion_adj_neck_dir(-1) and advances; state 1 on motion end runs func_23e230(0,0), advances and calls func_253ba0; tail ORs 1 into m20. Verified (300 B). |
| em01 arrow shot | `Em01_atck_arrow_shot` (0x1ac080, 284 B): attack-possible guard with parts=1; sets m812=1; state 0 either (m6e8&3)!=3 runs Human_motion_set(10,10,80)/func_253ba0 and sets state 2, or initializes ctrl 19, thread_mask, advances and clears m632; state 1 runs attack_prepare and on attack ctrl completion func_23e230/func_253ba0 and state 2. Verified (284 B). |
| large gladiator kiriage | `Com_damage_large_gladiator_kiriage` (0x1c33f0, 372 B): state 0 plays frame 917/64, ORs 1 into m30, advances and calls Call_dmg_se(0x0900090d); state 1 runs hit_stop_init(m46f,0,m665) and advances; state 2 on motion end runs func_23e230, sets m665=1, m66b=2, com_damage_change(36,4,-1), and when m4c8 is set ORs 8 into the motion field at 0x34; the tail ORs 8 into m30 when seq_get(0) has 0x00080000, else 4, and returns 0. Verified (372 B). |
| large gladiator burn | `Com_damage_large_gladiator_burn` (0x1c3130, 356 B): state 0 ORs 1 into m30, plays frame 2726/64, sets m270=4, advances then calls Call_dmg_se(0x0b00090d); state 1 on m270 expiry, unless m1 is set with m710 bit 9, calls throw_param_set(m51c,3,0) and throw_param_set(m520,4,0), then advances; state 2 on motion end runs func_23e230 and returns 1; tail ORs 2 into m30. Verified (356 B). |
| small gladiator guard | `Com_damage_small_gladiator_guard` (0x1c12b0, 420 B): splits m665 into direction (>>4) and variant (&0xf); state 0 ORs 1 into m30, calls com_wep(0 or 1,0) by direction, Com_damage_guard_efc_set(direction), frame 353/64 and sets m500 to -30 (variant nonzero) or -18, then advances; state 1 while m500 is nonzero runs Pos_set2(pCom+0x90, m4fe, 0,0,m500) and adds 0.75 clamping above zero, then Dir_move(m4fe,256) and sets the return when m1==2 with damage_cancel_check or on motion end; tail ORs 0x20000001 into m20. Verified (420 B). |
| small gladiator middle | `Com_damage_small_gladiator_middle` (0x1c2b30, 492 B): state 0 plays DAT_00437be0[m665]|0xa00 with blend 64, sets mB2 from m468+DAT_004b0b48[m665] masked to 0xfff, when m38 bit 5 is clear and m5e6>=m5e4 sets m66d=1 and zeroes m5e6 if m1==0, then Call_dmg_se(0x0500090d), OR 1 into m30 and advance; state 1 hit_stop_init(m46f,0,m665) and advance; state 2 when m1==0 and frame > 25 calls Pl_guard_ck and stores guard_flag_get into m4c9, and on motion end either com_damage_init(11,1,com_damage_stun_time_get(0),0,m670) when m66d and m382>=0 or returns 1; tail ORs 2 into m30. Verified (492 B). |
| small gladiator swoon | `Com_damage_swoon` (0x1c49e0, 200 B): state 0 plays frame 2734/80, clears m48c, m48e and m4cd, sets bit 4 in 0x552230 and advances; the shared tail sets m71f=1 when m1 is 1 or 2 and ORs 0x100000008 into m30, returning 0. Verified (200 B). |
| damage slip | `Com_damage_slip` (0x1c8ac0, 208 B): state 0 ORs 1 into m30, plays frame 2775/64 and advances; state 1 on motion end runs func_23e230, com_damage_change(2,4,54), sets m66b=1 and clears m4cd; tail ORs 8 into m30 and returns 0. Verified (208 B). |
| bird dead | `Com_damage_bird_dead` (0x1be740, 236 B): state 0 plays frame 835/64, sets mB2 from m468+2048 masked to 0xfff, ORs 1 into m30, advances and breaks; state 1 runs hit_stop_init(m46f,0,0) and advances; state 2 sets the return when the motion ends; tail ORs 2 into m30. Verified (236 B). |
| lever pull | `Com_damage_lever_pull` (0x1c5910, 256 B): state 0 ORs 1 into m30, plays frame 0x200005ba with blend 64, calls Call_dmg_se(0x0500090d) and advances; state 1 on motion end runs func_23e230, sets the return and advances; case 2 breaks to the tail, which ORs 0x20000000000000 into m20 and 2 into m30. Verified (256 B). |
| bird burn | `Com_damage_bird_burn` (0x1be830, 288 B): state 0 plays frame 2628/64, sets m270=4 and advances; state 1 on m270 expiry calls throw_param_set(m51c,3,0) and throw_param_set(m520,4,0) then advances; state 2 sets the return on motion end; tail ORs 0x20000000000 into m20 and 2 into m30. Verified (288 B). |
| duck fall | `Com_damage_duck_fall` (0x1bcae0, 288 B): state 0 plays frame 277/64, sets m4c8=1 and m244=-10 then falls into state 1; state 1 either plays frame 1302/64 and sets state 2 when m4c8 is clear, or Pos_set(pCom,0,m244,0) and copies m244 to m674, then ORs 4 into m30; state 2 sets the return on motion end and ORs 2 into m30. Verified (288 B). |
| damage burn | `Com_damage_burn` (0x1c9490, 332 B): state 0 ORs 1 into m30, plays frame 2726/64, calls Call_dmg_se(0x0b00090d), sets m270=4 and advances; state 1 on m270 expiry, unless m1 is set with m710 bit 9, calls throw_param_set(m51c,3,0) and throw_param_set(m520,4,0), then advances; state 2 sets the return on motion end; tail ORs 2 into m30. Verified (332 B). |
| damage haziki | `Com_damage_haziki` (0x1c9070, 368 B): state 0 branches on m665 (0: com_wep(1,0), frame 1412/64, haziki_efc_set(1), m668+=2 and break; else: com_wep(1,0), frame 1428/64, OR 1 into m30, haziki_efc_set(2), then m668+=1 falls into state 1 when m665==1 or m668+=2 and breaks); state 1 advances when Dir_move(m4fe,256) returns 0; state 2 sets the return on motion end; tail ORs 0x100000000 into m20 and 2 into m30. Verified (368 B). |
| damage hide | `Com_damage_hide` (0x1c9c80, 288 B): state 0 ORs 1 into m30, com_wep(4,230), frame 982/64, Call_dmg_se(0x0500090d) and when m28 bit 7 is set ORs 0x80 into m20, then advances; state 1 runs hit_stop_init(m46f,0,0) and advances; state 2 sets the return on motion end; tail ORs 0x100 into m20 and 2 into m30. Verified (288 B). |
| tiger low | `Com_damage_tiger_low` (0x1be610, 276 B): state 0 plays frame 880/64, calls Call_dmg_se(0x0500090d), ORs 1 into m30 and advances; state 1 runs hit_stop_init(m46f,0,0) and advances; state 2 uses a one-case switch on stand_damage_cancel_check to set the return, then also sets it on motion end; tail ORs 2 into m30. Verified (276 B). |
| damage stun | `Com_damage_stun` (0x1c95e0, 412 B): state 0 picks frame 2729 (m665==0, m668+=1) or 2730 (m668+=2), calls Call_dmg_se(0x0400090c,1) and clears m5e6 when m1==2; state 1 on motion end plays frame 426/64 and advances; state 2 subtracts (short)(Pl_pad_input_check*10+1) from m666 when m1==0 or decrements it, setting the return when negative; tail ORs 0x20 into m30. Verified (412 B). |
| bird low | `Com_damage_bird_low` (0x1be950, 388 B): state 0 switches on m665 (0: frame 838/64, mB2 = m468+2048; 1: 839/64, +1024; 2: 840/64, -1024; all masked 0xfff), then calls Call_dmg_se(0x0500090d), ORs 1 into m30 and advances; state 1 runs hit_stop_init(m46f,0,0) and advances; state 2 sets the return on motion end; tail ORs 2 into m30. Verified (388 B). |
| `Set_blood_neck2`/`Set_blood_neck` near miss: 3-word branch threading | 0x2f3c00/0x2f4ab0 (316 B) now match in size and body: type table, `((uint64)type & 0xffffffff) << 32 | 0x4180002/0x3180001`, func_1eadb0 allocation and the func_2f44d0/func_2f4bf0 tail all match. The three remaining words are the case exits at 0x2f3c74/84/94: retail branches to the default block's trailing `b` (0x2f3ca8), MWCC threads directly to 0x2f3cb8. Explicit default/null nops and distinct assignment spellings do not disable that branch threading. |
| `Em03_chop00_init`/`Em01_chop00_init` near miss: 19-word allocation | 0x3211e0/0x322190 (312 B) are now exact-size and instruction-identical: `Dir_get` with the 0x4c8b40/0x4c8b48 globals, the 32-step rng jitter, `Dir_base_get`, `com_damage_init(p,52/2,flag,0,-1,0)`, the mB2/m306/m46e stores and the `{0,0,0,1}` vector with Set_blood_neck/Set_blood_neck2 id 265. The 19 differences are pure register allocation (`p` in s2/s1/s0 and angle/dir/flag in s1/s0); O2/O3/O4 and other toolchains do not flip it. |
| `em42_normal_walk` near miss: dispatch delay slots | 0x391370 (416 B) is a four-state walk with movz-selected frames `(m73a != 0 ? 14/2/15 : 12/1/13) | 0xa00` and a state-2 Dir_move. The bodies and selects match, but 3.0b38 emits 424 B / 54 words: in the m73b dispatch retail fills the delay slots with the next compare constants (`li a2,2` then `li v1,1`), while ours leaves a nop after the 2 test; source case order 3,2,1,0 makes it worse (92 words). |
| bzip `decompress` near miss: last 18 words | 0x2a13c0 (9,568 B) is down to an exact-size, 18-word tie. Eight words are commutative `addu` operand swaps (`v0,v0,v1` vs `v0,v1,v0`); six are the `len` row address build around 0x2a23cc (`s + 0xae8c` before `2*(t+off)` and an explicit `addiu +0`); four are the `mtfa + mtfbase + 0` sequence around 0x2a2b70. Source `bzip-18-mtf-decrement-store/mtf-0-0.cpp`, compiler `matching-profiles --profile=decoder`, `-O3 -Cpp_exceptions=off -sdatathreshold=0`, size 9,568. Base-first rewrites, natural subscripts, pragmas and all usable toolchains do not reduce the count; see `decomp/build/largest-function-pilot/bzip-18-analysis.md`. |
| `npc01_atck_revenge_punch` near miss: 4-word allocation | 0x277e10 (244 B) matches the full body but MWCC puts the switch constant 1 in `v0` and the state in `v1`; retail uses `a2` for the constant and `v0` for the state (`beq v0,a2`). The four words are `li`/`lbu`/two `beq` register assignments. Lever search, local-state and case-order variants did not flip it. The sibling `npc01_atck_punch_r` (0x277f10) has the same shape. |
| `move_sub_get`/`move_value_get` near miss: 6 words | 0x23e0f0/0x23e160 (112 B) are exact-size after the union/`__int128` layout and explicit `nop`s, but MWCC folds the final `+32` into `lq v1,32(v1)` instead of retail's `addiu v1,v1,32; lq v1,0(v1)`, and the first branch/delay order differs by one slot. Six words remain; volatile pointer and pointer-increment spellings did not force the split. |
| `Set_Fire_ev`/`Set_torch_fire` near miss: effect setup | 0x21c280/0x21c410 (392 B) are reconstructed from the known `om0f_init` signature. The struct/field layout is close but the current build is 376 B/51 words off; the remaining difference is the positive-guard/return layout, the seed calculation register allocation, and the `m18` lookup sequence. Not registered. |
| `Human_action_walk_around` near miss: state register | 0x251210/0x251650 (204 B) are exact-size, 3 words off: retail keeps the switch state in `a2`, MWCC puts it in `a1`. Local-state, volatile, cast and if/else forms did not flip it. |
| `emf2_normal_stand_up` solved (historical): store scheduling | 0x381b80 (236 B) was a seven-word near miss where 3.0b38 moved the +8 store into the jal delay and left the +0xa store after the call. `mutate.py` found the missing `store-before-call` source rewrite and the function is now verified byte-identical (236 B); the current verified row is above. |
| `Emc_env_target_location_check` near miss: short-return extension | 0x291580 (220 B) returns two flags: bit 1 when `Vu0_distance(target+0x90, chr+0x90) > n_dist`, bit 2 when `Dir_ck(chr->mB2, Dir_get(chr+0x90, chr+0x98, target+0x90, target+0x98), 1024)` is nonzero, from state 1 only (null target/state 0 return 0). A 220-byte body matches the size with the `return 0` null guard and a post-guard result local, but retail sign-extends Dir_get's short return *before* the Dir_ck call (`dsll32/dsra32 a1`), while 3.0b38 passes v0 raw and instead extends Dir_ck's return; declaring Dir_get/Dir_ck as int with a `short` local grows the frame to 228 B. 17-28 words remain. |
| cms m2v dec callback | `CmsM2VDecCallBack` (0x30f540, 136 B) copies the payload to `(CmsMovieDMABuff + CmsMovieDMANext + CmsMovieDMAReqSize[DemuxBuffNo])` with the top four address bits forced to 0x2000_0000, advances the request-size slot and returns 1. The sum must be pointer arithmetic on the `unsigned char *` buffer: the integer cast spelling keeps the second term as the destination (`addu v1,a0,v1` instead of retail `addu a0,a0,v1`, plus the following load target), which is two words off. Verified (136 B). |
| `make_mess_list` near miss: loop entry order | 0x219960 (168 B) filters tagMOJIDATAINFO entries (flag bit 2 and char code 1) into the pointer list and aborts when the skipped byte offset exceeds mData_size. The retail loop stores the current candidate pointer before testing it, advances the slot only on acceptance and reloads mMess_num each round; member/local size forms and continue/break restructurings all land 8-24 words away (176-192 B). |
| `Pl_move_attack` near miss: mode-chain layout | 0x161bc0 (232 B) consumes the +0x6c8 timer in state 1, then for `m7ec & 0x10000` computes 0/1/2 from `m448 & 0xc0`, `m7ec & 0x400000` and the `m520->m4e8` high bit (0x800000000000), and ORs 0x400 into m20 when nonzero. The default-1 forms shrink to 208 B, the explicit if/else-if chain is 240 B; retail keeps the 0-set and the three 1-set blocks separate, so none of the C shapes reproduce its block layout. |
| `em06_atck_normal_r` near miss: `m51c` base register | 0x2b2fd0 (456 B) reaches a 14-word diff with the correct 20/225/18 dispatch and size; the remaining tie is the guard pointer: retail keeps `pEm->m51c` in `a1` (so the task value and constants rotate through `v1`/`a2`), while 3.0b38 picks `a2` and puts the task value in `a1`. The `switch (pEm->m51c->m2)` case order must be declared 18/225/20 to obtain retail's 20/225/18 compare chain. |
| `Pl03_attack_ck` near miss: early `return 0` scheduling | 0x2ad140 (180 B) matches size with a local `tgt = pPl->m51c` forcing the early load; the last 5 words are the first `return 0`: retail emits `b epilogue; move v0,0` in the delay, 3.0b38 emits `move v0,0; b` (a `goto ret0` shared-label form shrinks to 164 B). |
| `em23_normal_turn` near miss: 8-byte block padding | 0x3d8460 (652 B) matches the state-0/avoid logic but 3.0b38 inserts two extra nops before the motion-end block (retail target 0x3d8630, build 0x3d8638), shifting every later branch by 8 bytes; the avoid block itself is identical. |
| `em31_special_get_weapon` near miss: 32-bit mask extension | 0x3a52d0 (460 B) matches size with `unsigned int v = w->m4e8 & 3`; 3.0b38 inserts a redundant `dsll32/dsra32` after `andi a0,a0,3` and inverts the first `v == 2` test to `bne` + duplicate body. A 64-bit local removes the extension but loses the shared `m395 = 0` tail and shrinks to 452 B. |
| `em23_special_guard_wait` near miss: switch-value register | 0x3d6800 (396 B) matches size and branch targets; retail keeps the m73b value in v1 with the case-1 constant in a3, while 3.0b38 uses a0 for the value and v1 for the constant, which also reorders the state-0 store scheduling. |
| `em31_special_fall` / `em23_special_fall` near miss: vector address CSE | 0x3a4d10 (424 B) / 0x3d53c0 (480 B): the `__int128`/`lq`/`sq` copies are correct, but 3.0b38 keeps `pEm+0x90` in a second callee-saved register across `Adj_scr_floor_height_check_main`, giving a 96-byte frame with ra at 32 instead of retail's 80-byte frame with ra at 16. A `volatile` store or a late `dst` local does not break the CSE. |
| `em00_atck_hammer_normal` near miss: jump table + constant pool | 0x19d700 (1008 B) needs the 6-case jump table at 0x49e4a0 (rodata pinned) and the 16-byte `{0,0,150,1}` global at 0x42c090. The full state machine and all six case bodies are reconstructed, but 3.0b38 folds the constant address into `lq v0,-16240(at)` instead of retail's `lui v0,0x43; addiu v0,-16240; lq v0,0(v0)`, and assigns pEm/pCtrl to s3/s4 instead of s2/s1, leaving the frame at 160-176 bytes versus retail's 192. |
| `Com_damage_guard_chariot` / `haziki_chariot` near miss: angle-join register | 0x1c5330 (372 B) / 0x1c54b0 (348 B): the state machines, frame IDs and SE calls are reconstructed, but 3.0b38 evaluates the `m514 ? Dir_get(...) : mB2` angle into v0 and sign-extends at the join, adding an extra branch and duplicate `lh` loads (380/356 vs 372/348). Retail materialises the angle directly in `a1` in each branch, leaving `a0 = mB2` for the call. Ternary, `int ang`, and inline-argument forms all produce the same v0 join. |
| `add_gravity` near miss: loop alignment | 0x32e690 (176 B) zeroes a local vector with a byte loop (`if (p) do { *p++ = 0; } while (--n);`), sets `up.y = -9.8f * m0 * 0.8f`, then `vsub(gravity, m20, m20)`, `vcross(gravity, gravity, up)`, `vadd(mA0, mA0, up)` and `vadd(mB0, mB0, gravity)` through 0x103238/0x103078/0x103220. The do-while form is closest (188 B) but MWCC pads the loop start with one nop and pads the branch differently from retail (which has two nops inside the body), shifting the remainder; the while/for forms are 188-204 B. |
| `CreatPacketGt3St` near miss: prologue scheduling | 0x1337b0 (208 B) builds a GIF packet: the 0xb400000000008001 tag, `0x42142160 | ((pOt[1]>>5)&0x10)`, 0x421, `pOt[1]&0x7ff`, the classTEX_HANDLE::get_tex0 (0x12ea90) result, nine 64-bit copies from pOt+0x18.. to pMem+0x20.. and returns pMem+0x70. A natural struct implementation is 212 B and shifts the constant/frame setup scheduling (53 words), including the tag pcpyld sequence and load order. |
| `Set_sandsmoke` near miss: 64-bit type field | 0x1ce650 (180 B) loops `pTbl->mCount` times (SAND_TBL at 0x437ce0, 40-byte stride, count at +0) calling classEFC_SYS_COMMON::call (0x1eadb0) on the 0x4e7490 object with `(type byte at +4) | 0x40000000009`, then stores the table entry at pEfc+0xb4 and calls efc0900_sandsmoke_init (0x1cf520). Retail keeps 4 saved registers (80-byte frame) with pos in s3, the table in s1, the type-byte pointer s1+4 in s0 and i in s2; the natural forms are 176-188 B with a sign-extended 64-bit OR and different register allocation. |
| `Set_obj_package_effect` near miss: initial index computation | 0x1909d0 (180 B) walks the EFC_SET_DATA* table, calling Set_single_obj_package_effect (0x190a90) on each non-null entry and counting nonzero results, with ctr and num locals. Retail starts the pointer walk with a redundant `sll v0,zero,2; addu s0,a0,v0` from the `num` induction before strength-reducing to s0 += 4; the natural for/while/do-while forms compile to 172 B without that instruction. |
| small asm-corpus promotions near miss: lq/sq scheduling | The assembly corpus has several 16-96 B helpers that could be promoted to C. An aligned 16-byte union (`union VEC128 { float f[4]; unsigned long long q[2]; } __attribute__((aligned(16)));`) makes MWCC emit `lq/sq` for runtime 16-byte copies, unlike a plain float[4] struct (lwc1/swc1) or a 2x long long struct (ld/sd). With it, `Call_L1` (0x201fb0, 32 B) reaches 32 B with a 4-word register/schedule tie (retail materialises the 0x4ffaf0 address in v1 and loads into a0; MWCC uses a1/v1 and swaps the addiu/lq order), `aux_trans_set` (0x1ba130) folds 0x600 into the sq displacement (20 B vs 24, retail keeps addiu a2,a0,0x600), `init_pos_set` (0x23adc0) folds 0x820 and stores the shorts without the retail dsll32/dsra32 sign-extension (20 B vs 40), and `salvo_stack_check` (0x3b0c10) misses the retail `addu v0,zero,v0` truncation (12 B vs 16). |
| `draw` near miss: 16-bit unsigned constants | 0x137850 (144 B) aligns the OT cursor, compares the low-byte gap against 0xfffb and wraps to start+0xfffa. The retail pair is `ori at,0xfffb; slt` and `ori at,0xfffa; addu`, i.e. the positive 16-bit values 65531/65530. The closest MWCC form is `if (diff - 0xfffb < 0)` at 144 B / 4 words: it splits the constant into `addiu 0x8000/0x8005` pairs and keeps the correct size; plain `0xfffb`, `(unsigned short)-5` and hex forms produce `ori` but hoist the constant into v0, shifting the mask to v1 and the whole schedule (144 B / 14 words). The negative-constant form emits `slti -5`/`addiu -6` at 136 B. 3.0.1-020123 and 3.0.1b119 reproduce the same split/hoist, so the late `at` materialisation also looks like the unavailable 2005 scheduler rather than a source lever. |
| `mcd_search_dir_entry` near miss: hoisted entry base | 0x1379a0 (180 B) scans `mMcd_work[port].dir_entry_cnt` (MCD_INFO, 116-byte stride at +0x220, count at +0x5c) over the 64-byte directory entries at 0x4be8c0 + port*2048 (name at +0x20) and returns the first index whose `strcmp` (0x127390) matches, else -1. The explicit `count <= 0` guard must be omitted (retail keeps only the for-loop pre-test), but MWCC then hoists the 0x4be8c0+port*2048 base ahead of the loop test, shifting the schedule (180 B, 21-25 words) regardless of indexed/pointer/deref loop forms. |
| `local_map_grid_to_pos` near miss: compiler conversion idiom | 0x28a450 (160 B) converts gpos ints to grid positions with `base + grid_size * (g + 0.5f)` and writes w=1.0f. MWCC 3.0b38 folds each int load+convert into `lwc1` + `cvt.s.w` and CSEs the 0.5f constant, producing 112 B; retail uses `lw` + `mtc1` + `cvt.s.w` and rematerialises 0.5f per component (160 B). Int locals, float temps and per-line literals all reproduce the short form. |
| `emf3_damage_com_damage_ex` solved (historical): gp-relative pool | 0x3bbe80 (152 B) copies a one-entry function-pointer table from a constant pool and calls entry +0x18 through it, then frame_add_set(0,0), m4cd=0, damage_quit(0) and m4c9=0. The table shape and calls match (store before the call fills the delay so no s0 save), but MWCC emits the pool in `.data` at 0x3bbfa0 (absolute `lui/addiu`) while retail loads it gp-relative from 0x4b1878; `-sdatathreshold` 1/4/8 does not move it and 4/8 fail the gp link without an `.sdata` pin. 9 words / 160 B. |
| `oma2_move` near miss: unsigned index shift | 0x3a1090 (156 B) gates state 0 on `DAT_00552230[(mFree0+58)>>5] & (1<<((mFree0+58)&31))`, then seeds timers and repeat numbers and calls `se_call_obj_door(5, (int)pOm)` with `mRno3=0` in the delay. All structure matches; retail uses `srl` and keeps the constant 1 in t0, MWCC uses `sra` and a3 despite unsigned casts/locals (16 words). |
| `char_exist_check` near miss: 64-bit count conversion | 0x1739e0 (160 B) scans the selected 64-entry lockon queue, rejects null entries and attr bit 2, and returns the parent whose mChar_group matches. The `long num` form gives the retail `dsll32/dsra32` byte sign-extension and size, but MWCC converts the int loop counter every iteration instead of the count (29 words); int/signed-char counts lack the conversion pair (34 words). |
| model manage init | `classEM_CTRLCODE::model_manage_init` (0x22ded0, 120 B) allocates `num * sizeof(unsigned int)` bytes from the classHEAP at 0x4bd6c0 (`malloc(size, 16)`), stores the pointer at +0x5e0 and the count at +0x5dc, clears the block with `Clear_mem` (0x1d72c0) and returns it. The size must use the unsigned `sizeof` expression: `num * 4` lets MWCC CSE the scaled value into an extra saved register (132 B), while the sizeof form recomputes the shift from num after the call with only s0/s1 saved. Verified (120 B). |
| tex fix group set | `classTEX_FIX::group_set` (0x276760, 120 B) guards on `mpWork_adr == 0 || work_no >= mWork_num`, then writes a `MOD_GROUP_TBL` pair into one work record (work_no >= 0) or every record (work_no < 0), returning the first touched record. The guard must be a single `||` so both failures share one `return 0`; the common `pWork->pGroup_tbl = pTbl;` must precede the `pTbl_src` test so it fills the `bnez` delay; and the loop is `while (cnt-- != 0)` over an advancing copy with the untouched pointer kept for the return. Verified (120 B). |
| a cinesco exit state | `move_out` (0x2b22c0, 152 B) reads the global cine word at 0x4ea16c twice: bit 0x20000 plus bit 0x10000 exits immediately (state 1), bit 0x20000 alone starts a 64-tick state-2 countdown, and otherwise the short at +2 decrements; at zero the state/flags clear and bit 0x10000 is dropped with `&= 0xfffeffff`. The two direct global reads keep retail's separate `lui at,0x4f` sequences. |
| `Pl_equip_back_status_get` solved (historical): four live pointers | 0x159bd0 (160 B) builds a two-bit status from the pointers at +0x51c/+0x524/+0x520/+0x528, the signed byte at +0x4cc and bit 1 of the pointed-to 64-bit word at +0x4e8. Retail loads all four pointers up front (t0, a3, a2, a1) and funnels both second-bit cases into one shared `ret |= 2` block. Locals-first, `\|\|` chains, a shared `set2` goto and a shared boolean all still land at 160 bytes with 27-31 differing words (register roles and the duplicated `ori` block). |
| a countdown with a 32-bit reload | `om04_damage` (0x1e5340, 152 B) is a two-state hit reaction: state 0 seeds a 20-tick countdown, sets +0x4cd and latches the +0xb2 angle at +0x784; state 1 decrements and swings the angle by `(count & 3) * 8`, restoring the latched angle and clearing +0x14..+0x17 at zero. The swing term must re-read the count as a *32-bit* value (`*(unsigned int *)((char *)p + 0x270) & 3`); using the short local emits a dsll32/dsra32 sign-extension pair instead of retail's `lw`/`andi`. Free function taking `classOM *`. |
| a bitwise damage guard | `Com_damage_down_start_check` (0x1bb6d0, 156 B) fires a career reward when `(m30 & 8) & ~(m38 & 8)` is non-zero, choosing reward 12 when byte +1 is clear and 13 when +0x47c or +0x480 is set. The guard must be written as that bitwise expression, which gives retail's `ld`/`ld`/`andi`/`andi`/`nor`/`and`/`bnez`; a `&&` chain emits two branches. The body is entered through the inverted form (`if (!guard) return 0; ... return 1;`) so the success block stays out of line with `move v0,zero` in the `bnez` delay. The 0x551c00 global save object is the `this` argument to `gain_career`. |
| `repeat_read` solved (historical): the loop register | 0x12d320 (152 B) scans bits 0-23 of the masks at +0xc0/+0xc8, decrementing the per-bit counters at +0x20.. and returning the survived mask at +0xd0. Mask locals, a `PAD_WORK_SUB *` for +0x1c, a reload-based decrement (`m4[i] = m4[i] - 1; if (m4[i] == 0)`) and a pointer-to-tail for the final store reproduce every instruction; only the loop counter's register differs (retail a3, MWCC t0), 10 words total. Every declaration/result ordering tested lands at 10-17 words. |
| byte stores, table lookup, two-case switch | `com_damage_change` (0x1b94d0, 168 B) clears four hit-state bytes when +0x48e is set, stores the two ids as bytes at +0x664/+0x668, loads the pointer table at 0x4376f0 indexed by the *signed* byte at +0x664, then adds 0x13500/0x13600 to the dword at +0x14 for ids 53/54 unless byte +1 is set. The dword accumulator is read as a byte (`lbu`) and written with `sw`. Cases listed 53 then 54 give retail's 54-then-53 dispatch. |
| the `get_water` branch polarity | 0x307c30 (80 B) resolves the surface from either +8 (null argument) or arg-12, returning value+16 or null. It only matches with a result variable and the **null case first** (`if (v == 0) ret = 0; else ret = v + 16;`): that gives retail's `bnez v -> success` with the success block out of line as `b epilogue; addiu v0,v0,16` and the zero block falling through as `b epilogue; move v0,zero`. The natural `!= 0` order lays the success block inline. |
| `enable_check` blocked on dead-code elimination | 0x16fc40 (168 B) is a long chain of checks that all `return 0` (model pointer at +0x288, mode bytes, +0x280 sub-block, +0x28c flags, and a second model at this+8). Retail funnels every failure into one `move v0,zero` block. Writing the checks with `return 0` keeps them but duplicates the fail block per check (36 words); writing them with a shared `goto ret0` lets MWCC prove the function always returns 0 and delete the whole body (8-byte result). |
| the averaged weapon-position leaves | `Wp00_prog` (0x274e30), `Wp03_prog` (0x274d80) and `Wp11_prog` (0x26fb20, 164 B each) share one body: both mode bytes at +0x397/+0x398 must be 9 (the second must not), then `(mE0->m30 + mE0->mF0) / 2.0f` and the two following pairs are packed with 1.0f into a local `float[4]` and forwarded to `Set_all_tbl_efc_pos(id, 1024, v)` with ids 37/38/39. The sub-object must be read through the member for every component (`p->mE0->...`) so MWCC reloads +0xe0 three times. |
| a `/3` classifier needs `b > 1` | `Wp25_prog` (0x26e770, 184 B) clears +0x382 when mode +0x397 is 0 and the short is 1, then picks state 0/1/3/2 from `(a*2)/3 < b`, `a/3 < b`, `b > 1`. The last test must be written `b > 1`: it is what produces retail's `slti at,t0,2` + `bnez at` with the 2/3 constants in v1/a3; `b >= 2`, `2 <= b` and `b < 2` all leave the result in v1 (2-5 words off). Both divisions expand to the 0x55555556 multiply-high sequence. |
| a mode switch with a reused float body | `Wp0a_prog` (0x273070, 212 B) switches on +0x397: mode 6 calls `throw_dir_x_set` when +0x4e1 is set; mode 9 runs the same averaged float body as Wp03 (id 38). Cases listed 6 then 9 give retail's 9-then-6 probes with bodies in source order. |
| `Wp1d_prog` near miss: the lq/sq fold | 0x26ea00 (144 B) allocates through classWORK_MAN::malloc(12, 28, 2, 0), copies the 16 bytes at weapon+0x90 into object+0x90, writes the two shorts at +0x270/+0x272 and forwards weapon+0x90 to Set_all_tbl_efc_pos(77, 1024, v). With `__int128` and explicit `V16 *dst`/`V16 *src` locals MWCC still folds the copy to `lq a1,144(s0)` / `sq a1,144(v0)`, while retail materialises `src`/`dst` and uses `lq`/`sq` at 0 - the documented copy16_lq_sq blocker (20 words off). |
| a zero local fixes the float compare | `Wp0c_after_prog` (0x2716c0, 168 B) rotates two sub-objects at mD0+0x2a0/+0x380 by -/+spin, updates the model at +0x50, then repeats with the signs swapped. The zero test must use a local `float zero = 0.0f;` (`p->m540 != zero`), which makes MWCC emit `c.eq.s value,zero` (value as fs). Comparing against the literal `0.0f` canonicalises the constant into fs and leaves both compares with swapped operands (2 words off). |
| a switch of efc-position ids | `Wp16_prog` (0x26edf0, 296 B) maps byte +2 to `Set_all_tbl_efc_pos(id, 1024, p+0x90)`: 22->74, 26->76, 27->75, 25/31->9 then 47, 41->80, 200->79. Cases listed 22, 26, 27, 25, 31, 41, 200 produce retail's 200, 41, 31, 25, 27, 26, 22 dispatch with the shared 25/31 body. |
| `Wp1e_prog` and the same lq/sq fold | 0x26e8b0 (336 B) also copies the 16 bytes at +0x90 with materialised `src`/`dst` addresses around `lq`/`sq` (`a2 = v0+0x90`, `v1 = s0+0x90`, `lq a3,0(v1)`, `sq a3,0(a2)`), so it belongs to the same copy16_lq_sq blocker as Wp1d_prog. |
| a mask-clear unlock | `target_unlock` (0x235180, 176 B) keeps `unsigned short keep = (unsigned short)~mask`, ANDs it into the three masks at +0x704/+0x706/+0x708, then clears eight work pointers for mask bits 1, 2, 0x40, 4, 8, 0x80, 0x100 and 0x200 (`sw zero` at +0x69c/+0x6a4/+0x6a8/+0x6ac/+0x6b0/+0x6e0/+0x6a0/+0x6e4`). The `unsigned short` local is what produces the single `nor` + `andi 0xffff` pair. |
| `Weapon_Continue_Equip` near miss: the switch temp width | 0x206440 (176 B) gates on `table[a1 & 0xff] & 3` (64-bit `ld` table at 0x434570), then for 1/2/3 fills `*(int *)(this + k*4)` from the byte table at 0x436170, zeroes `*(short *)(this + k*2 + 0x10)` and stores `DAT_004e6e60 + a2*4 + 0x51c` at `this + k*4 + 0x18`, plus state 0x29 = 128 for (a2==0, t1==3). The dispatch matches, but the switch temp is the problem: `int`/`unsigned int` add a `dsll32`/`dsra32` conversion pair (33 words), `unsigned long` changes the dispatch and tail (40 words), and hoisting the base or the table value lands at 36. |
| `lower_upper_init` near miss: offset initialisation | 0x243100 (192 B) clears bits 2 and 1 of the u16 at each spline record +0xd6 (stride 0xe0, count at work+0x6a), then sets bit 4 for the lower mask and bit 2 for the upper mask per index. The body and both loops are exact; the only delta is the loop-offset initialisation, which retail places after the entry `beqz` (16 words). Do-while rewrites land at 31 words. |
| `set_state` near miss: mask/bit registers | 0x327920 (184 B) switches on the byte state: 0/2/3 replace bits 2/1/3 of the byte at +0 (`(m0 & ~4) | ((value & 1) << 2)` etc.), 1/4 store the value into the shorts at +4/+6. The dispatch and all instruction forms match; only the mask/shift registers are swapped (retail mask in v1, bit in a1; 12 words). Local `bit`/`mask` variables do not flip the allocator. |
| the cinesco entry mirror | `move_in` (0x2b2360, 160 B) mirrors `move_out`: with bit 0x20000 of the global cine word set it increments the 64-tick countdown and enters state 2 on overflow; without it, state 3 when bit 0x10000 is set, otherwise reset state 0 and clear 0x10000. The countdown must be the out-of-line arm, written as `if ((f & 0x20000) == 0) { ... }` first; the natural `!= 0` order puts the countdown on the fall-through (33 words off). Countdown reload after the store gives retail's `lh`/`slti`. |
| `get_normal_cam_type` solved (historical): 64-bit constants | 0x25be90 (176 B) reads the signed byte at 0x4e6e70; below 2 it accepts camera types 48, 51-52, 54 and 55 (result 7, else 6), above/equal it returns 5; it then sets/clears bit 5 of +0x182 for global 0x4be2e8 equal to 193/207. Retail's result constants are `daddiu v0,zero,5/6/7` (64-bit long) and its acceptance tests are ascending with an unsigned `(v-51) < 2` range; `int`/`long` result variants and switch forms give 33-40 words, and the `>= 2` arm layout does not align either. Address trap: `lui 0x4c` + `-7448` is 0x4be2e8. |
| the string-load request sort | `Cms_StrLoadReqSort` (0x281090, 176 B) sorts the u16 ids at handle+4 in descending key order, key(x) = dword at 0x525e00 + x*12 + 4, with nested loops i=0..n-2 and j=1..n-1 swapping when key(e[i]) < key(e[j]); n is byte +3, reloaded each iteration. The j element must be loaded before the i element (`b` before `a`) so the j value lands in t0 and i in a3 as retail does; the swap then stores a into e[j] and b into e[i]. |
| `level_disp_move` solved (historical): address CSE | 0x208ac0 (180 B) rejects when (u16 at +0x4434 & 0xf000) is set or a2 is zero, stores a2 at +0x444c, and in mode 7 publishes 300 to +0x4440, a 20/10/0 step byte at +0x4471 from thresholds 100/1000, and 300 to +0x443c/+0x4444 (duplicated in both mode arms); it always copies 0x4ff574 into +0x4496, a4 into +0x4450, a1 into +0x4458 and a3 into +0x4454. Raw pointer arithmetic made MWCC CSE the +0x4434 and +0x444c addresses into t2/t1 (42 words); class-member access removes the CSE and fixes the signed `slti` thresholds but leaves the first mask in v1 instead of retail's v0 (28 words). |
| a task's pointer-slot cleanup | `ctrl10_move` (0x334930, 188 B) is a three-state task: state 0 seeds state 1, clears +0x16/+0x17 and falls through into state 1's ctrl10_move_main; state 2 walks the three pointer slots at +0x3b0, sets each live target's state byte to 2, clears bit 1 of its u16 at +6 and byte at +0, zeroes the slot and calls ctrl_free. The walk needs an explicit `classCTRL **slot = (classCTRL **)((char *)p + 0x3b0)` incremented with `i` (`i < 3; i++, slot++`); plain `p->m3b0[i]` swaps base/index into a2/a3 and is 14 words off. |
| the thirteen-value down/up check | `Em00_down_ud_check` (0x1990f0, 196 B) is the Em02 sibling with thirteen accepted motion ids. Same recipe: a stacked-label switch listed in reverse retail order (128, 142, 131, 135, 117, 115, 119, 121, 120, 137, 118, 211, 224) gives retail's 224, 211, 118, 137, 120, 121, 119, 115, 117, 135, 131, 142, 128 probes and one shared return-1 block. |
| area progs with the global ACT_ATR | `area003_prog` (0x1ea760, 196 B) and `area0e2_prog` (0x39c5b0, 196 B) both run act_atr_check on the global ACT_ATR. The object is at **0x4e8080** (`lui 0x4f` + `-32640`), not 0x4f8080. area003 additionally uses the gp-relative HIT_MAN at 0x4b1c08 (`--gp 0x4b8a70`), calls relation_weapon_type_set, Set_cloud_generator_batch, Set_snow and get_pl_work_adr, then clears 0x4be2f8, sets 0x4be2fa = 2 and raises 0x800 of 0x4ea16c. area0e2 uses se_call(0x200c00, 3616, ...) on the zero path and, on bit 30 of 0x552234, queues message 730 with a movz ternary (`f != 0 ? 3 : 0` from 0x55140f) else raises 0x8000. |
| `area000_prog` near miss: the s0 base | 0x1ea540 (192 B) clears the gp-relative weapon relation and the area's +8 short, re-inits TEX_FIX at 0x523ec8 from the pointer at 0x4c45c0 and two group entries (second at +0x1c of the chain 0x4c45c0 -> +0x78 -> +0x3a0), calls Set_cloud_generator_batch(0, 1500), else runs area000_scenario_move and the audience move at 0x4fe920. Retail materialises the 0x4c45c0 slot base in s0 (`lui s0,0x4c; addiu s0,s0,0x45c0`) and reloads through it after each call; every C form tried folds the address into `lui at; lw ...(at)` (111 words). |
| `Pl03_attack_ck` near miss: return-block layout | 0x2ad140 (180 B) loads +0x51c early, rejects a zero +0x514, rejects a non-zero flag, then either rewrites the 2-bit field of +0x6cc into a parameter and calls Pl_attack_param_set(p, +0x6c4, a2), or (when +0x7f4 has 0x200000, +0x51c is non-null and its +0x4e8 qword has 0x01000000) calls Pl_attack_param_set(p, 0, 1). The body matches once +0x51c/+0x6c4/+0x6cc/+0x7f4 are at their true offsets, but MWCC's inline zero-return blocks and the shared ret0/jr differ (20 words). |
| an intentional case fallthrough | `cup_view` (0x3dc9e0, 184 B) is a three-state cup display. State 0 sets +0x12f and, when the global flag at 0x552656 is clear, bumps +2, resets state 0 and breaks; when set it seeds +0xb8 to 512, ORs 4 into +0x12e, advances the state and **falls through into state 1**. State 1 subtracts 8 from +0xb8 and clamps/advances at 257; state 2 bumps +2 and resets. The missing `break` (and the `break` inside the clear-flag `if`) is what produces retail's `bnez flag -> seed block` layout with the clear path on the fallthrough. |
| a /3 mode ladder | `em22_mode_chg_ck` (0x35e890, 184 B) advances the mode at +0x73a from 0 to 1 when +0x11 is set and the +0x382 angle is below 2/3 of +0x380, then 1 to 2 when below 1/3; mode 2 is terminal and it always returns 0. Both divisions are signed 0x55555556 multiply-high sequences, and the switch cases are listed 0, 1, 2. Free function taking classEMNPC_EX *. |

| the scene-step area progs | `area119_prog` (0x3ea5c0, 184 B), `area078_prog` (0x3e7710), `area079_prog` (0x3e7ad0), `area118_prog` (0x3ea1e0, 224 B) and `area082_prog` (0x3cd1b0, 260 B) share one body: a zero update calls the area init; otherwise they switch on 0x4be2e0, set a scene value through a *nested single-case switch* (which is what gives retail's `beqz body; b after; body:` assignment layout), call set_scene_no(0x551c00, 0x4be2e8, s), store s back to 0x4be2e0 and then set(0x4f0830, 20, 255, 0). Cases 1/2/3/4 dispatch to check_sub or an empty case. The local `s` must be `unsigned short`: that type produces the `daddiu sN,zero,1/4` immediates and passes to the unsigned-short parameter without a truncation `andi`. `area118` also needs the store before the set call to fill the jal delay. area082 is a 7-word near-miss: its outer dispatch lands the switch value in a1 and the constant in v1, while retail keeps the value in v1 and the constant in v0. |
| area progs with a pooled rodata vector | `area066_prog` (0x39ac50, 192 B) and `area013_prog` (0x347ea0, 212 B) copy a 16-byte rodata vector (0x481b10 = {1869, 0, -393, 1}; 0x46fa60 = {1144, 0, -748, 1}) to the stack with `lq`/`sq`, then switch on rno: case 0 fires se_call(base, id, pos, 0, ...) and case 1 the same with argument 4; only rno 0 runs the trailing call. The vector must be a `struct VEC4 { float f[4]; }` copy from the extern rodata symbol - a float[4] element initializer inlines the constants instead. area013 additionally sets the area byte at +0x3b to 1 before its trailing se_call(0x200c00, 304, ...). |
| the effect-list iterator | `area03d_prog` (0x40bf60, 168 B), `area03c_prog` (0x40a6d0, 176 B) and `area216_prog` (0x40be90, 204 B) walk the SCREFC effects returned by get_effect(0x547280, id, previous): the previous result is passed back as the third argument, starting from 0. area03c/03d are the same state machine over a 4-byte entry table (0x495830 absolute, or the gp table 0x4b1b40 with `--gp 0x4b8a70`) indexed by the byte at 0x4ea0d0, with the entry's signed short compared against the low 16 bits of the int at 0x53e320 (lhu + andi). The loop exit must materialise the boolean (`int ok = (t != 0) ? 1 : 0; ok ^= 1; if (ok) break;`) to get retail's sltu/xori/bnez. area216 uses `bool found` with `while (!found)` (bool yields `daddiu sN,zero,1`; `found == 0` or the ternary adds an `andi`). |
| area progs with paired scene-switch arms | `area091_prog` (0x3bb7e0, 304 B) and `area094_prog` (0x3cea30, 320 B) wrap get_scene_no(0x551c00, 0x4be2e8) in a single-case switch in each arm of `if (rno == 0) ... else ...`: that gives retail's `beq body; b end; body:` guard layout and makes each break land on the epilogue. area091 grades the checks: 0x552b30 >= 433 and scene 0x552505 == 59 raise bit 20, then scene number 1 runs act_atr_check(0x4e8080, 0, 5, 0, 255) on the non-zero path. area094 raises bits 20 and 21 for scene 67 and needs `volatile unsigned char DAT_00552505` so the second ==67 test reloads (two `lbu`); without it the compiler CSEs the load and the function is 8 bytes short. |
| area progs with COLOSSEUM setup | `area077_prog` (0x36ebe0, 192 B), `area075_prog` (0x36f140, 264 B), `area076_prog` (0x36f5c0, 256 B), `area060_prog` (0x37bcd0, 288 B) and `area0ba_prog` (0x39a360, 288 B) all configure the COLOSSEUM at 0x55f830: area_init(&COL, info, 1), the 0x55f8f4/0x55f8e7 zero pair, then battle_ctrl_set(6), area_escape_disable(&ROUTE(0x526f50), -1, gp+...) and up to three area_rect_suspend_set calls with rodata float pairs, or the 0x4737d0 info-table lookup, or the em_append_info_reentry path. Area-global address traps: 0x46a650/0x46a660 (not 0x47a650), and 0x5528c4 (not 0x5522c4) for the rno bit mask. area075/076 use gp data at 0x4b1670/0x4b1674/0x4b1678 and 0x4b167c. |
| area progs with one float[8] array | `area0c7_prog` (0x3dfb90, 308 B) fills a single float[8] stack array {-568, 285, 2956, 1, -700, 285, 2829, 1}, then runs area0c7_init or area0c7_main plus two torch controllers and two se_calls whose positions are `pos` and `pos + 4`, ending in area0c7_parts_disp_set. Writing it as two separate VEC4 locals produces a different frame (64 vs 80 bytes) and register allocation; one array with `pos + 4` makes MWCC keep the second pointer in s0, as retail does. |
| `area206_prog` near miss: branch-delay fill | 0x40c170 (220 B) switches on the byte state at 0x4ea0d0: case 0 requires 0x53e320 == 187 and adds gravity -1.6 at chain 7; case 1 advances the state and falls into case 2, which requires 255 and adds gravity +1.6; case 3 does nothing. The guard and bodies match, but retail fills both `bne` delay slots with the `lui` of the float constant (and uses v1 for it), while every source form tested leaves a `nop` and uses v0, making the epilogue 8 bytes later (30 differing bytes). |
| `area0d1_prog` near miss: loop register roles | 0x3e0260 (308 B) fires se_call(0x240c00, 3344, ...) for rno 0; otherwise it handles 0x4f573e == 5 with area_jump_req_set(..., 4, 15, 0, 255), then a pending 0x552513 value (clamped to 8 and copied to 0x4be2fe) before area_jump_req_set(..., 4, 6, 0, 255), else scans slots 0x551c00+0x908+i for i=1..8 and marks zero slots whose goods_num_get(&SHOP(0x555920), i) is 0. Making 0x4be2fe volatile fixes the clamp reload; the loop still differs in register roles: retail keeps i in s0 and the slot pointer in s1 while rematerialising the 0x551c00 base each iteration, whereas MWCC strength-reduces the base into s0 (59 words). |
| the scene-step area leaves | `area064_prog` (0x320a90, 240 B) and `area037_prog` (0x3ffe60, 240 B) share the two-case switch on 0x4be2e0 and the 0x552548 bit-4 clear. area037's case 1 stores omake_rank_check(0x4fe920, 0x4be2e8, 0x4be330) at 0x552656 and zeroes 0x552660/0x552664 *before* area_jump_req_set(p, 4, 7, 38, 255) so the second zero store fills the jal delay; its zero path saves restart data at 0x5542c0, runs area037_init and writes 0x4be2fb = 0, 0x4be318 = 5. area064 keeps the state byte at 0x552512, raises 0x8000 and calls Se_kill(0x2e0c00, 1600). |
| area progs with ACT_ATR state edits | `area0a2_prog` (0x331f20, 316 B) switches on 0x4be2e0: case 1 clears bit 30 of 0x552234 and bit 1 of the key-9 ACT_ATR entry; the default sets that bit; case 3 sets it and writes 3750/2610 to the gp int at 0x4b1e58 from the 0x552b30 < 450 test, then falls through into se_call(0x290c00, 2592, ...). Listing `case 3` *after* `default` is what makes case 3 the fallthrough body. The gp value needs an explicit if/else: the ternary emits the inverted `beqz` form with the 2610 constant in the delay slot. `area0c8_prog` (0x3de810, 320 B) uses the gp flag byte 0x4b2008, the vector {-2207, 314, 715, 1} (note the first two values) and quake_on(0x4e6980, 0, 0, 4096, 60); its act_atr_check uses flags 0,5,4,255 and selects between area_jump_req_set(0x4ea0d0, 1, 201, 0, 0) and the two lamp-fall checks. |
| `area031/080/101/111` selector family near miss | These four `area*_prog` functions (0x398100, 0x3ca820, 0x347af0, 0x36b540, 304-360 B) share one body: an area init call, then three `item_sub(0x551c00, sel, 24/27/28, 1/3/1)` calls where `mode = (0x4be338 >> 4) & 0xf` and `sel = (mode == 0 || mode == 3) ? 0 : (mode == 1 ? 1 : 2)`, then area main/torch. The winning first stage is `bool is03 = true; if (mode != 0 && mode != 3) is03 = false;` with `mode` declared after `is03` (matches retail's `daddiu a0,zero,1` default); `sel = 1; if (is03) sel = 0; else if (mode != 1) sel = 2;` inlined then matches the outer selector. Declaring the local prototype's second parameter as `int` instead of `unsigned char` removes the truncation `andi`. The remaining 15-27 words are the inner `mode != 1` layout: retail emits `bne mode,sel -> set2; b join; set2: li sel,2`, MWCC emits `beq mode,sel -> join; li sel,2` (and, with the uchar prototype, keeps sel in v0 plus an andi). Every tested inner form (empty-then if/else, single-case switch with default, both-arms assignment) keeps MWCC's inverted layout. |
| `Emc_env_carry_wep_target_lost_check` solved (historical): load and argument scheduling | 0x28f4d0 (192 B) switches on the signed mode byte +0x63c; case 1 reads the carry target at +0x6a8 and the value at +0x640, and marks it lost when the target is null, its byte +0 is zero or has bit 3, or its +0x397 mode is neither 0 nor 3-with-matching +0x384 dword; when lost and bit 6 of +0x708 is set it raises bit 6 of +0x70a and calls target_unlock(p, 64). The winning shape uses a `switch` with an explicit empty `case 0` (retail's beqz dispatch), a null-target arm that sets `lost = 1` and jumps to `check`, and a `fail:` label shared by the later tests at the end of the else block. It reaches 192 bytes with 11 differing words: retail hoists the `lb +0x397` above the bit-3 test and puts `li a1,64` in the jal delay after the store, while MWCC keeps the lb after the test and hoists the argument. Using byte/mode locals flips the goto flow (95 differing bytes). |
| a scene-flag state update | `area094_prog` (0x3cea30, 320 B) and `area091_prog` (0x3bb7e0, 304 B) pair the `get_scene_no(0x551c00, 0x4be2e8)` switch with the 0x552505/0x552234 bit sets and `act_atr_check(0x4e8080, 0, 5, 0, 255)`; area094 also checks scene 67 for bits 20 and 21, and needs `volatile unsigned char DAT_00552505` so the second ==67 test reloads (two `lbu`). Each guard is a single-case switch in its own if/else arm so its break lands on the epilogue. |

| the per-weapon lost-target checks | `Emc_env_carry_wep_target_lost_check` (0x28f4d0, 192 B) and `Emc_env_wep_target_lost_check` (0x28f590, 216 B) follow the registered `Emc_env_sight_target_lost_check` template: raw `char *` casts on a forward-declared `classEM_CONTROLLER`, a `switch (*(signed char *)((char *)p + 0x63c))` with empty `case 0`/`default`, and `target_unlock(p, mask)` **outside** the mask test but inside the lost test. The lost condition is one compound expression: `c == 0 || (c & 8) || (mode != 0 && (mode != 3 || dword != value))` for carry-wep (target +0x6a8, value +0x640, mask 0x40) and the same with modes 6/10 added and mask 2 for wep (target +0x6a4). Declaring `int value;` *before* the target pointer is what lands the target in a2 and the value in a3 as retail does. |
| `target_lost_check` near miss: the dispatcher | 0x235230 (304 B) doubles the signed byte at +0x672 from the target at +0x69c, checks the target kind byte at +1 (0/1/2), tests `1 << target[0x450]` against the +0x658 mask, then calls either 0x28f730 or 0x28f8d0 and raises +0x659, and finally calls the seven sibling checks (wep, carry_wep, damage, touch, call, om, sight). The body maps, but MWCC keeps `this` in s1 and takes `this + 0x672` in s0 (48-byte frame) while retail uses a single s0 base and 32 bytes, and the kind test compiles as a range check instead of retail's 1/2/0 compares (222 differing bytes). |

| a one-line motion-id switch | `em00_play_mot` (0x1a0bf0, 104 B) switches on the motion id: case 29 checks the pointer at +0x51c and stores 49 at +0x4c9 when its +2 byte is 42; case 167 is empty. The flag must be assigned through an explicit if/else (`v = 1;` / `else v = 0;`) and the cases listed 167 then 29 so the reverse dispatcher emits retail's 29-then-167 probes and the speculative `b true; li v,1` block. |
| `em00_damage_counterguard` near miss: prologue scheduling | 0x19ab70 (188 B) switches on the signed byte at +0x739: case 0 stores the result of 0x1b7890 at +0x4c9, calls the virtual at vtable +0x10 with (1309, 64), increments +0x739 and falls into case 1, which calls the virtual at vtable +0xc with 0 and, on success, clears +0x4cd, calls 0x24a390(p,1) and 0x233af0 with the +0xa00 dword before the unconditional 64-bit `|= 0x20000000` at +0x20. The vtable needs two leading slots (declare only v0, vc, v10 in that order) and the flag lives at +0x20. It reaches 188 bytes with 8 differing words: retail orders the prologue `lbu +0x739; lw +0xa00; beq; move s0` while MWCC hoists the `lw` above the `lbu` and moves s0 earlier. |

| a four-bit trigger scan | `Salvo_check_trgb4` (0x3b1e30, 180 B) loops i=0..3: when bit i of the byte at +4 is clear and bit `(i+98)` of the 32-bit flag array at 0x551c00+0x630 (i.e. 0x552230 + idx*4) is set, it calls salvo_check_work_open(0x55fd00, 180, 0) and ORs bit i into +4. The flag array must be accessed as a member at +0x630 (`classSAVEDATA { char pad[0x630]; unsigned int m630[]; }`): folding the +0x630 into the base makes MWCC load `0(v0)` instead of retail's `0x630(v0)`. The result is 180 bytes with 5 differing words: MWCC puts the post-call `lbu +4` in the jal delay slot, retail leaves a nop and reloads after the call (volatile does not stop the hoist). |

| `Salvo_check_trgb0` solved (historical): call-separation nops | 0x3b21b0 (224 B) tests the NPC byte at +2 == 34, then bits 49/50/51 of the qword at +0x30: bit 49 runs salvo_check_work_open(0x55fd00, 176, 0) and, when decius_nail_counter_up(p) == 8, work_open(..., 220, 0); bits 50 and 51 run work_open with 221 and 222. The NPC must be a class with `m2` and `m30` members so MWCC keeps `ld 0x30(s0)` instead of CSE-ing `npc+0x30`, and the masks are `0x2000000000000/0x4000000000000/0x8000000000000` (lui 2/4/8 + dsll32). It reaches 216 bytes against retail's 224: retail leaves a `nop` after each of the first two calls (8 bytes total) while MWCC schedules the next jal/load directly into the gap. |

| the salvo work-state step | `Salvo_checked` (0x3b1940, 188 B) reads the NPC at work+8, tests bit 50 of its +0x30 qword for hit_flag, runs salvo_check47_core(p, work, hit_flag), and only when that returns exactly 1 opens work 71 with the NPC, links it at q+8, bumps the work state at +3 and returns 0; the core result is the return value otherwise. When the +3 state is non-zero it opens work 7 and returns 1. The `if` must be written `if (pWork->m3 == 0) { main } else { open 7; rep = 1; }` so the else block lands out of line with retail's `bnez m3, else`. |
| the trga5 salvo gate | `Salvo_check_trga5` (0x3b2380, 296 B) rejects on NPC +0x77c, bit 37 of +0x30 and bit 42 of +0x460, then runs standard_damage_salvo_check and pressed_count_check, opening work 165/166 via `(rep != 0) ? 166 : 165` (the `== 0` order emits movn). Bit 60 of +0x28 selects work 168 and returns; bits 0x28 of +0x38 select 167. The three rejects need a shared `fail`/`ret0` label and the NPC needs real +0x28/+0x30/+0x38/+0x460/+0x77c members; the masks are 0x2000000000 and 0x40000000000. |
| `Salvo_checkfe` solved (historical): the 64-bit counter test | 0x3b1010 (324 B) moves the work state +2 through 0 (m4 = 180, state 1), 1 (decrement, reject on negative/+0x4fe flags, and switch to state 2 when the +0x20/+0x28 0x2000000 bits differ) and 2 (state 1's checks plus the +5/+6 gates and a work-7 open returning 1). The `pPl` global at 0x4e6e60 is loaded once. It reaches 316 bytes with 59 differing words: retail sign-extends the stored short with `dsll32/dsra32` before the negative test, while MWCC reloads it with `lh`; `long` locals and `(long)` casts both fold to the reload. |
| `Pl_lockon_ck` solved (historical): the guard delay and return funnel | 0x15eaf0 (128 B) returns 0 without player +0x7ec bit 16; with it, clear +0x448 bits 0xc0 returns 1, clear +0x7ec bit 22 returns 1, and otherwise a null +0x520 or a clear bit 47 of target+0x4e8 returns 2, else 1. Wrapping the body in `if (bit16 != 0)` makes the zero return shared and reaches 128 bytes with 21 differing words: retail loads +0x520 into a1 in the zero test delay and places the three return blocks at 0x15eb14/0x15eb50/0x15eb58, while MWCC parks the load after the +0x448 test and lays the 1/2 returns out differently. |
| `Ckp_get_work` shortcut return block (solved) | 0x201350 (128 B) scans `DAT_004e69e0[group]` nodes (work at node+4, key at work+2, sub at work+0x11) and returns the work when the key matches and (`sub_type == 0xff` or `work[0x11] == sub_type`). The exact shape nests the two returns: an inner `return pNpc` after the `work[0x11]` test and an outer `return pNpc` after the `if (sub_type != 0xff)` block. MWCC then emits retail's `beq sub,0xff` shortcut to the out-of-line outer return placed after the inner return; two sibling ifs or a short-circuit `continue` collapse the two return blocks (7 and 12 words off). |
| `Dir_move` near miss: the parameter-promotion schedule (solved) | 0x131f20 (128 B) is `short Dir_move(short *pDir, short tgt_dir, short add_dir)`: `d = (tgt_dir - *pDir + add_dir) & 0xfff`; when `d < 2*add_dir` it stores `tgt_dir & 0xfff` and returns 0, otherwise it does `*pDir -= add_dir`, adds `2*add_dir` when `d < 2049`, masks `*pDir` to 0xfff and returns 1. The earlier best C reached 12 differing words because a 32-bit `int d` made MWCC permute the add/d temporaries. The verified source declares `unsigned short d = ((tgt_dir - *pDir) + add_dir) & 0xfff;` with the mask folded into the initializer; see the verified-idioms table. |
| `Salvo_check99` solved (historical): block placement | 0x3b2b60 (264 B) steps the work state once (m4 = 0, state 1), then when player +0x30 bit 55 is set bumps the short timer and returns 3 at two; it returns 3 for +0x30 bit 0 and for motion numbers 107/130, returns 0 when player +0x20 bit 29 is set, else opens work 7 and returns 1. The natural early-return form reaches 264 bytes with 21 differing words: retail uses `slti at,v0,2` (MWCC uses v0), places the motion match return-3 block before the +0x20 test with an explicit `b` after the 130 compare, and inverts the bit-29 branch to `bnez -> return 0`. The +0x30 mask is bit 55 (`lui 0x80`), not bit 39. |
| `Salvo_check_trga2` draft: the two zero blocks and register swap | 0x3b24b0 (400 B) is the last trga leaf: NPC +0x77c must be clear, `(m20 & bit41) & ~(m28 & bit41)` non-zero, then `(m30 & 1)` or `(m30 & bit37) && d && m74f == 16`, then +0x460 bit41; it grants career 35, runs standard_damage_salvo_check, opens work 15 (sets work+0xd), then 162/163 via into_flame_count_check (movz), 164 when +0x28 bit44 is set and 173 when the u16 at 0x4be2e8 is 274. A nested-if restructure reaches 400 bytes with 23 differing words: retail keeps d in v1 and m30 in a0 (MWCC swaps them), and a nop after the work-15 call is needed but shifts the tail return block by 8 bytes. |


| `Salvo_check48` near miss: the materialised flag | 0x3b3e10 (228 B) rejects when the NPC work pointer at +8 is null, when its byte 0 has bit 3 set, when the work timer +4 hits zero, when the NPC +0x30 qword lacks bit 7, and otherwise opens work 7 and returns 1 exactly when +0x800 is set. A direct `if (a || b || !--pWork->m4)` compiles to a 156-byte short-circuit; retail instead materialises the whole condition into v0 (true values 1 from the null/bit operands, -1 from the negation), tests it once before the timer and again at the join. DWARF still attributes the entire chain to one source line and lists only `pEm`, and int/bool/ternary/two-statement flag forms all fall short (13-34 differing words). |
| `Salvo_check25` solved (historical): the reordered motion numbers | 0x3b51d0 (280 B) is a work-state step: state 0 requires NPC +0x20 bit 33, reads motion_no_get(player+0x21c, 0) & 0xff and accepts 120/124/121/123 as state 1 returning 1; state 1 returns 3 when the bit is clear; the shared tail returns 3 on NPC +0x30 bit 0 and otherwise `(player +0x30 bit 0) ? 3 : 0` (movz). Retail tests state 1 before state 0 and compares the four motion numbers individually in the order 120, 124, 121, 123; both switch and if/else source forms let MWCC test state 0 first and fold 120/121 into an `sltiu` range, leaving ~55 words off. |
| `com_damage_backhold_sub00` near miss: the RNG jitter addu operands | 0x1c7050 (696 B) rejects when `q->m20 & 0x200000` is set, clears m48c/m48e/m4cd/m4c8, then either plays frame 0x10000370 (m382>=0) or the m448&7 frame triple (`2` -> 0x960a73, `0/1/3` -> 0xa76), or copies the held NPC's motion frame, mB2 jitter `(rng&0xff)+q->mB2-128`, m244, m248/2, runs com_damage_die_se_set and com_damage_change(44/2,2,54), and copies m665. The full reconstruction is 696 B and exactly matches except one word: retail computes `andi a1,v0,0xff; lh v0,0xb2(s0); addu v0,v0,a1`, while every source form (`q->mB2 + jitter`, `jitter + q->mB2`, unsigned-char/int/short jitter, inline casts) gives either the load-first schedule or the swapped `addu v0,a1,v0` encoding. |

| world-map position pair solved: the shared zero return | `world_pos_calc` (0x28a390, 188 B) and `local_map_pos_calc` (0x28a4f0, 212 B) are 32-entry table lookups (`m8` count at +8, `mC` table at +0xc, id `-1` -> `DAT_004be2e8`) that copy or difference the found entry's floats at +0x28/+0x2c/+0x30 into `func_103220(out, src, vec)`. The loop must use the pointer `entry++` with `i < m8` inline, and the tail must be `if (found == 0) found = 0; else { ...call... } return found;` - the no-op zero assignment is kept in `s0`, so the not-found path emits `b epilogue; move s0,zero` and shares the epilogue's `move v0,s0`. Without it the compiler emits `move v0,s0` in the early path and the function is four bytes short (7-8 words off). Verified both (400 B). |

| action-end term check | `classEM_CONTROLLER::action_end_term_check` (0x234820, 144 B) switches on `mB54->m48`: case 0 returns 0, case 1 returns 1 when `m698` is nonzero else 0, cases 2/3 return 1 when `mB70 <= 0` else decrement `mB70` and return 0, default returns -1. The exact shape shares one `ret0:` block via gotos and puts the timer test in retail's polarity (`if (mB70 <= 0) return 1; mB70--; goto ret0;`); the enclosing-if form lets MWCC fold case 1 to `sltu` and reorders the timer block (14-18 words off). Verified (144 B). |These rules, plus `-opt full`, closed 35 functions in one pass from drafts that
had been 1-8 words off.

Two more closed during this pass: `Salvo_check02` needs the call result routed
through a separate `w` local and pWork2 typed/assigned from it after the null
checks, plus a trailing `asm("nop")`; `Salvo_check_trg0d` passes `pEm` as the
work-13 argument (retail never clears a2) and repeats `return 0` at the end of
the if body so both return-0 blocks appear. `Salvo_check_trg0f` needs its two
outer guards as one `&&` so reject paths share the trailing return block, and
its masks are bits 55/54 (`0x0080000000000000`/`0x0040000000000000`), not bits
39/38. `Salvo_check1a` sinks the last-declared of its pWep_h/pWep_l/pWep_r
locals into the branch delay, so the declaration order fixes a two-word gap.
`Salvo_check52` must load the player pointer before the state check so the
global load lands in the bnez delay slot. Later in the same pass `trgb4`,
`trgb0`, `trgd2` and `trg0e` all closed: `trgb4` needs an unsigned bit index
(`srl`), the save-data bit array as a struct member at +0x630 and a compound
`m4 |= bit`; `trgb0` wraps its whole body in `if (m2 == 34)` so the reject
shares the trailing return and adds the two post-open `asm("nop")` gaps;
`trgd2` only needed the nop after the work-53 open; `trg0e` puts its +0x48d
test in a one-case switch whose case body ends in `return 0`, which produces
retail's two zero blocks.

### Batch mining

`ghidra_pipeline.py scan --max-size 512 --branches 4` ranked 212 shape-eligible
functions; the `-opt full` diff pass found two exact matches
(`overlay_set_data_load`, `indicate_attr_set`) and the playbook closed
`view_camera_set` and `weapon_move_equip_reserved`.

The scan now has `--allow-calls`. With `--max-size 128 --branches 4
--allow-calls` it ranked 509 functions, of which 485 translated. The first
`-opt full` pass found no exact matches, but the playbook closed five more:
`Dir_face_get` (signed `slti` and an inverted arm), `get_miptbp` (loop condition
and initialisation order), `battle_manage_after` (struct tail and signed flag),
`com_attack_combo_check` (struct fields and signed bytes) and
`total_damage_add` (struct tail and compound assignment).

A later scan over the 129–192 byte band with calls (`--max-size 192 --branches 5
--allow-calls`) ranked 710 eligible functions. A 45-address sample translated to
30 drafts; none were exact, but `Dir_move_rate` reached diff 5–6,
`rad_get` 6, and `sight_search`/`sight_search_entry` 12–14. They are stored in
`build/call-pipeline/new-batch/drafts` with `build/diffs-new-batch.json`.

The `fix_draft_addresses.py` range fix then reopened the cast-only subset of the
318 compile errors in `diffs-256b.json`: 75 drafts had lost only their `int`
cast, and regenerating them from the raw Ghidra dump with the new rewrite closed
`Load_ContinueData`, `Load_RestartData`, `world_init`, `Save_ContinueData`,
`exit` (0x30af20 and 0x3e41f0), `sevol_clear`, `chop_parts_disp_off` and
`work_clear`, and made `throw_cursor_disp` and others tractable.

A separate sweep rewrote `unsigned int* self = (unsigned int*)this;` to direct
`this` use across 525 drafts from the 256/512/eligible pools. It closed
`load_init`, `data_set` (0x30b900), `set` (0x39f4e0) and `res_man_init`; the
same pass produced the near-exact `prev_paper`/`next_paper`, `get_left_space`,
`all_area_resume`, `kill` and `scene_kill_cnt_clear` sources, closed by the
struct, declaration-order, scoped-index and `short`-store rules in the playbook.

### Assembly transcription corpus (temporary)

Tail-call ranges are now C-recoverable with `-Cpp_exceptions=off`, so assembly
is no longer the intended representation for them. `decomp/tools/asm_track.py`
remains only as a provisional fallback for ranges not yet converted: it
disassembles the retail bytes, emits a `.set noreorder` assembler source with
labels for every branch target, assembles it with the retail
`asm_r5900_elf.exe`, links it at the retail address and compares bytes. A repair
loop replaces any word the assembler encodes differently (for example `mult`
with a non-zero `rd` field) with `.word`, so the listing stays exact.

**Scope rule.** `asm_manifest.py` rebuilds the assembly corpus from
`tail_classify.py`, which accepts only direct or indirect tail calls, and
excludes every address already verified as C. A normal `switch` is not blocked:
its `jr v0` is followed by case bodies and the compiler reproduces it from C.
Every recovered tail function moves from the assembly corpus to the C corpus;
the target is an empty assembly corpus.

    python decomp/tools/asm_track.py --pool tail
    python decomp/tools/asm_manifest.py
    python decomp/tools/asm_verify.py

| Metric | Value |
|---|---:|
| Assembly functions verified | **1,015** (3 original `crt0.s`, 27 pending C, 3 FPU helpers, 4 VU0 helpers, 870 bulk blocker transcriptions, 99 `fpu_accum` chains, 9 break/sync-ei/sqc2 leftovers) |
| Assembly bytes | **1,131,580** |
| Forced `.word` lines | repair loop, as needed |
| Gate | `asm_verify.py` exit 0, 1,015/1,015 |

The sources are ordinary editable `.s` files under `decomp/src/asm/`; editing
one and re-running `asm_verify.py` rebuilds and rechecks it.  `asm_transcribe.py ADDRESS --add` emits the
.word transcription for a range and appends its assembly entry; use it only for
ranges C cannot express (`sync`/`ei`, `syscall`, `lq`/`sq` copy blocks). For
whole blocked families use `asm_bulk.py --blocked <id> --add`, which stages and
byte-verifies every range before appending. They are labelled as
transcriptions, not C decompilation, and are counted separately. The
whole-program link includes them; the snapshot below verifies 568 C functions
plus the assembly functions that existed at the time.

Combined coverage: **1104 / 5,456 functions (20.2346%)**, **53,536 / 2,977,896
bytes (1.7978%)**, of which 1,086 functions are byte-exact C and 17 are remaining
tail-call transcriptions. decomp/tools/coverage.py prints this split.

### Translation-unit reconstruction

`decomp/tools/tu_build.py` merges the recovered per-function sources of one
original `.cpp` into a single translation unit: it aggregates the placeholder
class declarations, hoists and de-duplicates extern declarations and includes,
concatenates the method bodies in retail address order, compiles the result with
3.0b38 and compares every function by symbol.

| Unit | Result |
|---|---:|
| `c_event.cpp` | 30 / 30 matched |
| `c_emnpc_core.cpp` | 14 / 14 |
| `em_human_func.cpp` | 5 / 6 |
| `c_emnpc_unit.cpp` | 5 / 6 |
| `c_em_controller.cpp` | merge still fails to compile |

The tool proves the recovered sources can be rebuilt as their original units and
is the base for testing whether TU-level compilation changes codegen. Remaining
merge issues are class/typedef ordering in the less uniform units.

### Whole-program link harness

`decomp/tools/link_program.py` compiles every manifest source to its own object
and links them into a single ELF, with each function's `.text` pinned at its
retail address by a generated linker script (GNU ld per-object input-section
syntax, since no MIPS objcopy is available). Calls between recovered functions
resolve as real symbols instead of `--defsym`.

Current result over the whole corpus:

| Metric | Value |
|---|---:|
| Objects compiled | 583 / 583 (pre-tail-call snapshot) |
| Linked | 575 |
| Verified in the linked ELF | **568** |
| Mismatched | 7 |
| Excluded (GP-relative) | 8 |

**Historical snapshot.** These figures predate the tail-call recovery and the
dispatcher batch; the harness needs a re-run over the current 868 C objects.
The excluded objects use `R_MIPS_GPREL16`, which cannot be resolved against
absolute `--defsym` symbols when `_gp` is far away; they need real `.sdata`
objects placed near `_gp` (the per-function builder now does this with `--gp`).
The per-function gate remains the authoritative check.

This harness is the foundation for TU-level reconstruction and for pinning the
retail data segment (`program-layout.json` already carries the segment map and
`_gp = 0x4b8a70`).

### DWARF local retyping: measured, negative

`decomp/tools/retype_locals.py` pairs each Ghidra decompiler local with a DWARF
local that occupies the same register and width, then substitutes the original
name and type. On 18 medium drafts (513–1,024 bytes) it improved exactly **one**
function by one word, left seven unchanged, and turned **five compilable drafts
into compile errors** — the decompiler's storage assignment does not survive
register reuse, so the pairing is wrong often enough to be harmful. The tool is
kept for reference but is not wired into the pipeline.

This closes the last cheap route to the medium band. The reliable way forward
there is a real C++ front end (tree-sitter or libclang) plus symbolic execution
to recover types from use, which is a different class of project.

### One-command pipeline

`decomp/tools/pipeline.py` runs every stage in order for a whole size band:

```powershell
python decomp/tools/pipeline.py --calls --min-size 513 --max-size 768 `
    --limit 40 --jobs 12 --deepen 20
```

1. **select** — classify every unverified range and filter by size, call
   presence, and the exclusions (tail call, FPU, coprocessor, switch);
2. **decompile** — headless `BatchDecompile.java` into
   `decomp/build/pipeline/<name>-dump.txt`;
3. **draft** — `call_draft.py` (it handles both leaf and call functions, and
   synthesises a signature when DWARF has no linkage name);
4. **search** — `match_batch.py --call-drafts` with `addr-symbols` pinned,
   writing `decomp/build/last-batch-report.json`;
5. **gate** — `run_matches.py`, `metrics.py --verify`, `compile_all.py`.

`--no-apply` stops after the search; `--skip-gate` leaves the manifest changes
for a separate verification. A smoke run over ten 513–640 byte call functions
selected 10, drafted 9, and found no match (closest diff 99), which is the
expected shape for that band today.

`BatchDecompile.java` now also emits a `@@LOCALS` block: every decompiler local
with its name, `VariableStorage` and type. It is parsed into each record, so a
future pass can pair Ghidra's variables with the DWARF local records (which
carry names, types, registers and lexical scopes) without another decompile.

### Family workbench: similarity, clusters and unit ladders

The C-only backlog is 1 functions / 1,880 bytes, average 1,880 bytes; 5 of them already have assembly transcription.
366 ranges over 1 KiB hold 46% of the remaining bytes. The family-ranked subset is 2,052 functions / 1,565,188 bytes. The family workbench is the selection
layer for that tier:

```powershell
python decomp/tools/family_scan.py scan --refresh
python decomp/tools/family_scan.py next --limit 25
python decomp/tools/unit_report.py --list
python decomp/tools/unit_report.py --unit c_emnpc_core.cpp
python decomp/tools/template_scan.py explain 0x247210
```

`remaining.py` is the single-command worklist and scaffold layer on top of
those reports:

```powershell
python decomp/tools/remaining.py status
python decomp/tools/remaining.py list --limit 25
python decomp/tools/remaining.py list --write
python decomp/tools/remaining.py scaffold 0x3b3e10
```

`list` joins the DWARF range table, the verified manifest/assembly sets and
`family-report.json`, marks targets that already have a near-miss ledger row
with their best differing-word count, and `--write` refreshes
`decomp/build/REMAINING.md` and `remaining.json`. `scaffold ADDRESS|SYMBOL` writes a bundle under
`decomp/build/scaffold/` containing the retail disassembly, the DWARF
signature/locals and line table, callees, best-effort absolute data references,
matching class layouts, a starter `.cpp`, a ready-to-run `multi.run` probe and
the `register_function.py` template with `--defsym` entries recovered from the
disassembly. `status` reports the verified/remaining split (deduplicating the
assembly/manifest overlap) and the near-miss ledger count. The tool is
advisory and writes only under `decomp/build`.

`auto_match.py` is the iterative search harness for a drafted function:

```powershell
python decomp/tools/auto_match.py --address 0x3b1e30 --source draft.cpp --defsym ...
python decomp/tools/remaining.py match 0x3b1e30 --source draft.cpp
```

It evaluates the seed, then keeps a beam of the best sources and applies one
more transform per generation. Transforms come from `match_lab.py` (pads,
signedness, address symbols, struct members, ...) plus auto-match extras for
nops before/after individual calls, a duplicated final return, declaration
swaps, split initialisers and `|=` versus `= x | y`. Each state is tried with
the pinned compiler, `-O2` and 3.0, and the loop stops as soon as the differing
word count reaches zero, the budget runs out or patience expires. It never
registers anything: an exact candidate is written to
`decomp/build/auto-match/<addr>_<name>/winner.cpp` and the tool prints the copy
destination plus the `register_function.py --dry-run` command, so the result
still goes through the normal verification and gate.

`search_batch.py` is the batch/top-K layer on top of that loop:

```powershell
python decomp/tools/search_batch.py --address 0x3854a0 `
    --seed 0x3854a0=seed.cpp --defsym ... --budget 1000 --jobs 8 `
    --slots 0x3854a0=slots.json
```

It compiles one pinned toolchain per candidate, so a 1,000-build budget buys
1,000 distinct sources rather than ~330; it caches results by source hash,
deduplicates the archive by generated-code hash, and writes `top1.cpp` ...
`topK.cpp`, `results.json` and a `run.json` summary. A slot file enumerates
function-specific shape alternatives (pointer spelling, declaration and
assignment order, cast form, grouped vs split statements) as the base
generation; without slots the generic transform set usually saturates after a
few hundred builds. Measured throughput on this host is about 10-13 seconds per
1,000 builds at 8 jobs once the compiler is warm. It never registers anything;
a winner still goes through `register_function.py` and the full gate.

`tu_build_function.py` builds a whole-TU source: it compiles the target plus
static callees as one translation unit, renames each callee's input section and
places it at its retail address with `SUBALIGN(8)`, so interprocedural register
allocation and call encodings both survive. `clone_synth.py` copies a verified
seed source, applies explicit `--replace`/`--defsym` substitutions, builds
through the same wrapper and reports the differing-word count. Both are
advisory; TU entries carry a custom manifest variant, and clone winners still
go through the normal gate.

It extracts opcode 3-grams, direct calls, class offsets, constants and access
mix; clusters remaining functions inside each translation unit; attaches each
cluster to the nearest verified seed; and ranks targets by similarity, unit
seed count, size and tractability. `unit_report.py` adds class-offset hints and
callee readiness. Detectors live in `decomp/config/templates.json` and cover
the Emc_env/EMF3/16-byte-copy/FPU/COP2/gp-table families.

Nothing in the workbench accepts a match. Candidates still go through the
normal draft/`inspect_diff` loop and `metrics.py --verify`. Full documentation:
`decomp/tools/FAMILY_WORKBENCH.md`.

### Working on functions above 1 KB

Big functions need a different loop: a first draft reproduces a few percent, and
the useful question is *where* it diverges, not whether it matches. Three pieces
support that loop.

`decomp/tools/match_map.py` compiles a candidate, compares it word by word, and
reports matched words, the longest matching runs, and the first divergences with
both disassemblies. It also compiles the source a second time with `-g`, parses
the object's legacy line table, and prints the candidate source line for each
divergence. The debug object is never linked (the retail linker rejects it), so
the line table is shifted by the function's retail address.

```powershell
python decomp/tools/match_map.py --address 0x21d130 `
    --source decomp/build/pipeline/big-sample-drafts/0x21d130.cpp `
    --defsym-file .../0x21d130.defsyms --transform addr-symbols
```

`pipeline.py --map-only` runs select → decompile → draft and then scores every
draft, producing a coverage table and JSON instead of a pass/fail search:

```powershell
python decomp/tools/pipeline.py --calls --min-size 1000 --max-size 3000 `
    --limit 24 --map-only --jobs 8
```

The draft translator grew the constructs large functions need:

| Construct | Handling |
|---|---|
| `(**(code **)(p))(a,b)` virtual calls | rewritten to `((int (*)(int,int))(*(void **)(p)))(a,b)` with arity- and pointer-aware parameter types |
| `(*(code *)(e))(a)` indirect calls | `((int (*)(...))(e))(a)` |
| `PTR_DAT_00xxxxxx` / `&PTR_DAT_00xxxxxx` | pointer slot value / address of the slot |
| `piRam00xxxxxx`, `fRam00xxxxxx`, `iGpffffxxxx` | typed load from the absolute address, or from `_gp` (`0x4b8a70`) plus the signed displacement |
| `&*(T*)addr` | `(T*)addr` |
| pointer local assigned an address expression or call result | cast to the declared pointee type |
| array argument to an `int` parameter | `(int)(void*)(array)` |
| null pointer argument to a `float` parameter | `0.0f` |
| `3.0`, `0.5` floating literals | `3.0f`, `0.5f` — without the suffix the compiler emits software double helpers (`dptofp`) that retail never referenced and the linker rejects |
| `auStack_NN [gap]` arrays | Ghidra derives each size from the gap to the next stack variable, so it includes the original alignment padding; rounding every array to 16 bytes and redistributing the remainder reproduces the retail frame (1,696 bytes) instead of growing it to 1,728 |
| `long` locals | `int`; on the EE `long` is 64-bit and every `int` result gets `dsll32`/`dsra32` widening that retail did not emit |

`match_map --matrix` and `pipeline --map-matrix` compile each draft under the
whole toolchain/optimisation surface and keep the best coverage, which is the
right default for a first draft: the prologue and early blocks depend heavily on
the build.

On a 24-function sample of 1,000–3,000 byte call functions: 19 drafts produced,
11 score after the float-literal fix, and coverage is **3.2–11.6%** (best:
`change_display_mode`). The first divergence is usually a frame-size difference
(the draft saves one more callee-saved register) or a spilled parameter, and
`match_map` prints the source line responsible. The remaining compile failures
are a long tail of local type mismatches.

```powershell
python decomp/tools/match_batch.py --call-drafts decomp/build/call-pipeline/drafts-256 `
    --with-transform addr-symbols --max-subset 1 --deepen 40 --jobs 12 --apply
```

On its first run it closed two functions that manual work had left at 21 and 48
words: `Pl_wep_set` (0x1e6230, 100 B) and `Pl03_init` (0x2aff00, 196 B), both on
the `addr-symbols` variant. The lesson is that the table-base spelling, not the
logic, was the blocker in both cases.

The `c_motion_spline.cpp` **setters** complete the accessor family:
`frame_add_set` (0x23e230) and `attr_set` (0x23e280), 80 bytes each. They use
the same index/guard shape as the four getters, but write instead of read:

```cpp
int idx = mMotion_work_no_tbl[work_attr & 3];
SPLINE_MOTION_WORK* p;
if (idx < 0) p = 0;
else p = &mpSpline_motion_work[idx];
if (p != 0) {
    p->FIELD = value;
    asm("nop");        // retail pad before the join
}
```

The `asm("nop")` inside the guarded block is required: retail's `beq p,zero`
targets the join instruction after a pad. Both match on 3.0 and 3.0b38 at `-O3`;
2.4 is two words off.

`ev_work_pull_sp_id` (0x2aa690, 272 B) is the same two-word epilogue block as
`ev_work_pull_id`: retail restores `s3` before `li v0,1`, every local build
emits them in the opposite order. Neither `-O4`, 3.0.1b119, nor the extern-global
recipe moves it. `ev_voice_set` (192 B) and `ev_bg_parts_set` (224 B) have
two-branch call sequences whose scheduling diverges by 20+ words.

The extern-global recipe closed two call wrappers at once:

- `classEVENT::ev_player_change` (0x2a87b0, 84 B)
- `classEVENT::ev_light_set` (0x2a8350, 104 B)

The pattern is:

```cpp
class classSAVEDATA { public: void pl_change(unsigned char, unsigned char); };
extern classSAVEDATA g_savedata;          // --defsym g_savedata=0x551c00

g_savedata.pl_change(mpProc[0], mpProc[1]);   // --defsym <mangled callee>=...
```

compiled with `--flag=-sdatathreshold --flag=0`. Without that flag the extern
global is addressed through `gp` and the linker rejects the relocation; with
it, the address is materialised exactly as retail does it (`lui a0,0x55;
addiu a0,a0,0x1c00`). Naming the object as an extern global instead of casting
a literal also changes the register the address lands in, which is what the
earlier literal-cast attempts got wrong. `ev_light_set` additionally needed the
alignment `asm("nop")` at the end of the guarded block.

Both match on 3.0 and 3.0b38 at `-O3`.

`ev_work_pull_id` (256 B) was reduced to two words this way: only the epilogue
order (`lq s3` / `li v0,1`) differs, and neither `-O4` nor 3.0.1b119 nor a
local return variable moves it.

`classEVENT::ev_sp_work_pull` (0x2aa7a0, 88 bytes) is a call wrapper that still
matched: it calls `ev_work_pull` through the mangled callee
(`func_ev_work_pull__FP10classEVENT=0x2aa160` supplied with `--defsym`), then
conditionally writes two bytes of `mpCurrent_work` and advances `mpProc`. The
call itself is identical because the extern prototype puts `this` in `a0`, and
the guard plus stores fall out of the plain source. It matches on 3.0 and 3.0b38
at `-O3`; 2.4 is three words off.

This confirms the call-wrapper recipe: declare the callee as an `extern` with
exactly the parameters the mapped signature implies, pass the object explicitly,
and supply the mangled symbol via `--defsym`. The earlier failures
(`ev_player_change`, `ev_light_set`) were address-materialisation differences,
not the call mechanism.

`area0c6_lamp_fall_init` (0x3e5000, 120 bytes) is a pure branch-free bit clear
on the fixed global at `0x55223C`: four `g &= mask` operations
(`0xFFFBFFFF`, `0xFFF7FFFF`, `0xFFEFFFFF`, `0xFFDFFFFF`) then `return 1`. It is
byte-identical on 3.0b38 `-O3`; 3.0 and 2.4 are 15–27 words off, so it joins
`regist`, `ev_cap_mot_set`, `ev_mot_set` and `area0c6_lamp_fall_init` as
3.0b38-only matches.

The remaining branch-free unverified functions are a short list:
`Make_Clrstencil_Tag`, `Make_Bitbltbuf_Tag`, `set_first_trans`,
`make_parts_tag`, `Pl03_init`, `set_active`, `Pl_wep_set`,
`CreatPacketLineF5`, `Spline`, `Wp78_init_prog`, `update_lv`, `update_lc`, `read_adr_jump`,
`icon_adr_set`, `init_pos_set`, `Call_L1`, `emf8_move`, `aux_trans_set`,
`salvo_stack_check`. Most are blocked by constant materialisation
(`lui`+`ori` versus `lui`+`addiu`), operand order, or the final `jr` delay.

The weapon-program siblings `Wp1d_prog` (0x26ea00, 144 B) and `Wp1e_prog`
(0x26e8b0, 336 B) are another instance of the `copy16_lq_sq` blocker. Retail
copies the model position float4 with `addiu a1,v0,0x90; addiu v1,s0,0x90;
lq a2,0(v1); sq a2,0(a1)`, while 3.0b38 folds both offsets into the `lq`/`sq`
immediates. The DWARF line table puts the copy on one source line (2978 in
`Wp1d_prog`, 3001 in `Wp1e_prog`), and `classMODEL_BASE` shows the field is
`mModel.mPos_x..mPos_w` at 0x90. Every other instruction in `Wp1d_prog`
matches; only the two address adds differ. `aux_trans_set` (0x1ba130, 24 B) is
the minimal case of the same shape and is five words off for the same reason.
Inline helpers, `__int128`/`QWORD` copies, references, member operators,
`__memcpy` and pointer locals all fold the addresses, so `Wp1d_prog` stays
open rather than being forced into the assembly corpus.

`om0a_move` (0x295b40, 112 B) is the smallest member of the same family and was
used to re-measure the source surface. The DWARF line table and locals pin the
source exactly (`pOf` is `OM0A_FREE*` in `a3`; line 221 is the copy from
`mModel.mPos_x` to `mpWmat[0][3]`; line 253 is `mDir_y_old = mDir_y`), and an
`__int128` copy of the real members reproduces every instruction except the
address formation: retail has `addiu a1,s0,0x90; addiu a2,v1,0x30;
lq v1,0(a1); sq v1,0(a2)`, while every local build folds both offsets into the
`lq`/`sq` displacements. Sixteen source shapes were measured (direct member
copy, `__int128` deref through locals, address-of member, references, C++
reference parameters, inline helpers, `F4`/`Q2`/packed union copies, indexed
subranges, 4x float stores) on the installed 2.4, 3.0, 3.0.1b119, 3.0.3 and
3.0b38 builds at `-O1`-`-O4` with `-opt full|speed|space|none`. All but one
fold; a `volatile` pointer forces the `addiu` but spills both addresses to the
stack (`sw v1,44(sp)` / `lw a1,44(sp)`), which retail does not do. The retail
compiler therefore keeps an address-bearing temporary that the local builds'
fold pass removes; no source spelling found reproduces it.

Two further targets were reduced to a single measured blocker this pass:

- `Pl_guard_ck` (0x15ea60, 136 B): the best source (nested guards with the
  right-hand weapon declared first) matches the first 25 of 31 words, including
  both early guards and the 64-bit mask tests. Retail merges the two `return 1`
  paths into one `b end; li v0,1` block and the three `return 0` paths into one
  `move v0,zero`; 3.0b38 emits three separate exit blocks. Nine source layouts
  (`||`/`&&`/`goto`/ternary/result-local/switch) and all working compilers give
  11-24 differing words, always in the tail blocks.
- `model_manage_init` (0x22ded0, 120 B): the best source matches the 48-byte
  frame, the `s1`/`s0` saves and the `sll a1,a1,2` in the `malloc` delay slot.
  `Clear_mem(mp, mp + mEmc_manage_work_num)` reloads the member (128 B, two
  words over), while `Clear_mem(mp, mp + num)` lets MWCC CSE `num*4` into an
  extra saved register and grow the frame to 64 bytes (132 B). Retail
  recomputes the shift from `num` after the call with only `s0`/`s1` saved.

`unit_clear` was subsequently closed by expressing the accesses as the real
`mpList_tag[grp - 0x40]` / `mpList_last[grp - 0x40]` members instead of raw
`this` offsets; see the verified-idioms table.

Four more scheduled-state functions closed with ordinary source shapes:

- `Wp26_prog` (0x26e730, 64 B) needs the comparison written as
  `pWep->mLife > pWep->mLife_max / 2` (life on the left), not
  `mLife_max / 2 < mLife`. The reversed operand order loads both shorts
  before the signed divide and gives `lh a1` / `lh a2` / `bgez a1`.
- `list_search` (0x16e080, 104 B) is two sequential `if (pList == 0)`
  blocks, the first inside an explicit equal/else pair, followed by a
  `do { ... } while (pList != 0)` inside `if (pList != 0)`. The second
  `if` must be outside the first, or the compiler inverts the lookup and
  loop blocks.
- `Check_Round_Item_Num` (0x201f50, 96 B) tests
  `Cockpit.mRound_item[i].Type & 0x80000000` (bit 31), not 0x8000.
  `lui a0,0x8000` is the 32-bit mask, and `cnt` must stay an
  `unsigned char` with the `cnt++` mask.
- `classMOTION_DIFF::init` (0x23d070, 124 B) calls
  `base_init__16classMOTION_BASEFv` at 0x23c140. The `jal` raw field
  `0x08f050` decodes to 0x23c140, not 0x8f050; write the zero loop through
  the real member array (`mArray[i + j]`) so the base stays `this` and the
  displacement is 0xc0.

Four `c_event`/`c_em_ctrlcode` bytecode helpers followed the same rules:

- `read_next_depth_set` (0x22dce0, 120 B) must access `mpCurrent_thread`
  through the member at every store, not through a local pointer. The
  repeated `lw a3,0x5c4(a0)` reloads are what match the array stores;
  `if (read_depth >= 7) return 0;` is the guard.
- `ev_script_call` (0x2aab30, 108 B) tests `DAT_004bfa04 <= id` (count on
  the left), not `id >= count`. The reversed operand order is what puts the
  `sltu` result in `at` and branches to the table body.
- `ev_status_set` (0x2a8420, 136 B) is the natural
  `if (*mpProc++ == 0) arr[idx] &= ~status; else arr[idx] |= status;`
  with `idx`/`status` as `unsigned char`; `~status` is emitted as
  `nor` + `andi 0xff`.
- `ev_parts_set` (0x2a90d0, 172 B) needs the shared `goto end` tail and the
  array index `(parts_no >> 5) * 4`. Early returns add a jump, and omitting
  the index leaves the `0x6c0`/`0x6d0` displacement raw.

`ev_area_jmp` (0x2a8e40, 176 B) closes with an `int` byte local:
`scene_no = *(signed char *)mpProc++`, then
`if (scene_no >= 0) { set_scene_no(..., (signed char)scene_no); asm("nop"); }`
with `mStatus |= 0x20;` **outside** the `if`. The negative path branches
over the call and nop to the shared status block, and the `(signed char)`
cast is what makes the compiler emit `dsll32`/`dsra32` 24 into `a2` before
the call.

`Set_onmemory_stream` (0x2f75f0, 72 B) needs a wider local for the
comparison: declare `unsigned int rid = resource_id;` (not `unsigned
short`) and test `if (DAT_004bfb40 <= rid)`. The wide local keeps the
`andi 0xffff` on `a2` and puts the `sltu` result in `at`; testing
`rid >= count` instead spells the same branch with a normal temporary and
misses by two words.

`em2b_move` (0x30d070, 108 B) casts the cylinder inline:
`((classADJ_SCR_CYLINDER *)((char *)p + 0x3b0))->vertical_size_set(...)`.
A local pointer changes the prologue and register allocation; the inline
cast recomputes `a0 = p + 0x3b0` in each arm. `p->m300 / 2.0f` emits the
`lui 0x4000`/`div.s` pair, and the call's `0.0f, 0` gives the retail
`mtc1 zero`/`a1 = 0` setup.

`wep_search_opt00` (0x2477b0, 68 B) needs two `goto` joins:

```cpp
if (status != 0) goto ret0;
if (call(...) != 0) goto ret1;
ret0: return 0;
ret1: return 1;
```

The status test returns **0**, unlike the sibling `opt01`/`opt02` shapes.
The shared labels give retail's `bne status,zero,ret0` and
`bne result,zero,ret1` without the extra inversion a plain `if`/`return`
produces.

`pushed_work_get` (0x249f50, 88 B) is direct: OR the two `lhu` fields
at 0x294/0x296, then test bits **1, 4, 2** in that order and return the
pointers at 0x29c/0x2a4/0x2a0. The bit order is the whole recipe.

`emnpc_quit` (0x24d780, 92 B) is the plain `mStatus = 2;` plus
`for (i = 0; i < 13; i++) if (mpWeapon[i]) mpWeapon[i]->weapon_quit();`
with the pointer array at 0x51c. The member array form matches; a local
pointer loop changes the saved-register setup.

`actor_erase` (0x2ac0d0, 92 B) is the exact sibling of `emnpc_quit`: the
same 13-slot `mpWeapon` loop at 0x51c, but the leading store is
`*(unsigned char *)this = 8` instead of `mStatus = 2`. The direct member
array form matches byte-for-byte.

`special_hand_parts_set` (0x24a5c0, 108 B) needs the reversed status
ternary:

```cpp
int status = (mpWeapon[hand] != 0) ? 1 : 2;
switch (hand) {
case 0: mModel.parts_disp_right_hand(status); break;
case 1: mModel.parts_disp_left_hand(status); break;
}
```

`!= 0 ? 1 : 2` is what gives retail's `movz t0,a2,a3` register choice;
the equivalent `== 0 ? 2 : 1` allocates the temporaries differently and
misses by eleven words.

`om40_move` (0x30e560, 160 B) is **5 words off**: the body and the
`asm("nop")` before `p->m270++` match, but the compiler schedules the final
`sh` before `jr` and adds a pad, while retail puts the `sh` in the `jr`
delay slot. This is the same final-store/delay-slot family as `update_lv`
and `update_lc`; no compiler or `-O` level tried fills the slot.

`frame_init` (0x12ffa0, 188 B) and its release mirror `frame_free`
(0x12feb0, 236 B) are both verified. The record scan is the byte-truth
`while (p->Be_flg && p->Id != Frame) p++;`; frame_free additionally clears
the TEX_INFO chain with a `do { ... } while (--Pix_num > 0)` inner loop and
needs the `pNext = 0` store written before the head's null test so it lands
in the `beqz` delay slot.

The model-base color setters `set_parts_base_color` (0x2216c0, 104 B) and
`set_base_color` (0x221630, 136 B) are 26/34 words off. Retail starts with
`mtc1`/`cvt.s.w` and repeats `mpParts + parts_no * 0x180` for each color,
while 3.0b38 reorders the index computation and, for unsigned-int inputs,
inserts an unsigned-to-float range check. Casting to `int` removes the
check but still changes the schedule.

`wep_search_opt03` (0x247670, 104 B) is the remaining sibling: the
status/call structure matches, but the byte at 0x450 is the same
`lbu` + `dsll32`/`dsra32` sign-extension blocker as
`search_sight_opt03`/`om_search_opt03`, and `arg == -1` adds a `pcpyld`
when the comparison is spelled through 64-bit `unsigned long`.

`arm_enable_check` (0x2456e0, 112 B) is 23-25 words off: the mask/bit
selection (`type == 1 -> 2/2`, `type == 0 -> 1/1`, otherwise `0/0`) and
the two `m6e8`/`m760` tests are clear, but the compiler lays out the
type-1/type-0 branches opposite to retail. `switch` and nested
`if`/`else` shapes all miss the same way.

`damage_cancel_check` (0x24a080, 124 B) needs the mask inside the ternary
arm, not on the joined result:

```cpp
if (m382 < 0) goto ret0;
if (m78b == 0) goto ret0;
unsigned long v = (m710 & 1) ? 0 : (mpMotion_spline->seq_get(0) & 0x20000UL);
if (v) return 1;
ret0:
    return 0;
```

With `unsigned long v = (m710 & 1) ? 0 : seq_get(0);` followed by a
separate `v & 0x20000` test, the zero arm is converted through
`dsll32`/`dsrl32` and joins before the mask. Moving the 64-bit mask into
the call arm leaves the zero arm as a plain `v0 = 0` that branches
straight to the final test, which is retail's layout.

The 13 `*_damage` dispatchers (`em2b`, `em29`, `em40`, `em2a`, `em4c`,
`em49`, `em47`, `emfd`, `em2e`, `em42_damage_elephant`, `emf3`,
`npc11`, `emfa`; 56 bytes each) share one body: a local copy of a
global dispatch record, indexed by a byte field of classEMNPC_EX.

```cpp
struct T { double d; };
extern T g_damage_tbl __attribute__((section(".sdata")));

void em2e_damage(classEMNPC_EX* p)
{
    T t = g_damage_tbl;
    ((void (*)(classEMNPC_EX*))(*(unsigned int*)(
        (unsigned int*)&t + *(unsigned char*)((char*)p + 0x9d3))))(p);
}
```

The **struct copy** is what produces retail's
`addiu v1,sp,0x18; ld v0,g; sd v0,0(v1)`; a scalar assignment gives the
base/value registers the other way round. The 4-byte instances use
`struct T { float d; }` and `lwc1`/`swc1`. Each instance differs only in
the .sdata address and the class byte offset; all 13 are registered with
`--gp 0x4b8a70`.

Three larger dispatchers follow the same copy shape with extra logic:

- `em43_move_special` (0x368360, 80 B) computes the sub-object pointer
  `p + 0x9a0` **before** the table copy, so the compiler places
  `addiu s0,a0,0x9a0` in the `jalr` delay slot.
- `emfa_move0_special` (0x408d60, 80 B) indexes the table with
  `(unsigned int*)&t + byte - 41`; pointer arithmetic (not
  `&t[byte - 41]`) lets the compiler fold the constant into the
  `lw` displacement as `-124`.
- `em22_damage` (0x3551b0, 80 B) copies the table, then calls
  `em22_get_info` and `em22_guard_ck_sub` before the indexed call;
  the `sd` of the table copy lands in the first `jal` delay slot.

Two larger tables use the same idiom:
`em00_damage` (0x19af20, 72 B, 32-byte eight-entry table) and
`em43_move_normal` (0x368410, 88 B, 16-byte four-entry table). Declaring
the global `const` (not `.sdata`) makes the compiler materialise its
address with `lui`/`addiu` and copy it with `lq`/`sq`.

The 12-byte tables (`Human_damage`, `em07_damage`, `emf5_damage`,
`emf6_damage`, `emfa_battle`) need a **packed** struct:

```cpp
#pragma pack(1)
struct T { double d; float f; };
#pragma pack()
extern const T g_damage_tbl;
```

Retail copies the members as `ld` (8) + `lwc1` (4); an unpacked struct
is 16 bytes and the compiler emits `lq`. `Em06_damage` adds
`q[0x7c7] = 1;` before the dispatch and keeps the 8-byte `.sdata`
copy.

The later dispatchers fill in the table sizes between those cases:

- 16 bytes: `struct T { double d[2]; }` (`em30_damage`,
  `em23_damage`, `emf2_damage`, `em42_damage`).
- 20 bytes: `#pragma pack(1) struct T { double d[2]; float f; }`
  (`em02_damage`, `em31_damage`).
- 24 bytes: `struct T { double d[3]; }` (`Em01_damage`,
  `npc01_damage`).
- 32 bytes: `struct T { double d[4]; }` (`em00_damage`).
- 36 bytes: `#pragma pack(1) struct T { double d[4]; float f; }`
  (`em09_damage`); it also clears `p->m75f` and `p->m7c2` when the
  global byte at 0x4e7cff is nonzero.

`emfa_ex_damage` uses the 4-byte float copy and a second saved
register. Declare the `p + 0x9a0` pointer **before** the float copy:

```cpp
char* s = (char*)p + 0x9a0;
float f;
*(float*)((unsigned int)&f) = g_damage_tbl;
int r = ((int (*)(classEMNPC_EX*))(*(unsigned int*)((float*)&f + q[0x739])))(p);
if (r != 0) {
    s[0x20] = 0;
    p->mpMotion_spline->frame_add_set(0, 0);
    Human_damage_quit(p);
}
```

The early declaration keeps `s` live across the dispatch, so retail
saves both `s1 = p` and `s0 = p + 0x9a0`.

Several of them also write `p + 0x9a0` into a `.sdata` pointer before
dispatching; the assignment must follow the table copy in source order
so the `sw` lands after the `sq`:

```cpp
T t = g_damage_tbl;
DAT_GP = (char*)p + 0x9a0;
```

`em42_damage` additionally tests `((unsigned char*)DAT_GP)[0x2a]`; an
`unsigned char` cast is required for retail's `lbu`, and the body
stores zero to `DAT_GP + 0x30` and `[0x2a]`.

`Clear_mem` (0x1d72c0, 36 B) is a `-O2` loop:

```cpp
do {
    *p = 0;
    asm("nop");   // retail loop-body pad
    p++;
} while (end != p);
```

The pad is the nop retail keeps between the store and the increment;
the condition must be written `end != p` so the back-edge is
`bne a1,a0`.

It cannot be clean C (checked 2026-12-10, both 3.0b38 and 3.0b50, -O1 to
-O4, 20 loop spellings and the pass pragmas): without the asm the body is
`sw; addiu; nop; nop; nop; bne` (the short-loop pad), with retail's first
pad nop after the `addiu` instead of between the store and the increment.
The retail line table (`skeleton.py show 0x1d72c0`, memory.cpp line 23)
gives each of the three loop nops its own source line (L+1, L+3, L+4), so
the original wrote three explicit nops, the same evidence as the approved
`__I_nop()` delay loops. `do { *p = 0; __I_nop(); p++; __I_nop();
__I_nop(); } while (end != p);` is byte-exact at -O2 on both compilers
(build/opus5/1d72c0/v/n3.cpp). The user extended the `__I_nop()` exception
to Clear_mem on 2026-12-10 and it is now registered that way, as clean C.

`atck_permit_check` (0x1d3f30, 120 B) is a member of classENEMY_MAN
(so the symbol is `...__14classENEMY_MANFP15classEMNPC_CORE`, not a
free function). The last two checks are both `return 0`, and the final
boolean must be a full ternary:

```cpp
if (pEm->m514 != g) return 1;
if (this->m1b2 < 2) return 1;
if (this->m1b4 == 0) return 0;
if (this->m1ba > 0) return 0;
return (this->m1b4 != 0) ? 1 : 0;
```

The `? 1 : 0` is what places `sltu` and the `nop` exactly; a bare
`return this->m1b4 != 0;` puts the `sltu` in the branch delay slot and
loses the dead `v0 = 0`.

`hit_trg_set_call` (0x1d7490, 76 B) wraps two member calls on globals:

```cpp
char* p = DAT_004e69e0.get_pl_work_adr(0, 0);
int r = DAT_004e8080.hit_check((float*)(p + 0x90),
                               *(signed short*)(p + 0xb2), 0);
if (r != 0) DAT_004e8090 = r;
```

The `hit_check` id parameter must be **`signed short`**: this compiler
mangles plain `short` as `Us` and `signed short` as `s`, and retail's
symbol is `...FPfsUi` (with `lh`, not `lhu`).

`Em21_init` (0x3334c0, 60 B) is two calls and a byte store:

```cpp
void Em21_init(classEMNPC_CORE* pEm)
{
    Em01_init(pEm);
    classEM_CTRLCODE* pCode = *(classEM_CTRLCODE**)((char*)pEm + 0xa00);
    pCode->preset_func_entry((void*)em21_emc_preset_func);
    *(signed char*)((char*)pEm + 0x75e) = -1;
}
```

Declaring the calls as normal C++ functions (not `extern "C"`) is what
produces `Em01_init__FP15classEMNPC_CORE`,
`preset_func_entry__16classEM_CTRLCODEFPv` and
`em21_emc_preset_func__FP16classEM_CTRLCODEiiiii`.

The same wrapper pattern recurs in `Em27_init`, `Em44_init`,
`Em05_init`, `Em34_init`, `Em04_init`, `Em29_init` and `Emfd_init`:
chain `Human_init`/`Em01_init`/`Npc01_init`, call the entry setters
(`Human_motion_set_func_entry`, `Human_each_move_func_entry`,
`Human_action_ex_func_entry`, `Human_attack_func_entry`,
`preset_func_entry(*(p+0xa00), cb)`), store the damage/die pointers
at 0x69c/0x6a0/0x6c8, adjust the masks at 0x710/0x714, then call
`Human_init_last`. The `classEMNPC_CORE*` parameter is cast to
`classEMNPC_EX*` for the Human setters. `Emfd_init` ends with
`se_call(0x204c090a, (unsigned int)pEm, (float*)((char*)pEm + 0x90), 0, 0, 0)`.

`Emfa_init`, `Emf2_init`, `Em2a_init` and `Em2b_init` complete the family.
`Emfa`/`Emf2` also update the 64-bit `m448` with `|= 0x77000000000ULL`,
set `m67c = 1`, and end with `Hp_bar_init(1)`. The tail order matters:

```cpp
// Emfa
m9b8 = 0; m67c = 1; Hp_bar_init(1);
// Emf2
m67c = 1; m75e = -1; Human_init_last(...); Hp_bar_init(1);
```

`Em2b_init` calls a virtual method on `*(void**)(p + 0x21c)`. Model it as
an interface with **two leading virtuals** and then the target; the
vtable has two preface entries, so the target is at `+0x10` and the
dispatch uses `t9` (a raw function-pointer call uses `v0` instead).

The `Emc_env_pos_*` functions are the `pPos` siblings of the damage
variants: `Emc_env_pos_ang_calc` (0x28dca0, 168 B) and
`Emc_env_pos_dir_calc` (0x28dd50, 140 B) use case 0 with
`Dir_get(sub + 0x50, sub + 0x58, pPos[0], pPos[2])` and
`Dir_diff_get(*(short*)(sub + 0x60), ...)`, case 1 with
`+0x90`/`+0x98` and `+0xb2`. The `Dir_get` argument order is
`(x1, z1, x2, z2)`.

`Emc_env_setpos_dist_calc` (0x28dde0, 180 B) is still open: the
case-1 `__int128` copy is folded to `lq`/`sq` with immediate offsets,
while retail materializes `sub + 0x90` and `sub + 0x390` into a
register first.

The `c_motion_spline.cpp` accessors are a second shared-body cluster: 
`frame_add_get` (0x23e1d0), `attr_get` (0x23e2d0), `seq_old_get` (0x23e330)
and `seq_get` (0x23e470), 88 bytes each. All four reduce to:

```cpp
int idx = mMotion_work_no_tbl[work_attr & 3];
SPLINE_MOTION_WORK* p;
int result;
if (idx < 0) p = 0;
else p = &mpSpline_motion_work[idx];      // idx * 816 bytes
if (p != 0) result = p->FIELD;
else { result = 0; asm("nop"); }          // pad only in the else arm
return result;
```

`FIELD` is the only difference (`Frame_add`, `Attr`, `Sequence_old`,
`Sequence`). The `asm("nop")` at the end of the else arm is what makes the
compiler emit retail's branch target after the pad instead of on it. All four
match on 3.0 and 3.0b38 at `-O3`; 2.4 is five words off.

The `c_enemy_man.cpp` seven-member getter cluster (`scene_kill_char_cnt_get`,
`append_rest_num_get`, `live_num_get`, `scene_set_num_get`,
`scene_vanish_cnt_get`, `scene_die_cnt_get`, `scene_kill_cnt_get`, 104 bytes
each) is a near-identical family but stalls at two words: retail puts a dead
`nop` before each of the two block labels and branches past it, while our builds
either make the pad the branch target (if/else form) or drop it as unreachable
(goto form). All seven are the same two-word gap.

A small-function pass through `c_pos_info_man`, `c_adj_obj`, `c_em_ctrlcode`,
`c_emnpc_core`, `c_enemy_man` and `c_em_controller` added eight exact matches.
The reusable shapes:

- Linked-list search returns the loop variable, not a separate result:
  `for (T* p = head; p != 0; p = p->next) if (key match) return p; return 0;`
  closed `manager_adr_get` (0x2a75a0, 96 B). A `while`/`break` form leaves the
  third comparison folded into a `beq`; the `for` form emits retail's third
  `bne` and its shared null-return block.
- A shared false block needs an uninitialized `result` assigned in both arms:
  `char* result; if (base == 0 || i >= max) result = 0; else result = ...;
  return result;` closed `work_adr_get` (0x171eb0, 64 B). Initializing `result`
  at declaration makes the compiler invert the first test.
- `if (i < 0 || i >= count) return 0; return table[i];` closed
  `manage_model_adr_get` (0x22de30, 56 B) exactly.
- For a slot pointer, declare the return type as pointer-to-pointer and return
  the slot address: `classWORK_CORE** p = &mpTable[i]; if (*p) return 0;
  *p = work; return &mpTable[i];` closed `manage_model_entry` (0x22de70, 88 B).
- `start + i * 80` with a null base check and a separate count check closed
  `adj_info_get` (0x157bb0, 72 B); compute the element address before the null
  test to get retail's `addu a2,...` in the branch delay slot.
- `mBits *= 2; unsigned int bit; if (mSuspicion >= 3) bit = 1; else bit = 0;
  mBits |= bit;` closed `suspicion_history_make` (0x1d3790, 64 B). The
  `unsigned int` temporary keeps the `addiu` in the branch delay slot.
- A two-key search with a `goto zero` for both mismatches closed
  `om_search_opt04` (0x247180, 56 B): `if (om->m2 != 0x56) goto zero;
  if (om->m1a != 0) goto zero; return 1; zero: return 0;`.
- `return ((cond & opt) != 0) ^ 1;` is the source form that produces the
  `sltu`/`xori`/`andi` chain for an `unsigned char` result (`om_search_opt02`,
  0x247210, 68 B); the direct `== 0` form becomes `sltiu`.
- The same two-key search with an extra `om != 0` guard closed `coded_func15`
  (0x231a00, 64 B). Its retail linkage has **four** trailing `i` parameters,
  even though the body only reads the object pointer and the `classOM` bytes;
  the fourth parameter is required for the symbol to link.

`damage_arrow_regulate` (0x24a210, 72 B) closed once the guard was written as
`if (m4cc <= 1) return;`. The `<= 1` form emits retail's `slti at,v1,2`;
writing `< 2` makes the compiler allocate the comparison result to `v1`
instead. `Wp26_prog` (0x26e730, 64 B) remains seven words off: retail loads both
shorts before the signed divide, while the local compiler sinks the second load
past the `bgez`/`sra` pair.

The 16-byte copies use `__int128`, which emits `lq`/`sq`. `aux_trans_set`
(0x1ba130, 24 B), `init_pos_set` (0x23adc0, 40 B) and `Call_L1` (0x201fb0,
32 B) are close but not closed: retail computes the destination address into a
register (`addiu t0,a0,0x820` / `lui v1` + `addiu`) and stores through offset
zero, while the local compiler folds the offset into the `sq` immediate.
`init_pos_set` additionally sign-extends both `int` arguments through
`dsll32`/`dsra32` before the `sh` stores, a form the local builds did not
reproduce from `(short)` casts.

A second small-function pass added six more exact matches. The reusable shapes:

- `switch (m1) { case 2: case 1: return ...; } return 0;` closed
  `search_sight_opt08` (0x233240, 64 B). Writing the cases in reverse order is
  what makes the compiler emit the ascending `== 1` / `== 2` tests with the
  second constant preloaded in the first branch delay slot.
- `unsigned char* p = mpList; if (p == 0) return 0;
  while (*p != 0xff) { if (*p == id) return 1; p++; } return 0;` closed
  `arrow_action_check` (0x233a40, 72 B). The `for (;;)` + `break` form rotates
  the loop differently and misses.
- A fixed 64-entry table walk closed `hit_delete` (0x1d7e00, 64 B):
  `for (int i = 0; i < 64; i++) { if (e == p) { *e = 0; return 0; }
  e += 0x80; } return -1;`. The four tested loop forms all compile identically.
- `Wep_motion_id_search` (0x1b3760, 72 B) needed a result variable seeded with
  the null-table fallback and a **reversed** comparison: `if (id == p->m0)`
  emits retail's `bne a1,v0`, while `p->m0 == id` emits the operands the other
  way round. The loop breaks with `result = p->m2` for both the negative-key
  sentinel and the matching key.
- `stun_point_max_set` (0x248db0, 112 B) needs a **direct store in every arm**,
  not a shared `result` variable: `if (v >= 80) m5e4 = m784; else if (v >= 40)
  m5e4 = m786; else m5e4 = m788;`. The single-result form makes the compiler
  merge the three stores and shifts the branch targets.
- `world_route_area_info_get` (0x289c10, 72 B) returns `mpTable[i]`, not the slot
  address: declare the member as `int**` and use `int* result; if (i < 0 ||
  i >= mNum || mpTable == 0) result = 0; else result = mpTable[i]; return
  result;`. The `&mpTable[i]` form loses the final `lw` and is one word short.
- `model_scale` (0x2222a0, 108 B) must reload `mpLoad_model` for every field
  access. Writing `mpLoad_model->m0`, then `mpLoad_model->m1`, and so on makes
  the compiler reload the pointer after each store to `this` (the stores can
  alias the member). Caching the pointer in a local collapses the eight reloads
  and is 25 words off.
- `set_parts_vu_type` (0x221830, 28 B) uses a typed 384-byte `PART` array with
  the byte at `+2`; the typed subscript emits `addu v1,a0`, while a raw cast
  expression emits the operands the other way round.
- `set_parts_all_semi` (0x2218f0, 108 B) is an **unguarded** `do/while`: it calls
  once even when the count is zero. The callee is `set_parts_semi` at
  `0x221960`; remember that the local disassembler prints the raw `jal` field,
  not the target. The loop must save the two arguments in `s1`/`s2` before the
  count load, so avoid an `if (i >= 0)` guard.
- `NPC_Gauge_on` (0x201480, 88 B) needs the loop counter declared **before** the
  base pointer: `unsigned char i = 0; unsigned char* p = g_base; while (...)`.
  Declaring `p` first swaps retail's `a1` base and `a2` counter. Declaring the
  two byte arrays as `.sdata`-style extern symbols with `--defsym` also forces
  retail's signed `lui 0x50; addiu -2544` materialisation instead of
  `lui 0x4f; ori 0xf610`.
- `local_route_area_info_get` (0x289c60, 80 B) likewise needs the loop counter
  declared before the count and pointer locals. The body is the pointer-scan
  sibling of `world_route_area_info_get`: compare the record's `unsigned short`
  key, return the record pointer on a match, and advance by 104 bytes.
- `local_map_info_get` (0x28a6c0, 96 B) adds a default-id fallback: `if (id ==
  -1) id = g_default_map_id;` with the global at `0x4be2e8`. Its count is at
  `this+8`, the table pointer at `this+0xc`, entries are 32 bytes (key at 0,
  value at +8). Declare `unsigned char* p; int i; int count;` in that order and
  assign `count`/`p` after the default-id `if`, otherwise the count/pointer
  registers swap.
- `route_area_num_get` (0x288ca0, 120 B) is the same lookup plus a postprocess.
  Keep `result` uninitialized, `goto post` on the match, set `result = 0` only
  after the loop, then use `if (result == 0) return 0; result =
  *(int *)(result + 0x4c); return result;`. Initializing `result` at declaration
  breaks the default-id allocation.
- `node_work_get_id` (0x3174a0, 96 B) and `course_work_get_id` (0x317500, 96 B)
  are the same scan shape with two differences: the node getter takes the
  course-work pointer as a parameter, reads a **signed short** count at `+2`, and
  advances node records by 48 bytes; the course getter reads an `int` count at
  `this+0`, a pointer at `this+4`, and advances 8 bytes. Both need `int i;`
  declared before the pointer/count locals.
- `emr_next_node_get` (0x3170c0, 112 B) is a custom-RNG table picker. The
  parameter type is `EMPLOT_EMR_NODE_WORK*` (count at `+4`, table at `+0x10`);
  the random state lives at `0x4ec270` and advances with
  `rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5;`. The `+` between the
  shifted halves is essential: `|` emits `or` and is one word off. The index is
  an unsigned `rng % count` (`divu`), and the table base is an extern symbol so
  the global load uses `lui 0x4f; lw -15760`. The new registration symbol gate
  caught an initial `EMPLOT_EMR_COURSE_WORK*` parameter before it reached the
  full gate.
- `bgm_resume` (0x2f7830, 56 B) needs the float destination built with an
  **integer** sum, not pointer arithmetic: `unsigned int idx = no * 4;
  unsigned int addr = idx + base;`. `(char*)this + no * 4` emits `addu a0,idx`
  and is one word off, while `idx + base` emits retail's `addu idx,a0`.
- `em03_play_mot` (0x34ef10, 64 B) is another reversed `switch`: writing
  `case 167: break; case 222: ...; break;` makes the compiler emit the `222`
  compare first, matching retail.
- `bgm_pause` (0x2f7870, 64 B) uses the same masked-index-before-slot order as
  `bgm_resume`; the float address additionally needs a named `unsigned int off =
  idx * 4;` before `off + base`, otherwise the final `addu` has its operands the
  other way round.
- `ctrl2d00_move_main` (0x3dfce0, 64 B) needs the **pad inside the early-return
  guard**:
  `if (*(unsigned char*)0x53e30f != 2) { asm("nop"); return; }` followed by the
  second check. The nop becomes retail's pad before the second block.
- `emf4_think_down` (0x39e8d0, 56 B) combines that pad with the correct inner
  direction: `if (free->m19 != 0) { asm("nop"); return; } if (em->m17 <= 2)
  return; free->m18 = 2; free->m19 = 0;`. The stores run when `m17 >= 3`;
  writing `< 3` for the stores inverts the branch.
- `bgm_play_end` (0x2f78b0, 112 B) is an if/else, not an early return. The
  “unreachable” `sb zero,0x30(slot)` is the **else** arm of the bit-2 test:
  `if (flags & 2) { ...main path... } else { slot[0x30] = 0; }`. The second
  `if (flags & 4)` contains only `*(unsigned int*)fp = 0;`; the shared else store
  supplies the rest of the tail.
- `bgm_play_end_all` (0x2f76f0, 136 B) is the loop version. It uses **base-first**
  sums for both the slot and the float pointer: `slot = (unsigned char*)base +
  idx;` and `faddr = base + off;`. The index-first forms are two operand-order
  words off.
- `bgm_resume_all` (0x2f7780, 72 B) is the loop form of `bgm_resume`. Its
  mangled name is `FUcf`, so the source must declare an **unused unsigned char**
  parameter before the float: `void bgm_resume_all(unsigned char no, float vol)`.
  Omitting it still produces byte-identical code, but `run_matches` rejects the
  function because the generated symbol is `Ff`.
- `bgm_pause_all` (0x2f77d0, 88 B) is the pause counterpart of the loop: mask
  the loop counter into `unsigned int idx` before building the slot pointer,
  then test `(flags & 2) != 0 && (flags & 4) == 0` and store `4`/`0` plus the
  float. It uses the same `(char*)this + idx * 4` float address (this-first
  `addu`) as `bgm_resume_all`.

**Check the mangled parameter list before declaring a recovered function.** The
`coded_func15` and `bgm_resume_all` misses both came from a signature that
matched the bytes but not the symbol. The CodeWarrior names list every parameter
(`Fiiii`, `FUcf`, ...), and `run_matches` only passes when the compiled symbol
has the recorded name.

`Check_Round_Item_Num` (0x201f50, 96 B) is six to seven words off: the local
compiler swaps the count/base registers or hoists the table base above the loop
guard; the closest form declares the loop counter first and masks the result
each iteration. `lockon_remove` (0x176770, 104 B) is ten words off on the loop
counter initialization and table-base scheduling. `Get_player_fileid`
(0x13c8c0, 112 B) is 23 words off on the file-id key/table
register assignment. `search_sight_opt0a/0b`
(0x233180/0x233110) are eight words off:
the table base and accumulator registers now match, but the `or` that builds
the condition lands in `v1` instead of `t0`, and the accumulator zero-init and
base materialisation are swapped. `emf4_think_down` (0x39e8d0, 56 B)
and `ctrl2d00_move_main` (0x3dfce0, 64 B) are ten to thirteen words off because
the compiler lays the early-return block inline instead of branching past it.
`sight_search` (0x32f100, 48 B) and `sight_search_entry`
(0x32f130, 60 B) are twelve and fifteen words off on the same `__int128`
destination-address fold as `aux_trans_set`. `MakeQuaternion` (0x1477f0, 108 B)
is 24 words off because the compiler materialises the sine table base in `at`
rather than retail's `a3` and orders the angle shift after the base load.
`die_cnt_set` (0x1d30c0, 128 B) closed once both counter
addresses used integer index-first sums: `unsigned int off = idx * 4;
(*(int *)((char *)(off + base) + 0x28c))++;` and the same for the signed
`signed char type` index at `+0x2d4`. The early-out kill flag is the global at
`0x4ea16c`.

`die_count_up` (0x24d000, 88 B) closed with a shared `m77e = 1` tail and
`goto out` labels: `if (m77e > 0) { if (!(m38 & 0x400000000UL)) goto out;
m77d = 1; if (m77e < 255) m77e++; goto out; } m77e = 1; out: return;`.
The `goto` is what places the increment store in the delay slot of the return
branch; a plain `return` makes MWCC store before branching.

`classTASK::execute` (0x12e1f0, 60 B) closed only with direct member access
(`mWork[id].Thread.entry = ...`) and the complete 48-byte `ThreadParam`. A
`TASK_WORK *t` local reorders the index/base registers. `Thread.gpReg` is the
`.sdata` symbol at `0x4b8a70`, i.e. `gp+0`; a plain literal becomes
`lui/ori` instead of retail's `addiu a0,gp,0`. `CPK_malloc` (0x2a3d00, 20 B)
loads the heap through a symbol (`DAT_004ec4bc`) so the constant materialises
as `lui a0,0x4f; addiu a0,a0,-15172`, and its signature is
`void* CPK_malloc(void *unused, int a, int b)`. The EE `mult` writes its result
straight to the destination register (`mult a1,a1,a2`), so the five-word
multiply-and-tail-call needs no `mflo`.

`free_indicate_area_get_opt` (0x316760) and `free_indicate_area_get`
(0x3168c0) are the same 112-byte slot scan with a different arity. Hoisting the
`for` counter to function scope and ordering the declarations `p`, `i`,
initialized `count` gives retail's `a3`/`t0` split; `decl_scan.py --hoist-for`
found it. `indicate_area_manage` (0x316680) needs member access (`m0c`, `m8`)
rather than cached pointer/count locals: the loop condition reads `m8` again
each iteration because the body's store can alias `this`, and the clear
condition is the **or** form `(p[0] & 8) != 0 || *(short *)(p + 0x382) < 0`.
`Salvo_check_trg1a` (0x3b5530) is a `void` function returning through
`if (result) return;` with two `asm("nop")` pads; the first nop stays before
the branch and the second fills its delay slot.

The `areaNNN_prog` family followed from three rules. First, absolute data
addresses that retail materialises with `lui reg,%hi; addiu reg,reg,%lo` must
be extern symbols (`--defsym NAME=0x...`); a literal produces `lui v0`/`ori`
and moves the base into `at`. Second, an early return that retail lays out as
`beq cond,zero,body; b epilogue` needs `asm("nop"); return;` inside the guard;
without the pad MWCC threads the branch and emits `bne cond,zero,epilogue`.
Third, `switch (pArea->m0)` with `case 0`/`case 1` explains the compare chain
in `area030`/`area033`/`area034`, and the `area065` store must precede the
`se_call` so the `sb` lands in the call delay slot. `area044_prog` also needs
a `classAREA*` declaration (C++ linkage), not `extern "C"`, for the symbol
gate.

`Dma_ot_entry` (0x1e80c0, 88 B) uses the mask `0xFFFFFFFF0000FFFF`, not
`0xffffffff`: that literal makes MWCC build the constant as
`addiu -1` / `dsll32` / `ori 0xffff` / `or` and then `pcpyld`, exactly retail.
`pcpyld rd,zero,rt` copies `rt` into the GPR, so the trailing `and` is
effectively part of the constant materialisation. The signature is
`void Dma_ot_entry(void*, void*, void*)`; typed `QWORD*`/`unsigned int`
parameters produce a different mangled name.

The seven `classENEMY_MAN` count getters (`live_num_get`, `scene_set_num_get`,
`scene_kill_char_cnt_get`, `append_rest_num_get`, `scene_vanish_cnt_get`,
`scene_die_cnt_get`, `scene_kill_cnt_get`) are one recipe: an accumulator
`int result = 0;`, a `no < 0 || no >= 6` guard, six `result += mN;` statements,
and an index-first return `unsigned int off = no * 4;
*(int *)((char *)(off + (unsigned int)this) + BASE)`. The index-first sum is
what emits `addu v0,v0,a0` instead of `addu v0,a0,v0`.

`wait_wep_num_get` (0x3085a0, 136 B) walks `*(void **)0x4e69f0` through
`p->next` at `+0`, reads the data pointer at `+4`, and skips entries whose
first byte has bit 3 set or whose `+0x397` byte is 2, 8, 9, 11 or 13. The
descending compare chain is a `switch` over those five cases (the equivalent
descending `if` chain also matches).

The `Vu0_make_matrix_*` family shares a sine table at `0x4232f0`: index
`angle & 0xfff` gives `sin`, `(angle + 0x400) & 0xfff` gives `cos`, and the
matrix rows are written in order (`m[0][0] = c; m[0][1] = s; ...`). `Z`, `Y`
and `X` are 128 bytes, `Z_ntrans` is the same without the fourth row, and
`YXZ` multiplies `Y * X * Z` through `ext_00103030`. The `_ntrans` and `XYZF`
forms take different arguments (`short`, or a `float*` angle triple with
`0x103470`/`0x103518`/`0x1033c8` taking the angle in `f12`). `RotVectorY`
and `Vu0_rot_matrix_Y` are one `Vu0_make_matrix_Y` plus one
`ext_00103000`/`0x103030` call over `float m[4]` or `float m[4][4]`.
The `(char *)jnt + 192` angle pointer and the `jnt + 0x30` result in
`Om_make_virtual_matrix_ZYX/XYZ` come from the `_JNT_WK` layout; the local
result buffer is `float m[4]`, not a 64-byte matrix.

`em23_damage_guard` (0x3d3cc0, 100 B) is a `switch` on `em->m739` with cases
0/1/2 dispatching to `em23_damage_guard_normal`, `_slide` and `_invite`; the
compiler orders the case compares 2, 1, 0. `em23_angry_check`
(0x3d46a0, 88 B) walks the list at `0x4e69e8`, compares the data byte at `+2`
with 35, writes `data + 0x9a0` to the `.sdata` global at `0x4b1fe4`
(`--gp 0x4b8a70`), and returns `global[0x24]`. The store-then-reload of the
global is the source's assign-then-read, not a CSE failure.

`em23_move` (0x3d8870, 108 B) is the same global plus a jump table at
`0x4856f0` indexed by `em->m738`, a `weapon_supply_main` call at
`0x567640`, and three `0x08000000` stores through `*(int **)(em + 0xcc)` at
`+0x1804`, `+0x1984`, `+0x1b04`. The global assignment must come **before**
the `em23_think` call in the source; the compiler then moves the store into
the call delay slot. `ctrl02_get_kakashi_break_num` (0x2a4ab0, 80 B) and
`ctrl02_kakashi_break` (0x2a4b00, 104 B) search the list at `0x4e6a10` for
`q[2] == 2`, then use the pointer at `q + 0x3a4`: the getter returns
`ptr[0x5d]`, the setter increments it when `ptr[0x34]` is nonzero and writes
it to `0x4be330`. `Em0f_lever_rel_get` (0x3c7fb0, 104 B) searches
`0x4e69e8`, skips `q[0] & 8`, requires `q[2] == 15`, and compares
**`obj->m18` first**: writing `obj->m18 == q[0x11]` emits retail's
`lbu a1,24(a0)` before the `lbu v1,17(v0)`.

`Dir_get` (0x132190, 84 B) computes `dx = x2 - x1` and `dy = y2 - y1` (that
order), calls the unnamed `atan2` helper at `0x11f840` with `(dx, dy)`, scales
by `651.8986206054688f` (`4096 / 2π`), and returns
`(short)((short)(int)(...) & 0xfff)`. The double `short` cast produces the two
`dsll32`/`dsra32` pairs around the `andi 0xfff`.

`packet_malloc` (0x1e8f00, 72 B) is two words off and is otherwise exact: retail
materialises the `-16` alignment mask before `size + 15`, while every source
shape tried schedules the mask one instruction later. `custom_pad_get`
(0x12d150, 104 B) is sixteen words off on the strength-reduced `idx * 508`
sequence, which retail computes into `v1` via a `v0` shift temporary.
`makeMaps_d` (0x2a1370, 80 B) is six words off with a volatile table pointer;
retail keeps the table offset in `a2` instead of strength-reducing to a moving
base pointer. `Check_Round_Item_Num` (0x201f50, 96 B) differs by about twenty
words because the local compiler simplifies `count > 0` to `blez` while retail
emits `slt at,zero,count` / `beq`.
`Set_onmemory_stream` (0x2f75f0, 72 B) is two words off after inverting the
condition (`if (no >= count) v = 0; else v = table[no];`), which gives retail's
else-block layout; the remaining gap is `sltu at,a2,v1` vs `sltu v1,a2,v1`.
`set_parts_all_vu_type` (0x2217f0, 56 B) drops from ten words to **three** when
the source is built with `-O3 -Cpp_exceptions=off -sdatathreshold=0` and
**without `-opt full`**. The residual difference is the order of the
`i * 384` shift pair and the `lw 0x7c(a0)` base load; every typed-array,
raw-cast, and volatile-base shape tried keeps the load first. This is the first
case where the retail TU appears not to use `-opt full`, so the flag choice is
worth rechecking on nearby strength-reduced loops.

`Salvo_check42` (0x3b4420, 96 B) is two words off: the first call is followed
by one `asm("nop")` and `if (r != 0)`, and every source shape tried lets the
scheduler move the `beq` above that nop. `area036_prog` (0x3ac0b0, 148 B) is
nine words off after the nop-in-guard fix; the remaining gap is the register
allocator choosing `a0` instead of retail's `a1` for `*(int *)0x552548`.
`area03c_prog` (0x40a6d0) and `area03d_prog` (0x40bf60) need the table base
as a symbol plus retail's `sltu`/`xori` boolean loop test around
`get_effect`. The six `ctrl26_combo_*` leaves now hit the right code shape
(including retail's trailing `b` to the epilogue) and differ only in the
`pFw` register (retail keeps the loaded `mpEm` pointer in `t0`, the local
allocator reuses `a0`) and the short-store constant materialisation
(`daddiu v1,zero,4/7` vs `li`).

The four `*_jmp` setters in `c_event.cpp` closed together: `ev_event_jmp`
(0x2a8740, 108 B), `ev_telop_jmp` (0x2a8a20, 120 B), `ev_cpsave_jmp`
(0x2a8810, 120 B) and `ev_story_jmp` (0x2a89a0, 120 B). They share one body:

```cpp
mpProc++;
*(unsigned char*)FIRST = *mpProc++;                       // per-opcode global byte
*(unsigned short*)0x4be2ea = mpProc[0] | (mpProc[1] << 8); // 16-bit global
mpProc += 2;
*(unsigned char*)0x4be2f5 = *mpProc++;
mStatus |= BIT;                                            // per-opcode status bit
return 2;                                                  // ev_event_jmp returns 1
```

The only per-function differences are `FIRST`, `BIT` and the return constant.
All four match on 3.0, 3.0b38 and 2.4 at `-O3`. This is the first family where
the shared-shape approach produced several functions in one pass, and it worked
because the bodies are branch-free and every global address is a signed
`lui`/`addiu` pair (`0x4BE2xx`).

`ev_parts_set` (172 B) was reduced to one-word-off but not closed: the local
builds CSE one `andi` across the `*mpProc` branch that retail emits twice, which
shifts the rest of the function by one instruction.

`classEVENT::ev_mot_set` (`0x2a9cc0`, 204 bytes) is the largest verified function
so far and the third on 3.0b38 `-O3`. It follows the same `mpProc` walk as
`ev_cap_mot_set`, with two differences that mattered: the packed value uses
`mpProc[1] + (mpProc[2] << 8)` (**add**, not `or`; retail emits `addu`), and the
two guarded blocks each need the documented alignment pad. With `|` in place of
`+` the function was one word off.

The `c_event.cpp` translation unit still has 37 unverified functions. The
pointer-walk setters (`ev_light_set`, `ev_status_set`, `ev_parts_set`,
`ev_om_work_set`, ...) are the next cluster; `ev_light_set` is close but its
`classLIGHT::set_active` call needs the exact mangled callee symbol and the
`lui a0`/`addiu` address form, which the local builds produce as `lui v0`/`ori`.

`classEVENT::ev_movie_play` (`0x2a86a0`, 100 bytes) and
`classEVENT::ev_cap_mot_set` (`0x2a9d90`, 164 bytes) broke the large-function
drought, and they also exposed a **sign-extended-`lui` pitfall** in reading the
disassembly. The retail bytes `lui at,0x4c` + `sb v0,-7462(at)` do not address
`0x4C000000 - 7462`; the immediate is signed, so the address is
`0x4BE2DA`. Writing `0x4CE2DA` in the source produced `lui 0x4d` and one wrong
word. Always evaluate `lui` + `addiu` as the signed sum, not as a high half plus
a zero-extended low half. `ev_movie_play` then matches on 3.0, 3.0b38 and 2.4 at
`-O3`.

`ev_cap_mot_set` also needed two documented alignment pads, and matched only
after the array access was written as a **subscript**:
`((classOBJ_MODEL**)((char*)this + 0x2c0))[mCurrent_id]`. The pointer-addition
form compiles to `addu v0,a0,v0`; the subscript form compiles to retail's
`addu v0,v0,a0`. Under 3.0b38 `-O3` it is byte-identical; 3.0-011126 and 2.4
produce a different 164-byte sequence. This is the second function recorded
against 3.0b38.

`classCOCKPIT::init` (`0x20e360`, 132 bytes) is the first larger function taken
under the "larger first" policy, and it is the template for the easiest large
class: straight-line field/global initialisers with no loop transformation.
The retail body is 33 instructions and every one is a store of a constant or of
a loaded field; transcribing the writes in retail order is sufficient. Two
details mattered: `mRno0` is assigned twice (retail really does emit the store
twice), and the fixed-address byte written with `0xff` is a **signed**
`-1` in the source, which is why retail materialises `addiu v1,zero,-1` rather
than `255`. 3.0 and 3.0b38 at `-O3` reproduce it; 2.4 does not.

Larger functions with loop transformations are a different matter.
`make_clut` (`0x2b9470`, 876 bytes) has a fully recovered structure — three
8-way unrolled fills of a 256-entry CLUT with `pObject_id[6]`, `[9]`, `[8]` and
`[0..7]` — but the retail compiler strength-reduces the first loop to a pointer
walk and computes eight separate addresses in the other two, while every local
build does the opposite. `classSALVO_CHECK::init` (`0x3b0e70`, 188 bytes) is the
same story: the field clears match, but retail's loop is bottom-tested with the
increment and bound check scheduled into the body, and neither `for` nor
`do/while` reproduces that shape. Both are documented as loop-shape blockers
rather than source bugs.

A wider push over large functions confirmed the boundary. Every remaining
branchless function of 96 bytes or more is one of two packed GIF-tag builders
(`Make_Bitbltbuf_Tag` 0x1e8650, `set_first_trans` 0x2233e0); both diverge in
constant materialisation (`lui`+`ori` versus `lui`+`addiu`) and in the order of
the shift/or chain. Functions whose size comes from a table fill or a search
loop (`Pl03_init` 0x2aff00, `prev_paper`/`next_paper` 0x3dad60/0x3dae10,
`om40_init` 0x30e600, `frame_create` 0x130060) diverge in register allocation,
delay-slot fill and load-delay padding. Filtering the whole table for functions
whose branch delay slots are all `nop` leaves only five candidates, and those
still differ in the surrounding structure. So the only large class that
reproduces reliably with the local builds is the straight-line field/global
initialiser represented by `classCOCKPIT::init`.

`regist` (`0x23af50`, 52 bytes) closed on the **3.0b38 (2003-03-07)** build at
`-O3`. The source had been correct for a long time; `3.0-011126` and 2.4 both
insert a branch-target `nop` that retail does not have, while 3.0b38 and
3.0.1b119 emit retail's exact `lw`/`beq`/`jr` sequence with no pad. The manifest
now records 3.0b38 for that function. This is the first match that needed a
compiler other than 3.0-011126 or 2.4.

`setup` (`0x23c0f0`, 80 bytes) is the same `latch the pointer in a local` shape
as `stun_ctrl`: the slope work pointer and the two unconditional stores first,
then the guarded block, with the documented `asm("nop")` at the end of the
guarded block for retail's pad. It matches with 3.0, 3.0b38 and 3.0.1b119 at
`-O3`.

`stun_ctrl` (`0x1bb660`, 72 bytes) shows the same principle in the other
direction. The Ghidra draft had folded the point update into a comma expression
inside the guard; the retail sequence falls out of the straightforward shape
instead: latch `mStun_point` in a local, test it against `mStun_point_max` and
`(mCondition2 & 0x4fe) == 0`, then assign and clamp. All four
toolchain/optimisation combinations reproduce it.

Adding a method that the shared header has not declared exposed a latent drift
in `decomp/config/recovered-methods.json` (a missing `que_clear`, a stale
no-argument `parts_disp_auto`), which broke eight previously verified sources
when the header was regenerated. `decomp/tools/reconcile_methods.py` now rebuilds
the declaration set from the `classX::name(args)` definitions in `decomp/src`
and regenerates the header, so the configured prototypes cannot drift from the
sources again.

### Largest-function pilot

A separate pilot targets the ten largest uncovered functions; seven are already
assembly-exact (86,784 bytes). The C focus is the 9,568-byte bzip
`decompress__FP6DState` at 0x2a13c0: the best aligned draft reproduces 2,197 of
2,392 instruction words with the 716-byte prefix and 2,452-byte suffix exact,
40 bytes short. This unit is documented as 3.0-011126, but the refill trial
ELFs were built with 2.4.1.01; a 3.0-011126 rebuild of the same draft is 9,496
bytes with 2,150 raw differing words. The recipe and the missing call addresses
(`retail_random` = 0x126fe8, plus the three bzip helpers) are recorded in
`decomp/build/largest-function-pilot/bzip-addressing-trials/REPRO.md`. No pilot
build is registered; the manifest remains at 1,955.

## Remaining opportunities, measured

Three pools were measured and are not yet exploited; each is bounded.

**Backlog (later): clean-C rewrites of the 113 "C with inline asm"
functions** (14,932 bytes, list in `config/asm-in-c.json`, report via
`python -B tools/asm_check.py --report` into `build/asm_audit.md`). Start with
the 82 nop-only ones (7,636 bytes) once the easy matches run out; each rewrite
moves its bytes from "C with inline asm" into clean C.

0. **Source shape for indexed pointer members (confirmed on decomp.me).** The
   five scheduling partials (`rad_set`, `vertical_size_set`,
   `physics_jnt_disable`, `get_hit_power`, `ctrl26_move_init`) are not a
   compiler problem. Tested on decomp.me with `mwcps2-2.4-001213`, this source

   ```cpp
   form_work* work = &self->mpForm_work[p1];   // index computed first
   if (self->mpForm_work != 0)                  // pointer tested second
       work->rad = p0;
   ```

   reproduces retail's instruction order and register allocation exactly
   (`lw; sll; addu; sll; beqz; addu(delay); swc1`), whereas
   `if (work != 0) work[i].rad = p0;` makes every 3.0.x build hoist the test to
   offset 4. The only remaining difference is the branch-target `nop`, which the
   existing `asm("nop")` pad covers. **Generator change required:** when a store
   base is `member + index` and the guard tests that same pointer member, emit
   the hoisted local and address the body through it. Also broaden the pad
   trigger (currently `words[-4]` must be an integer store) to accept COP1
   stores (`swc1`/`sdc1`), since `rad_set` ends in one.

   Evidence: decomp.me scratch runs with 2.4, 3.0.1b119, 3.0.1b210, 3.0.3-020716
   and 3.0b50 all hoisted the guard with the old source; the new source matches
   at 89.5% with only the pad outstanding. Note that decomp.me's `.comment`
   argument is settled too: the version string comes from MWLD and does not pin
   the compiler, so compiler hunting was the wrong lead.

1. **Fixed-address data access (113 functions, 8 recovered so far).** Ranges the survey rejects only
   because of `lui`, where the formed address is used by a load or store and the
   function returns through `ra`. Example `0x2014e0`: `lui at,0x50; lb
   a0,-1927(at); lui v1,0x50; addiu v1,v1,-1916; ...; lw a0,0(v1); if (a0)
   a0->field = 1;` - a global table indexed by a global byte. These can be
   spelled with literal addresses (`*(TYPE*)0x4FF884`), which compiles to the
   same `lui`/`addiu` pair; the symbol names are unknown but the addresses are
   evidence. Needs a new `lui` + `addiu` address tag in `parse_stores` and a
   literal-address base in the store/load path.
2. **`lui` dispatchers (139 functions).** `lui v0,0x46; addiu
   v0,v0,-28368; sll v1,v1,2; addu v0,v0,v1; lw v0,0(v0); jr v0` - the same
   indirect tail call as the 69 `gp` dispatchers, but through an absolute
   function-pointer table. The table at the decoded address holds code
   addresses and has no bounds check; the shape is therefore blocked on the
   same 2.4-only indirect tail call, not on switch recovery.
3. **Coprocessor-only ranges (12 functions).** Excluded only by a COP operand;
   one is `_CpCB_Null` (`sync`/`ei`, unfixable by rule). FP compare/convert
   support would cover the other eleven at most.

Everything else is exhausted: widening the survey to 128 bytes added 54
candidates and none parsed, and no range is excluded solely by an internal `j`.

The store survey is not a coverage ceiling. The 5,456-entry debug table also
contains small straight-line leaves that the store parser's filters skip.
Scanning it directly for branchless bodies (no `jal`/`j`, at most two branches)
recently yielded `classPRIM_OT::entry` in both overloads, `classSNDDRV::set_se_object`,
`classEVENT::ev_roll_jmp`, `set_scene_fog_wb` and `ctrl06_move_init`. That table,
not the 762-row survey, is the next frontier.

## Re-verifying with another compiler build

### The retail 2.4.1.01 compiler is available

`SLES_529.50`'s `.comment` section says `MW MIPS C Compiler (2.4.1.01)`. The
`decompme/compilers` build `mwcps2-2.4-001213` contains that exact backend
string, and `decomp-kit` installs it. A copy now lives at
`decomp/build/toolchains/2.4-001213/` with the `LMGR326B.dll` from the working
3.0 build; the public tarball's own DLL asks for the `Win32_Plugins_MIPS_PS2`
FLEXlm feature.

`vertical_size_get` rebuilt with 2.4.1.01 is byte-identical, so this is the
right compiler generation. It is not a global switch: only 347 of the then-474
sources still match with it, because the rest were shaped for 3.0. The 12
partials also do not flip at `-O2`, `-O3`, or `-O4`. It is most useful as a
second variant and for distinguishing compiler-version effects from source
shape. `ghidra_pipeline.py` tries both toolchains.

The other two local builds are usable after copying the working
`LMGR326B.dll` beside them. `3.0b38-030307` (2003-03-07) is worth a try for any
pad-sensitive function: `regist` matches there and not on 3.0-011126 or 2.4.
`3.0.1b119` (2004-09-14) schedules differently and has not matched anything new
yet. `ghidra_pipeline.py try` now includes 3.0b38 `-O3`.

### Ghidra-assisted pipeline

`decomp/tools/ghidra_pipeline.py` implements `scan -> decompile -> draft ->
try -> apply`. It mines the full 5,456-entry table, batches candidates through
`BatchDecompile.java`, drafts self-contained C from Ghidra, tries source-shape
variants across both compilers, and only appends byte-identical results when
run with `apply --apply`. It never writes unverified source.

The manifest records the exact compiler in each variant. To try another build:

```powershell
# 1. Point the generator at the new compiler (paths recorded relative to decomp/tools)
python decomp/tools/reset_stores.py
python decomp/tools/derive_stores.py SLES_529.50 decomp/build/next-signatures.json `
    decomp/config/retail-functions.json `
    --compiler <path to mwccps2.exe> `
    --linker <path to mips64r5900el-ps2-elf-ld.bfd.exe>

# 2. Rebuild and compare every candidate
python decomp/tools/run_matches.py decomp/config/retail-functions.json --attempts 3 `
    --seconds 2400 --state decomp/build/retail-functions.results.json `
    --objdump decomp\build\toolchains\ps2dev\ee\bin\mips64r5900el-ps2-elf-objdump.exe

# 3. Verify, then update the README figures
python decomp/tools/metrics.py SLES_529.50 --verify
```

`derive_stores.py` reports `lost_previously_verified` if a changed toolchain
makes a previously verified range underivable, so a regression cannot pass
silently. The 12 partials are the most likely to flip to verified: their sources
are already correct and differ only in scheduling or alignment.

### Call-containing functions

The leaf pipeline deliberately rejects functions with `jal`, which excludes
3,921 of the 4,958 unverified ranges and 94% of the code bytes. The reason was
never the call itself: `decomp/probes/call_relocation.c` shows that a `--defsym`
at the retail address reproduces the `R_MIPS_26` encoding exactly. What was
missing is a declaration for the callee and a prototype the decompiler will
honour.

The new path supplies both:

1. `retail_symbols.py` walks every DWARF subprogram and writes
   `decomp/build/retail-symbols.json` (5,437 linkage names to addresses) and a
   signature TSV (5,432 functions) in Ghidra token form.
2. `decomp/build/ghidra-scripts/ApplySignatures.java` replays the TSV into the
   project. This is the key step: without a prototype Ghidra decompiles
   `heap->free(p)` as `FUN_0012c5c0();` and drops the arguments. With the
   prototype it emits `FUN_0012c5c0(param_1,param_2)`.
3. `call_draft.py` turns a `BatchDecompile` dump into a compilable translation
   unit, declaring each callee with the ABI-correct parameter kinds (pointer,
   float, integer), rewriting the call with matching casts, and writing a
   `.defsyms` sidecar.
4. `match_batch.py --call-drafts` runs the full transform and toolchain search
   over those drafts and applies exact matches.

An unknown callee is declared from the callee's DWARF signature when one
exists and from call arity otherwise; pointer arguments are cast to `void*` and
scalars to `int`, so mismatched Ghidra types cannot block the build while the
ABI stays correct.

The first 34 translated functions produced two exact matches — `pad_data_clear`
(0x12ca10, 96 bytes) and `old_offset_set` (0x157d50, 76 bytes). Scaling the
translate/try pipeline to all 1,083 call-containing functions of at most 256
bytes drafted 813 translation units and matched **50** of them exactly on the
first pass (`--max-subset 1`), adding 3,256 verified bytes. That raised the
corpus from 489 to 539 functions and from 15,988 to 19,244 bytes in a single
batch, with no hand editing. A later pass with the signedness transform added
`init__16classEM_CTRLCODE` (0x231940, 184 bytes): Ghidra had emitted an unsigned
halfword load and retail used the signed one, so `unsigned-to-signed` on the
3.0b38 build was the whole difference.

That pass brought the corpus to 583 verified functions and 22,616 bytes; the
tail-call and dispatcher/thunk work since then has taken it to 868. The same run
left 380 near misses; 40 were re-searched at `--max-subset 2`, and the closest
now differ by a single word - mostly commutative `addu` operand order,
one-instruction register-setup differences, and branch-offset pads.

The FPU exclusion turned out to be too broad. `classify` skipped every function
with floating-point instructions, but 242 unverified ranges of at most 256 bytes
are FPU-only and WCC handles them fine once literals carry the `f` suffix.
Running the pipeline over that band (`--allow-fpu`, 250 candidates, 229 drafts)
produced **9 exact matches**: `offset_set`, `Pl_move_aux_control`, four `Wp??_prog`
entry points, `Wp06_prog`, `set_save_point`, and `area063_prog` (560 bytes).
The same treatment over `fpu+calls` of the same size (105 drafts) produced
none; `plain` leaves of 513-1,024 bytes produced none (closest diff 108).

Extending the pool to 257-512 bytes did not pay off with raw Ghidra drafts: 712
functions decompiled, 626 translated (the signature fallback below lifted the
draft rate from 75% to 88%), and **no** exact matches, with the closest at diff
17. Re-running that pool with `addr-symbols` pinned in every variant changed
nothing, which rules out address materialisation as the blocker there. The
reason is the translator, not the search: bodies above ~250 bytes are dominated
by structure that Ghidra flattens - member access becomes byte offsets, locals
lose their DWARF types, and the register allocator then makes different choices.
The same pass over the *leaf* drafts, extended to 512 bytes, did find
`target_work_check` (0x235100, 120 bytes): Ghidra had folded `uVar1 |= 1` into
`uVar1 = 0x31`, and the `const-or-merge` transform restored the block-local OR
that retail emits as `ori`.

That diagnosis produced the `struct-members` transform, and it works. The
`free` family had been stuck at diff 2 because the compiler folded a constant
object offset into the base register:

```
retail:    daddu s0,a0,zero ; sw zero,28(s0)
candidate: addiu s0,a0,28   ; sw zero,0(s0)
```

Rewriting `*(unsigned int *)(((char*)self + 0x1c))` as a synthesised struct
member (`((__L_self*)self)->m1c`) made the compiler keep the base. Combined with
`addr-symbols` this closed `free__12classADJ_SCR` and, with `pad-then` and
`unsigned-to-signed`, three `emNN_move` entry points and `mess_stream_call`
(0x351060) - five functions, 308 bytes, from one run over the small call pool.
That is the first time function coverage has crossed ten percent.

`emit_types.py --layouts` now also writes the DWARF member offsets as
`decomp/build/class-layouts.json`, so the named-member form is available; the
synthesised struct is used instead because it does not depend on the class being
one of the 74 header roots.

The next lever is a member-aware translator for the medium pool: the synthetic
struct proves the addressing form matters, but medium bodies need member access
*and* correct local types before the allocator agrees. More search breadth is
not the answer.

## Coverage by translation unit

415 of the 504 debug-listed translation units contain at least one verified
function. The densest are the environment-controller, NPC and damage units,
where the recovered shapes cluster:

| Translation unit | Verified | Functions |
| --- | ---: | ---: |
| `emc_env_func.cpp` | 120 | 138 |
| `c_em_controller.cpp` | 53 | 77 |
| `c_emnpc_core.cpp` | 53 | 96 |
| `pl_common.cpp` | 48 | 123 |
| `com_damage.cpp` | 47 | 85 |
| `c_event.cpp` | 41 | 60 |
| `salvo_check_opt.cpp` | 40 | 81 |
| `c_character.cpp` | 38 | 99 |
| `c_em_ctrlcode.cpp` | 37 | 40 |
| `em_human_func.cpp` | 37 | 75 |
| `c_enemy_man.cpp` | 33 | 63 |
| `em01.cpp` | 31 | 57 |
| `em23.cpp` | 31 | 45 |
| `wep_opt.cpp` | 28 | 74 |

`decomp/build/coverage.py` regenerates this from the DWARF inventory and the
results ledger.

## Rules the corpus follows

- No result is claimed without a binary comparison; `metrics.py --verify` exits
  non-zero on any failed rebuild.
- The original executable is never modified.
- No inline assembly outside the `src/include/vu0.h` helpers. 113 functions
  registered before 2026-12-05 break this (82 only with `asm("nop")` filler);
  they are frozen in `config/asm-in-c.json`, counted as "C with inline asm"
  apart from clean C, and the gate (`tools/asm_check.py`) and `finalize.py`
  refuse any new one.
- Shapes that cannot be expressed are reported with a reason rather than guessed
  at (`decomp/build/derive-stores.json`, `decomp/config/toolchain-issues.json`).

## Recovery workbench

`decomp/tools/WORKBENCH.md` documents the six working tools: `scaffold.py`, `mutate.py`, `family_clone.py`, `diffclass.py`, `finalize.py` and `work_queue.py`.  `mutate.py` found the `store-before-call` form for `emf2_normal_stand_up`; `family_clone.py` reproduced `emf6_normal_walk` from `emf2_normal_sit_walk` exactly.  `finalize.py` verifies, installs, registers, gates and syncs the headline coverage in one command.

## Near-miss matching toolkit

`decomp/tools/MATCHING_TOOLKIT.md` documents the loop used by the PS2
matching projects: seed, evidence, compile/judge, then regsearch/permuter for
register and scheduler ties. The new tools are:

- `near_queue.py` ranks unmatched functions by expected bytes per cost instead
  of queue order; the top near rows are the 9,568-byte bzip2 `decompress` at
  3 words and the 256-byte `ev_work_pull_id` at 3 words.
- `unit_queue.py` ranks translation units by near bytes first, then remaining
  bytes; `decompress.cpp` leads, followed by the large `c_screfc.cpp` and
  `pl_common.cpp` units.
- `regsearch.py` compiles byte-neutral source variants (declaration order,
  commutative operands, statement/line swaps, scope blocks, explicit forms and
  beam rounds) with the recorded CodeWarrior build and scores retail words.
  Initial searches bottomed out at 3 words for both near targets after 268 and
  54 compiled forms respectively; the remaining differences are scheduler ties.
- `permute.py` wires the real decomp-permuter through Git Bash and verifies its
  outputs with the retail gate. On `0x2aa590` it moved the 256-byte function
  from 3 words to 2; the remaining epilogue reorder is still open. The 9,568-byte
  bzip2 `decompress` has a faithful 3-word C++ base and a working permuter target
  (score 20), but a 10-minute search did not close it; it stays open as C.
- `attempts.py` records hypotheses per address and warns on repeats.
- `compiler_audit.py` verifies the local 21-build PS2 CodeWarrior matrix against
  the decomp.me archive; all 21 smoke-compile.

The model worker remains a draft generator: it now stops a function after a
duplicate, unchanged, or inline-asm-changing draft instead of spending the
remaining attempts on an identical answer.


