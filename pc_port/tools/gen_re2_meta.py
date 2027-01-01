#!/usr/bin/env python3
"""gen_re2_meta.py — Build-time ROM-free metadata & symbol/layout generator for RE2 PC Port.

Reads:
  - decomp/config/segments.json
  - decomp/config/tu_map.json
  - decomp/linker/symbol_addrs.ld
  - decomp/linker/seg_*.ld
  - decomp/build/elf/*.elf & decomp/build/bin/*.bin & decomp/build/matching/**/*.o

Generates (with ZERO retail ROM code/data bytes embedded!):
  1. pc_port/src/loader/pc_embedded_meta.c   (blob table + fnptr rows)
  2. pc_port/src/data_symbols.S              (guest VA mirror absolute binds)
  3. pc_port/src/fn_aliases.ld               (Slot 0/1 enemy entry + libultra aliases)
  4. pc_port/src/loader/pc_data_layout_table.c (typed endianness span table)
"""
import collections
import hashlib
import json
import os
import pathlib
import re
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
DECOMP = ROOT / "decomp"
PCPORT = ROOT / "pc_port"

NM_BIN = str(ROOT / ".toolchain/binutils/usr/bin/mips-linux-gnu-nm")
NM_ENV = dict(os.environ)
NM_ENV["LD_LIBRARY_PATH"] = str(ROOT / ".toolchain/binutils/usr/lib/x86_64-linux-gnu")
if not os.path.exists(NM_BIN):
    NM_BIN = "nm"

# N64 RCP MMIO registers (KSEG1)
RE2_MMIO_BINDS = {
    "OS_AI_DRAM_ADDR_REG": 0xA4500000,
    "OS_AI_LEN_REG": 0xA4500004,
    "OS_PI_STATUS_REG": 0xA4600010,
    "OS_SI_DRAM_ADDR_REG": 0xA4800000,
    "OS_SI_PIF_ADDR_RD64B_REG": 0xA4800004,
    "OS_SI_PIF_ADDR_WR64B_REG": 0xA4800010,
    "OS_SP_DRAM_ADDR_REG": 0xA4040004,
    "OS_SP_MEM_ADDR_REG": 0xA4040000,
    "OS_SP_RD_LEN_REG": 0xA4040008,
    "OS_SP_STATUS_REG": 0xA4040010,
    "OS_SP_WR_LEN_REG": 0xA404000C,
    "OS_VI_CURRENT_REG": 0xA4400010,
}

# Fixed N64 RDRAM markers that stay at their native N64 VA (not relocated overlay .data)
FIXED_NATIVE_SYMS = {
    "g_title_ovl_base",
    "g_mode_ovl_base",
    "g_rdram_post_ovl_base",
}

# ovl02_data symbols referenced by ovl01 (fmv_player.c)
OVL02_SHARED_DATA_SYMS = {
    "g_fmv_ovl_fb_addrs",
    "g_fmv_ovl_fb_index",
    "g_fmv_ovl_yuv_planes",
    "g_fmv_ovl_skip_flag",
}

# Standard host libc/libm/libgcc functions never emitted in data_symbols.S
HOST_STDLIB_FUNCS = {
    "memcpy", "memmove", "memset", "memcmp",
    "bcopy", "bzero", "bcmp",
    "strchr", "strlen", "strcmp", "strncmp", "strcpy", "strncpy", "strcat",
    "sprintf", "snprintf", "vsprintf", "vsnprintf",
    "ldiv", "lldiv", "div", "abs", "labs",
    "cosf", "sinf", "sqrtf", "fabsf", "sqrt", "cos", "sin", "powf", "lrintf",
    "malloc", "calloc", "realloc", "free", "abort", "exit", "printf", "fprintf",
    "__divdi3", "__udivdi3", "__umoddi3", "__moddi3",
}

# Enemy slot0/slot1 entry symbol suffix -> native C entry function
ENEMY_ENTRY_MAP = {
    "zombie": "zombie_update",
    "cerberus": "cerberus_update",
    "crow": "crow_update",
    "licker": "licker_update",
    "alligator": "alligator_update",
    "licker_lab": "licker_lab_update",
    "spider": "spider_update",
    "spiderling": "spiderling_update",
    "g_embryo": "g_embryo_update",
    "g_adult": "g_adult_update",
    "roach": "roach_update",
    "tyrant": "tyrant_update",
    "super_tyrant": "super_tyrant_update",
    "wall_arms": "wall_arms_update",
    "ivy_vine": "ivy_vine_update",
    "ivy": "ivy_update",
    "ivy_tendril": "ivy_tendril_update",
    "birkin_g1": "birkin_g1_update",
    "birkin_g2": "birkin_g2_update",
    "birkin_g3": "birkin_g3_main",
    "birkin_g4": "birkin_g4_main",
    "birkin_g5": "birkin_g5_main",
    "g5_tentacle": "g5_tentacle_main",
    "dummy": "dummy_em_main",
    "moth": "moth_main",
    "larva": "larva_main",
    "cutscene_ent": "cutscene_ent_main",
    "event_ent": "event_ent_main",
}

# Explicit element width overrides for symbols declared as u8[] / generic byte buffers in C
# when they actually hold multi-byte words (s32[], u16[], etc.).
EXPLICIT_WIDTH_OVERRIDES = {
    "k_n64_sched_vi_mode_ids": 4,
    "k_camutil_room_bg_rom_id_ptrs": 4,
    "k_rdt_msg_rom_id_ptrs": 4,
}

# Big-endian sub-word aliases of 32-bit globals: on N64 BE, the low u16 of an
# s32 at addr lives at addr+2 and the low u8 at addr+3; on x86-64 LE, both live
# at addr (addr & ~3). Rebind these symbols in data_symbols.S!
LE_SUBWORD_LOW_ALIASES = {
    "g_gfx_bg_strip_rows_u16",        # 0x800c4eb6 -> 0x800c4eb4 (g_gfx_bg_strip_rows)
    "g_analog_steer_turn_vel_lo",     # 0x8010dd6a -> 0x8010dd68 (g_analog_steer_turn_vel)
    "g_wpn_loaded_part_count_u8",     # 0x80111163 -> 0x80111160 (g_wpn_loaded_part_count)
    "g_sca_query_ceil_y_s16",         # 0x80112712 -> 0x80112710 (g_sca_query_ceil_y)
    "g_gfx_cam_vi_width_lo",          # 0x801137da -> 0x801137d8 (g_n64_sched_vi_width)
    "g_gfx_cam_vi_height_lo",         # 0x801137de -> 0x801137dc (g_n64_sched_vi_height)
    "g_aot_saved_hit_idx_a_lo",       # 0x801152d2 -> 0x801152d0 (g_aot_saved_hit_idx_a)
    "g_aot_saved_hit_idx_b_lo",       # 0x801152d6 -> 0x801152d4 (g_aot_saved_hit_idx_b)
    "g_t64rq_dual_tex_prim_alpha",    # 0x8012483b -> 0x80124838 (g_npcai_fade_prim_alpha)
    "g_alligator_blast_yaw_lo",       # 0x80166352 -> 0x80166350 (g_alligator_blast_target_yaw)
    "g_super_tyrant_bleed_hit_zone",  # 0x80166657 -> 0x80166654 (g_super_tyrant_bleed_hit_zone_word)
    "g_tyrant_bleed_hit_zone",        # 0x80166903 -> 0x80166900 (g_tyrant_bleed_hit_zone_word)
    "g_ending_snapshot_save_count",   # 0x80171ea1 -> 0x80171ea0 (EndingClearSnapshot.save_count u16)
}

# Explicit (va_start, size, width) spans for unnamed nested sub-tables & raw blobs
def _skin_joint_spans(entries):
    """Build (va, size, width) spans for (blend_tbl_va, buf_va) skin-joint pairs."""
    out = []
    for tbl_va, buf_va in entries:
        if buf_va > tbl_va:
            out.append((tbl_va, buf_va - tbl_va, 2))  # BlendEntry { u16 grp_idx; u16 weight; }
        out.append((buf_va + 0x00, 2, 1))             # u8 bone_a, bone_b
        out.append((buf_va + 0x02, 2, 2))             # u16 count
        out.append((buf_va + 0x04, 0x34, 4))          # pointers & zero-init runtime scratch
    return out


def _wpn_atk_box_spans(ranges):
    """Build spans for WpnAttackBoxEntry (28B: u8[4] + 12*s16/u16) ranges."""
    out = []
    for start_va, count in ranges:
        for k in range(count):
            base = start_va + k * 28
            out.append((base + 0x00, 4, 1))   # header_flags, zone0/1/2 masks
            out.append((base + 0x04, 24, 2))  # 3x (ofs_x, ofs_z, width, depth)
    return out


