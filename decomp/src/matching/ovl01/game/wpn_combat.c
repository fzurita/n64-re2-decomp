/* Merged Pure-C TU: ovl01/game/ovl01_mod_171 (24 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s16 mat3[3][3];
    u8 pad_0x1A[2];
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
    s16 f_0x28;
    s16 f_0x2A;
    s16 f_0x2C;
    u8 pad_0x2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 f_0x14;
        } u;
    } m38;
    s32 f_0x58;
    s16 f_0x5C;
    u8 pad_0x5E[2];
    s32 f_0x60;
    void *f_0x64;
    u8 pad_0x68[0x40];
    s32 f_0xA8;
    s32 f_0xAC;
    u8 pad_0xB0[4];
    s32 f_0xB4;
    u8 pad_0xB8[4];
    s32 f_0xBC;
    u8 pad_0xC0[8];
    s32 f_0xC8;
    s32 f_0xCC;
    u8 pad_0xD0[0x40];
    u8 f_0x110;
    u8 pad_0x111[0x1B];
    s32 f_0x12C;
    u8 pad_0x130[0x48];
} Part5A3D0;
typedef struct {
    u8 pad_0[8];
    u8 f_0x8;
    u8 pad_9[0x19A];
    u8 f_0x1A3;
    u8 pad_1A4[6];
    u16 f_0x1AA;
    u8 pad_1AC[0x70];
    u32 f_0x21C;
    u32 f_0x220;
    u8 pad_224[0x10];
    Part5A3D0 *f_0x234;
} Obj5A3D0;
typedef struct {
    u8 pad_0[0x18274];
    Part5A3D0 *f_18274;
} SysC76B0;
typedef struct {
    u8 pad_0[0x4C];
    void *f_0x4C;
    u8 pad_50[0x58];
} Work5A3D0;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
} ModelHdr;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad1[0x1AA - 9];
    u16 f1aa;
    u8 pad2[0x234 - 0x1AC];
    u8 *f234;
} S5a770Arg;
typedef struct {
    u32 f00;
    u8 pad0[0x1C - 4];
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad1[0x64 - 0x28];
    void *f64;
    u8 pad2[0x12C - 0x68];
    void *f12c;
} S5a770Sub;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
} S5a770Glob;
typedef struct {
    s32 f0;
    u8 pad4[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x3C];
    void *f64;
    u8 pad68[0xB6];
    s16 f11E;
    u8 pad120[0xC];
    void *f12C;
    u8 pad130[0x48];
} Elem5a804;
typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0xD00];
    Elem5a804 elems[2];
} Sub5a804;
typedef struct {
    u8 pad[0x234];
    Sub5a804 *f234;
} Arg5a804;
typedef struct {
    s32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0xC4];
    void *f12C;
    u8 f130;
    u8 pad131[0x47];
    s32 f178;
    u8 pad17C[0x18];
    s32 f194;
    s32 f198;
    s32 f19C;
    u8 pad1A0[0x3C];
    void *f1DC;
    u8 pad1E0[0xC4];
    void *f2A4;
    u8 pad2A8[0x48];
} Elem2F0;
typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0xD00];
    Elem2F0 elems[6];
} Base5a868;
typedef struct {
    u8 pad0[0x234];
    Base5a868 *f234;
} Arg5a868;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    s32 status;
    u8 reserved_a[4];
    union {
        Mat32 raw;
        struct {
            s32 rot_words[5];
            s32 trans_x;
            s32 trans_y;
            s32 trans_z;
        } mtx;
    } local;
    u8 reserved_b[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_c[6];
    void *mesh_ptr;
    u8 reserved_d[0xA9];
    s8 spin_phase;
    s8 spin_active;
    u8 reserved_e[9];
    s16 spin_angle;
    s16 spin_speed;
    u8 reserved_f[0xC];
    void *parent_ptr;
} WpnPartState;
typedef struct {
    u8 reserved_a[0x1028];
    u8 base_part[0x38];
    u8 mesh_data[0x720];
    WpnPartState left_part;
    u8 reserved_b[0x4B0];
    WpnPartState right_part;
} WpnModelBank;
typedef struct {
    s32 f0;
    u8 pad4[4];
    Mat32 mat;
    s32 f28; /* wait: 8 + 32 = 0x28 */
} Dummy;
typedef struct {
    s32 f0;
    u8 pad4[4];
    Mat32 f8;
    u8 pad28[0x30];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    void *f64;
    u8 pad68[0xA9];
    s8 f111;
    s8 f112;
    u8 pad113[9];
    s16 f11C;
    s16 f11E;
    u8 pad120[0xC];
    void *f12C;
} Slot5aa30;
typedef struct {
    u8 pad[0x19A76];
    u8 f19a76;
} S5ab10;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part178;
typedef struct {
    u32 f0;
    s32 f4;
    u8 f8;
    u8 pad9[7];
    u8 f10[0x18];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0xA];
    u16 f136;
    u8 pad138[0x72];
    u16 f1AA;
    u8 pad1AC[0x41];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part178 *f234;
    u8 pad238[0x25];
    u8 f25D;
    u8 pad25E[0xE];
    u16 f26C;
    s8 f26E;
    u8 f26F;
    u8 pad270[0x18];
    u8 f288;
    u8 f289;
    s16 f28A;
    u8 pad28C[0xC];
    s32 f298;
} Obj5A;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4[4];
    u16 f8;
    u16 fA;
    u8 fC[6];
    u16 f12;
    u8 f14[6];
    u16 f1A;
} AtkEntry;
typedef struct {
    u8 f0;
    u8 f1;
} SeqPair;
typedef struct {
    AtkEntry *f0;
    SeqPair *f4;
} AtkArg2;
typedef struct {
    u32 f0;
    u32 f4;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
} DmgEntry;
typedef struct {
    u8 pad0[0x1828C];
    Obj5A **f1828C;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0;
typedef struct {
    u8 pad_0[0x8];
    s16 f_0x8;
    s16 f_0xA;
    s16 f_0xC;
    s16 f_0xE;
    s16 f_0x10;
    s16 f_0x12;
} Struct5B4D8;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef union {
    SVECTOR vec;
    struct {
        s32 xy;
        s32 zp;
    } pair;
} SvecUnion;
typedef struct {
    u8 pad_0[0x18];
    s32 x;
    s32 y;
    s32 z;
} Obj5B69C_1;
typedef struct {
    s16 f_0x0;
    s16 f_0x2;
    u16 f_0x4;
    s16 f_0x6;
} Obj5B69C_2;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u12;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    s16 d;
} Box5B930;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR_u13;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x124];
} Part178_u13;
typedef struct Obj5bc04 Obj5bc04;
struct Obj5bc04 {
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x7E];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part178_u13 *f234;
    u8 pad238[0x18];
    Obj5bc04 *f250;
    u8 pad254[9];
    u8 f25D;
};
typedef struct {
    u8 pad0[0x1828C];
    Obj5bc04 **end;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0_u13;
typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08;
    u8 pad09[0x23];
    s32 f2C;
    u8 pad30[0x24A];
    s16 f27A;
} Obj5bdf4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u15;
typedef struct {
    u16 vx;
    u16 pad0;
    u16 vy;
    u16 pad1;
} Out5bea0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} Tbl6;
typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08[0x20];
    u16 f28;
    u16 f2A;
    u16 f2C;
    u8 pad2E[0xA];
    u8 f38[0x20];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[0xB3];
    u8 f111;
    u8 f112;
    u8 pad113[9];
    s16 f11C;
    s16 f11E;
    u8 pad120[0x58];
} Part178_u15;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x5D];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x88];
    u8 *f234;
    u8 pad238[0x26];
    u16 f25E;
} Arg5bea0;
typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08[0x20];
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    s16 f58;
    u8 pad5A[0xB7];
    s8 f111;
    u8 pad112[10];
    s16 f11C;
    u16 f11E;
    u8 pad120[0x58];
} Part178_u16;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x88];
    u8 *f234;
} Arg5c03c;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
} SVECTOR_u21;
typedef struct {
    u8 pad0[8];
    u8 f8[0x30];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[6];
    u16 f56;
} Sub5c3e8;
typedef struct {
    u8 pad0[0x14];
    u8 f14[0x52];
    u16 f66;
    u8 pad68[0x140];
    u16 f1A8;
    u8 pad1AA[0x8A];
    Sub5c3e8 *f234;
} Obj5c3e8;

