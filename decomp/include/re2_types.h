#ifndef RE2_TYPES_H
#define RE2_TYPES_H

#include "types.h"

/*
 * Canonical shared data structures for Resident Evil 2 (USA, Rev A, N64).
 * Every guest-memory pointer field uses RE2_PTR_CELL / RE2_FPTR_CELL so struct
 * layouts remain byte-identical on both N64 MIPS32 (ILP32) and 64-bit hosts
 * (LP64 / LLP64).
 */

/* Standard PS1/N64 GTE math primitives */
typedef struct Re2SVec {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Re2SVec;

typedef struct Re2Vec {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Re2Vec;

typedef struct Re2Matrix {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} Re2Matrix;

/* Packed 4-byte RE2 actor routine state (routine_0..3) */
typedef union Re2RoutineState {
    u32 word;
    s32 s_word;
    struct {
        u8 routine_0;
        u8 routine_1;
        u8 routine_2;
        u8 routine_3;
    } bytes;
    struct {
        s8 routine_0;
        s8 routine_1;
        s8 routine_2;
        s8 routine_3;
    } sbytes;
    struct {
        u16 hi;
        u16 lo;
    } u16s;
    struct {
        s16 hi;
        s16 lo;
    } s16s;
} Re2RoutineState;

/* 32-bit coordinate/word accessed as both s32/u32 and paired 16-bit halves */
typedef union Re2Split32 {
    s32 w;
    u32 uw;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(u16 hi, u16 lo);
    } u;
} Re2Split32;

/* 16-bit integer accessed as both signed and unsigned (e.g. yaw angle 0..4095) */
typedef union Re2I16 {
    s16 s;
    u16 u;
} Re2I16;

/* 8-bit integer accessed as both signed and unsigned */
typedef union Re2I8 {
    s8 s;
    u8 u;
} Re2I8;

/* 32-bit word accessed as signed, unsigned, or 32-bit guest pointer cell */
typedef union Re2Word32 {
    s32 s;
    u32 u;
    RE2_PTR_CELL(void) p;
} Re2Word32;

/*
 * Angel Studios N64 zlib 1.0.4 ROM-streaming inflation context (0x54 bytes).
 * Embeds the standard 0x38-byte zlib 1.0.4 z_stream header followed by the
 * 7 N64 cartridge/RAM streaming state fields (zero padding bytes).
 */
typedef struct Re2ZlibStream {
    /* Standard zlib 1.0.4 z_stream (0x00..0x37) */
    RE2_PTR_CELL(u8)   next_in;       /* 0x00 */
    u32               avail_in;      /* 0x04 */
    u32               total_in;      /* 0x08 */
    RE2_PTR_CELL(u8)   next_out;      /* 0x0C */
    u32               avail_out;     /* 0x10 */
    u32               total_out;     /* 0x14 */
    RE2_PTR_CELL(char) msg;           /* 0x18 */
    RE2_PTR_CELL(void) state;         /* 0x1C */
    RE2_PTR_CELL(void) zalloc;        /* 0x20 */
    RE2_PTR_CELL(void) zfree;         /* 0x24 */
    RE2_PTR_CELL(void) opaque;        /* 0x28 */
    s32               data_type;     /* 0x2C */
    u32               adler;         /* 0x30 */
    u32               reserved;      /* 0x34 */
    /* N64 ROM-streaming extension (0x38..0x53) */
    s32               eof_flag;      /* 0x38 */
    s32               total_src_len; /* 0x3C */
    u32               z_status;      /* 0x40 */
    u32               src_addr;      /* 0x44 */
    u32               src_rem;       /* 0x48 */
    RE2_PTR_CELL(void) in_buf;        /* 0x4C */
    RE2_PTR_CELL(u8)   out_cursor;    /* 0x50 */
} Re2ZlibStream;

/* === CANONICAL_RE2_STRUCTS_BEGIN === */

/* Canonical RE2 Global Game State (Capcom G_WORK, g_game_state @ 0x800C76B0) */
typedef struct Re2GameState {
    s32 blood_mode_hi; /* 0x0 */
    s32 blood_mode_lo; /* 0x4 */
    u8 pad_8[0x181f8];
    RE2_PTR_CELL(void) gfx_dl_ptr; /* 0x18200 */
    s32 ot_cur; /* 0x18204 */
    RE2_PTR_CELL(void) dl_ovl_b_head; /* 0x18208 */
    s32 pad_cur; /* 0x1820c */
    s8 stick_x; /* 0x18210 */
    s8 stick_y; /* 0x18211 */
    u8 pad_18212[0x1e];
    s32 pad_prev; /* 0x18230 */
    u8 p2_stick_x; /* 0x18234 */
    u8 p2_stick_y; /* 0x18235 */
    u8 pad_18236[0x22];
    u32 pad_held; /* 0x18258 */
    u16 pad_repeat; /* 0x1825c */
    u16 pad_trig; /* 0x1825e */
    u8 pad_18260[0x4];
    s32 key_held; /* 0x18264 */
    u32 pad_trig_18268; /* 0x18268 */
    u8 pad_1826c[0x4];
    s32 gib_timer_flag; /* 0x18270 */
    s32 pl_parts_end; /* 0x18274 */
    s32 pl_skel_end; /* 0x18278 */
    RE2_PTR_CELL(void) rdt_hdr; /* 0x1827c */
    s32 rdt_base; /* 0x18280 */
    s32 morph_pool_ptr; /* 0x18284 */
    RE2_PTR_CELL(void) cur_actor_ptr; /* 0x18288 */
    RE2_PTR_CELL(void) enemy_list_end; /* 0x1828c */
    s32 room_light_ptr; /* 0x18290 */
    RE2_PTR_CELL(void) cur_cut_info; /* 0x18294 */
    RE2_PTR_CELL(void) pl_hit_cb_tbl[17]; /* 0x18298 */
    RE2_PTR_CELL(void) em_pl_crow_cb; /* 0x182dc */
    RE2_PTR_CELL(void) pl_attack_cb; /* 0x182e0 */
    RE2_PTR_CELL(void) boss_hook_cb; /* 0x182e4 */
    RE2_PTR_CELL(void) pl_attack_cb_182e8; /* 0x182e8 */
    u8 pad_182ec[0x10];
    RE2_PTR_CELL(void) pl_grab_cb; /* 0x182fc */
    RE2_PTR_CELL(void) pl_grab_cb_18300; /* 0x18300 */
    RE2_PTR_CELL(void) pl_grab_cb_18304; /* 0x18304 */
    u8 pad_18308[0x4];
    RE2_PTR_CELL(void) player_grab_cb; /* 0x1830c */
    RE2_PTR_CELL(void) grab_cb_normal; /* 0x18310 */
    u8 pad_18314[0x10];
    RE2_PTR_CELL(void) pl_hit_cb; /* 0x18324 */
    u8 pad_18328[0x14];
    RE2_PTR_CELL(void) grab_cb_poison; /* 0x1833c */
    RE2_PTR_CELL(void) player_grab_cb_18340; /* 0x18340 */
    u8 pad_18344[0x54];
    RE2_PTR_CELL(void) em_pl_death_tbl[16]; /* 0x18398 */
    RE2_PTR_CELL(void) rdt_em_ptr; /* 0x183d8 */
    u8 pad_183dc[0x34];
    RE2_PTR_CELL(void) death_cb_normal; /* 0x18410 */
    u8 pad_18414[0x10];
    RE2_PTR_CELL(void) pl_dead_cb; /* 0x18424 */
    u8 pad_18428[0x14];
    RE2_PTR_CELL(void) death_cb_poison; /* 0x1843c */
    u8 pad_18440[0x58];
    s32 sram_slot_flags; /* 0x18498 */
    u8 pad_1849c[0xc];
    RE2_PTR_CELL(void) active_door; /* 0x184a8 */
    u8 pad_184ac[0x4];
    RE2_PTR_CELL(void) aot_ptrs[33]; /* 0x184b0 */
    s32 start_frame; /* 0x18534 */
    u8 frame_toggle; /* 0x18538 */
    u8 sound_mode; /* 0x18539 */
    u8 pad_1853a[0x38];
    u8 room_shadow_flg; /* 0x18572 */
    u8 pad_18573[0x1441];
    s32 sram_status_flags; /* 0x199b4 */
    s32 sca_hit_box; /* 0x199b8 */
    u8 pad_199bc[0x7c];
    s32 model_compact_mask; /* 0x19a38 */
    s32 sys_flags; /* 0x19a3c */
    u8 char_slot_flags; /* 0x19a40 */
    u8 mirror_axis; /* 0x19a41 */
    s16 mirror_plane_coord; /* 0x19a42 */
    u16 mirror_max; /* 0x19a44 */
    u16 mirror_min; /* 0x19a46 */
    u8 pad_19a48[0x2];
    u8 scenario_idx; /* 0x19a4a */
    u8 demo_idx; /* 0x19a4b */
    s32 hit_pos_x; /* 0x19a4c */
    s32 hit_pos_y; /* 0x19a50 */
    s32 hit_pos_z; /* 0x19a54 */
    u8 pad_19a58[0x4];
    s32 status_flg; /* 0x19a5c */
    s32 scenario_flags; /* 0x19a60 */
    s32 frame_trig_0; /* 0x19a64 */
    s32 frame_trig_1; /* 0x19a68 */
    s32 frame_trig_2; /* 0x19a6c */
    s32 frame_trig_3; /* 0x19a70 */
    u8 bg_slide_idx; /* 0x19a74 */
    s8 bg_slide_dirty; /* 0x19a75 */
    u8 enemy_count; /* 0x19a76 */
    u16 ivy_global_flg; /* 0x19a78 */
    u16 hud_flg; /* 0x19a7a */
    u8 pad_19a7c[0x4];
    s32 pl_be_flag; /* 0x19a80 */
    s8 pl_routine_0; /* 0x19a84 */
    u8 pl_r_no_1; /* 0x19a85 */
    s8 player_routine_2; /* 0x19a86 */
    s8 player_routine_3; /* 0x19a87 */
    u8 player_char_id; /* 0x19a88 */
    u8 pad_19a89[0x5];
    u16 pl_em_id; /* 0x19a8e */
    u8 pad_19a90[0x18];
    Re2Split32 player_pos_x; /* 0x19aa8 */
    Re2Split32 player_pos_y; /* 0x19aac */
    Re2Split32 player_pos_z; /* 0x19ab0 */
    s16 pl_prev_x; /* 0x19ab4 */
    s16 pl_prev_y; /* 0x19ab6 */
    s16 pl_prev_z; /* 0x19ab8 */
    u8 pad_19aba[0x2c];
    u16 pl_rot_y; /* 0x19ae6 */
    u8 pad_19ae8[0xcc];
    s16 player_height_ofs; /* 0x19bb4 */
    u16 player_radius; /* 0x19bb6 */
    u8 pad_19bb8[0x6a];
    u8 player_floor_idx; /* 0x19c22 */
    u8 pad_19c23[0x5];
    s16 pl_poison_cnt; /* 0x19c28 */
    u16 player_weapon_id; /* 0x19c2a */
    u8 pad_19c2c[0x8];
    s16 pl_col_x; /* 0x19c34 */
    s16 pl_col_z; /* 0x19c36 */
    u8 pad_19c38[0x28];
    s16 player_vel_x; /* 0x19c60 */
    s16 player_vel_y; /* 0x19c62 */
    s16 player_vel_z; /* 0x19c64 */
    u8 pad_19c66[0x2];
    s8 player_anim_id; /* 0x19c68 */
    s8 player_anim_frame; /* 0x19c69 */
    s8 player_anim_blend; /* 0x19c6a */
    u8 pad_19c6b[0x5];
    u16 player_aim_flg; /* 0x19c70 */
    s16 pl_hp; /* 0x19c72 */
    s16 pl_hp_prev; /* 0x19c74 */
    s16 player_timer; /* 0x19c76 */
    u8 pad_19c78[0x6];
    u16 pl_hp_max; /* 0x19c7e */
    u16 player_anim_a; /* 0x19c80 */
    u8 pad_19c82[0x2];
    u16 player_anim_b; /* 0x19c84 */
    u8 player_bite_escaped; /* 0x19c86 */
    u8 pad_19c87[0x1d];
    s32 player_grapple_anim_a; /* 0x19ca4 */
    s32 player_grapple_anim_b; /* 0x19ca8 */
    RE2_PTR_CELL(void) evt_anim_tbl; /* 0x19cac */
    RE2_PTR_CELL(void) evt_anim_data; /* 0x19cb0 */
    RE2_PTR_CELL(void) player_parts; /* 0x19cb4 */
    u8 pad_gap[24]; /* 0x19cb8 */
    RE2_PTR_CELL(void) grabber_work; /* 0x19cd0 */
    u8 pad_19cd4[0x8];
    u8 pl_ik_flg; /* 0x19cdc */
    u8 player_los_part_idx; /* 0x19cdd */
    s16 player_ground_y; /* 0x19cde */
    u8 pad_19ce0[0xf];
    u8 player_invuln_flg; /* 0x19cef */
    u8 pad_19cf0[0x10];
    s32 door_lock_block; /* 0x19d00 */
    u8 pad_19d04[0x30];
    u16 poison_flg; /* 0x19d34 */
    s8 player_poison_tick; /* 0x19d36 */
    RE2_PTR_CELL(void) target_actor_ptrs[2]; /* 0x19d38 */
    RE2_PTR_CELL(void) boss_actor; /* 0x19d40 */
    RE2_PTR_CELL(void) tentacle_0; /* 0x19d44 */
    RE2_PTR_CELL(void) tentacle_1; /* 0x19d48 */
    RE2_PTR_CELL(void) tentacle_2; /* 0x19d4c */
    RE2_PTR_CELL(void) tentacle_3; /* 0x19d50 */
    u8 pad_19d54[0x12c];
    RE2_PTR_CELL(void) npc_handler_ptrs[28]; /* 0x19e80 */
    u8 pad_19ef0[0x50];
    RE2_PTR_CELL(void) tbl1[96]; /* 0x19f40 */
    RE2_PTR_CELL(void) tbl2[96]; /* 0x1a0c0 */
    s16 ovl_slot0_id; /* 0x1a240 */
    u8 pad_1a242[0x2];
    s16 ovl_slot1_id; /* 0x1a244 */
    u8 pad_1a246[0x36a];
    s32 cut_trigger_flag; /* 0x1a5b0 */
    u8 pad_1a5b4[0x2c];
    s32 chase_trigger_flag; /* 0x1a5e0 */
    u8 pad_1a5e4[0x6964];
    RE2_PTR_CELL(void) omodel_end; /* 0x20f48 */
    u8 pad_20f4c[0x8];
    u8 aot_count; /* 0x20f54 */
    u8 pickup_item_id; /* 0x20f55 */
    u8 pad_20f56[0x2];
    u8 pc_active_flag; /* 0x20f58 */
    u8 pc_sub_state; /* 0x20f59 */
    s8 pc_input_mode; /* 0x20f5a */
    u8 border_anim_dir; /* 0x20f5b */
    u8 pad_20f5c[0x3];
    u8 itembox_omodel_idx; /* 0x20f5f */
    u8 pad_20f60[0xd];
    s8 door_task_state; /* 0x20f6d */
    u8 sub_task_step; /* 0x20f6e */
    u8 enemy_se_idx; /* 0x20f6f */
    u8 pad_20f70[0x300];
    s16 bg_scroll_y; /* 0x21270 */
    RE2_PTR_CELL(void) aot_sub_task; /* 0x21274 */
    RE2_PTR_CELL(void) sub_task_fn; /* 0x21278 */
    u8 pad_2127c[0x204];
    s32 accum_frames; /* 0x21480 */
    u8 pad_21484[0x4];
    u8 max_inv_slots; /* 0x21488 */
    u8 save_stereo_mode; /* 0x21489 */
    u8 save_player_id; /* 0x2148a */
    u8 stage_id; /* 0x2148b */
    u8 save_se_vol; /* 0x2148c */
    u8 save_bgm_vol; /* 0x2148d */
    u8 control_mode; /* 0x2148e */
    u8 save_equip_weapon_id; /* 0x2148f */
    u16 save_equip_item_id; /* 0x21490 */
    s32 save_status_flags; /* 0x21494 */
    u8 save_inv_cursor; /* 0x21498 */
    u8 save_inv_mode; /* 0x21499 */
    u16 save_player_hp; /* 0x2149a */
    u16 kill_count; /* 0x2149c */
    u8 pad_2149e[0x2];
    u16 save_count; /* 0x214a0 */
    u16 save_pos_x; /* 0x214a2 */
    u16 save_pos_y; /* 0x214a4 */
    u16 save_pos_z; /* 0x214a6 */
    s32 ctrl_flg; /* 0x214a8 */
    u16 arr[142]; /* 0x214ac */
    s16 aot_trig_0; /* 0x215c8 */
    s16 aot_trig_1; /* 0x215ca */
    s16 aot_trig_2; /* 0x215cc */
    s16 aot_trig_3; /* 0x215ce */
    u8 pad_215d0[0x10];
    s16 door_flags; /* 0x215e0 */
    s16 door_state_val; /* 0x215e2 */
    s16 door_reverse_flag; /* 0x215e4 */
    s16 door_id; /* 0x215e6 */
    u8 pad_215e8[0x10];
    s16 stage_no; /* 0x215f8 */
    s16 room_no; /* 0x215fa */
    s16 cam_id; /* 0x215fc */
    s16 prev_room_cut; /* 0x215fe */
    s16 prev_cut; /* 0x21600 */
    s16 scd_prng_val; /* 0x21602 */
    u8 pad_21604[0x4];
    s16 cur_pl_id; /* 0x21608 */
    s16 scd_var_a; /* 0x2160a */
    s16 scd_var_b; /* 0x2160c */
    u8 pad_2160e[0x42];
    s32 scd_room_flags; /* 0x21650 */
    s32 frame_trig_flags; /* 0x21654 */
    u8 pad_21658[0x1b8];
    u32 door_unlock_flags; /* 0x21810 */
    u8 pad_21814[0x10];
    u8 bonus_slot_item; /* 0x21824 */
    u8 bonus_slot_qty; /* 0x21825 */
    u8 bonus_slot_size; /* 0x21826 */
    u8 pad_21827[0x19];
    u8 special_item_id; /* 0x21840 */
    u8 pad_21841[0x103];
    u8 file_log[24]; /* 0x21944 */
    u16 save_rot_y; /* 0x2195c */
    u8 pad_2195e[0x1];
    u8 partner_poison_flg; /* 0x2195f */
    u16 extra_flags; /* 0x21960 */
    u8 opt_flags; /* 0x21962 */
    u8 ex_file_nibbles[8]; /* 0x21963 */
    u8 ex_file_count; /* 0x2196b */
} Re2GameState;

/* Canonical RE2 Global Game State High Window (g_game_state_hi @ 0x800DF6B0, +0x18000) */
typedef struct Re2GameStateHi {
    u8 pad_0[0x200];
    RE2_PTR_CELL(void) gdl; /* 0x200 */
    s32 ot_cur; /* 0x204 */
    s32 dl_cursor; /* 0x208 */
    u8 pad_20c[0x4c];
    u32 pad_held; /* 0x258 */
    u16 pad_trigger; /* 0x25c */
    u16 pad_repeat; /* 0x25e */
    u8 pad_260[0x8];
    u32 pad_trg; /* 0x268 */
    u8 pad_26c[0x24];
    RE2_PTR_CELL(void) cur_cam_quad; /* 0x290 */
    u8 pad_294[0x2a4];
    u8 buf_idx; /* 0x538 */
    u8 stereo_mode; /* 0x539 */
    u8 pad_53a[0x1502];
    u32 sys_flags; /* 0x1a3c */
    u8 term_mode; /* 0x1a40 */
    u8 pad_1a41[0x1b];
    s32 event_flags; /* 0x1a5c */
    u8 pad_1a60[0x28];
    u8 player_char_id; /* 0x1a88 */
    u8 pad_1a89[0x1f];
    s32 pl_pos_x; /* 0x1aa8 */
    u8 pad_1aac[0x4];
    s32 pl_pos_z; /* 0x1ab0 */
    u8 pad_1ab4[0x288];
    RE2_PTR_CELL(s32) partner_actor; /* 0x1d3c */
} Re2GameStateHi;

/* Canonical RE2 Global Game State Save Window (g_game_state_save_hi @ 0x800E76B0, +0x20000) */
typedef struct Re2GameStateSaveHi {
    u8 pad_0[0xf48];
    RE2_PTR_CELL(void) omodel_tail; /* 0xf48 */
    u8 pad_f4c[0x53c];
    u8 max_inv_slots; /* 0x1488 */
    u8 pad_1489[0x15d];
    s16 door_id; /* 0x15e6 */
    u8 pad_15e8[0x258];
    u8 special_item_id; /* 0x1840 */
    u8 pad_1841[0x121];
    u8 detach_fx_flg; /* 0x1962 */
} Re2GameStateSaveHi;

/* Canonical RE2 Unified Entity / Actor (Capcom EM_WORK / PL_WORK) */
typedef struct Re2Actor {
    s32 be_flg; /* 0x0 */
    Re2RoutineState routine; /* 0x4 */
    u8 id; /* 0x8 */
    u8 type; /* 0x9 */
    s8 obj_no; /* 0xa */
    s8 sce_no; /* 0xb */
    u8 attribute; /* 0xc */
    u8 last_hit_actor; /* 0xd */
    u16 move_flags; /* 0xe */
    u8 world_mtx[4]; /* 0x10 */
    u8 root_mtx[20]; /* 0x14 */
    Re2Split32 pos_x; /* 0x28 */
    Re2Split32 pos_y; /* 0x2c */
    Re2Split32 pos_z; /* 0x30 */
    s16 prev_pos_x; /* 0x34 */
    s16 spawn_y; /* 0x36 */
    s16 cdir_x; /* 0x38 */
    s16 cdir_y; /* 0x3a */
    s16 cdir_z; /* 0x3c */
    s16 prev_col_z; /* 0x3e */
    u8 pad_40[0x8];
    s32 vtx_buf_addr; /* 0x48 */
    RE2_PTR_CELL(void) mesh_hdr; /* 0x4c */
    u8 pad_50[0x14];
    s16 rot_x; /* 0x64 */
    Re2I16 rot_y; /* 0x66 */
    s16 rot_z; /* 0x68 */
    u16 rot_pad; /* 0x6a */
    u8 pad_6c[0x4];
    s32 surface_mtx; /* 0x70 */
    u8 pad_74[0x4];
    u8 actor_work_buf; /* 0x78 */
    u8 pad_79[0x4b];
    RE2_PTR_CELL(void) part_hdr; /* 0xc4 */
    RE2_PTR_CELL(void) model; /* 0xc8 */
    u8 pad_cc[0x44];
    u8 part_idx; /* 0x110 */
    u8 pad_111[0xf];
    s32 col_x; /* 0x120 */
    s32 col_y; /* 0x124 */
    s32 col_z; /* 0x128 */
    u16 col_half_x; /* 0x12c */
    u16 col_half_z; /* 0x12e */
    s16 col_z_or_rot_x; /* 0x130 */
    s16 col_w_or_rot_y; /* 0x132 */
    s16 col_y_min; /* 0x134 */
    u16 col_size_x; /* 0x136 */
    s16 col_ofs_x; /* 0x138 */
    s16 col_y_max; /* 0x13a */
    s16 ox; /* 0x13c */
    s16 col_ofs_z; /* 0x13e */
    u8 pad_140[0xc];
    s16 hit_cyl_x; /* 0x14c */
    s16 hit_cyl_y; /* 0x14e */
    s16 hit_cyl_z; /* 0x150 */
    s16 hit_cyl_r; /* 0x152 */
    s16 hit_cyl_h; /* 0x154 */
    s16 hit_cyl_p0; /* 0x156 */
    s16 hit_cyl_p1; /* 0x158 */
    s16 hit_cyl_p2; /* 0x15a */
    u8 pad_15c[0x44];
    u8 tex_page_base; /* 0x1a0 */
    u8 clut_base; /* 0x1a1 */
    u8 floor_no; /* 0x1a2 */
    u8 part_count; /* 0x1a3 */
    s32 anim_chunk_ptr; /* 0x1a4 */
    s16 water_y; /* 0x1a8 */
    u16 status_flags; /* 0x1aa */
    u32 move_flags_1ac; /* 0x1ac */
    RE2_PTR_CELL(void) avoid_rect; /* 0x1b0 */
    s16 prev_x; /* 0x1b4 */
    s16 prev_z; /* 0x1b6 */
    u8 pad_1b8[0x20];
    s16 local_rot_x; /* 0x1d8 */
    s16 local_rot_y; /* 0x1da */
    s16 local_rot_z; /* 0x1dc */
    s16 local_rot_pad; /* 0x1de */
    s16 vel_x; /* 0x1e0 */
    s16 vel_y; /* 0x1e2 */
    s16 spd_z; /* 0x1e4 */
    s16 vel_pad; /* 0x1e6 */
    Re2RoutineState anim_state; /* 0x1e8 */
    u8 los_timer; /* 0x1ec */
    s8 anim_slot; /* 0x1ed */
    s8 anim_aux_b; /* 0x1ee */
    s8 anim_aux_c; /* 0x1ef */
    u16 target_dist; /* 0x1f0 */
    s16 hp; /* 0x1f2 */
    s16 timer; /* 0x1f4 */
    s16 turn_step; /* 0x1f6 */
    s16 probe_x; /* 0x1f8 */
    u8 pad_1fa[0x2];
    s16 probe_z; /* 0x1fc */
    s16 max_hp; /* 0x1fe */
    u16 grapple_ofs_x; /* 0x200 */
    u16 grapple_ofs_y; /* 0x202 */
    u16 grapple_ofs_z; /* 0x204 */
    s8 swing_mode; /* 0x206 */
    s8 swing_hit_flg; /* 0x207 */
    RE2_PTR_CELL(void) shadow_slot; /* 0x208 */
    s16 neck_x; /* 0x20c */
    s16 neck_y; /* 0x20e */
    s16 neck_z; /* 0x210 */
    RE2_PTR_CELL(void) keyframe_flg_ptr; /* 0x214 */
    s32 anim_delta_ptr; /* 0x218 */
    s32 anim_tbl; /* 0x21c */
    s32 anim_data; /* 0x220 */
    s32 sec_anim_tbl; /* 0x224 */
    s32 sec_anim_data; /* 0x228 */
    s32 extra_anim_hdr; /* 0x22c */
    s32 extra_anim_bank; /* 0x230 */
    RE2_PTR_CELL(void) parts; /* 0x234 */
    u8 pad_238[0x8];
    RE2_PTR_CELL(void) skin_buf_ptr; /* 0x240 */
    u8 pad_244[0xc];
    RE2_PTR_CELL(void) target_actor; /* 0x250 */
    RE2_PTR_CELL(void) hit_col_ptr; /* 0x254 */
    RE2_PTR_CELL(void) morph_data; /* 0x258 */
    u8 ik_flg; /* 0x25c */
    u8 head_part_idx; /* 0x25d */
    s16 ground_y; /* 0x25e */
    s16 aim_yaw_lo; /* 0x260 */
    s16 aim_yaw_hi; /* 0x262 */
    s16 init_param_a; /* 0x264 */
    u8 pad_266[0x1];
    u8 done_flag_bit; /* 0x267 */
    u16 ctrl_flg; /* 0x268 */
    u8 defeated_bit_idx; /* 0x26a */
    u8 tex_variant_cfg; /* 0x26b */
    s16 init_param_c; /* 0x26c */
    u8 hit_zone; /* 0x26e */
    u8 invuln_timer; /* 0x26f */
    s16 path_flags; /* 0x270 */
    s16 move_spd_y; /* 0x272 */
    s16 follow_x; /* 0x274 */
    s16 follow_z; /* 0x276 */
    u8 pad_278[0x2];
    s16 anim_mask_flg; /* 0x27a */
    u8 pad_27c[0x4];
    RE2_PTR_CELL(void) standing_omodel; /* 0x280 */
    s32 active_flg; /* 0x284 */
    u8 atk_seq_timer; /* 0x288 */
    u8 atk_seq_idx; /* 0x289 */
    s16 ai_dist_val; /* 0x28a */
    u32 dist_to_player; /* 0x28c */
    u32 partner_dist_flags; /* 0x290 */
    s16 partner_yaw; /* 0x294 */
    s32 saved_state; /* 0x298 */
    u8 pad_29c[0x4];
    RE2_PTR_CELL(void) pre_render_cb; /* 0x2a0 */
    RE2_PTR_CELL(void) morph_cb; /* 0x2a4 */
    u8 pad_2a8[0x8];
    u16 climb_yaw; /* 0x2b0 */
    u8 pad_2b2[0x2];
    u8 target_partner; /* 0x2b4 */
    u8 action_timer; /* 0x2b5 */
    u16 ai_flags; /* 0x2b6 */
    u16 ai_flags_2b8; /* 0x2b8 */
    u16 tactic_state; /* 0x2ba */
    s16 evade_angle; /* 0x2bc */
    u8 spider_ai_state; /* 0x2be */
    u8 ai_sub_id; /* 0x2bf */
    s16 combat_timer; /* 0x2c0 */
    u16 blood_fx_timer; /* 0x2c2 */
    u8 jaw_state; /* 0x2c4 */
    u8 jaw_substate; /* 0x2c5 */
    u8 shoot_cooldown; /* 0x2c6 */
    u8 charge_cooldown; /* 0x2c7 */
    u16 licker_flags; /* 0x2c8 */
    s8 jaw_repeat_cnt; /* 0x2ca */
    u8 last_weapon_id; /* 0x2cb */
    u8 hit_weapon_id; /* 0x2cc */
    u8 fx_step; /* 0x2cd */
    s8 posture_mode; /* 0x2ce */
    u8 shotgun_blood_timer; /* 0x2cf */
    u8 jaw_bone_a; /* 0x2d0 */
    u8 jaw_bone_b; /* 0x2d1 */
    u8 prowl_timer; /* 0x2d2 */
    u8 wall_edge_flg; /* 0x2d3 */
    u16 jump_timer; /* 0x2d4 */
    u8 jump_stage; /* 0x2d6 */
    u8 leap_target_idx; /* 0x2d7 */
    u8 roar_cooldown; /* 0x2d8 */
    u8 knockback_flag; /* 0x2d9 */
    u8 chase_cooldown; /* 0x2da */
    u8 sfx_cooldown; /* 0x2db */
    u8 tongue_step; /* 0x2dc */
    s16 anchor_dy; /* 0x2de */
    s16 anchor_dz; /* 0x2e0 */
} Re2Actor;

/* Canonical RE2 Model Limb / Part (Capcom PARTS_WORK, stride 0x178) */
typedef struct Re2PartsWork {
    u32 flags; /* 0x0 */
    u32 render_flags; /* 0x4 */
    u8 local_mtx[20]; /* 0x8 */
    s32 local_tx; /* 0x1c */
    s32 local_ty; /* 0x20 */
    s32 local_tz; /* 0x24 */
    s16 scatter_yaw; /* 0x28 */
    s16 scatter_pitch; /* 0x2a */
    s16 scatter_vel_y; /* 0x2c */
    s16 scatter_vel_z; /* 0x2e */
    u16 rot_y; /* 0x30 */
    s16 scatter_roll; /* 0x32 */
    u8 pad_34[0x4];
    u8 world_mtx[20]; /* 0x38 */
    Re2Split32 world_x; /* 0x4c */
    Re2Split32 world_y; /* 0x50 */
    Re2Split32 world_z; /* 0x54 */
    s16 rot_x; /* 0x58 */
    s16 rot_y_5a; /* 0x5a */
    s16 rot_z; /* 0x5c */
    s32 tint_color; /* 0x60 */
    RE2_PTR_CELL(void) parent_mtx; /* 0x64 */
    u8 pad_68[0x40];
    s32 tex_param_0; /* 0xa8 */
    s32 tex_param_1; /* 0xac */
    s32 tex_param_2; /* 0xb0 */
    s32 tex_param_3; /* 0xb4 */
    u32 mesh_vtx_b; /* 0xb8 */
    u32 mesh_prim_a; /* 0xbc */
    u32 mesh_prim_b; /* 0xc0 */
    u16 clut_x; /* 0xc4 */
    u16 clut_y; /* 0xc6 */
    s32 vtx_ptr; /* 0xc8 */
    s32 prim_ptr; /* 0xcc */
    u8 pad_d0[0x41];
    s8 detach_timer; /* 0x111 */
    s8 organ_dir; /* 0x112 */
    u8 pad_113[0x9];
    s16 organ_weight; /* 0x11c */
    s16 detach_state; /* 0x11e */
    RE2_PTR_CELL(void) morph_weights; /* 0x120 */
    s16 scale_x; /* 0x124 */
    s16 scale_y; /* 0x126 */
    s16 scale_z; /* 0x128 */
    RE2_PTR_CELL(void) parent_part; /* 0x12c */
    s16 col_ofs_x; /* 0x130 */
    s16 vel_y; /* 0x132 */
    s16 cur_rot_z; /* 0x134 */
    s16 ang_vel_x; /* 0x136 */
    s16 ik_limit_c; /* 0x138 */
    s16 ik_limit_d; /* 0x13a */
    s16 gravity_y; /* 0x13c */
    u8 pad_tail[0x3a];
} Re2PartsWork;

/* Canonical RE2 Inventory / Status Screen State (g_stat_work @ 0x8012BF98) */
typedef struct Re2StatusWork {
    u8 mode; /* 0x0 */
    u8 routine_1; /* 0x1 */
    u8 routine_2; /* 0x2 */
    u8 step; /* 0x3 */
    u8 routine_4; /* 0x4 */
    u8 anim_timer; /* 0x5 */
    u8 routine_6; /* 0x6 */
    u8 routine_7; /* 0x7 */
    u8 equip_slot_idx; /* 0x8 */
    u8 equip_reserved; /* 0x9 */
    u8 equip_item_id; /* 0xa */
    u8 prev_equip_item; /* 0xb */
    u8 cursor_slot; /* 0xc */
    u8 combine_slot; /* 0xd */
    u8 cursor_mode; /* 0xe */
    u8 submenu_idx; /* 0xf */
    u8 screen_mode; /* 0x10 */
    s8 file_row; /* 0x11 */
    s8 file_col; /* 0x12 */
    u8 file_page; /* 0x13 */
    u8 pad_14[0x2];
    u8 can_close; /* 0x16 */
    u8 stack_slot_idx; /* 0x17 */
    u8 pad_18[0x1];
    u8 pickup_is_file; /* 0x19 */
    u8 area_idx; /* 0x1a */
    u8 icon_reload_req; /* 0x1b */
    s8 combine_src_dx; /* 0x1c */
    s8 combine_src_dy; /* 0x1d */
    s8 pulse_val; /* 0x1e */
    s8 pulse_dir; /* 0x1f */
    s8 combine_dst_dx; /* 0x20 */
    s8 combine_dst_dy; /* 0x21 */
    s8 pulse_val_22; /* 0x22 */
    s8 pulse_dir_23; /* 0x23 */
    u8 box_scroll_top; /* 0x24 */
    s8 box_scroll_y; /* 0x25 */
    u8 result_qty; /* 0x26 */
    u8 result_size; /* 0x27 */
    u8 blink_val; /* 0x28 */
    u8 blink_dir; /* 0x29 */
    s8 blink_val_2a; /* 0x2a */
    s8 blink_dir_2b; /* 0x2b */
    s16 cursor_timer; /* 0x2c */
    u16 open_angle; /* 0x2e */
    u16 carousel_angle; /* 0x30 */
    s16 carousel_ang_vel; /* 0x32 */
    s16 grid_x; /* 0x34 */
    s16 grid_y; /* 0x36 */
    s16 msg_box_x; /* 0x38 */
    u16 panel_b_y; /* 0x3a */
    u16 panel_a_x; /* 0x3c */
    s16 y0; /* 0x3e */
    u16 frame_w; /* 0x40 */
    u16 anim_timer_b; /* 0x42 */
    s16 topbar_x; /* 0x44 */
    u16 panel_b_x; /* 0x46 */
    s16 submenu_x; /* 0x48 */
    s16 submenu_y; /* 0x4a */
    s16 preview_x; /* 0x4c */
    s16 preview_y; /* 0x4e */
    s16 panel_x; /* 0x50 */
    s16 panel_y; /* 0x52 */
    u16 pl_marker_x; /* 0x54 */
    u16 pl_marker_y; /* 0x56 */
    s16 scroll_x; /* 0x58 */
    s16 scroll_y; /* 0x5a */
    s16 page_x; /* 0x5c */
    u16 page_y; /* 0x5e */
    s16 ecg_phase; /* 0x60 */
    s8 heal_fx_type; /* 0x62 */
    u8 ecg_scan_done; /* 0x63 */
    s16 ecg_scan_x; /* 0x64 */
    s16 ecg_scan_y; /* 0x66 */
} Re2StatusWork;

/* Canonical RE2 Script VM Thread (Capcom SCD_WORK) */
typedef struct Re2ScdThread {
    s8 flags; /* 0x0 */
    s8 active; /* 0x1 */
    s8 gosub_depth; /* 0x2 */
    s8 thread_id; /* 0x3 */
    u8 if_sp[4]; /* 0x4 */
    s8 loop_sp[4]; /* 0x8 */
    u8 saved_if_sp[16]; /* 0xc */
    RE2_PTR_CELL(u8) pc; /* 0x1c */
    s32 loop_start[16]; /* 0x20 */
    s32 loop_end[16]; /* 0x60 */
    u16 loop_cnt[16]; /* 0xa0 */
    u8 if_stack[128]; /* 0xc0 */
    RE2_PTR_CELL(void) if_sp_ptr; /* 0x140 */
    s32 ret_pc[4]; /* 0x144 */
    RE2_PTR_CELL(void) target_actor; /* 0x154 */
    u16 spd_x; /* 0x158 */
    u16 spd_y; /* 0x15a */
    u16 spd_z; /* 0x15c */
    u16 rot_spd_x; /* 0x15e */
    u16 rot_spd_y; /* 0x160 */
    u16 rot_spd_z; /* 0x162 */
    u16 acc_x; /* 0x164 */
    u16 acc_y; /* 0x166 */
    u16 acc_z; /* 0x168 */
    u16 rot_acc_x; /* 0x16a */
    u16 rot_acc_y; /* 0x16c */
    u16 rot_acc_z; /* 0x16e */
} Re2ScdThread;

/* Canonical RE2 Script VM Global State (g_scd_vm_work @ 0x80113AD0) */
typedef struct Re2ScdVmWork {
    u8 flags; /* 0x0 */
    s8 active; /* 0x1 */
    s8 gosub_depth; /* 0x2 */
    s8 thread_id; /* 0x3 */
    s8 if_sp; /* 0x4 */
    u8 pad_5[0x3];
    s8 loop_sp; /* 0x8 */
    u8 pad_9[0xe80];
    u8 door_thread_active; /* 0xe89 */
    u8 pad_e8a[0x5ce];
    u32 prng_state; /* 0x1458 */
    s32 script_base_ptr; /* 0x145c */
    RE2_PTR_CELL(void) last_em_actor; /* 0x1460 */
    s8 sub_mode; /* 0x1464 */
    u8 pad_1465[0x1];
    u8 last_em_id; /* 0x1466 */
    u8 last_model_flags; /* 0x1467 */
    u8 last_motion_grp; /* 0x1468 */
    u8 pad_1469[0x3];
    u8 em_se_bank_a; /* 0x146c */
    u8 em_se_bank_b; /* 0x146d */
    u8 saved_se_vol; /* 0x146e */
} Re2ScdVmWork;

/* Canonical RE2 Effect Sprite Instance (Capcom ESP_WORK) */
typedef struct Re2EspWork {
    s8 cmd_id; /* 0x0 */
    u8 cmd_id_1; /* 0x1 */
    u8 sub_cmd_hit; /* 0x2 */
    u8 sub_cmd_miss; /* 0x3 */
    u16 scale_x; /* 0x4 */
    u16 scale_y; /* 0x6 */
    s8 acc_x; /* 0x8 */
    s8 acc_y; /* 0x9 */
    s8 acc_z; /* 0xa */
    u8 life_cnt; /* 0xb */
    s16 vel_x; /* 0xc */
    s16 vel_y; /* 0xe */
    s16 vel_z; /* 0x10 */
    u16 phase_step; /* 0x12 */
    s32 floor_y; /* 0x14 */
    u16 be_flg; /* 0x18 */
    u8 parent_idx; /* 0x1a */
    s8 sub_phase; /* 0x1b */
    u8 bank_id; /* 0x1c */
    u8 owner_id; /* 0x1d */
    u8 sub_id_flags; /* 0x1e */
    u8 script_idx; /* 0x1f */
    u8 frame_wait; /* 0x20 */
    u8 anim_frame; /* 0x21 */
    s16 dir_y; /* 0x22 */
    s16 ofs_x; /* 0x24 */
    s16 ofs_y; /* 0x26 */
    s16 ofs_z; /* 0x28 */
    u16 attr_flags; /* 0x2a */
    s16 local_x; /* 0x2c */
    u16 rel_y; /* 0x2e */
    u16 rel_z; /* 0x30 */
    u16 blend_mode; /* 0x32 */
    s16 pos_x; /* 0x34 */
    s16 pos_y; /* 0x36 */
    s16 pos_z; /* 0x38 */
    u16 base_scale; /* 0x3a */
    s16 hit_x; /* 0x3c */
    s16 hit_y; /* 0x3e */
    s16 hit_z; /* 0x40 */
    s16 phase_timer; /* 0x42 */
    s16 rot_x; /* 0x44 */
    s16 rot_y; /* 0x46 */
    s16 rot_z; /* 0x48 */
    s16 damage_enable; /* 0x4a */
    s32 world_mtx_origin; /* 0x4c */
    u8 pad_50[0x1c];
    s32 parent_mtx; /* 0x6c */
    RE2_PTR_CELL(void) keyframe_tbl; /* 0x70 */
    RE2_PTR_CELL(u8) uv_table; /* 0x74 */
    RE2_PTR_CELL(void) script_frames; /* 0x78 */
} Re2EspWork;

/* Canonical RE2 Screen Fade & Pause Control (g_screen_fade_ctrl @ 0x800E9174) */
typedef struct Re2ScreenFadeCtrl {
    u8 pad_0[0x8];
    u32 repeat_mask; /* 0x8 */
    u8 repeat_delay; /* 0xc */
    u8 repeat_rate; /* 0xd */
    s8 fade_mode; /* 0xe */
    u8 vi_hold_flag; /* 0xf */
    s16 level; /* 0x10 */
    s16 alpha_step; /* 0x12 */
    u8 pad_14[0x8];
    u8 ch0_tile_buf[120]; /* 0x1c */
    s16 bg_ch3_level; /* 0x94 */
    s16 fade_override_flag; /* 0x96 */
    u8 pad_98[0x28];
    s32 viewport_xy; /* 0xc0 */
    s32 viewport_wh; /* 0xc4 */
    u8 bg_clear_mode; /* 0xc8 */
    u8 pad_c9[0x1];
    s8 default_ctrl_mode; /* 0xca */
    u8 pad_cb_flag; /* 0xcb */
    u8 logic_paused; /* 0xcc */
    u8 intro_sync_state; /* 0xcd */
    u8 fade_state; /* 0xce */
    u8 demo_fast_fade; /* 0xcf */
    u16 pause_pad_cur; /* 0xd0 */
    u16 pause_pad_trg; /* 0xd2 */
    u8 pad_d4[0x2];
    s16 bg_clear_param; /* 0xd6 */
} Re2ScreenFadeCtrl;

/* Canonical RE2 3D Camera & Viewport State (g_gfx_camera_state @ 0x80131550) */
typedef struct Re2GfxCameraState {
    u8 pad_0[0x40];
    u8 model_mtx[64]; /* 0x40 */
    s32 eye_x; /* 0x80 */
    s32 eye_y; /* 0x84 */
    s32 eye_z; /* 0x88 */
    s32 target_x; /* 0x8c */
    s32 target_y; /* 0x90 */
    s32 target_z; /* 0x94 */
    s32 proj_depth; /* 0x98 */
    u8 pad_9c[0x4];
    s16 vp_scale_x; /* 0xa0 */
    s16 vp_scale_y; /* 0xa2 */
    s16 vp_scale_z; /* 0xa4 */
    s16 vp_scale_pad; /* 0xa6 */
    s16 vp_trans_x; /* 0xa8 */
    s16 vp_trans_y; /* 0xaa */
    s16 vp_trans_z; /* 0xac */
    s16 vp_trans_pad; /* 0xae */
    u8 persp_mtx[64]; /* 0xb0 */
    s32 view_mtx; /* 0xf0 */
    u8 pad_f4[0xbc];
    f32 fov_y; /* 0x1b0 */
    f32 near_plane; /* 0x1b4 */
    f32 far_plane; /* 0x1b8 */
    f32 aspect_ratio; /* 0x1bc */
    u16 persp_norm; /* 0x1c0 */
    s32 eye_x_1c4; /* 0x1c4 */
    s32 eye_y_1c8; /* 0x1c8 */
    s32 eye_z_1cc; /* 0x1cc */
    f32 up_x; /* 0x1d0 */
    s32 up_y; /* 0x1d4 */
    s32 up_z; /* 0x1d8 */
    f32 target_z_1dc; /* 0x1dc */
    s32 zbuffer_enabled; /* 0x1e0 */
    s32 morph_refresh_step; /* 0x1e4 */
    u8 pad_1e8[0x40];
    s32 cam_state_word; /* 0x228 */
} Re2GfxCameraState;

/* Canonical RE2 Interactive Object Model (OMODEL_WORK) */
typedef struct Re2OmodelWork {
    u32 flags; /* 0x0 */
    s32 render_flags; /* 0x4 */
    u8 char_id; /* 0x8 */
    u8 col_mask_hi; /* 0x9 */
    s8 hit_omodel_idx; /* 0xa */
    u8 pad_b[0x1];
    u8 actor_slot_id; /* 0xc */
    u8 last_hit_actor; /* 0xd */
    u8 pad_e[0x6];
    s32 world_mtx[3]; /* 0x14 */
    u8 pad_20[0x8];
    s32 pos_x; /* 0x28 */
    s32 pos_y; /* 0x2c */
    s32 pos_z; /* 0x30 */
    u8 pad_34[0x6];
    s16 prev_col_x; /* 0x3a */
    s16 prev_col_y; /* 0x3c */
    s16 prev_col_z; /* 0x3e */
    u8 pad_40[0x4];
    u8 world_mtx_44[4]; /* 0x44 */
    u8 pad_48[0x10];
    s32 mtx_tx; /* 0x58 */
    s32 mtx_ty; /* 0x5c */
    s32 mtx_tz; /* 0x60 */
    u16 rot_x; /* 0x64 */
    u16 yaw; /* 0x66 */
    u16 rot_z; /* 0x68 */
    u32 tint_color; /* 0x6c */
    RE2_PTR_CELL(void) model_data; /* 0x70 */
    u8 pad_74[0x4];
    u8 part_work[64]; /* 0x78 */
    s32 tex_handle_a; /* 0xb8 */
    s32 tex_handle_b; /* 0xbc */
    s32 vtx_buf; /* 0xc0 */
    RE2_PTR_CELL(void) model_hdr; /* 0xc4 */
    u8 pad_c8[0xc];
    u16 mesh_id_a; /* 0xd4 */
    u16 mesh_id_b; /* 0xd6 */
    RE2_PTR_CELL(void) mesh_ptr; /* 0xd8 */
    s32 mesh_flags; /* 0xdc */
    u8 pad_e0[0x40];
    s32 col_pos_x; /* 0x120 */
    s32 col_pos_y; /* 0x124 */
    s32 col_pos_z; /* 0x128 */
    u16 col_half_x; /* 0x12c */
    u16 col_half_z; /* 0x12e */
    u16 col_ofs_x; /* 0x130 */
    u16 col_ofs_z; /* 0x132 */
    s16 col_ofs_y; /* 0x134 */
    u16 col_size_x; /* 0x136 */
    u16 col_size_z; /* 0x138 */
    u16 col_size_y; /* 0x13a */
    s16 col_cur_ofs_x; /* 0x13c */
    s16 col_cur_ofs_z; /* 0x13e */
    u8 pad_140[0x62];
    u8 floor_no; /* 0x1a2 */
    u8 pad_1a3[0x3e];
    u8 item_glint_flags; /* 0x1e1 */
    u8 pad_1e2[0x9e];
    RE2_PTR_CELL(void) standing_omodel; /* 0x280 */
    u8 pad_284[0xc];
    s32 part_tex_a; /* 0x290 */
    s32 part_tex_b; /* 0x294 */
    s32 part_vtx_buf; /* 0x298 */
    RE2_PTR_CELL(void) part_model_hdr; /* 0x29c */
    u8 pad_2a0[0xc];
    u16 part_mesh_id_a; /* 0x2ac */
    u16 part_mesh_id_b; /* 0x2ae */
    u16 climb_yaw; /* 0x2b0 */
    s32 part_mesh_flags; /* 0x2b4 */
    u8 pad_2b8[0xac];
    RE2_PTR_CELL(s16) uv_scroll_cfg; /* 0x364 */
} Re2OmodelWork;

/* Canonical RE2 Title Screen Work State (g_title_work @ 0x80160C1C) */
typedef struct Re2TitleWork {
    u8 main_state; /* 0x0 */
    s8 sub_state; /* 0x1 */
    u8 menu_page; /* 0x2 */
    s8 menu_step; /* 0x3 */
    u8 menu_flag; /* 0x4 */
    u8 exit_mode; /* 0x5 */
    u8 cursor_idx; /* 0x6 */
    u8 pulse_val; /* 0x7 */
    u8 pulse_dir; /* 0x8 */
    u8 fade_step; /* 0x9 */
    u8 fade_out_rgb; /* 0xa */
    u8 fade_in_rgb; /* 0xb */
    s8 sub_cursor; /* 0xc */
    u8 sub_choice; /* 0xd */
    s16 idle_timer; /* 0xe */
    s16 fade_level; /* 0x10 */
    s16 fade_delta; /* 0x12 */
    s16 flash_timer; /* 0x14 */
    s16 logo_y; /* 0x16 */
    s32 flash_step; /* 0x18 */
    u8 r; /* 0x1c */
    u8 g; /* 0x1d */
    u8 b; /* 0x1e */
    u8 pad_1f[0x781];
    u16 extra_opt0_x; /* 0x7a0 */
    u16 extra_opt0_y; /* 0x7a2 */
    u8 pad_7a4[0x10];
    u16 extra_opt1_x; /* 0x7b4 */
    u16 extra_opt1_y; /* 0x7b6 */
    u8 pad_7b8[0xc];
    u8 logo_spr0[6]; /* 0x7c4 */
    s16 logo_spr0_y; /* 0x7ca */
    u8 pad_7cc[0x20];
    u8 logo_spr1[6]; /* 0x7ec */
    s16 logo_spr1_y; /* 0x7f2 */
    u8 pad_7f4[0x20];
    u8 logo_spr2[6]; /* 0x814 */
    s16 logo_spr2_y; /* 0x81a */
} Re2TitleWork;

/* Canonical RE2 Message / Text Box Work State (g_msg_work @ 0x800FE288) */
typedef struct Re2MsgWork {
    u8 pad_0[0xd008];
    RE2_PTR_CELL(void) printf_cursor; /* 0xd008 */
    u8 msg_status; /* 0xd00c */
    u8 demo_flag1; /* 0xd00d */
    u8 demo_flag2; /* 0xd00e */
    u8 msg_item_id; /* 0xd00f */
    u8 pad_d010[0x4];
    RE2_PTR_CELL(u8) text_ptr; /* 0xd014 */
    u8 pad_d018[0xc];
    u16 pos_x; /* 0xd024 */
    u16 pos_y; /* 0xd026 */
    u16 draw_flags; /* 0xd028 */
    u32 saved_pause_flags; /* 0xd02c */
    s32 lock_mask; /* 0xd030 */
} Re2MsgWork;

/* Canonical RE2 Game Over Sequence Work State (g_gameover_work @ 0x8017E700) */
typedef struct Re2GameOverWork {
    s16 cam_y_speed; /* 0x0 */
    u16 state_idx; /* 0x2 */
    s16 timer; /* 0x4 */
    s16 fade_alpha; /* 0x6 */
    u8 pad_8[0x26];
    s16 orbit_ang_step; /* 0x2e */
    s32 orbit_rad_step; /* 0x30 */
    u8 blink_cnt; /* 0x34 */
    u8 sfx_loaded; /* 0x35 */
    s16 cam_y_accel; /* 0x36 */
    u16 kill_delay; /* 0x38 */
    RE2_PTR_CELL(void) cam_cut; /* 0x3c */
} Re2GameOverWork;

/* Canonical RE2 Main Game Loop Control (g_gameloop_ctrl @ 0x80131780) */
typedef struct Re2GameLoopCtrl {
    u8 mode_req; /* 0x0 */
    u8 light_type; /* 0x1 */
    u8 light_mode; /* 0x2 */
    s8 color_r; /* 0x3 */
    s8 color_g; /* 0x4 */
    s8 color_b; /* 0x5 */
    u8 pad_6[0x2];
    u8 saved_light_buf[40]; /* 0x8 */
    s32 pos_x; /* 0x30 */
    s32 pos_y; /* 0x34 */
    s32 pos_z; /* 0x38 */
    u8 pad_3c[0x4];
    u32 logic_ticked; /* 0x40 */
    s32 saved_stop_flg; /* 0x44 */
    u8 pad_48[0x34];
    u16 demo_max_frames; /* 0x7c */
    u8 pad_7e[0x8];
    u16 demo_inputs[1]; /* 0x86 */
} Re2GameLoopCtrl;

/* Canonical RE2 Cooperative Task Scheduler Context (g_task_sched_ctx @ 0x8010B328) */
typedef struct Re2TaskSchedCtx {
    volatile u16 state; /* 0x0 */
    s16 sleep_ticks; /* 0x2 */
    u8 pad_4[0x4];
    u8 thread[432]; /* 0x8 */
    s32 entry_addr; /* 0x1b8 */
    s32 slot0_id; /* 0x1bc */
    RE2_PTR_CELL(void) slot0_stack; /* 0x1c0 */
    s16 slot0_flag; /* 0x1c4 */
    u8 pad_1c6[0x2];
    s16 slot1_state; /* 0x1c8 */
    u8 pad_1ca[0x1ba];
    s32 slot1_id; /* 0x384 */
    RE2_PTR_CELL(void) slot1_stack; /* 0x388 */
    s16 slot1_flag; /* 0x38c */
    RE2_PTR_CELL(void) cur_slot; /* 0x390 */
} Re2TaskSchedCtx;

/* Canonical RE2 Sound SFX Channel Queue (g_snd_sfx_chan_queue) */
typedef struct Re2SndChanQueue {
    u8 active; /* 0x0 */
    u8 sfx_idx; /* 0x1 */
    s16 sfx_id; /* 0x2 */
    s16 bank_id; /* 0x4 */
    s16 attr_flags; /* 0x6 */
    s16 pan_param; /* 0x8 */
    u8 pad_a[0x8];
    s16 is_3d; /* 0x12 */
    f32 pos_x; /* 0x14 */
    f32 pos_y; /* 0x18 */
    f32 pos_z; /* 0x1c */
    s16 reverb_on; /* 0x20 */
} Re2SndChanQueue;

/* Canonical RE2 Room Data File Header (Capcom RDT_HEADER) */
typedef struct Re2RdtHeader {
    u8 pad_0[0x2];
    u8 count; /* 0x2 */
    u8 pad_3[0x3];
    u8 reverb_level; /* 0x6 */
    s32 room_edh_ptr; /* 0x8 */
    u8 pad_c[0x14];
    RE2_PTR_CELL(void) sca_table; /* 0x20 */
    RE2_PTR_CELL(void) cam_list; /* 0x24 */
    RE2_PTR_CELL(void) cam_switches; /* 0x28 */
    RE2_PTR_CELL(void) light_cuts; /* 0x2c */
    RE2_PTR_CELL(void) omodel_table; /* 0x30 */
    RE2_PTR_CELL(void) floor_table; /* 0x34 */
    RE2_PTR_CELL(s16) floor_data; /* 0x38 */
    u8 pad_3c[0xc];
    s32 init_script_ptr; /* 0x48 */
    s32 main_script_ptr; /* 0x4c */
    RE2_PTR_CELL(s32) esp_bank_ids; /* 0x50 */
    u8 pad_54[0x4];
    s32 esp_eff_ptr; /* 0x58 */
    s32 esp_tim_ptr; /* 0x5c */
} Re2RdtHeader;

/* Canonical RE2 Actor Shadow Slot */
typedef struct Re2ShadowSlot {
    u8 pad_0[0x4];
    u16 radius_x; /* 0x4 */
    u16 radius_z; /* 0x6 */
    u8 pad_8[0x6];
    s8 active; /* 0xe */
    u8 pad_f[0x5];
    RE2_PTR_CELL(void) follow_pos; /* 0x14 */
    u8 color_r; /* 0x18 */
    u8 color_g; /* 0x19 */
    u8 color_b; /* 0x1a */
} Re2ShadowSlot;

/* Canonical RE2 Vertex Morph Animation Work */
typedef struct Re2MorphWork {
    u8 pad_0[0x4];
    s32 frames_offset; /* 0x4 */
    s32 frame_stride; /* 0x8 */
    s16 weight_a; /* 0xc */
    s16 weight_pad; /* 0xe */
    s16 weight_b; /* 0x10 */
    u8 pad_12[0x2];
    s16 weight_c; /* 0x14 */
    u8 pad_16[0x2];
    s16 morph_weight; /* 0x18 */
    u8 pad_1a[0x2];
    s16 weight_e; /* 0x1c */
} Re2MorphWork;

/* Canonical RE2 Room Area-Of-Trigger Entry (Capcom AOT_DATA) */
typedef struct Re2AotEntry {
    u8 aot_sce; /* 0x0 */
    u8 sat_flags; /* 0x1 */
    u8 pad_2[0x2];
    s16 x0; /* 0x4 */
    s16 z0; /* 0x6 */
    s16 x1; /* 0x8 */
    s16 z1; /* 0xa */
    u16 item_id; /* 0xc */
    s16 item_qty; /* 0xe */
    u16 item_flag_bit; /* 0x10 */
    u8 omodel_id; /* 0x12 */
    s16 water_height; /* 0x14 */
} Re2AotEntry;

/* === CANONICAL_RE2_STRUCTS_END === */
#endif /* RE2_TYPES_H */