def _esp_def6_spans(start_va, count):
    """Build spans for 6-byte ESP def entries ({ u8, u8, u16, u16 })."""
    out = []
    for k in range(count):
        base = start_va + k * 6
        out.append((base + 0x00, 2, 1))
        out.append((base + 0x02, 4, 2))
    return out


EXPLICIT_SPANS = {
    0: [
        (0x80012110, 0x0004, 4),  # g_boot_build_version_str (char* pointer)
        (0x8001286c, 0x0004, 4),  # g_rom_archive_name_ptr (char* pointer)
    ],
    1: [
        (0x800b8738, 0x0008, 2),  # k_esp_grenade_fly_hitbox (4 x s16)
        (0x800b8740, 0x0008, 2),  # k_esp_gas_hit_box (SVECTOR)
        (0x800b8748, 0x0008, 2),  # k_esp_flame_pool_hitbox (4 x s16)
        (0x800b8774, 0x0010, 2),  # k_esp_explosion_hitboxes (8 x s16)
        (0x800b879c, 0x0008, 2),  # k_esp_flamethrower_hitbox (4 x s16)
        (0x800b90ac, 0x0014, 2),  # k_wpn_fire_aim_anim_ids (s16[5] + s16[4])
        (0x800b9338, 0x0008, 2),  # k_sca_box_clamp_offset_vec (4 x s16, before "DRAW3DA")
        (0x800b9c18, 0x0008, 2),  # k_partner_walk_anim_ids (S16x3)
        (0x800ba23c, 0x0008, 2),  # k_filemdl_default_rot (Vec3s)
        (0x800bb680, 0x0800, 4),  # k_rsp_ucode_main3d data (S2DEX2 2.06, swap32 for RT64 GBI hash)
        (0x800bc630, 0x0800, 4),  # k_rsp_ucode_overlay2d data (F3DEX2.Rej 2.06, swap32 for RT64 GBI hash)
        # g_gfx_bg_color_sprite (0x800c4eb8), spare uObjBg (0x800c4ee0), & g_gfx_bg_zbuf_sprite (0x800c4f08): native-LE uObjBg
        (0x800c4eb8, 0x0010, 2), (0x800c4ec8, 0x0004, 4), (0x800c4ecc, 0x0002, 2),
        (0x800c4ece, 0x0002, 1), (0x800c4ed0, 0x0008, 2), (0x800c4ed8, 0x0008, 4),
        (0x800c4ee0, 0x0010, 2), (0x800c4ef0, 0x0004, 4), (0x800c4ef4, 0x0002, 2),
        (0x800c4ef6, 0x0002, 1), (0x800c4ef8, 0x0008, 2), (0x800c4f00, 0x0008, 4),
        (0x800c4f08, 0x0010, 2), (0x800c4f18, 0x0004, 4), (0x800c4f1c, 0x0002, 2),
        (0x800c4f1e, 0x0002, 1), (0x800c4f20, 0x0008, 2), (0x800c4f28, 0x0008, 4),
        # g_gfx_bg_color_tlut_cmd (0x800c4f30) & g_gfx_bg_alt_tlut_cmd (0x800c4f48): native-LE uObjTxtr
        # Layout: u32 type, u32 image, u16 tmem, u16 val1, u16 val2, u16 sid, u32 flag, u32 mask
        (0x800c4f30, 0x0008, 4), (0x800c4f38, 0x0008, 2), (0x800c4f40, 0x0008, 4),
        (0x800c4f48, 0x0008, 4), (0x800c4f50, 0x0008, 2), (0x800c4f58, 0x0008, 4),
        # k_gte_identity_mtx (0x800e9028), g_fade_letterbox_tiles (0x800e909c), g_cam_mirror_view_mtx (0x800e9154)
        (0x800e9028, 0x0014, 2), (0x800e903c, 0x000c, 4),
        (0x800e909c, 0x0040, 2),
        (0x800e9154, 0x0014, 2), (0x800e9168, 0x000c, 4),
        (0x800eb204, 0x0060, 1),  # enemy overlay seg_id u8[48] x 2 tables (pointed to by k_em_overlay_slot_tables)
        (0x800eb290, 0x0004, 4),  # g_em_eyeball_tex_slot (s32 = -2)
        (0x800eb2a0, 0x0040, 2),  # k_ik_hair_chain_tables targets (4 x IkHairChainParam, all s16/u16)
        # k_prim2d_quad_vtx_template (4 x Vtx: s16[6] + u8[4])
        (0x800efda8, 0x000c, 2), (0x800efdb4, 0x0004, 1),
        (0x800efdb8, 0x000c, 2), (0x800efdc4, 0x0004, 1),
        (0x800efdc8, 0x000c, 2), (0x800efdd4, 0x0004, 1),
        (0x800efdd8, 0x000c, 2), (0x800efde4, 0x0004, 1),
        (0x8010dbe0, 0x0020, 2),  # k_pl_tex_set_ids (16 x u16)
        # WpnAttackSeqStep { u8 atk_idx; u8 duration; } spans interleaved with WpnAttackBoxEntry
        (0x8010fe2c, 0x0004, 1), (0x8010febc, 0x0010, 1), (0x8010ff58, 0x0010, 1),
        (0x8010fff4, 0x0010, 1), (0x80110090, 0x0010, 1), (0x801100f4, 0x0004, 1),
        (0x8011014c, 0x0004, 1), (0x801101a4, 0x0008, 1), (0x80110200, 0x0010, 1),
        (0x80110264, 0x0014, 1), (0x801102cc, 0x0004, 1), (0x80110324, 0x0008, 1),
        (0x80110380, 0x0008, 1),
        (0x801105f8, 0x0180, 1),  # k_wpn_bowgun_bone_mask (48 x u8[8])
        (0x80110e24, 0x003c, 1),  # g_wpn_aim_frame_params (20 x u8[3])
        (0x801110f8, 0x0008, 2),  # k_wpn_bowgun_room409_bounds (4 x s16)
        (0x801111d0, 0x0270, 1),  # k_esp_common_bank_ids + per-room ESP bank ID u8[] lists
        (0x80111684, 0x0a38, 2),  # per-room u16 PR2 depth-mask ROM ID arrays
        (0x801120bc, 0x0244, 4),  # PR2 L1/L2 pointer tables + k_rdt_pr2_rom_id_ptrs
        (0x80112300, 0x0108, 2),  # per-room u16 EDT ROM ID arrays
        (0x80112408, 0x0020, 4),  # k_rdt_edt_rom_id_ptrs
        (0x80115440, 0x0558, 2),  # 16 stage voice ID tables + SFX ID list (u16[])
        (0x80115998, 0x0100, 1),  # audio distance/volume attenuation curve (u8[256])
        (0x80115a98, 0x0340, 2),  # per-character SFX ID tables (u16[])
        (0x8011b750, 0x0a38, 2),  # per-room u16 BG ROM ID arrays (pointed to by 0x8011c188..)
        (0x8011c188, 0x0244, 4),  # L2 room BG pointer arrays + k_camutil_room_bg_rom_id_ptrs
        (0x8011c860, 0x00c4, 2),  # k_esprnd_tex_clut_table (EspTexClutEntry: u16 tpage, u16 clut_id)
        (0x80124834, 0x0008, 4),  # g_t64rq_cached_tex_id (2 x s32)
        (0x80124840, 0x0038, 1),  # k_t64rq_default_light_ambient (Light bytes)
        (0x801275c0, 0x11f0, 2),  # k_t64rq_tex_set_rom_id_table (u16[] texture set descriptors)
        # RDT room sub-file ROM ID tables (RID, RVD, BLK, FLR, LIT, SCA, SCDX, SCD_A, SCD_B, MSG)
        (0x80129040, 0x0104, 2), (0x80129144, 0x001c, 4),  # RID
        (0x80129160, 0x0104, 2), (0x80129264, 0x001c, 4),  # RVD
        (0x80129280, 0x0104, 2), (0x80129384, 0x001c, 4),  # BLK
        (0x801293a0, 0x0104, 2), (0x801294a4, 0x001c, 4),  # FLR
        (0x801294c0, 0x0104, 2), (0x801295c4, 0x001c, 4),  # LIT
        (0x801295e0, 0x0104, 2), (0x801296e4, 0x001c, 4),  # SCA
        (0x80129700, 0x0104, 2), (0x80129804, 0x001c, 4),  # SCD (X)
        (0x80129820, 0x0104, 2), (0x80129924, 0x001c, 4),  # SCD scen A
        (0x80129940, 0x0104, 2), (0x80129a44, 0x0024, 4),  # SCD scen B
        (0x80129a68, 0x0104, 2), (0x80129b6c, 0x001c, 4),  # MSG
        (0x80129b88, 0x0104, 2), (0x80129c8c, 0x001c, 4),  # Room event anim scen A
        (0x80129ca8, 0x0104, 2), (0x80129dac, 0x0024, 4),  # Room event anim scen B + ptrs
        (0x8012a040, 0x160c, 2),  # per-room u16 OMD model/tex lists
        (0x8012b64c, 0x0440, 4),  # OMD L1/L2 pointer tables + k_rdt_omd_list_ptrs
        (0x8012ba8c, 0x0034, 2),  # k_rdt_rand_item_omd_list (u16 count + pairs)
        (0x8012fb80, 0x0140, 2),  # k_statdraw_file_page_rom_ids target u16[] arrays
        (0x8012fd24, 0x00a0, 2),  # k_statdraw_ex_file_page_rom_ids target u16[] arrays
        (0x8012fe68, 0x0140, 1),  # StatCombineRecipePair[] (u8[4] item combine recipes)
        (0x801302d0, 0x00a4, 2),  # g_stat_file_meta_tbl & k_stat_ex_file_meta_tbl (PageEntry: s16, s16)
        (0x80130d54, 0x0320, 1),  # k_statdraw_ecg_waveform_ptrs targets (5 x 160B u8 ECG waveforms)
        (0x80132100, 0x0010, 4),  # g_doortrans_tex_range_start/end + g_doortrans_show_debug_msg (s32)
        (0x80136b50, 0x0250, 1),  # msx_hw_ucode_data (RSP mixer V1.1 ucode data only)
    ] + _skin_joint_spans([
        (0x800eb2f0, 0x800eb414),  # k_skin_joint_pelvis_torso
        (0x800eb44c, 0x800eb4a8),  # k_skin_joint_torso_r_arm
        (0x800eb4e0, 0x800eb53c),  # k_skin_joint_torso_l_arm
        (0x800eb574, 0x800eb584),  # skin joint 4 (bone 2->5)
        (0x800eb5bc, 0x800eb604),  # k_skin_joint_pelvis_r_leg
        (0x800eb63c, 0x800eb684),  # k_skin_joint_pelvis_l_leg
        (0x800eb6bc, 0x800eb78c),  # k_skin_joint_r_elbow
        (0x800eb7c4, 0x800eb8e8),  # k_skin_joint_mirror_torso
    ]) + [
        # 22 x 18 = 396 WpnDamageEntry (20B: 2*u32 + 6*s16 vertical hit bands) @0x8010dd80..0x8010fdd8
        span
        for k in range(22 * 18)
        for base in (0x8010dd80 + k * 20,)
        for span in (
            (base + 0x00, 8, 4),   # dmg_packed, flinch_packed
            (base + 0x08, 12, 2),  # high/mid/low top/bot s16
        )
    ] + _wpn_atk_box_spans([
        (0x8010fdd8, 3), (0x8010fe30, 5), (0x8010fecc, 5), (0x8010ff68, 5),
        (0x80110004, 5), (0x801100a0, 3), (0x801100f8, 3), (0x80110150, 3),
        (0x801101ac, 3), (0x80110210, 3), (0x80110278, 3), (0x801102d0, 3),
        (0x8011032c, 3),
    ]) + [
        # 148 MapUiRoomEntry (16B: u8[4] + u16[4] + u8[4]) @0x80130374..0x80130cb4
        span
        for k in range(148)
        for base in (0x80130374 + k * 16,)
        for span in (
            (base + 0x00, 4, 1),  # u, v, w, h
            (base + 0x04, 8, 2),  # pos_x, pos_y, pl_ofs_x, pl_ofs_y
            (base + 0x0c, 4, 1),  # visited_bit, special_bit, leon_mask, claire_mask
        )
    ] + [
        # 20 MapUiFloorDesc (8B: ptr + u8 count + u8 map_flag_bit + u16 bg_tex_idx) @0x80130cb4..0x80130d54
        span
        for k in range(20)
        for base in (0x80130cb4 + k * 8,)
        for span in (
            (base + 0x00, 4, 4),  # MapUiFloorDesc.entries
            (base + 0x04, 2, 1),  # MapUiFloorDesc.count, map_flag_bit
            (base + 0x06, 2, 2),  # MapUiFloorDesc.bg_tex_idx
        )
    ] + [
        span
        for k in range(22)
        for base in (0x80134510 + k * 0x112,)
        for span in (
            (base + 0x00, 0x5C, 2),  # hdr + dims + s16 clip_ids[40]
            (base + 0x5C, 0x50, 1),  # u8 clip_flags[40] + u8 clip_frame_rates[40]
            (base + 0xAC, 0x66, 2),  # s16 speech/bgm cue tables
        )
    ],
    2: [
        (0x80184b50, 0x0910, 1),  # ovl02 MPEG stw / VLCtab / Pair / DCTtab (u8/s8 struct arrays)
        (0x801854a0, 0x0160, 1),  # ovl02 MPEG zigzag / alternate / qmat / nonlinear_qscale (u8[])
    ],
    3: [
        # k_title_blood_menu_sprite_init (TitleBloodSprite @0x8016048c, 20 B)
        (0x8016048c, 0x0004, 1), (0x80160490, 0x0004, 2), (0x80160494, 0x0002, 1),
        (0x80160496, 0x0002, 2), (0x80160498, 0x0004, 4), (0x8016049c, 0x0004, 2),
        # g_title_flash_overlay_poly (2 x TitleFlashTile @0x80160888, 32 B each)
        (0x80160888, 0x0004, 4), (0x8016088c, 0x0004, 1), (0x80160890, 0x0018, 2),
        (0x801608a8, 0x0004, 4), (0x801608ac, 0x0004, 1), (0x801608b0, 0x0018, 2),
        # g_title_extra_curtain_rects (2 x TitleCurtainRect @0x80160b78, 16 B each)
        (0x80160b78, 0x0004, 4), (0x80160b7c, 0x0004, 1), (0x80160b80, 0x0008, 2),
        (0x80160b88, 0x0004, 4), (0x80160b8c, 0x0004, 1), (0x80160b90, 0x0008, 2),
    ] + [
        # k_title_sprite_defs (52 x Entry @0x801608c8..0x80160b38, 12 B each: u16[4] + u8[4])
        span
        for k in range(52)
        for base in (0x801608c8 + k * 12,)
        for span in (
            (base + 0x00, 8, 2),
            (base + 0x08, 4, 1),
        )
    ],
    5: [
        # g_optui_keycfg_arrows (28 x Spr43988 @0x8017e300..0x8017e530, 20 B each)
        span
        for k in range(28)
        for base in (0x8017e300 + k * 20,)
        for span in (
            (base + 0x00, 4, 1),  # tag (r, g, b, mode)
            (base + 0x04, 4, 2),  # x, y
            (base + 0x08, 2, 1),  # u, v
            (base + 0x0a, 2, 2),  # tlut_off
            (base + 0x0c, 4, 4),  # tex ptr
            (base + 0x10, 4, 2),  # w, h
        )
    ],
    21: [
        (0x8016393c, 0x01c0, 2),  # k_roach_latch_point_tbl (32 x RoachLatchEntry: 7 x s16/u16)
    ],
    22: _skin_joint_spans([
        (0x801663d0, 0x80166458),
        (0x80166490, 0x80166528),
        (0x80166560, 0x801665f8),
        (0x80166630, 0x80166638),
        (0x80166670, 0x80166678),
    ]),
    27: _skin_joint_spans([
        (0x80163e40, 0x80163e68),
        (0x80163ea0, 0x80163ed4),
    ]),
    28: [
        (0x80169028, 0x0018, 1),  # k_birkin_g1_face_anim_roar/mutate (u8 pose, duration)
    ],
    29: [
        (0x80169894, 0x0018, 2),  # k_birkin_g2_roof_ambush_pts (6 x {s16 x, s16 z})
    ],
    30: _esp_def6_spans(0x80167ff4, 8),  # k_birkin_g3_esp_def_tbl (u8, u8, u16, u16)
    31: _skin_joint_spans([
        (0x8016c58c, 0x8016c680),
    ]),
    32: _skin_joint_spans([
        (0x80167034, 0x8016731c),
        (0x80167354, 0x80167388),
    ]),
    35: _esp_def6_spans(0x80166858, 10),  # k_moth_esp_def_tbl (u8, u8, u16, u16)
    33: [
        (0x801671b8, 0x0008, 1),  # k_g5_tentacle_lash_frame_tbl (u8[2][4])
    ] + _skin_joint_spans([
        (0x801672c8, 0x80167340),
        (0x80167378, 0x801673c8),
        (0x80167400, 0x80167440),
    ]),
}