extern s32 k_tag_weapon;
extern s32 k_tag_wep_tm3;
extern u32 g_arena_asset_work_buf;
extern s16 k_gte_identity_rot3x3[3][3];
extern s32 *k_wpn_model_rom_id_ptrs[];
extern s32 *k_wpn_tex_set_id_ptrs[];
extern u32 *k_wpn_anim_delta_id_ptrs[];
extern u32 *k_wpn_anim_chunk_id_ptrs[];
extern void (*k_wpn_post_load_init_table[])(Obj5A3D0 *);
extern u32 g_wpn_emd_area_overflow_bytes;
extern s32 g_wpn_loaded_part_count;
extern S5a770Glob g_wpn_aim_frame_params;
extern u8 g_wpn_loaded_part_count_u8;
extern DmgEntry *g_wpn_em_dmg_table_ptrs[];
extern u8 k_wpn_hit_zone_priority_table[];
extern s16 k_wpn_aim_elevation_limits[][4];
extern s8 k_wpn_char_height_group_table[];
extern u8 k_wpn_eject_part_type_table[];
extern Tbl6 k_wpn_eject_part_motion_table[];
extern u16 k_wpn_grenade_break_angles[];
extern s32 k_wpn_knife_state_table;

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern u32 rom_load_delta_stream(u16, u32);
extern u32 rom_load_chunk_table(u16, u32);
extern void mdlutil_fixup_model_ptrs(void *);
extern void t64rq_unregister_tex_range(void *, void *, void *);
extern void *t64rq_load_texture_set(void *, s32 *, s32 *, s32, s32);
extern void t64rq_validate_mesh_tex_ids(Work5A3D0 *, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern u32 gte_sqrt_u32(s32);
extern void gte_mul_matrix0_asm(MATRIX *, MATRIX *, MATRIX *);
extern void gte_mtx_mul_inplace(void *, void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern void esp_spawn_basic(u32, s32, void *, SVECTOR_u21 *);
s32 wpn_get_vertical_hit_band(Struct5B4D8 *arg0, u8 arg1, s32 *arg2, s32 *arg3);
s32 wpn_test_obb_hit_entity(s32 arg0, Obj5B69C_1 *arg1, Obj5B69C_2 *arg2);

void wpn_load_model_and_anim(Obj5A3D0 *arg0) {
    extern SysC76B0 g_game_state;
    extern MATRIX k_gte_identity_mtx;

    Work5A3D0 work;
    s32 spC0;
    s32 spC4;
    u8 *buf_start;
    Part5A3D0 *p;
    Part5A3D0 *base;
    u8 *buf;
    u8 *buf_alt;
    ModelHdr *hdr;
    s32 idx;
    s32 kind;
    s32 id2;
    s32 n_parts;
    s32 model_off;
    u8 part_no;
    s32 i, j;

    u16 flg;
    p = g_game_state.f_18274;
    flg = arg0->f_0x1AA;
    base = p;
    buf_start = buf = (u8 *)base + 0x1D60;
    idx = flg & 0xFFF;
    kind = arg0->f_0x8;
    if (idx >= 0x14) {
        idx = 0;
        arg0->f_0x1AA = flg & 0xF000;
    }
    buf_alt = (u8 *)base + 0x3D60;
    t64rq_unregister_tex_range(buf, buf_alt, &k_tag_weapon);

    id2 = k_wpn_tex_set_id_ptrs[kind][idx];
    spC0 = 0;
    spC4 = 0;
    if (id2 >= 0) {
        buf = t64rq_load_texture_set(buf, &spC0, &spC4, id2, 0);
    }
    if ((u32)(buf - buf_start) < 0x2000U) {
        buf = buf_alt;
    }

    hdr = (ModelHdr *)buf;
    buf += rom_archive_load_entry(k_wpn_model_rom_id_ptrs[kind][idx], buf, 0, &k_tag_wep_tm3);
    buf = (u8 *)(((u32)buf + 7) & ~7);
    mdlutil_fixup_model_ptrs(hdr);
    work.f_0x4C = hdr;
    t64rq_validate_mesh_tex_ids(&work, id2);

    n_parts = hdr->f_0x4;
    model_off = hdr->f_0x8;
    part_no = arg0->f_0x1A3;
    arg0->f_0x220 = (u32)buf;
    arg0->f_0x1A3 = part_no + n_parts;
    g_wpn_loaded_part_count = n_parts;

    buf = (u8 *)((rom_load_delta_stream((u16)k_wpn_anim_delta_id_ptrs[kind][idx], (u32)buf) + 7) & ~7);
    arg0->f_0x21C = (u32)buf;
    buf = (u8 *)((rom_load_chunk_table((u16)k_wpn_anim_chunk_id_ptrs[kind][idx], (u32)buf) + 7) & ~7);

    do {
        s16 *dst_row;
        s16 *src_row;

        p->f_0x64 = &k_gte_identity_mtx;
        p->f_0x12C = 0;
        p->f_0x28 = 0;
        p->f_0x1C = 0;
        p->f_0x2A = 0;
        p->f_0x20 = 0;
        p->f_0x2C = 0;
        p->f_0x24 = 0;
        p->m38.m = k_gte_identity_mtx;
        dst_row = &p->mat3[0][0];
        i = 2;
        src_row = &k_gte_identity_rot3x3[0][0];
        do {
            s16 *dst = dst_row;
            s16 *src;
            j = 2;
            src = src_row;
            do {
                *dst++ = *src++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        p->f_0xCC = -1;
        p->f_0x4 = 0;
        p->f_0x60 = 0x808080;
        p->f_0x58 = 0;
        p->f_0x5C = 0;
        p->f_0x0 = 0;
        p->f_0xC8 = model_off;
        model_off += 0x10;
        p->f_0x110 = part_no;
        part_no++;
        p->m38.u.f_0x14 = 0;
        p->f_0xB4 = 0;
        p->f_0xBC = 0;
        p->f_0xA8 = spC0;
        p->f_0xAC = spC4;
        p++;
    } while (--n_parts != 0);

    p = base;
    base = arg0->f_0x234 + 11;
    base->f_0xA8 = p->f_0xA8;
    base->f_0xC8 = p->f_0xC8;
    base->f_0xB4 = p->f_0xB4;
    base->f_0xBC = p->f_0xBC;
    base->f_0xA8 = p->f_0xA8;
    base->f_0xAC = p->f_0xAC;

    k_wpn_post_load_init_table[arg0->f_0x1AA & 0xFFF](arg0);
    if (g_arena_asset_work_buf + 0x3B800 < (u32)buf) {
        u32 c = 0x3B800;
        g_wpn_emd_area_overflow_bytes = ((u32)buf - c) - g_arena_asset_work_buf;
    }
}

void wpn_init_default_noop(void) {

}

void wpn_init_handgun_mag(S5a770Arg *arg0) {
    u8 *base = arg0->f234;
    u8 id = arg0->f08;
    void *p1028 = base + 0x1028;
    S5a770Sub *sub = (S5a770Sub *)(base + 0x1780);

    if (id & 1) {
        sub = (S5a770Sub *)(base + 0x1D60);
    }
    if (id == 0xE) {
        sub = (S5a770Sub *)((u8 *)sub + 0x178);
    }
    sub->f64 = base + 0x1060;
    sub->f00 = 0;
    sub->f12c = p1028;
    sub->f1c = 0;
    sub->f20 = 0x96;
    sub->f24 = 0;
    if ((arg0->f1aa & 0xFFF) == 2) {
        S5a770Glob *g = &g_wpn_aim_frame_params;
        u8 id2;
        g->f03 |= 0x80;
        id2 = arg0->f08;
        if (id2 == 8 || id2 == 0xA) {
            g->f03 = 3;
        }
    }
}

void wpn_init_grenade_launcher(Arg5a804 *arg0) {
    Sub5a804 *sub = arg0->f234;
    Elem5a804 *e = &sub->elems[0];

    e->f0 = 1;
    e->f64 = sub->f1060;
    e->f12C = sub->f1028;
    e->f24 = 0;
    e->f1C = 0x40;
    e->f20 = 0x3C0;
    e->f11E = 0xFF;

    e = &sub->elems[1];
    e->f0 = 0;
    e->f1C = 0x87;
    e->f64 = sub->f1060;
    e->f12C = sub->f1028;
    e->f20 = 0x1C3;
    e->f24 = 0;
}

void wpn_init_bowgun_bolts(Arg5a868 *arg0) {
    Base5a868 *b = arg0->f234;
    Elem2F0 *e;
    void *p1060 = b->f1060;
    void *p1028 = b->f1028;

    e = &b->elems[0];
    e->f00 = 0;
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 0;
    e->f130 = 0xFF;
    e->f178 = 0;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[1];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = -200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[2];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[3];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 0;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[4];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = -200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[5];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;
}

void wpn_init_smg_or_flamethrower(void *arg0) {
    WpnModelBank *bank;
    WpnPartState *part;
    u8 *p1028;

    bank = *(WpnModelBank **)((s8 *)(arg0) + (0x234));
    part = &bank->left_part;
    p1028 = bank->base_part;
    if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
        part = &bank->right_part;
    }
    part->mesh_ptr = bank->mesh_data;
    part->status = 0;
    part->parent_ptr = p1028;
    part->local.mtx.trans_x = 0;
    part->local.mtx.trans_y = 0x96;
    part->local.mtx.trans_z = 0;
    if (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) == 0x10) {
        part->local.mtx.trans_y = 0x190;
        part->local.mtx.trans_x = -0xC8;
    }
}

void wpn_init_gatling_barrel(void *arg0) {
    extern Mat32 k_gte_identity_mtx;

    WpnModelBank *bank;
    u8 *base_part;
    WpnPartState *part;

    bank = *(WpnModelBank **)((s8 *)arg0 + 0x234);
    part = &bank->left_part;
    bank->left_part.local.raw = k_gte_identity_mtx;
    base_part = bank->base_part;
    if ((*(u8 *)((s8 *)arg0 + 8)) & 1) {
        part = &bank->right_part;
        part->local.mtx.trans_x = -0xD6;
        part->local.mtx.trans_y = 0x188;
        part->local.mtx.trans_z = 0;
    } else {
        part->local.mtx.trans_x = -0xC5;
        part->local.mtx.trans_y = 0x18B;
        part->local.mtx.trans_z = -1;
    }
    part->status = 1;
    part->spin_angle = 0;
    part->spin_phase = 0;
    part->spin_active = 0;
    part->spin_speed = 0;
    part->mesh_ptr = base_part + 0x38;
    part->parent_ptr = base_part;
    part->rot_x = 0;
    part->rot_y = 0;
    part->rot_z = 0;
}

void wpn_unload_parts(void *arg0) {
    (*(u8 *)((s8 *)(arg0) + (0x1A3))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x1A3))) - g_wpn_loaded_part_count_u8);
}