def parse_seg_ld_data_va(blob_name: str) -> int:
    ld_path = DECOMP / "linker" / f"seg_{blob_name}.ld"
    if not ld_path.exists():
        return 0
    txt = ld_path.read_text()
    m = re.search(r"\.data\s+(0x[0-9a-fA-F]+)\s*:", txt)
    return int(m.group(1), 16) if m else 0


def parse_symbol_addrs():
    syms = {}
    for ln in (DECOMP / "linker/symbol_addrs.ld").read_text().splitlines():
        m = re.match(r"\s*PROVIDE\(\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9a-fA-F]+)\s*\)\s*;", ln)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    return syms


def is_ieee_float_or_double_prefix(raw: bytes, pos: int) -> bool:
    """Reject 4-byte aligned IEEE-754 float/double patterns that look like ASCII
    (e.g. 0x40733333 = '@s33' = 3.8f, 0x3F666666 = '?fff' = 0.9f)."""
    if pos % 4 != 0 or pos + 4 > len(raw):
        return False
    b0 = raw[pos]
    if b0 in (0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2):
        # Check if bytes 1..3 look like typical non-word float mantissa (not normal prose like "At m" / "DIE ")
        b1, b2, b3 = raw[pos + 1], raw[pos + 2], raw[pos + 3]
        if not (chr(b0).isalpha() and chr(b1).isalpha() and (chr(b2).isalpha() or b2 == 0x20)):
            return True
    return False