void wpn_reset_hit_seq(void *arg0, void *arg1) {
    extern S5ab10 g_game_state;

    if (g_game_state.f19a76 != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x289))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x288))) = (u8) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (4)))) + (1)));
    }
}

s32 wpn_check_hit_enemies(Obj5A *arg0, u32 arg1, AtkArg2 *arg2) {
    extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
    extern GlobalC76B0 g_game_state;
    extern Obj5A *g_enemy_ptr_list[];

    GlobalC76B0 *g = &g_game_state;
    s32 sp10[3];
    s32 sp20[3];
    s32 min_y;
    s32 max_y;
    s32 best_hit;
    Obj5A **ptr;
    DmgEntry *dmg;
    DmgEntry *best_dmg;
    u32 best_dist;
    u32 best_part;
    s32 saved_136;
    s32 *src_pos;
    Obj5A *best;
    u32 part;

    best_dist = 0x7FFFFFFF;
    best_hit = 0;
    best = NULL;

    if (g->f19A76 == 0) {
        return (s32)best;
    }

    if (arg0->f288 == 0) {
        arg0->f289++;
        arg0->f288 = arg2->f4[arg0->f289].f1;
    }
    {
        u32 idx = arg2->f4[arg0->f289].f0;
        if (idx == 0xFF) {
            arg0->f288--;
            return 0;
        }
        if (idx == 0xFE) {
            arg0->f289 = 0;
            arg0->f288 = arg2->f4[0].f1;
            idx = arg2->f4[arg0->f289].f0;
            if (idx == 0xFF) {
                return 0;
            }
        }
        if (arg0->f288 == 0xFF) {
            return 0;
        }

        ptr = g_enemy_ptr_list;
        {
            AtkEntry *atk = &arg2->f0[idx];
            src_pos = &arg0->f234[arg0->f25D].f4C;
            do {
                Obj5A *e = *ptr;
                if (!(e->f0 & 1) || e->f26F != 0) {
                    ptr++;
                    continue;
                }
                if (e->f1F2 < 0) {
                    ptr++;
                    continue;
                }
                {
                    s32 hit;
                    s32 dy;
                    s32 mask;
                    s32 off;
                    s32 row;
                    s32 flag8;
                    s32 step;
                    u32 range;

                    if ((e->f1AA & 0xC000) ||
                        (sp10[0] = e->f120,
                         sp10[1] = e->f234[e->f25D].f50,
                         sp10[2] = e->f128,
                         sca_raycast_los(src_pos, sp10, 0x80, 1) != 0)) {
                        ptr++;
                        continue;
                    }
                    hit = 0;

                    saved_136 = e->f136;
                    off = saved_136 >> 2;
                    atk->fA += off;
                    atk->f12 += off;
                    atk->f1A += off;
                    atk->f8 += e->f28A >> 2;

                    sp20[0] = e->f28;
                    sp20[2] = e->f30;
                    e->f28 = e->f120;
                    e->f30 = e->f128;
                    e->f26C &= 0xFF00;

                    dmg = g_wpn_em_dmg_table_ptrs[e->f8 - 0x10];
                    dmg += (arg1 >> 16);
                    dy = e->f2C - arg0->f2C;
                    mask = (e->f0 >> 26) & 7;

                    if (mask != 0) {
                        if (atk->f1 != 0) {
                            step = wpn_get_vertical_hit_band(dmg, atk->f1, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->f1 & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (wpn_test_obb_hit_entity(arg0->f10, e->f10, atk->f4) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    k = base + 2;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                    k = base + 1;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                    v = k_wpn_hit_zone_priority_table[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                }
                            }
                        }
                        if (atk->f2 != 0) {
                            step = wpn_get_vertical_hit_band(dmg, atk->f2, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->f2 & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (wpn_test_obb_hit_entity(arg0->f10, e->f10, atk->fC) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    hit = 0;
                                    k = base + 2;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                    k = base + 1;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                    v = k_wpn_hit_zone_priority_table[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                }
                            }
                        }
                        if (atk->f3 != 0) {
                            step = wpn_get_vertical_hit_band(dmg, atk->f3, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->f3 & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (wpn_test_obb_hit_entity(arg0->f10, e->f10, atk->f14) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    hit = 0;
                                    k = base + 2;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                    k = base + 1;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                    v = k_wpn_hit_zone_priority_table[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                }
                            }
                        }
                        e->f26C |= hit;
                        if (hit != 0) {
                            s32 dx = arg0->f28 - e->f28;
                            s32 dz = arg0->f30 - e->f30;
                            u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
                            if (dist < best_dist) {
                                best = e;
                                best_dist = dist;
                                best_hit = hit;
                                best_part = part;
                                best_dmg = dmg;
                            }
                        }
                    }

                    off = saved_136 >> 2;
                    atk->fA -= off;
                    atk->f12 -= off;
                    atk->f1A -= off;
                    atk->f8 -= e->f28A >> 2;
                    e->f28 = sp20[0];
                    ptr++;
                    e->f30 = sp20[2];
                }
            } while (ptr != g->f1828C);
        }
    }

    arg0->f288--;
    if (arg1 & 0x8000) {
        return (s32)best;
    }
    if (best != NULL) {
        u32 t = best_hit & 2;
        s32 zone = (t != 0);
        s32 ang;
        s32 old_f4;
        if (best_hit & 4) {
            zone = 2;
        }
        old_f4 = best->f4;
        best->f1F2 -= (best_dmg->f0 >> (zone * 10)) & 0x3FF;
        best->f4 = 0x02000000;
        best->f298 = old_f4;
        if (best->f1F2 < 0) {
            best->f4 = 0x03000000;
        }
        if (best_part == 0) {
            best->f1EF -= (best_dmg->f4 >> (zone * 3)) & 7;
            if (best->f1EF < 0) {
                best->f1EF = -1;
            }
        }
        if (best_part == 1) {
            best->f1EE -= (best_dmg->f4 >> (zone * 3)) & 7;
            if (best->f1EE < 0) {
                best->f1EE = -1;
            }
        }
        if (best_part == 2) {
            best->f1ED -= (best_dmg->f4 >> (zone * 3)) & 7;
            if (best->f1ED < 0) {
                best->f1ED = -1;
            }
        }
        ang = actor_atan2_xz((s16)arg0->f28, (s16)arg0->f30, (s16)best->f28, (s16)best->f30);
        ang -= best->f66;
        if (((ang + 0x400) & 0xFFF) < 0x800) {
            best->f26C |= 0x20;
        }
        if (((ang + 0x600) & 0xFFF) < 0x400) {
            best->f26C |= 0x40;
        }
        if (((ang - 0x200) & 0xFFF) < 0x400) {
            best->f26C |= 0x80;
        }
        best->f26E = zone * 3 + best_part;
        ((s8 *)&best->f4)[1] = (arg1 >> 16) + 1;
        best->f26F &= 0x80;
        best->f26F |= (best_dmg->f4 >> (zone * 7 + 9)) & 0x7F;
        return part + 1;
    }
    return 0xFF;
}

s32 wpn_get_vertical_hit_band(Struct5B4D8 *arg0, u8 arg1, s32 *arg2, s32 *arg3) {
    s32 i = 0;
    s32 ret;

    while (!(arg1 & 1)) {
        arg1 >>= 1;
        i++;
    }
    switch (i) {
    case 0:
        ret = (arg0->f_0x10 - arg0->f_0x12) / 3;
        *arg2 = arg0->f_0x10 - ret * 2;
        *arg3 = arg0->f_0x12 - ret * 2;
        break;
    case 1:
        ret = (arg0->f_0x10 - arg0->f_0x12) / 3;
        *arg2 = arg0->f_0x10 - ret;
        *arg3 = arg0->f_0x12 - ret;
        break;
    case 2:
        ret = (arg0->f_0x10 - arg0->f_0x12) / 3;
        *arg2 = arg0->f_0x10;
        *arg3 = arg0->f_0x12;
        break;
    case 3:
        ret = (arg0->f_0xC - arg0->f_0xE) / 3;
        *arg2 = arg0->f_0xC;
        *arg3 = arg0->f_0xE;
        break;
    case 4:
        ret = (arg0->f_0x8 - arg0->f_0xA) / 3;
        *arg2 = arg0->f_0x8;
        *arg3 = arg0->f_0xA;
        break;
    case 5:
        ret = (arg0->f_0x8 - arg0->f_0xA) / 3;
        *arg2 = arg0->f_0x8 + ret;
        *arg3 = arg0->f_0xA + ret;
        break;
    case 6:
        ret = (arg0->f_0x8 - arg0->f_0xA) / 3;
        *arg2 = arg0->f_0x8 + ret * 2;
        *arg3 = arg0->f_0xA + ret * 2;
        break;
    }
    return ret;
}

s32 wpn_test_obb_hit_entity(s32 arg0, Obj5B69C_1 *arg1, Obj5B69C_2 *arg2) {
    extern void gte_comp_matrix_asm(s32, MATRIX *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(s32, SVECTOR *, SVECTOR *);
    extern MATRIX k_gte_identity_mtx;

    SvecUnion sv0;
    SVECTOR sv1, sv2;
    SVECTOR p0, p1, p2;
    MATRIX m0, m1;
    s32 base = arg0 + 4;
    u32 d;

    m0 = k_gte_identity_mtx;
    m0.t[0] = arg2->f_0x0;
    m0.t[1] = 0;
    m0.t[2] = -arg2->f_0x2 - arg2->f_0x6 * 4;
    gte_comp_matrix_asm(base, &m0, &m1);

    p0.vy = 0;
    p0.vx = m1.t[0] >> 2;
    p0.vz = m1.t[2] >> 2;

    sv0.vec.vx = arg2->f_0x4;
    sv0.pair.zp = 0;
    sv0.vec.vy = 0;
    gte_apply_matrix_sv_asm(base, &sv0.vec, &sv1);

    sv0.vec.vz = (u16)arg2->f_0x6 * 2;
    sv0.pair.xy = 0;
    sv0.vec.pad = 0;
    gte_apply_matrix_sv_asm(base, &sv0.vec, &sv2);

    p1.vy = 0;
    p2.vy = 0;
    p1.vx = p0.vx + sv1.vx;
    p1.vz = p0.vz + sv1.vz;
    p2.vx = p0.vx + sv2.vx;
    p2.vz = p0.vz + sv2.vz;

    d = (arg1->x >> 2) - p0.vx;
    p0.vx = d;
    p0.vy = d >> 16;
    p0.vz = (arg1->z >> 2) - p0.vz;

    d = (arg1->x >> 2) - p1.vx;
    p1.vx = d;
    p1.vy = d >> 16;
    p1.vz = (arg1->z >> 2) - p1.vz;

    d = (arg1->x >> 2) - p2.vx;
    p2.vx = d;
    p2.vy = d >> 16;
    p2.vz = (arg1->z >> 2) - p2.vz;

    m0.m[0][0] = sv1.vx;
    m0.m[0][1] = 0;
    m0.m[0][2] = sv1.vz;
    m0.m[1][0] = sv2.vx;
    m0.m[1][1] = 0;
    m0.m[1][2] = sv2.vz;

    m1.m[0][0] = p0.vx;
    m1.m[0][1] = p1.vx;
    m1.m[0][2] = p2.vx;
    m1.m[1][0] = 0;
    m1.m[1][1] = 0;
    m1.m[1][2] = 0;
    m1.m[2][0] = p0.vz;
    m1.m[2][1] = p1.vz;
    m1.m[2][2] = p2.vz;

    gte_mul_matrix0_asm(&m0, &m1, &m0);
    if ((m0.m[0][0] & 0x8000) != (m0.m[0][1] & 0x8000)) {
        if ((m0.m[1][0] & 0x8000) != (m0.m[1][2] & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

s32 wpn_test_obb_hit_pos(VECTOR *arg0, s16 arg1, VECTOR *arg2, Box5B930 *arg3) {
    extern void gte_rot_matrix_yxz(SVECTOR_u12 *, MATRIX *);
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u12 *, SVECTOR_u12 *);
    extern MATRIX k_gte_identity_mtx;

    SVECTOR_u12 tmp;
    SVECTOR_u12 u0;
    SVECTOR_u12 v0;
    SVECTOR_u12 v1;
    SVECTOR_u12 v2;
    SVECTOR_u12 v3;
    MATRIX m1;
    MATRIX m3;
    MATRIX m2;
    SVECTOR_u12 rot;
    s32 d;

    m1 = k_gte_identity_mtx;
    m1.t[0] = arg3->x;
    m1.t[1] = 0;
    m1.t[2] = -arg3->z - (arg3->d << 2);
    rot.vx = 0;
    rot.vy = arg1;
    rot.vz = 0;
    gte_rot_matrix_yxz(&rot, &m2);
    m2.t[0] = arg0->x;
    m2.t[1] = 0;
    m2.t[2] = arg0->z;
    gte_comp_matrix_asm(&m2, &m1, &m3);

    v1.vy = 0;
    v1.vx = m3.t[0] >> 2;
    v1.vz = m3.t[2] >> 2;

    tmp.vx = arg3->w;
    tmp.vy = 0;
    tmp.vz = 0;
    tmp.pad = 0;
    gte_apply_matrix_sv_asm(&m2, &tmp, &u0);

    tmp.vx = 0;
    tmp.vy = 0;
    tmp.vz = arg3->d << 1;
    tmp.pad = 0;
    gte_apply_matrix_sv_asm(&m2, &tmp, &v0);

    v2.vy = 0;
    v3.vy = 0;
    v2.vx = v1.vx + u0.vx;
    v2.vz = v1.vz + u0.vz;
    v3.vx = v1.vx + v0.vx;
    v3.vz = v1.vz + v0.vz;

    d = (arg2->x >> 2) - v1.vx;
    v1.vx = d;
    v1.vy = (u32)d >> 16;
    v1.vz = (arg2->z >> 2) - v1.vz;

    d = (arg2->x >> 2) - v2.vx;
    v2.vx = d;
    v2.vy = (u32)d >> 16;
    v2.vz = (arg2->z >> 2) - v2.vz;

    d = (arg2->x >> 2) - v3.vx;
    v3.vx = d;
    v3.vy = (u32)d >> 16;
    v3.vz = (arg2->z >> 2) - v3.vz;

    m1.m[0][0] = u0.vx;
    m1.m[0][1] = 0;
    m1.m[0][2] = u0.vz;
    m1.m[1][0] = v0.vx;
    m1.m[1][1] = 0;
    m1.m[1][2] = v0.vz;

    m3.m[0][0] = v1.vx;
    m3.m[0][1] = v2.vx;
    m3.m[0][2] = v3.vx;
    m3.m[1][0] = 0;
    m3.m[1][1] = 0;
    m3.m[1][2] = 0;
    m3.m[2][0] = v1.vz;
    m3.m[2][1] = v2.vz;
    m3.m[2][2] = v3.vz;

    gte_mul_matrix0_asm(&m1, &m3, &m1);

    if ((m1.m[0][0] & 0x8000) != (m1.m[0][1] & 0x8000)) {
        if ((m1.m[1][0] & 0x8000) != (m1.m[1][2] & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

s32 wpn_find_autoaim_target(Obj5bc04 *arg0, u32 arg1) {
    extern s32 sca_raycast_los(void *, VECTOR_u13 *, s32, s32);
    extern GlobalC76B0_u13 g_game_state;
    extern Obj5bc04 *g_enemy_ptr_list[];

    VECTOR_u13 vec;
    Obj5bc04 **p;
    Obj5bc04 *best1;
    Obj5bc04 *best2;
    u32 min1;
    u32 min2;

    min1 = 0x7FFFFFFF;
    best1 = NULL;
    min2 = 0x7FFFFFFF;
    best2 = NULL;
    if (g_game_state.f19A76 == 0) {
        arg0->f250 = arg0;
        return 0;
    }
    if (arg1 != 0) {
        min1 = arg1;
    }
    p = g_enemy_ptr_list;
    do {
        Obj5bc04 *cur = *p;
        if ((cur->flags & 1) && !(cur->f1AA & 0xC000)) {
            s32 dx = arg0->x - cur->x;
            s32 dz = arg0->z - cur->z;
            u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
            vec.vx = cur->f120;
            vec.vy = cur->f234[arg0->f25D].f50;
            vec.vz = cur->f128;
            if (cur->f1F2 >= 0) {
                if (sca_raycast_los(&arg0->f234[arg0->f25D].f4C, &vec, 0x80, 1) == 0) {
                    if (!(cur->f1AA & 0x2000)) {
                        if (dist < min1) {
                            min1 = dist;
                            best1 = cur;
                        }
                    } else {
                        if (dist < min2) {
                            min2 = dist;
                            best2 = cur;
                        }
                    }
                }
            }
        }
        do { p++; } while (0);
    } while (p != g_game_state.end);
    if (best1 != NULL) {
        arg0->f250 = best1;
    } else if (best2 != NULL) {
        arg0->f250 = best2;
    } else {
        arg0->f250 = arg0;
        return 0;
    }
    return 1;
}

void wpn_update_aim_elevation(Obj5bdf4 *arg0, s32 arg1, s16 arg2) {
    s32 v;
    arg0->f00 &= 0x1FFFFFFF;
    v = k_wpn_aim_elevation_limits[arg2 - 1][k_wpn_char_height_group_table[arg0->f08] + 2] + arg0->f2C;
    v *= arg0->f27A;
    v >>= 12;
    if (arg1 < v + k_wpn_aim_elevation_limits[arg2 - 1][0]) {
        arg0->f00 |= 0x80000000;
    } else if (arg1 > v + k_wpn_aim_elevation_limits[arg2 - 1][1]) {
        arg0->f00 |= 0x20000000;
    } else {
        arg0->f00 |= 0x40000000;
    }
}

void wpn_eject_magazine_part(Arg5bea0 *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern void gte_apply_matrix_sv_asm(void *, void *, void *);

    MATRIX mtx;
    SVECTOR_u15 sv;
    Out5bea0 out;
    u32 t;
    Part178_u15 *part;
    Tbl6 *tbl;
    u8 *base;
    s16 *svptr;
    u8 f08;

    t = arg0->f1AA & 0xFFF;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            part = (Part178_u15 *)(arg0->f234 + k_wpn_eject_part_motion_table[t].f0 * 0x178);
            f08 = arg0->f08;
            if (f08 & 1) {
                part += 4;
            }
            if (f08 == 14 || f08 == 65) {
                part += 1;
            }
            svptr = &part->f58;
            tbl = &k_wpn_eject_part_motion_table[t];
            base = arg0->f234;
            part->f00 |= 0x41;
            part->f11C = (s8)tbl->f1;
            part->f111 = 1;
            part->f112 = 0;
            part->f11E = tbl->f3;
            part->f58 = 0;
            part->f5A = 0;
            part->f5C = 0;
            gte_rot_matrix_yxz(svptr, part->f08);
            gte_comp_matrix_asm(base + 0x1060, part->f08, part->f38);
            part->f28 = arg0->f25E;
            sv.vx = 0;
            sv.vy = tbl->f4 + arg0->f66;
            sv.vz = 0;
            gte_rot_matrix_yxz(&sv, &mtx);
            sv.vx = tbl->f2;
            sv.vy = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv, &out);
            part->f2A = out.vx;
            part->f2C = out.vy;
        }
    }
}

void wpn_update_ejected_part(Arg5c03c *arg0) {
    extern u32 actor_rand_u8(void);
    extern void gte_rot_matrix_yxz(void *, void *);

    u32 t;
    u8 f08;
    Part178_u16 *p;

    t = arg0->f1AA & 0xFFF;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            f08 = arg0->f08;
            p = (Part178_u16 *)(arg0->f234 + k_wpn_eject_part_motion_table[t].f0 * 0x178);
            if (f08 & 1) {
                p += 4;
            }
            if (f08 == 14 || f08 == 65) {
                p += 1;
            }
            if (p->f00 & 1) {
                p->f11C += 20;
                p->f50 += p->f11C;
                if (p->f28 < p->f50) {
                    if (p->f111 != 0) {
                        {
                            s32 c11c;
                            u32 c11e;
                            do {
                                c11c = p->f11C;
                                p->f50 = p->f28;
                                c11e = p->f11E;
                            } while (0);
                            p->f11C = -(c11c / 2);
                            p->f111--;
                            if (c11e & 2) {
                                if (actor_rand_u8() & 1) {
                                    s32 a = p->f2A;
                                    s32 c = p->f2C;
                                    p->f2A = -a;
                                    p->f2C = -c;
                                }
                            }
                        }
                        sndmgr_queue_sfx_3d(0x010E0001, &p->f4C);
                    } else {
                        p->f00 &= ~1;
                    }
                }
                if (p->f111 != 0) {
                    if (p->f11E & 1) {
                        p->f58 = 0x100;
                        gte_rot_matrix_yxz(&p->f58, p->f08);
                        gte_mtx_mul_inplace(p->f08, p->f38);
                        p->f4C += p->f2A;
                        p->f54 += p->f2C;
                    }
                }
                if (p->f111 == 0) {
                    p->f58 = 0x100;
                    gte_rot_matrix_yxz(&p->f58, p->f08);
                    gte_mtx_mul_inplace(p->f08, p->f38);
                    p->f4C += p->f2A;
                    p->f54 += p->f2C;
                }
            }
        }
    }
}

void wpn_reset_grenade_break_anim(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1D60;
    (*(s16 *)((s8 *)(temp_v0) + (0x11C))) = 0;
    (*(s8 *)((s8 *)(temp_v0) + (0x112))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x11E))) = 0;
}

void wpn_update_grenade_break_anim(void *arg0) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_a1;
    u16 temp_v0;
    void *temp_a0;

    if (((u32) (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) - 9) < 3U) && (temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))), temp_a0 = (void *)(temp_a1 + 0x1D60), ((*(s16 *)((s8 *)(temp_a0) + (0x11E))) != 0xFF))) {
        temp_v0 = k_wpn_grenade_break_angles[(*(s8 *)((s8 *)(temp_a0) + (0x112)))];
        (*(u16 *)((s8 *)(temp_a0) + (0x5C))) = temp_v0;
        if (temp_v0 == 0x8000) {
            (*(u16 *)((s8 *)(temp_a0) + (0x5C))) = 0U;
            (*(s16 *)((s8 *)(temp_a0) + (0x11E))) = 0xFF;
            return;
        }
        (*(s8 *)((s8 *)(temp_a0) + (0x112))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a0) + (0x112))) + 1);
        gte_rot_matrix_yxz(temp_a1 + 0x1DB8, temp_a1 + 0x1D68, 0xFF);
    }
}

void wpn_trigger_gatling_spin(void *arg0) {
    void *var_v1;
    s32 temp_a1;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    var_v1 = temp_a1 + 0x1780;
    if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
        var_v1 = temp_a1 + 0x1D60;
    }
    (*(s8 *)((s8 *)(var_v1) + (0x112))) = 1;
}

void wpn_update_gatling_spin(void *arg0) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_v1;
    u16 temp_v0;
    u16 temp_v0_2;
    void *var_a0;
    void *var_s0;

    if (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) == 0x12) {
        temp_v1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
        var_s0 = temp_v1 + 0x1780;
        if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
            var_s0 = temp_v1 + 0x1D60;
        }
        if ((*(s8 *)((s8 *)(var_s0) + (0x112))) == 0) {
            temp_v0 = (*(u16 *)((s8 *)(var_s0) + (0x11E))) - 8;
            (*(u16 *)((s8 *)(var_s0) + (0x11E))) = temp_v0;
            if ((s16)temp_v0 < 0) {
                (*(u16 *)((s8 *)(var_s0) + (0x11E))) = 0U;
                goto apply_spin;
            }
            var_a0 = (unsigned char *)(var_s0) + 0x58;
        } else {
            temp_v0_2 = (*(u16 *)((s8 *)(var_s0) + (0x11E))) + 0x20;
            (*(u16 *)((s8 *)(var_s0) + (0x11E))) = temp_v0_2;
            var_a0 = (unsigned char *)(var_s0) + 0x58;
            if ((s16) temp_v0_2 >= 0x201) {
                (*(u16 *)((s8 *)(var_s0) + (0x11E))) = 0x200U;
apply_spin:
                var_a0 = (unsigned char *)(var_s0) + 0x58;
            }
        }
        (*(u16 *)((s8 *)(var_s0) + (0x5A))) = (u16) ((*(u16 *)((s8 *)(var_s0) + (0x5A))) + (*(u16 *)((s8 *)(var_s0) + (0x11E))));
        gte_rot_matrix_yxz(var_a0, (unsigned char *)(var_s0) + 8);
        (*(s8 *)((s8 *)(var_s0) + (0x112))) = 0;
    }
}