def _parse_struct_byte_pattern(body: str, prim_w: dict, known_structs: dict):
    """Parse a simple flat C struct body into a per-byte width tuple (with alignment)."""
    # Strip comments
    body = re.sub(r"/\*.*?\*/", " ", body, flags=re.S)
    body = re.sub(r"//[^\n]*", " ", body)
    # Expand RE2_BE_PAIR(a, b) / RE2_BE_QUAD(a, b, c, d) into semicolon-separated fields
    body = re.sub(r"RE2_BE_PAIR\s*\(\s*([^,()]+?)\s*,\s*([^()]+?)\s*\)", r"\1; \2", body)
    body = re.sub(
        r"RE2_BE_QUAD\s*\(\s*([^,()]+?)\s*,\s*([^,()]+?)\s*,\s*([^,()]+?)\s*,\s*([^()]+?)\s*\)",
        r"\1; \2; \3; \4",
        body,
    )
    # Skip nested unions/bitfields for safety
    if "union" in body or ":" in body or "{" in body:
        return None
    pat = []
    max_align = 1
    for stmt in body.split(";"):
        stmt = stmt.strip()
        if not stmt:
            continue
        # Handle RE2_PTR_CELL(...) / RE2_FPTR_CELL(...)
        mf = re.match(r"RE2_F?PTR_CELL\s*\([^)]*\)\s+(.+)$", stmt)
        if mf:
            ty_pat, align = (4, 4, 4, 4), 4
            decls_str = mf.group(1)
        else:
            m = re.match(r"(?:const\s+|volatile\s+)*([A-Za-z_]\w*)\s+(.+)$", stmt)
            if not m:
                return None
            ty, decls_str = m.group(1), m.group(2)
            if ty in prim_w:
                w = prim_w[ty]
                ty_pat, align = (w,) * w, w
            elif ty in known_structs:
                ty_pat, align = known_structs[ty]
            else:
                return None
        for decl in decls_str.split(","):
            decl = decl.strip()
            if not decl:
                continue
            if decl.startswith("*"):
                f_pat, f_align = (4, 4, 4, 4), 4
                decl = decl.lstrip("*").strip()
            else:
                f_pat, f_align = ty_pat, align
            # Array dimensions e.g. a[3][3]
            dims = [int(d, 0) for d in re.findall(r"\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]", decl)]
            count = 1
            for d in dims:
                count *= d
            # Align offset
            while len(pat) % f_align != 0:
                pat.append(1)
            max_align = max(max_align, f_align)
            for _ in range(count):
                pat.extend(f_pat)
    if not pat:
        return None
    while len(pat) % max_align != 0:
        pat.append(1)
    return (tuple(pat), max_align)


def scan_c_extern_widths():
    """Scan all decomp/src/**/*.c extern declarations (including typedef structs) to infer (pattern_tuple, is_array)."""
    widths = {}  # sym_name -> (tuple_of_byte_widths, is_array)
    ext_re = re.compile(
        r"^\s*extern\s+(?:const\s+|volatile\s+)*"
        r"([A-Za-z_]\w*(?:\s*\*+)?)\s+([A-Za-z_]\w*)(\s*(?:\[[^\]]*\])*)\s*;"
    )
    f5ptr_re = re.compile(
        r"^\s*extern\s+(?:const\s+|volatile\s+)*"
        r"RE2_F?PTR_CELL\s*\(.*\)\s+([A-Za-z_]\w*)(\s*(?:\[[^\]]*\])*)\s*;"
    )
    struct_re = re.compile(r"typedef\s+struct(?:\s+[A-Za-z_]\w*)?\s*\{([^{}]*)\}\s*([A-Za-z_]\w*)\s*;", re.S)
    type_w = {
        "u8": 1, "s8": 1, "char": 1, "Re2I8": 1, "Re2U8": 1,
        "u16": 2, "s16": 2, "short": 2, "Re2I16": 2, "Re2U16": 2,
        "u32": 4, "s32": 4, "f32": 4, "int": 4, "float": 4, "Re2Ptr32": 4,
        "Re2I32": 4, "Re2U32": 4, "Re2Word32": 4,
        "u64": 8, "s64": 8, "f64": 8, "double": 8, "OSTime": 8,
    }
    global_structs = {
        "SVECTOR": ((2, 2, 2, 2, 2, 2, 2, 2), 2),
        "Vec3s": ((2, 2, 2, 2, 2, 2), 2),
        "VECTOR": ((4,) * 16, 4),
        "MATRIX": ((2,) * 20 + (4,) * 12, 4),
        "GteMatrix": ((2,) * 20 + (4,) * 12, 4),
    }

    # Also scan decomp/include/**/*.h for shared typedef structs
    for hp in sorted((DECOMP / "include").rglob("*.h")):
        htext = hp.read_text(errors="replace")
        for ms in struct_re.finditer(htext):
            nm_s = ms.group(2)
            if nm_s in global_structs:
                continue
            parsed = _parse_struct_byte_pattern(ms.group(1), type_w, global_structs)
            if parsed is not None:
                global_structs[nm_s] = parsed

    def is_default_w4(pat):
        return all(x == 4 for x in pat)

    for p in sorted((DECOMP / "src").rglob("*.c")):
        text = p.read_text(errors="replace")
        local_structs = dict(global_structs)
        for ms in struct_re.finditer(text):
            parsed = _parse_struct_byte_pattern(ms.group(1), type_w, local_structs)
            if parsed is not None:
                local_structs[ms.group(2)] = parsed
        for ln in text.splitlines():
            s = ln.lstrip()
            if not s.startswith("extern "):
                continue
            mf = f5ptr_re.match(ln)
            if mf:
                nm, arr = mf.group(1), ("[" in mf.group(2))
                widths[nm] = ((4, 4, 4, 4), arr)
                continue
            if "(" in ln:
                continue
            m = ext_re.match(ln)
            if not m:
                continue
            ty = m.group(1).strip()
            nm = m.group(2)
            arr = "[" in m.group(3)
            if "*" in ty:
                pat = (4, 4, 4, 4)
            elif ty in type_w:
                w = type_w[ty]
                pat = (w,) * w
            elif ty in local_structs:
                pat = local_structs[ty][0]
            else:
                continue
            prev = widths.get(nm)
            if prev is None:
                widths[nm] = (pat, arr)
            elif is_default_w4(prev[0]) and not is_default_w4(pat):
                widths[nm] = (pat, arr or prev[1])
            elif prev[0] == pat and arr and not prev[1]:
                widths[nm] = (pat, True)
            elif len(pat) > len(prev[0]) and not is_default_w4(pat) and all(x == 1 for x in prev[0]) and not all(x == 1 for x in pat):
                # Prefer a typed multi-byte struct over an opaque `extern u8 g_foo[]` view,
                # never downgrading an array to a scalar.
                widths[nm] = (pat, arr or prev[1])
    return widths


def build_blob_layout(entry_idx: int, data_va: int, raw: bytes, sym_list, ext_widths: dict, valid_fn_vas=None):
    """Assign an explicit width (1, 2, 4, 8) to every byte of [data_va, data_va + len(raw))."""
    n = len(raw)
    if n == 0:
        return []
    # Default width = 4 (or 1 for unaligned tail)
    wmap = bytearray([4] * n)
    locked = bytearray(n)

    # 1. Explicit exact spans (raw microcode blobs, nested room u16/ptr tables, etc.)
    explicit_locked = bytearray(n)
    for va_s, sz, w in EXPLICIT_SPANS.get(entry_idx, []):
        off = va_s - data_va
        if 0 <= off < n:
            end = min(n, off + sz)
            for i in range(off, end):
                wmap[i] = w
                locked[i] = 1
                explicit_locked[i] = 1

    # 1b. Lock every 4-byte aligned word that holds a valid guest function VA to width=4
    # so an adjacent unsized array can never mis-swap a function-pointer table as elem=2/1.
    fn_word_offs = set()
    if valid_fn_vas:
        for off in range(0, n - 3, 4):
            if explicit_locked[off]:
                continue
            w = struct.unpack_from(">I", raw, off)[0]
            if w in valid_fn_vas:
                fn_word_offs.add(off)
                for k in range(4):
                    wmap[off + k] = 4
                    locked[off + k] = 1

    # 2. Symbol-bounded extern type widths (including per-field struct patterns)
    sorted_syms = sorted(sym_list, key=lambda x: x[0])
    for idx, (sva, snm) in enumerate(sorted_syms):
        off = sva - data_va
        if off < 0 or off >= n:
            continue
        next_off = (sorted_syms[idx + 1][0] - data_va) if idx + 1 < len(sorted_syms) else n
        next_off = min(n, max(off, next_off))

        is_hard_str_name = (
            snm.startswith("k_tag_")
            or snm.startswith("k_str_")
            or snm.startswith("k_fmt_")
            or any(k in snm for k in ("_str", "_fmt", "_ucode", "_clut", "_bmp", "_pal"))
        )
        is_soft_str_name = any(k in snm for k in ("_text", "_msg", "_name", "_tex", "_img"))
        if snm in EXPLICIT_WIDTH_OVERRIDES:
            w = EXPLICIT_WIDTH_OVERRIDES[snm]
            pat, is_arr = (w,) * w, True
        elif is_hard_str_name and snm not in ("k_rdt_msg_rom_id_ptrs", "k_msg_choice_cursor_str"):
            pat, is_arr = (1,), True
        elif snm in ext_widths:
            pat, is_arr = ext_widths[snm]
            # Keep raw byte buffers like k_msg_*_text_* as width=1
            if is_soft_str_name and all(x == 4 for x in pat) and not snm.endswith("_ids") and not snm.endswith("_ptrs"):
                pat, is_arr = (1,), True
        elif is_hard_str_name or is_soft_str_name:
            pat, is_arr = (1,), True
        else:
            continue

        # Never let a scalar smear across unnamed tables after it!
        if not is_arr:
            span_end = min(next_off, off + len(pat))
        else:
            # Skip over mid-array scalar aliases (e.g. extern u16 elem7 pointing inside
            # a u16[]/struct[] table) so they do not prematurely truncate the array span.
            scan_idx = idx + 1
            while scan_idx < len(sorted_syms):
                nsva, nsnm = sorted_syms[scan_idx]
                noff = nsva - data_va
                if noff >= n:
                    break
                ninfo = ext_widths.get(nsnm)
                if ninfo is None or ninfo[1]:  # unknown or another array -> real boundary
                    break
                if noff in fn_word_offs or nsnm.endswith(("_tbl", "_table", "_funcs")):
                    break
                npat = ninfo[0]
                rel = (noff - off) % len(pat)
                if len(npat) <= len(pat) and all(pat[(rel + k) % len(pat)] == npat[k] for k in range(len(npat))):
                    scan_idx += 1
                    continue
                break
            next_off = (sorted_syms[scan_idx][0] - data_va) if scan_idx < len(sorted_syms) else n
            next_off = min(n, max(off, next_off))
            span_end = next_off
            # If it's a single C string label (k_tag_*, k_str_*, k_fmt_*), stop after its NUL + 4B pad
            if (snm.startswith("k_tag_") or snm.startswith("k_str_") or snm.startswith("k_fmt_")) and pat == (1,):
                z = off
                while z < next_off and raw[z] != 0:
                    z += 1
                if z < next_off:
                    z += 1
                    while z < next_off and (z % 4) != 0 and raw[z] == 0:
                        z += 1
                    span_end = z

        span_len = span_end - off
        if len(set(pat)) == 1:
            w = pat[0]
            if w > 1 and (off % w != 0 or span_len % w != 0):
                w = 1
            for i in range(off, span_end):
                if not locked[i]:
                    wmap[i] = w
                    if w in (1, 2, 8):
                        locked[i] = 1
        else:
            plen = len(pat)
            # Only apply tiled struct pattern if span covers whole struct instances (or trailing pad)
            full_end = off + (span_len // plen) * plen
            # Walk field-by-field within each struct instance so multi-byte fields
            # check alignment at field start, NOT per-byte!
            inst = off
            while inst < full_end:
                pos = 0
                while pos < plen:
                    fw = pat[pos]
                    # Verify full field fits inside pattern
                    if fw > 1 and pos + fw <= plen and all(pat[pos + k] == fw for k in range(fw)):
                        abs_p = inst + pos
                        eff_w = fw if (abs_p % fw == 0) else 1
                        for k in range(fw):
                            if not locked[abs_p + k]:
                                wmap[abs_p + k] = eff_w
                                locked[abs_p + k] = 1
                        pos += fw
                    else:
                        abs_p = inst + pos
                        if not locked[abs_p]:
                            wmap[abs_p] = 1
                            locked[abs_p] = 1
                        pos += 1
                inst += plen

    # 2.5 Protect 4-byte aligned N64 KSEG0 pointers before ASCII scanning so the
    # string detector never eats the trailing printable byte(s) of a preceding pointer
    # (e.g. 0x800eb234 ending in '4' before "d:/bio2/..." or 0x80002158 before "invalid...").
    # Never override explicitly typed u16/u64 spans (e.g. {0x8000, 0x2000} button masks!).
    for pos in range(0, n - 3, 4):
        if any(explicit_locked[pos + k] or wmap[pos + k] in (2, 8) for k in range(4)):
            continue
        be32 = int.from_bytes(raw[pos : pos + 4], "big")
        if 0x80000480 <= be32 < 0x80190000 and (be32 & 3) == 0:
            for k in range(4):
                wmap[pos + k] = 4
                locked[pos + k] = 1

    # 3. Null-terminated ASCII string detector on unlocked spans
    # (with RS64 IEEE-754 float-prefix rejection & non-ASCII word-prefix protection!)
    i = 0
    while i < n:
        if locked[i]:
            i += 1
            continue
        # Never start a string mid-word if earlier bytes of this 4B word are non-ASCII/non-NUL
        # (e.g. float/int/pointer tail bytes) or if the 4B word itself looks like an IEEE float.
        wbase = i & ~3
        if (i & 3) != 0:
            if is_ieee_float_or_double_prefix(raw, wbase) or any(
                not (raw[p] == 0 or 0x20 <= raw[p] <= 0x7E) for p in range(wbase, i)
            ):
                i += 1
                continue
        # Look for >= 4 printable ASCII bytes followed by NUL(s) to 4B boundary
        if 0x20 <= raw[i] <= 0x7E and not is_ieee_float_or_double_prefix(raw, i):
            j = i
            while j < n and not locked[j] and (0x20 <= raw[j] <= 0x7E or raw[j] in (0x09, 0x0A, 0x0D)):
                j += 1
            if j - i >= 4 and j < n and raw[j] == 0:
                # Include trailing NUL padding up to next 4-byte boundary
                k = j
                while k < n and not locked[k] and raw[k] == 0 and (k % 4 != 0 or k == j):
                    k += 1
                while k < n and not locked[k] and raw[k] == 0 and k % 4 != 0:
                    k += 1
                # Extra safety: require at least 2 letters or '%' (printf) to avoid binary tables
                sbytes = raw[i:j]
                alpha = sum(1 for b in sbytes if (0x41 <= b <= 0x5A) or (0x61 <= b <= 0x7A) or b == 0x25)
                if alpha >= 2:
                    for p in range(i, k):
                        wmap[p] = 1
                        locked[p] = 1
                    i = k
                    continue
        i += 1

    # 3.5 Safety pass: ensure no 4-byte aligned N64 KSEG0 pointer was partially split.
    for pos in range(0, n - 3, 4):
        if any(explicit_locked[pos + k] or wmap[pos + k] in (2, 8) for k in range(4)):
            continue
        if any(wmap[pos + k] != 4 for k in range(4)):
            be32 = int.from_bytes(raw[pos : pos + 4], "big")
            if 0x80000480 <= be32 < 0x80190000 and (be32 & 3) == 0:
                wmap[pos] = wmap[pos + 1] = wmap[pos + 2] = wmap[pos + 3] = 4

    # 4. Enforce alignment legality for every run (e.g. w=4 requires off%4==0 and len%4==0)
    # Walk byte-by-byte and coalesce into valid (va, size, width) spans
    spans = []
    pos = 0
    while pos < n:
        w = wmap[pos]
        if w > 1 and pos % w != 0:
            # Emit only the unaligned prefix bytes up to the next w-byte boundary!
            next_aligned = min(n, (pos + w - 1) & ~(w - 1))
            end = pos + 1
            while end < next_aligned and wmap[end] == w:
                end += 1
            spans.append((data_va + pos, end - pos, 1, entry_idx))
            pos = end
            continue
        end = pos + 1
        while end < n and wmap[end] == w:
            end += 1
        # Trim end so (end - pos) is a multiple of w
        if w > 1:
            usable = ((end - pos) // w) * w
            if usable == 0:
                spans.append((data_va + pos, end - pos, 1, entry_idx))
                pos = end
                continue
            spans.append((data_va + pos, usable, w, entry_idx))
            pos += usable
            if pos < end:
                spans.append((data_va + pos, end - pos, 1, entry_idx))
                pos = end
        else:
            spans.append((data_va + pos, end - pos, 1, entry_idx))
            pos = end
    return spans


def main():
    seg_cfg = json.loads((DECOMP / "config/segments.json").read_text())
    tu_map = json.loads((DECOMP / "config/tu_map.json").read_text())["tus"]
    ld_syms = parse_symbol_addrs()
    ext_widths = scan_c_extern_widths()

    # 1. Build blob table (boot, ovl01, ovl02..ovl38)
    blobs_raw = seg_cfg["blobs"]
    ordered_names = ["boot", "ovl01"] + sorted(
        (k for k in blobs_raw if k not in ("boot", "ovl01")),
        key=lambda k: blobs_raw[k]["entry_idx"],
    )

    pc_ovl_data_cursor = 0x80800000
    blobs = []
    blob_by_name = {}
    for bname in ordered_names:
        info = blobs_raw[bname]
        entry_idx = int(info["entry_idx"])
        rom_off = int(info["rom_off"], 16)
        comp_size = int(info["comp_size"], 16)
        raw_size = int(info["raw_size"], 16)
        orig_vma = int(info["vma"], 16)
        orig_data_va = parse_seg_ld_data_va(bname)
        if orig_data_va:
            data_size = (orig_vma + raw_size) - orig_data_va
        else:
            data_size = 0

        if bname in ("boot", "ovl01", "ovl03"):
            pc_data_va = orig_data_va
        elif data_size > 0:
            pc_data_va = pc_ovl_data_cursor
            pc_ovl_data_cursor = (pc_ovl_data_cursor + data_size + 15) & ~15
        else:
            pc_data_va = 0

        bss_va = 0
        bss_size = 0
        if bname == "boot":
            bss_va = 0x800138a0
            bss_size = 0x80018a80 - bss_va
        elif bname == "ovl01":
            bss_va = 0x80136da0
            bss_size = 0x8015b030 - bss_va

        rec = {
            "name": bname,
            "entry_idx": entry_idx,
            "rom_off": rom_off,
            "comp_size": comp_size,
            "raw_size": raw_size,
            "orig_vma": orig_vma,
            "orig_data_va": orig_data_va,
            "data_size": data_size,
            "pc_data_va": pc_data_va,
            "bss_va": bss_va,
            "bss_size": bss_size,
        }
        blobs.append(rec)
        blob_by_name[bname] = rec

    # 2. Scan decomp/build/matching/**/*.o to determine exact per-blob defined & undefined symbols
    blob_objs = collections.defaultdict(list)
    for tu in tu_map:
        bname = tu["section"].strip(".").split(".")[0]
        rel = tu["src"].removeprefix("src/").removesuffix(".c") + ".o"
        obj = DECOMP / "build/matching" / rel
        if obj.exists():
            blob_objs[bname].append(str(obj))

    sym_ref_blobs = collections.defaultdict(set)
    defined_text_by_blob = collections.defaultdict(set)
    defined_data_c = set()
    for bname, objs in sorted(blob_objs.items()):
        out = subprocess.check_output([NM_BIN, "-g"] + objs, env=NM_ENV, text=True)
        for ln in out.splitlines():
            p = ln.split()
            if len(p) == 2 and p[0] == "U":
                sym_ref_blobs[p[1]].add(bname)
            elif len(p) == 3:
                if p[1] in ("T", "W"):
                    defined_text_by_blob[bname].add(p[2])
                elif p[1] in ("D", "B", "R", "G", "S", "C"):
                    defined_data_c.add(p[2])

    all_defined_text = set().union(*defined_text_by_blob.values())

    # 3. Extract guest-VA -> function name rows from decomp/build/elf/*.elf
    fn_rows = []
    fn_seen = set()
    hasher = hashlib.sha256()
    for b in blobs:
        bname = b["name"]
        elf = DECOMP / "build/elf" / f"{bname}.elf"
        if elf.exists():
            hasher.update(elf.read_bytes())
            out = subprocess.check_output([NM_BIN, "--defined-only", "-g", str(elf)], env=NM_ENV, text=True)
            text_lo = b["orig_vma"]
            text_hi = b["orig_data_va"] if b["orig_data_va"] else (b["orig_vma"] + b["raw_size"])
            for ln in out.splitlines():
                p = ln.split()
                if len(p) == 3 and p[1] in ("T", "W"):
                    va = int(p[0], 16)
                    nm = p[2]
                    if nm.startswith(".") or nm.startswith("__sn64"):
                        continue
                    if text_lo <= va < text_hi:
                        key = (b["entry_idx"], va, nm)
                        if key not in fn_seen:
                            fn_seen.add(key)
                            fn_rows.append(key)
        # Also include Slot 1 relocated entry address for enemy overlays
        if bname.startswith("ovl") and b["entry_idx"] >= 11:
            # Find entry function for this enemy overlay from ENEMY_ENTRY_MAP
            for suf, fn_nm in ENEMY_ENTRY_MAP.items():
                if fn_nm in defined_text_by_blob.get(bname, set()):
                    s0_va = ld_syms.get(f"g_em_slot0_{suf}_entry")
                    s1_va = ld_syms.get(f"g_em_slot1_{suf}_entry")
                    for v in (s0_va, s1_va):
                        if v is not None:
                            key = (1, v, fn_nm)  # reachable from ovl01 table fixups too
                            if key not in fn_seen:
                                fn_seen.add(key)
                                fn_rows.append(key)
                    break

    # Also add boot & ovl01 ASM functions (GTE, GSM, libultra ASM) from symbol_addrs.ld
    extra_asm_fns = [
        (0, "osGetCount"), (0, "__osDisableInt"), (0, "os_disable_interrupts"),
        (0, "__osRestoreInt"), (0, "os_enable_interrupts"), (0, "osInvalDCache"),
        (0, "osInvalICache"), (0, "osWritebackDCache"), (0, "osWritebackDCacheAll"),
        (0, "__osGetSR"), (0, "__osSetSR"), (0, "__osSetFpcCsr"), (0, "__osGetFpcCsr"),
        (0, "boot_set_cp0_sr_asm"), (0, "boot_init_fpu_asm"),
        (1, "gte_mul_matrix_asm"), (1, "gte_apply_matrix_lv_asm"),
        (1, "gte_mul_matrix0_asm"), (1, "gte_mul_matrix2_asm"),
        (1, "gte_transpose_matrix_asm"), (1, "gte_comp_matrix_asm"),
        (1, "gte_apply_matrix_sv_asm"), (1, "gte_apply_matrix_asm"),
        (1, "Gsm_RPE_Decoding"), (1, "Gsm_Long_Term_Synthesis_Filtering"),
        (1, "Short_term_synthesis_filtering"),
    ]
    for eid, nm in extra_asm_fns:
        va = ld_syms.get(nm)
        if va is not None:
            key = (eid, va, nm)
            if key not in fn_seen:
                fn_seen.add(key)
                fn_rows.append(key)

    # Also add mode overlay entry points into entry_idx=1 so k_task_mode_ovl_table in ovl01_data patches cleanly!
    mode_entries = [
        ("ovl02", 0x80180cd0, "mpeg_play_movie"),
        ("ovl03", 0x8015b030, "title_main"),
        ("ovl04", 0x8017b410, "saveui_main"),
        ("ovl05", 0x8017b4a4, "optui_main"),
        ("ovl07", 0x8016e880, "ending_main"),
        ("ovl10", 0x8017b410, "gameover_main"),
    ]
    # Verify actual function names at those VMAs from fn_rows
    by_blob_va = {(eid, va): nm for eid, va, nm in fn_rows}
    for bname, va, fallback_nm in mode_entries:
        eid = blob_by_name[bname]["entry_idx"]
        real_nm = by_blob_va.get((eid, va), fallback_nm)
        # Note: ovl04 and ovl10 both have entry at 0x8017b410!
        # We handle k_task_mode_ovl_table explicitly in pc_loader.c using seg_id!
        print(f"  Mode overlay {bname} (seg {eid}): 0x{va:08x} -> {real_nm}")

    fn_rows.sort()
    sha = hasher.hexdigest()

    # 4. Build data_symbols.S & fn_aliases.ld
    # Symbols defined in C (non-excluded TUs) or host HLE must NOT be emitted in data_symbols.S!
    # Wait: what about libultra TUs excluded in CMake? Their functions are defined by pc_hle_*.c,
    # while their globals (__osPiDevMgr, __osRunningThread, etc.) live in boot_data / boot_bss!
    # Any symbol in defined_data_c is defined as a C global in boot/zlib or boot/libultra/jdhuff/em_birkin_g3.
    # Let's check which defined_data_c live in excluded libultra TUs vs compiled C TUs!
    EXCLUDED_LIBULTRA = {
        "cosf.c", "sinf.c", "sprintf.c", "strlen.c", "xlitob.c", "memcpy.c",
        "ldiv.c", "lldiv.c", "strchr.c", "ldtob.c", "ldunscale.c", "xprintf.c",
        "proutsprintf.c", "assert.c",
        "createmesgqueue.c", "gettime.c", "jammesg.c", "recvmesg.c", "sendmesg.c",
        "virtualtophysical.c", "pigetcmdq.c", "vimgr.c", "viswapcontext.c",
        "initialize.c", "pimgr.c", "sptask.c", "sptaskstartgo.c", "sptaskyielded.c",
        "timerintr.c", "timerservicesinit.c", "settimer.c", "stoptimer.c",
        "controller.c", "contgetreaddata.c", "contstartreaddata.c", "packreaddata.c",
        "contramread.c", "contramwrite.c", "contpfs_rest.c", "motor.c",
        "pfsallocatefile.c", "pfschecker.c", "pfsfilestate.c", "pfsfreeblocks.c",
        "pfsgetstatus.c", "pfsinitpak.c", "pfsisplug.c", "pfsreadwritefile.c",
        "pfssearchfile.c", "crc.c", "idchecksum.c", "sumcalc.c",
        "createthread.c", "destroythread.c", "getthreadpri.c", "setthreadpri.c",
        "startthread.c", "stopthread.c", "thread.c", "yieldthread.c",
        "devmgr.c", "pidma.c", "epidma.c", "pirawdma.c", "epirawdma.c",
        "pirawread.c", "epirawread.c", "epirawwrite.c", "pigetstat.c", "piacs.c",
        "cartrominit.c", "leodiskinit.c", "leointerrupt.c", "leoresume.c", "leoabnormalresume.c",
        "si.c", "siacs.c", "sirawdma.c", "sirawread.c", "sirawwrite.c",
        "sp.c", "spgetstat.c", "sprawdma.c", "spsetpc.c", "spsetstat.c",
        "dpctr.c", "dpsetstat.c", "ai.c", "aisetfreq.c", "aisetnextbuf.c",
        "vi.c", "viblack.c", "vigetcurrcontext.c", "visetevent.c", "visetmode.c",
        "visetspecial.c", "visetxscale.c", "visetyscale.c", "viswapbuf.c",
        "seteventmesg.c", "setglobalintmask.c", "resetglobalintmask.c",
    }
    # Scan only COMPILED (non-excluded) C objects for defined data symbols
    compiled_defined_data = set()
    compiled_defined_text = set()
    for tu in tu_map:
        src = tu["src"]
        if src.startswith("src/boot/libultra/") and os.path.basename(src) in EXCLUDED_LIBULTRA:
            continue
        if src.startswith("src/boot/libgcc/"):
            continue
        rel = src.removeprefix("src/").removesuffix(".c") + ".o"
        obj = DECOMP / "build/matching" / rel
        if obj.exists():
            out = subprocess.check_output([NM_BIN, "-g", "--defined-only", str(obj)], env=NM_ENV, text=True)
            for ln in out.splitlines():
                p = ln.split()
                if len(p) == 3:
                    if p[1] in ("T", "W"):
                        compiled_defined_text.add(p[2])
                    elif p[1] in ("D", "B", "R", "G", "S", "C"):
                        compiled_defined_data.add(p[2])

    # Symbols provided by pc_hle_*.c (functions)
    hle_funcs = {
        "osGetCount", "__osDisableInt", "os_disable_interrupts", "__osRestoreInt",
        "os_enable_interrupts", "osInvalDCache", "osInvalICache", "osWritebackDCache",
        "osWritebackDCacheAll", "os_inval_dcache", "os_writeback_dcache", "call_66288", "__osGetSR", "__osSetSR",
        "__osSetFpcCsr", "__osGetFpcCsr", "osMapTLBRdb", "osUnmapTLBAll", "__osProbeTLB",
        "boot_set_cp0_sr_asm", "boot_init_fpu_asm",
        "__osEnqueueAndYield", "__osEnqueueThread", "__osPopThread", "__osDispatchThread",
        "__osCleanupThread", "__osDequeueThread", "__osExceptionPreamble",
        "osInitialize", "osVirtualToPhysical", "osCreateMesgQueue", "osSendMesg",
        "osRecvMesg", "osJamMesg", "osCreateThread", "osDestroyThread", "osStartThread",
        "osStopThread", "osYieldThread", "osGetThreadPri", "osSetThreadPri",
        "osSetEventMesg", "osSetIntMask", "__osSetGlobalIntMask", "__osResetGlobalIntMask",
        "osGetTime", "osSetTimer", "osStopTimer", "__osTimerServicesInit",
        "__osTimerInterrupt", "__osSetTimerIntr", "__osInsertTimer", "__osSetCompare",
        "osCreatePiManager", "osPiGetCmdQueue", "osPiGetStatus", "osPiStartDma",
        "osPiRawStartDma", "osPiRawReadIo", "__osPiRawStartDma", "__osPiCreateAccessQueue",
        "osEPiStartDma", "osEPiRawStartDma", "osEPiRawReadIo", "osEPiRawWriteIo",
        "osCartRomInit", "__osDevMgrMain", "osDriveRomInit",
        "osCreateViManager", "__osViInit", "__osViSwapContext", "__osViGetCurrentContext",
        "osViBlack", "osViSetEvent", "osViSetMode", "osViSetSpecialFeatures",
        "osViSetXScale", "osViSetYScale", "osViSwapBuffer", "osViGetCurrentFramebuffer",
        "osViGetNextFramebuffer", "osViGetStatus",
        "osSpTaskLoad", "osSpTaskStartGo", "osSpTaskYield", "osSpTaskYielded",
        "__osSpDeviceBusy", "__osSpRawStartDma", "__osSpSetPc", "__osSpSetStatus", "__osSpGetStatus",
        "osDpGetCounters", "osDpSetStatus", "osDpGetStatus",
        "osAiGetLength", "osAiGetStatus", "osAiSetFrequency", "osAiSetNextBuffer",
        "osContInit", "osContStartReadData", "osContGetReadData", "osContStartQuery",
        "osContGetQuery", "__osPackReadData", "__osSiRawStartDma", "__osSiDeviceBusy",
        "__osSiRawReadIo", "__osSiRawWriteIo", "__osSiCreateAccessQueue", "__osSiGetAccess", "__osSiRelAccess",
        "osMotorInit", "osMotorStart", "osMotorStop", "__osMotorAccess",
        "__osContRamRead", "__osContRamWrite", "__osContAddressCrc", "__osContDataCrc",
        "osPfsInitPak", "osPfsChecker", "osPfsFindFile", "osPfsAllocateFile",
        "osPfsDeleteFile", "osPfsFileState", "osPfsFreeBlocks", "osPfsReadWriteFile",
        "osPfsIsPlug", "osPfsRepairId", "__osPfsSelectBank", "__osPfsGetStatus",
        "__osGetId", "__osCheckId", "__osCheckPackId", "__osRepairPackId",
        "__osPfsRWInode", "__osSumcalc", "__osIdCheckSum",
        "gte_mul_matrix_asm", "gte_apply_matrix_lv_asm", "gte_mul_matrix0_asm",
        "gte_mul_matrix2_asm", "func_8004249c", "gte_transpose_matrix_asm",
        "gte_comp_matrix_asm", "gte_apply_matrix_sv_asm", "gte_apply_matrix_asm",
        "Gsm_RPE_Decoding", "Gsm_Long_Term_Synthesis_Filtering", "Short_term_synthesis_filtering",
        "speech_player_assign_id",
        "dcache_create_dirty_range", "auddma_callback_fn", "msx_hw_ucode",
    }

    skip_data = compiled_defined_text | compiled_defined_data | hle_funcs | HOST_STDLIB_FUNCS

    # Map boot & ovl01 .text VAs -> canonical ELF function name (so code aliases in
    # symbol_addrs.ld like c_memcpy, zcalloc, k_doortrans_task_entry become fn_aliases.ld
    # instead of non-executable guest VA binds in data_symbols.S!)
    UCODE_TEXT_LABELS = {
        "gspF5Rogue_ucode_start", "k_rsp_boot_ucode_start",
        "asys_Sample", "k_rsp_boot_ucode_end",
        "k_rsp_ucode_main3d_text", "k_rsp_ucode_overlay2d_text",
        "aspF5MusyxTextStart",
    }
    va_to_fn = {}
    for eid, va, fn_nm in fn_rows:
        if eid in (0, 1) and va not in va_to_fn:
            va_to_fn[va] = fn_nm

    data_binds = []
    fn_aliases = []
    blob_data_syms = collections.defaultdict(list)  # entry_idx -> [(orig_va, name)]

    for nm, va in sorted(ld_syms.items()):
        # Handle 56 enemy slot entry symbols -> fn_aliases.ld!
        m_em = re.match(r"^g_em_slot[01]_(\w+)_entry$", nm)
        if m_em:
            suf = m_em.group(1)
            fn_aliases.append((nm, ENEMY_ENTRY_MAP[suf], va))
            continue

        if nm in skip_data:
            continue

        # Also skip any non-compiled text symbol from an excluded libultra TU that isn't data
        if nm in all_defined_text and nm not in UCODE_TEXT_LABELS:
            continue

        # Never emit a boot/ovl01 .text code address as a data symbol!
        in_boot_text = (0x80000400 <= va < 0x80011860)
        in_ovl01_text = (0x80018a80 <= va < 0x800b6a90)
        if (in_boot_text or in_ovl01_text) and nm not in UCODE_TEXT_LABELS:
            target_fn = va_to_fn.get(va)
            if target_fn and target_fn != nm:
                fn_aliases.append((nm, target_fn, va))
            continue

        # Determine if this symbol belongs to an overlay's .data section
        bind_va = va
        owner_eid = None
        if va < 0x80018a80:
            owner_eid = 0
        elif va < 0x8015b030:
            owner_eid = 1
        elif nm in FIXED_NATIVE_SYMS:
            owner_eid = None
        elif nm in OVL02_SHARED_DATA_SYMS:
            b = blob_by_name["ovl02"]
            owner_eid = b["entry_idx"]
            bind_va = b["pc_data_va"] + (va - b["orig_data_va"])
        else:
            owners = sorted(b for b in sym_ref_blobs.get(nm, set()) if b not in ("boot", "ovl01"))
            if len(owners) == 1:
                b = blob_by_name[owners[0]]
                if b["orig_data_va"] and b["orig_data_va"] <= va < b["orig_vma"] + b["raw_size"]:
                    owner_eid = b["entry_idx"]
                    bind_va = b["pc_data_va"] + (va - b["orig_data_va"])
            elif 0x80160410 <= va < 0x80161cf0:
                owner_eid = 3  # ovl03 stays native

        if owner_eid is not None:
            b_obj = next((bb for bb in blobs if bb["entry_idx"] == owner_eid), None)
            if b_obj and b_obj["orig_data_va"] and b_obj["orig_data_va"] <= va < b_obj["orig_data_va"] + b_obj["data_size"]:
                blob_data_syms[owner_eid].append((va, nm))

        if nm in LE_SUBWORD_LOW_ALIASES:
            bind_va = bind_va & ~3

        data_binds.append((nm, bind_va))

    # Add required RS/IJIM substrate compatibility aliases in data_symbols.S
    emitted = {nm for nm, _ in data_binds}
    substrate_binds = [
        ("os_run_queue", 0x80012948),
        ("os_running_thread", 0x80012950),
        ("msgq_ptr_slot", 0x80012940),
        ("__osThreadTail", 0x80012940),
        ("__osFaultedThread", 0x80012954),
        ("osMemSize", 0x80000318),
        ("osTvType", 0x80000300),
    ] + sorted(RE2_MMIO_BINDS.items())
    for nm, va in substrate_binds:
        if nm not in emitted and nm not in skip_data:
            data_binds.append((nm, va))
            emitted.add(nm)

    data_binds.sort(key=lambda x: (x[1], x[0]))

    # 5. Generate typed static data layout spans for all blobs with .data
    all_spans = []
    for b in blobs:
        if b["data_size"] == 0:
            continue
        bin_path = DECOMP / "build/bin" / f"{b['name']}.bin"
        if not bin_path.exists():
            continue
        raw_blob = bin_path.read_bytes()
        data_off = b["orig_data_va"] - b["orig_vma"]
        data_bytes = raw_blob[data_off : data_off + b["data_size"]]
        valid_fn_vas = {va for (eid, va, _) in fn_rows if eid in (0, 1, b["entry_idx"])}
        spans = build_blob_layout(b["entry_idx"], b["orig_data_va"], data_bytes,
                                  blob_data_syms.get(b["entry_idx"], []), ext_widths, valid_fn_vas)
        covered = sum(s[1] for s in spans)
        assert covered == b["data_size"], f"{b['name']}: covered {covered} != {b['data_size']}"
        # Build-time guard: zero non-explicitly-locked function pointer words may have elem != 4
        explicit_ranges = EXPLICIT_SPANS.get(b["entry_idx"], [])
        for s_va, s_sz, s_w, _ in spans:
            if s_w != 4:
                s_off = s_va - b["orig_data_va"]
                for o in range((s_off + 3) & ~3, s_off + s_sz - 3, 4):
                    w = struct.unpack_from(">I", data_bytes, o)[0]
                    va_w = b["orig_data_va"] + o
                    if w in valid_fn_vas and not any(ea <= va_w < ea + esz for ea, esz, _ in explicit_ranges):
                        raise AssertionError(f"{b['name']}: fnptr 0x{w:08x} at 0x{va_w:08x} fell in elem={s_w} span!")
        all_spans.extend(spans)

    # 6. Write outputs
    # 6a. pc_port/src/data_symbols.S
    with open(PCPORT / "src/data_symbols.S", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — DO NOT EDIT.\n")
        f.write(f" * RE2 guest VA mirror absolute symbol bindings ({len(data_binds)} symbols). */\n")
        f.write("#ifndef _WIN32\n.section .note.GNU-stack,\"\",@progbits\n#endif\n\n")
        for nm, va in data_binds:
            f.write(f".globl {nm}\n.set {nm}, 0x{va:08x}\n")

    # 6b. pc_port/src/fn_aliases.ld
    with open(PCPORT / "src/fn_aliases.ld", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — RE2 fn aliases */\n")
        for nm, target, va in sorted(fn_aliases):
            f.write(f"PROVIDE({nm} = {target}); /* 0x{va:08x} */\n")

    # 6c. pc_port/src/loader/pc_embedded_meta.c
    with open(PCPORT / "src/loader/pc_embedded_meta.c", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — DO NOT EDIT.\n")
        f.write(" * Metadata-only (ZERO retail ROM code/data bytes embedded).\n")
        f.write(f" * blobs={len(blobs)} fns={len(fn_rows)} sha256={sha}. */\n")
        f.write('#include "pc_loader.h"\n\n')
        f.write(f'const char pc_embedded_elf_sha256[] = "{sha}";\n\n')
        f.write("const pc_re2_blob_t pc_re2_blobs[] = {\n")
        for b in blobs:
            f.write(
                f'  {{{b["entry_idx"]}, 0x{b["rom_off"]:08x}u, 0x{b["comp_size"]:08x}u, '
                f'0x{b["raw_size"]:08x}u, 0x{b["orig_vma"]:08x}u, 0x{b["orig_data_va"]:08x}u, '
                f'0x{b["data_size"]:08x}u, 0x{b["pc_data_va"]:08x}u, 0x{b["bss_va"]:08x}u, '
                f'0x{b["bss_size"]:08x}u, "{b["name"]}"}},\n'
            )
        f.write("};\n")
        f.write(f"const unsigned int pc_re2_blobs_count = {len(blobs)}u;\n\n")
        f.write("const pc_re2_fn_t pc_re2_fns[] = {\n")
        for eid, va, nm in fn_rows:
            f.write(f'  {{0x{va:08x}u, {eid}, "{nm}"}},\n')
        f.write("};\n")
        f.write(f"const unsigned int pc_re2_fns_count = {len(fn_rows)}u;\n")

    # 6d. pc_port/src/loader/pc_data_layout_table.c
    with open(PCPORT / "src/loader/pc_data_layout_table.c", "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_re2_meta.py — DO NOT EDIT.\n")
        f.write(f" * Typed endianness spans ({len(all_spans)} spans across {len(blobs)} blobs). */\n")
        f.write('#include "pc_loader.h"\n\n')
        f.write("const pc_data_span_t g_pc_data_layout[] = {\n")
        for va, sz, w, eid in all_spans:
            f.write(f"  {{0x{va:08x}u, 0x{sz:x}u, {w}u, {eid}}},\n")
        f.write("};\n")
        f.write(f"const size_t g_pc_data_layout_count = {len(all_spans)}u;\n")

    print(f"gen_re2_meta: blobs={len(blobs)}, fns={len(fn_rows)}, data_binds={len(data_binds)}, "
          f"fn_aliases={len(fn_aliases)}, layout_spans={len(all_spans)}, "
          f"pc_ovl_data_end=0x{pc_ovl_data_cursor:08x}")


if __name__ == "__main__":
    main()