static __inline__ s16 sub_ang(u16 a, s32 b) {
    return (s16)(a - b);
}

void wpn_spawn_water_splash_ring(Obj5c3e8 *arg0) {
    extern u8 actor_rand_u8(void);
    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern s32 k_gte_identity_mtx;

    SVECTOR_u21 sv;
    Sub5c3e8 *p = arg0->f234;

    gte_comp_matrix_asm(arg0->f14, p->f8, p->f38);
    sv.vx = p->f4E;
    sv.vy = arg0->f1A8;
    sv.vz = p->f56;
    esp_spawn_basic((actor_rand_u8() * 4 + 0x818) | 0x1A000000, sub_ang(arg0->f66, actor_rand_u8() * 4), &k_gte_identity_mtx, &sv);
    esp_spawn_basic((actor_rand_u8() * 4 + 0x818) | 0x1A000000, sub_ang(arg0->f66, actor_rand_u8() * 4 - 0x400), &k_gte_identity_mtx, &sv);
    esp_spawn_basic((actor_rand_u8() * 4 + 0xC00) | 0x1A000000, sub_ang(arg0->f66, actor_rand_u8() * 4 - 0x800), &k_gte_identity_mtx, &sv);
    esp_spawn_basic((actor_rand_u8() * 4 + 0xC00) | 0x1A000000, sub_ang(arg0->f66, actor_rand_u8() * 4 - 0xC00), &k_gte_identity_mtx, &sv);
}

void wpn_input_aim_noop(void) {

}

void wpn_dispatch_knife_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_knife_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}
