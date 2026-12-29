/* Merged Pure-C TU: ovl01/game/ovl01_mod_166 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
} S_sub;
typedef struct {
    s32 count;
    S_sub *p4;
    S_sub *p8;
    void *pC;
} S_entry;
typedef struct {
    s16 ver;
    s16 flag;
    s32 count;
    S_entry *entries;
    void *pC;
    void **p10;
    s32 n14;
} S_hdr;
typedef struct {
    void *f0;
    u8 pad4[0xA];
    s16 fE;
} Sub82674;
typedef struct {
    s32 f0;
    Sub82674 *f4;
    u32 f8;
    u32 fC;
} Entry82674;
typedef struct {
    u32 f0;
    s32 cnt;
    Entry82674 *entries;
    u32 fC;
    u32 f10;
    u32 f14;
} Hdr82674;
typedef struct {
    u8 pad0[0x78];
    u8 f78[0x40];
    u32 fB8;
    u32 fBC;
    u32 padC0;
    Hdr82674 *fC4;
    u8 padC8[0xC];
    u16 fD4;
    u16 fD6;
    u32 fD8;
    u32 fDC;
} Obj82674;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC;
typedef struct {
    u8 pad0[0x40];
    u8 f40[0x40];
    VEC f80;
    VEC f8C;
} Global131550;
typedef struct {
    u8 pad[0x80];
    s32 a[3];
    s32 b[3];
} S_82d10;
typedef struct {
    s32 x, y, z;
} VECTOR;
typedef struct {
    u8 pad[0x19A41];
    u8 f_19A41;
} S_800c76b0;
typedef struct {
    u8 f_0;
    u8 type[3];       /* 0x01..0x03 */
    u8 col[3][3];     /* 0x04..0x0C */
    u8 amb[3];        /* 0x0D..0x0F */
    s16 pos[3][3];    /* 0x10..0x21 */
    u16 rad[3];       /* 0x22..0x27 */
} LightRoom;
typedef struct {
    u8 pad[0x2C];
    LightRoom *lights;
} S_1827C;
typedef struct {
    u8 pad[0x1827C];
    S_1827C *f_1827C;
    u8 pad2[0x215FC - 0x18280];
    s16 f_215FC;
} S_800c76b0_u1;
typedef struct {
    u8 col1[4];       /* 0x00 */
    u8 col2[4];       /* 0x04 */
    s8 dir[4];        /* 0x08 */
    u8 pad[4];        /* 0x0C */
} LightEntry;
typedef struct {
    u8 amb1[4];       /* 0x00 */
    u8 amb2[4];       /* 0x04 */
    LightEntry l[3];  /* 0x08..0x37 */
    s32 num;          /* 0x38 */
} LightOut;
typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
} S837d0A;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S8_8383c;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR_u4;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 f2a;
    u8 pad1[0x32 - 0x2C];
    u16 f32;
    u8 pad2[0x66 - 0x34];
    s16 f66;
    u8 pad3[0x12C - 0x68];
    u16 f12c;
    u8 pad4[0x1F8 - 0x12E];
    s16 f1f8;
    u8 pad5[2];
    s16 f1fc;
} S83a4c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0x10];
} CamEntry;
typedef struct {
    u8 pad0[0x18294];
    CamEntry *f18294;
    u8 pad18298[0x1810];
    s32 f19AA8;
    u8 pad19AAC[0x176];
    u8 f19C22;
    u8 pad19C23[0x79D9];
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    u16 f0;
    u16 f2;
    u8 f4[0xC];
    u8 f10[0x10];
} Cam83c14;
typedef struct {
    u8 pad0[0x24];
    Cam83c14 *f24;
} Sub83c14;
typedef struct {
    u8 pad0[0x1827C];
    Sub83c14 *f1827C;
    u8 pad1[0x14];
    s32 f18294;
    u8 pad2[0x9364];
    s16 f215FC;
} S_800c76b0_u4;
typedef struct {
    u8 pad[0x28];
    void *f28;
} S83cecSub;
typedef struct {
    u8 pad[0x1827C];
    S83cecSub *f1827c;
} S83cec;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    u8 pad0[4];
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} Quad16;
typedef struct {
    s16 x;
    s16 z;
} Pt2S;
typedef struct {
    u8 pad0[4];
    Pt2S pts[4];
} QuadArea;
typedef struct {
    u8 pad0[0x290];
    QuadArea *f290;
} GlobalDF6B0;
typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08;
} EnemyPtr;
typedef struct {
    u8 pad0[0x1828C];
    EnemyPtr **f1828C;
    u8 pad18290[0x17AC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    EnemyPtr *f19D40[1];
    u8 pad19D44[0x78B4];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} GlobalC76B0_u5;
typedef struct {
    u8 pad0[0x80];
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
} Global131550_u5;
typedef struct {
    f32 f0;
    f32 f4;
} WeightPair;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x7BB8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} S_800c76b0_u6;

extern u32 g_gfx_fb_width;
extern u32 g_gfx_fb_height;
extern s32 *g_gfx_bg_color_buf_0;
extern s32 *g_gfx_bg_color_buf_1;
extern MATRIX k_gte_identity_mtx;
extern MATRIX g_cam_view_mtx;
extern s32 g_camutil_lookat_dist;
extern MATRIX g_cam_mirror_view_mtx;
extern s32 g_gfx_mirror_view_mtx;
extern GlobalDF6B0 g_game_state_hi;
extern s8 **k_camutil_room_lod_bias_ptrs[];
extern WeightPair k_camutil_em_lod_weight_table[];
extern u8 k_camutil_wpn_lod_penalty_table[];
extern u8 g_stat_work_equipped_wpn_id;
extern u8 g_cam_cut_pending_flag;
extern u16 **k_camutil_room_bg_rom_id_ptrs[];

extern void memcpy(void *, void *, s32);
extern void *em_mgr_alloc_mesh_vtx_buf(void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void gte_mul_matrix_asm(MATRIX *, MATRIX *);
extern void mtx43_to_n64_scaled(f32 *, void *, s32);
extern f32 sqrtf(f32);
extern void re2_memset(void *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, s32, s32);
extern s16 gte_ratan2(s32, s32);
extern s32 gte_sqrt_q12(s32);
extern void gte_mtx_transpose(MATRIX *, MATRIX *);
extern void gte_mtx_orthonormalize_y(MATRIX *, MATRIX *);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, VECTOR_u4 *);
extern void main_queue_video_mode(s32);
extern void main_set_room_camera_cut(s32);
extern void gfx_cam_set_projection(s32);
extern void bg_mask_rasterize_zbuf(s32);
extern void se_bank_update_3d_listener(void *, void *);
extern void main_queue_bg_image(u16);
extern void main_request_bg_zbuf_clear(void);
void camutil_switch_camera_cut(s32 arg0);
void *camutil_find_zone_list_for_cam(s32 arg0);
s32 geom2d_point_in_quad(Vec32 *arg0, Quad16 *arg1);
s32 camutil_calc_lod_budget(void);

void camutil_clear_framebuffers(void) {
    s32 *p;
    u32 n;

    p = g_gfx_bg_color_buf_0;
    n = (g_gfx_fb_width * g_gfx_fb_height) >> 1;
    while (n--) {
        *p++ = 0;
    }
    if (g_gfx_bg_color_buf_1 != 0) {
        p = g_gfx_bg_color_buf_1;
        n = (g_gfx_fb_width * g_gfx_fb_height) >> 1;
        while (n--) {
            *p++ = 0;
        }
    }
}

void camutil_byte_copy(u8 *arg0, u8 *arg1, s32 arg2) {
    u32 temp_v1;
    u8 *var_a0;
    u8 *var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    temp_v1 = var_a0 + arg2;
    do {
        *var_a0 = *var_a1;
        var_a0 += 1;
        var_a1 += 1;
    } while ((u32) var_a0 < temp_v1);
}

void camutil_zero_words(u32 *arg0, u32 arg1) {
    do {
        *arg0++ = 0;
    } while (--arg1 != 0);
}

void camutil_vram_sync_noop(void) {

}

void mdlutil_fixup_model_ptrs(S_hdr *arg0) {
    S_entry *ent;
    S_sub *sub;
    void **pp;
    s32 i, j;

    if (arg0->flag == 0) {
        arg0->entries = (S_entry *)((u8 *)arg0 + (u32)arg0->entries);
        if (arg0->ver >= 0x12D) {
            arg0->pC = arg0->pC ? ((u8 *)arg0 + (u32)arg0->pC) : NULL;
            arg0->p10 = arg0->p10 ? (void **)((u8 *)arg0 + (u32)arg0->p10) : NULL;
            pp = arg0->p10;
            i = arg0->n14;
            if (pp != NULL) {
                while (--i != -1) {
                    *pp = (u8 *)arg0 + (u32)*pp;
                    pp++;
                }
            }
        }
        ent = arg0->entries;
        i = arg0->count;
        for (;;) {
            i--;
            if (i == -1) {
                goto done;
            }
            if (arg0->ver >= 0x140) {
                ent->pC = ent->pC ? ((u8 *)arg0 + (u32)ent->pC) : NULL;
            }
            ent->p4 = (S_sub *)((u8 *)arg0 + (u32)ent->p4);
            sub = ent->p4;
            j = ent->count;
            while (--j != -1) {
                sub->f0 = sub->f0 ? ((u8 *)arg0 + (u32)sub->f0) : NULL;
                sub->f4 = sub->f4 ? ((u8 *)arg0 + (u32)sub->f4) : NULL;
                sub->f8 = sub->f8 ? ((u8 *)arg0 + (u32)sub->f8) : NULL;
                sub++;
            }
            if (ent->p8 != NULL) {
                ent->p8 = (S_sub *)((u8 *)arg0 + (u32)ent->p8);
                sub = ent->p8;
                j = ent->count;
                while (--j != -1) {
                    sub->f0 = sub->f0 ? ((u8 *)arg0 + (u32)sub->f0) : NULL;
                    sub->f4 = sub->f4 ? ((u8 *)arg0 + (u32)sub->f4) : NULL;
                    sub->f8 = sub->f8 ? ((u8 *)arg0 + (u32)sub->f8) : NULL;
                    sub++;
                }
            }
            ent++;
        }
    }
    return;
done:
    arg0->flag = 1;
}

void *mdlutil_clone_model_instance(Obj82674 *arg0, Obj82674 *arg1, u32 arg2) {
    Hdr82674 *hdr;
    Entry82674 *entry;
    s32 cnt;
    s32 found;

    arg1->fB8 = arg0->fB8;
    arg1->fBC = arg0->fBC;
    arg1->fD4 = arg0->fD4;
    arg1->fD6 = arg0->fD6;
    arg1->fDC = arg0->fDC;
    arg1->fD8 = arg0->fD8;

    hdr = arg0->fC4;
    cnt = hdr->cnt;
    entry = hdr->entries;
    found = 0;
    for (cnt--; cnt != -1; cnt--) {
        if (entry->fC != 0) {
            do { found++; } while (0);
        }
        entry++;
    }
    if (found == 0) {
        arg1->fC4 = arg0->fC4;
        return em_mgr_alloc_mesh_vtx_buf(arg1->f78, (void *)arg2);
    } {
        Hdr82674 *new_hdr;
        Entry82674 *new_entries;
        Entry82674 *src_entries;

        if (((u32)arg2 << 1) & 1U) { s32 t = (s32)arg2; t = (t ^ 1) + 3; t = (t ^ 2) + 3; t = (t ^ 3) + 3; t = (t ^ 4) + 3; t = (t ^ 5) + 3; t = (t ^ 6) + 3; t = (t ^ 7) + 3; t = (t ^ 8) + 3; t = (t ^ 9) + 3; t = (t ^ 10) + 3; t = (t ^ 11) + 3; t = (t ^ 12) + 3; t = (t ^ 13) + 3; t = (t ^ 14) + 3; t = (t ^ 15) + 3; t = (t ^ 16) + 3; t = (t ^ 17) + 3; t = (t ^ 18) + 3; t = (t ^ 19) + 3; t = (t ^ 20) + 3; t = (t ^ 21) + 3; t = (t ^ 22) + 3; t = (t ^ 23) + 3; t = (t ^ 24) + 3; t = (t ^ 25) + 3; t = (t ^ 26) + 3; t = (t ^ 27) + 3; t = (t ^ 28) + 3; t = (t ^ 29) + 3; t = (t ^ 30) + 3; t = (t ^ 31) + 3; t = (t ^ 32) + 3; t = (t ^ 33) + 3; t = (t ^ 34) + 3; t = (t ^ 35) + 3; t = (t ^ 36) + 3; t = (t ^ 37) + 3; t = (t ^ 38) + 3; t = (t ^ 39) + 3; t = (t ^ 40) + 3; t = (t ^ 41) + 3; t = (t ^ 42) + 3; t = (t ^ 43) + 3; t = (t ^ 44) + 3; t = (t ^ 45) + 3; t = (t ^ 46) + 3; t = (t ^ 47) + 3; t = (t ^ 48) + 3; t = (t ^ 49) + 3; t = (t ^ 50) + 3; t = (t ^ 51) + 3; t = (t ^ 52) + 3; t = (t ^ 53) + 3; t = (t ^ 54) + 3; t = (t ^ 55) + 3; t = (t ^ 56) + 3; t = (t ^ 57) + 3; t = (t ^ 58) + 3; t = (t ^ 59) + 3; t = (t ^ 60) + 3; t = (t ^ 61) + 3; t = (t ^ 62) + 3; t = (t ^ 63) + 3; t = (t ^ 64) + 3; t = (t ^ 65) + 3; t = (t ^ 66) + 3; t = (t ^ 67) + 3; t = (t ^ 68) + 3; t = (t ^ 69) + 3; t = (t ^ 70) + 3; return (void *)(t + (s32)entry); }
        arg2 = (arg2 + 7) & ~7;
        new_hdr = (Hdr82674 *)arg2;
        src_entries = hdr->entries;
        *new_hdr = *hdr;
        arg2 = ((u32)(new_hdr + 1) + 7) & ~7;
        new_entries = (Entry82674 *)arg2;
        memcpy(new_entries, src_entries, hdr->cnt * 16);
        cnt = new_hdr->cnt;
        arg2 += hdr->cnt * 16;
        new_hdr->entries = new_entries;
        while (1) {
            cnt--;
            if (cnt == -1) break;
            if (new_entries->fC != 0) {
                Sub82674 *sub;
                s32 sub_cnt;
                void *src_sub;

                arg2 = (arg2 + 7) & ~7;
                sub = (Sub82674 *)arg2;
                sub_cnt = new_entries->f0;
                src_sub = new_entries->f4;
                new_entries->f4 = sub;
                arg2 += sub_cnt * 16;
                memcpy(sub, src_sub, sub_cnt * 16);
                for (sub_cnt--; sub_cnt != -1; sub_cnt--) {
                    arg2 = (arg2 + 7) & ~7;
                    memcpy((void *)arg2, sub->f0, sub->fE * 16);
                    sub->f0 = (void *)arg2;
                    arg2 += sub->fE * 16;
                    sub++;
                }
            }
            new_entries++;
            if (((u32)arg2 << 1) & 1U) return (void *)(arg2 + (arg2 ^ 1));
        }
        arg1->fC4 = new_hdr;
    }
    return em_mgr_alloc_mesh_vtx_buf(arg1->f78, (void *)arg2);
}

void camutil_noop_a(void) {

}

void camutil_noop_b(void) {

}

void camutil_noop_c(void) {

}

void camutil_set_lookat_matrix(VEC *arg0, VEC *arg1) {
    extern void gte_apply_matrix_lv_asm(MATRIX *, VEC *, s32 *);
    extern Global131550 g_gfx_camera_state;

    f32 mf[12];
    MATRIX mat;
    VEC neg;
    f32 unused[16];
    f32 *mf_ptr = mf;
    s32 dist, dist_xz;
    s32 dx, dy, dz;
    s32 dx2, dy2, dz2;
    s32 sin_x, cos_x;

    g_gfx_camera_state.f80.x = arg0->x;
    g_gfx_camera_state.f80.y = arg0->y;
    g_gfx_camera_state.f80.z = arg0->z;
    g_gfx_camera_state.f8C.x = arg1->x;
    g_gfx_camera_state.f8C.y = arg1->y;
    g_gfx_camera_state.f8C.z = arg1->z;

    g_cam_view_mtx = k_gte_identity_mtx;

    dx = arg1->x - arg0->x;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    dx2 = dx * dx;
    dy2 = dy * dy;
    dz2 = dz * dz;

    dist = gte_sqrt_u32(dx2 + dy2 + dz2);
    sin_x = (dy << 12) / dist;
    g_camutil_lookat_dist = dist;
    dist_xz = gte_sqrt_u32(dx2 + dz2);
    cos_x = (dist_xz << 12) / dist;

    mat = k_gte_identity_mtx;
    mat.m[1][1] = cos_x;
    mat.m[2][2] = cos_x;
    mat.m[1][2] = -sin_x;
    mat.m[2][1] = sin_x;
    gte_mul_matrix_asm(&g_cam_view_mtx, &mat);

    if (dist_xz != 0) {
        s32 cos_y = (dz << 12) / dist_xz;
        s32 sin_y = (dx << 12) / dist_xz;
        mat = k_gte_identity_mtx;
        mat.m[0][0] = cos_y;
        mat.m[2][2] = cos_y;
        mat.m[0][2] = -sin_y;
        mat.m[2][0] = sin_y;
        gte_mul_matrix_asm(&g_cam_view_mtx, &mat);
    }

    neg.x = -arg0->x;
    neg.y = -arg0->y;
    neg.z = -arg0->z;
    gte_apply_matrix_lv_asm(&g_cam_view_mtx, &neg, g_cam_view_mtx.t);

    mf[0] = g_cam_view_mtx.m[0][0] * (1.0 / 4096.0);
    mf[1] = -g_cam_view_mtx.m[1][0] * (1.0 / 4096.0);
    mf[2] = -g_cam_view_mtx.m[2][0] * (1.0 / 4096.0);
    mf[3] = g_cam_view_mtx.m[0][1] * (1.0 / 4096.0);
    mf[4] = -g_cam_view_mtx.m[1][1] * (1.0 / 4096.0);
    mf[5] = -g_cam_view_mtx.m[2][1] * (1.0 / 4096.0);
    mf[6] = g_cam_view_mtx.m[0][2] * (1.0 / 4096.0);
    mf[7] = -g_cam_view_mtx.m[1][2] * (1.0 / 4096.0);
    mf[8] = -g_cam_view_mtx.m[2][2] * (1.0 / 4096.0);
    mf[9] = g_cam_view_mtx.t[0];
    mf[10] = -g_cam_view_mtx.t[1];
    mf[11] = -g_cam_view_mtx.t[2];

    mtx43_to_n64_scaled(mf_ptr, g_gfx_camera_state.f40, 1);
}

void camutil_get_eye_and_target(s32 *arg0, s32 *arg1) {
    extern S_82d10 g_gfx_camera_state;

    arg0[0] = g_gfx_camera_state.a[0];
    arg0[1] = g_gfx_camera_state.a[1];
    arg0[2] = g_gfx_camera_state.a[2];
    arg1[0] = g_gfx_camera_state.b[0];
    arg1[1] = g_gfx_camera_state.b[1];
    arg1[2] = g_gfx_camera_state.b[2];
}

void camutil_set_mirror_matrix(VECTOR *arg0, VECTOR *arg1) {
    extern void gte_apply_matrix_lv_asm(MATRIX *, VECTOR *, s32 *);

    extern S_800c76b0 g_game_state;

    f32 mtxf[12];
    MATRIX m;
    VECTOR v;
    s32 unused[16];
    s32 dx, dy, dz;
    s32 dx2, dz2;
    s32 dist, dist_xz;
    s32 sin_x, cos_x;

    g_cam_mirror_view_mtx = k_gte_identity_mtx;
    dx = arg1->x - arg0->x;
    dx2 = dx * dx;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    dz2 = dz * dz;
    dist = gte_sqrt_u32(dx2 + dy * dy + dz2);
    sin_x = (dy << 12) / dist;
    g_camutil_lookat_dist = dist;
    dist_xz = gte_sqrt_u32(dx2 + dz2);
    cos_x = (dist_xz << 12) / dist;

    m = k_gte_identity_mtx;
    m.m[1][1] = cos_x;
    m.m[2][2] = cos_x;
    m.m[1][2] = -sin_x;
    m.m[2][1] = sin_x;
    gte_mul_matrix_asm(&g_cam_mirror_view_mtx, &m);

    if (dist_xz != 0) {
        s32 cos_y = (dz << 12) / dist_xz;
        s32 sin_y = (dx << 12) / dist_xz;
        m = k_gte_identity_mtx;
        m.m[0][0] = cos_y;
        m.m[2][2] = cos_y;
        m.m[0][2] = -sin_y;
        m.m[2][0] = sin_y;
        gte_mul_matrix_asm(&g_cam_mirror_view_mtx, &m);
    }

    v.x = -arg0->x;
    v.y = -arg0->y;
    v.z = -arg0->z;
    gte_apply_matrix_lv_asm(&g_cam_mirror_view_mtx, &v, g_cam_mirror_view_mtx.t);

    if (g_game_state.f_19A41 != 2) {
        g_cam_mirror_view_mtx.m[0][0] *= -1;
        g_cam_mirror_view_mtx.m[0][1] *= -1;
        g_cam_mirror_view_mtx.m[0][2] *= -1;
        g_cam_mirror_view_mtx.t[0] = -g_cam_mirror_view_mtx.t[0];
    } else {
        g_cam_mirror_view_mtx.m[1][0] *= -1;
        g_cam_mirror_view_mtx.m[1][1] *= -1;
        g_cam_mirror_view_mtx.m[1][2] *= -1;
        g_cam_mirror_view_mtx.t[1] = -g_cam_mirror_view_mtx.t[1];
    }

    mtxf[0] = (f32)(g_cam_mirror_view_mtx.m[0][0] / 4096.0);
    mtxf[1] = (f32)(-g_cam_mirror_view_mtx.m[1][0] / 4096.0);
    mtxf[2] = (f32)(-g_cam_mirror_view_mtx.m[2][0] / 4096.0);
    mtxf[3] = (f32)(g_cam_mirror_view_mtx.m[0][1] / 4096.0);
    mtxf[4] = (f32)(-g_cam_mirror_view_mtx.m[1][1] / 4096.0);
    mtxf[5] = (f32)(-g_cam_mirror_view_mtx.m[2][1] / 4096.0);
    mtxf[6] = (f32)(g_cam_mirror_view_mtx.m[0][2] / 4096.0);
    mtxf[7] = (f32)(-g_cam_mirror_view_mtx.m[1][2] / 4096.0);
    mtxf[8] = (f32)(-g_cam_mirror_view_mtx.m[2][2] / 4096.0);
    mtxf[9] = (f32)g_cam_mirror_view_mtx.t[0];
    mtxf[10] = (f32)(-g_cam_mirror_view_mtx.t[1]);
    mtxf[11] = (f32)(-g_cam_mirror_view_mtx.t[2]);
    mtx43_to_n64_scaled(mtxf, &g_gfx_mirror_view_mtx, 1);
}

void camutil_calc_actor_lights(LightOut *arg0, VECTOR *arg1) {
    extern S_800c76b0_u1 g_game_state;

    s32 d[3];
    u8 tmpc[4];
    LightRoom *lr;
    s32 i, j, k;
    s32 cnt;

    lr = &g_game_state.f_1827C->lights[g_game_state.f_215FC];
    cnt = 0;

    i = 0;
    while (1) {
        f32 fx, fy, fz, len, scale;
        if (i >= 3) {
            break;
        }
        if (lr->type[i] == 0) {
            s32 dist, rad, att;
            d[0] = (arg1->x - lr->pos[i][0]) >> 4;
            d[1] = (arg1->y - lr->pos[i][1]) >> 4;
            d[2] = (arg1->z - lr->pos[i][2]) >> 4;
            dist = gte_sqrt_u32(d[0] * d[0] + d[2] * d[2]);
            rad = lr->rad[i] >> 4;
            att = rad - dist;
            if (att < 0) {
                att = 0;
            }
            if (rad != 0) {
                tmpc[0] = (lr->col[i][0] * att) / rad;
                tmpc[1] = (lr->col[i][1] * att) / (lr->rad[i] >> 4);
                tmpc[2] = (lr->col[i][2] * att) / (lr->rad[i] >> 4);
                for (j = 0; j < 3; j++) {
                    arg0->l[cnt].col1[j] = (lr->col[i][j] * att) / (lr->rad[i] >> 4);
                    arg0->l[cnt].col2[j] = (lr->col[i][j] * att) / (lr->rad[i] >> 4);
                }
                arg0->l[cnt].dir[0] = (-d[0]) >> 4;
                arg0->l[cnt].dir[1] = (-d[1]) >> 4;
                arg0->l[cnt].dir[2] = (-d[2]) >> 4;
                fx = (f32)(-d[0]);
                fy = (f32)(-d[1]);
                fz = (f32)(-d[2]);
                len = sqrtf(fx * fx + fy * fy + fz * fz);
                if (len > 1.0f) {
                    len = 120.0f / len;
                } else {
                    len = 0.0f;
                }
                arg0->l[cnt].dir[0] = (s8)(len * fx);
                arg0->l[cnt].dir[1] = (s8)(len * fy);
                arg0->l[cnt].dir[2] = (s8)(len * fz);
                cnt++;
            } else {
                *(u32 *)tmpc = 0;
            }
        } else {
            for (j = 0; j < 3; j++) {
                arg0->l[cnt].col1[j] = lr->col[i][j];
                arg0->l[cnt].col2[j] = lr->col[i][j];
            }
            fx = (f32)(-lr->pos[i][0]);
            fy = (f32)(-lr->pos[i][1]);
            fz = (f32)(-lr->pos[i][2]);
            len = sqrtf(fx * fx + fy * fy + fz * fz);
            if (len > 1.0f) {
                len = 120.0f / len;
            } else {
                len = 0.0f;
            }
            arg0->l[cnt].dir[0] = (s8)(len * fx);
            arg0->l[cnt].dir[1] = (s8)(len * fy);
            arg0->l[cnt].dir[2] = (s8)(len * fz);
            cnt++;
        }
        i++;
    }

    for (k = 0; k < 3; k++) {
        arg0->amb1[k] = lr->amb[k];
        arg0->amb2[k] = lr->amb[k];
    }
    if (cnt == 0) {
        for (j = 0; j < 3; j++) {
            arg0->l[cnt].col1[j] = 0;
            arg0->l[cnt].col2[j] = 0;
        }
        arg0->l[cnt].dir[0] = 0;
        arg0->l[cnt].dir[1] = 0;
        arg0->l[cnt].dir[2] = 0;
        cnt++;
    }
    arg0->num = cnt;
}

void camutil_noop_d(void) {

}

void camutil_noop_e(void) {

}

void bitflag_set(s32 arg0, u32 arg1) {
    s32 *temp_a2;

    temp_a2 = ((arg1 >> 5) * 4) + arg0;
    *temp_a2 |= 0x80000000U >> (arg1 & 0x1F);
}

void bitflag_clear(s32 arg0, u32 arg1) {
    s32 *temp_a2;

    temp_a2 = ((arg1 >> 5) * 4) + arg0;
    *temp_a2 &= ~(0x80000000U >> (arg1 & 0x1F));
}

s32 bitflag_test(s32 arg0, u32 arg1) {
    return (*(s32 *)((((arg1 >> 5) * 4) + arg0))) & (0x80000000U >> (arg1 & 0x1F));
}

void camutil_rotate_vec_y(s16 arg0, s32 arg1, s32 arg2) {
    extern void gte_rot_matrix_yxz(void *, void *);

    S837d0A sp10;
    u8 sp18[32];

    re2_memset(&sp10, 0, 8);
    sp10.f2 = arg0;
    gte_rot_matrix_yxz(&sp10, sp18);
    gte_apply_matrix_sv_asm(sp18, arg1, arg2);
}

void camutil_rotate_vec_y_mtx(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void gte_mtx_mul_inplace(s32, void *);
    extern void gte_rot_matrix_yxz(void *, void *);

    S8_8383c sp10;
    s32 sp18[8];

    re2_memset(&sp10, 0, sizeof(sp10));
    sp10.f2 = arg0;
    gte_rot_matrix_yxz(&sp10, sp18);
    gte_mtx_mul_inplace(arg1, sp18);
    gte_apply_matrix_sv_asm(sp18, arg2, arg3);
}

void camutil_extract_euler_angles(VECTOR_u4 *arg0, SVECTOR *arg1, MATRIX *arg2, SVECTOR *arg3) {
    extern void gte_mtx_mul_inplace(MATRIX *, MATRIX *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);

    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    VECTOR_u4 v;
    s16 a, b, c;
    s32 d;

    m1.t[0] = arg0->vx;
    m1.t[1] = arg0->vy;
    m1.t[2] = arg0->vz;
    gte_rot_matrix_yxz(arg3, &m1);
    gte_mtx_mul_inplace(&m1, arg2);
    gte_mtx_orthonormalize_y(arg2, arg2);
    a = arg2->m[0][2];
    b = arg2->m[1][2];
    c = arg2->m[2][2];
    d = a * a;
    d += b * b;
    d += c * c;
    d = (a << 12) / (d / 4096);
    arg1->vx = gte_ratan2(-b, c);
    arg1->vy = gte_ratan2(d, gte_sqrt_q12(4096 - (d * d) / 4096));
    arg1->vz = 0;
    m1.t[0] = 0;
    m1.t[1] = 0;
    m1.t[2] = 0;
    gte_rot_matrix_yxz(arg1, &m1);
    gte_mtx_transpose(&m1, &m2);
    sv.vx = arg2->m[0][0];
    sv.vy = arg2->m[1][0];
    sv.vz = arg2->m[2][0];
    gte_apply_matrix_asm(&m2, &sv, &v);
    arg1->vz = gte_ratan2(v.vy, v.vx);
}

void camutil_calc_actor_probe_pos(S83a4c *arg0) {
    Vec3s v;

    v.x = (s32)(arg0->f12c * 0xB3) >> 7;
    v.z = 0;
    camutil_rotate_vec_y(arg0->f66, &v, &v);
    arg0->f1f8 = arg0->f2a + v.x;
    arg0->f1fc = arg0->f32 + v.z;
}

void camutil_prof_noop_a(void) {

}

void camutil_prof_noop_b(void) {

}

void camutil_prof_noop_c(void) {

}

void camutil_prof_noop_d(void) {

}

void camutil_prof_noop_e(void) {

}

void camutil_prof_noop_f(void) {

}

void camutil_prof_noop_g(void) {

}

s32 camutil_check_camera_zones(s32 arg0) {
    extern GlobalC76B0 g_game_state;

    GlobalC76B0 *g = &g_game_state;
    CamEntry *p = g->f18294 + 1;

    while (p->f2 == g->f215FC) {
        if (p->f0 != 0) {
            if (p->f1 == 0xFF || p->f1 == g->f19C22) {
                if (geom2d_point_in_quad(&g->f19AA8, p) != 0) {
                    camutil_switch_camera_cut(p->f3);
                    return 1;
                }
            }
        }
        p++;
    }
    if (arg0 != 0) {
        camutil_switch_camera_cut(g->f215FC);
        return 1;
    }
    return 0;
}

void camutil_switch_camera_cut(s32 arg0) {
    extern S_800c76b0_u4 g_game_state;

    S_800c76b0_u4 *g = &g_game_state;

    main_set_room_camera_cut(arg0);
    g->f18294 = camutil_find_zone_list_for_cam(arg0);
    if (g->f1827C != (void *)0) {
        camutil_set_lookat_matrix(g->f1827C->f24[g->f215FC].f4, g->f1827C->f24[g->f215FC].f10);
        se_bank_update_3d_listener(g->f1827C->f24[g->f215FC].f4, g->f1827C->f24[g->f215FC].f10);
        gfx_cam_set_projection(g->f1827C->f24[g->f215FC].f2 >> 7);
    }
    main_queue_video_mode(camutil_calc_lod_budget());
    bg_mask_rasterize_zbuf(0);
}

void *camutil_find_zone_list_for_cam(s32 arg0) {
    extern S83cec g_game_state;

    u8 *var_v1;

    var_v1 = (u8 *)g_game_state.f1827c->f28;
    while (var_v1[2] != arg0) {
        var_v1 += 0x14;
    }
    return var_v1;
}

s32 geom2d_point_in_quad(Vec32 *arg0, Quad16 *arg1) {
    s32 x0, dz, e1x, dx, e1z, e3x, e3z, z0, e2z, e2x;

    x0 = arg1->x0;
    z0 = arg1->z0;
    dz = arg0->z - z0;
    e1x = arg1->x1 - x0;
    dx = arg0->x - x0;
    e1z = arg1->z1 - z0;
    e3x = arg1->x3 - x0;
    e3z = arg1->z3 - z0;
    if (e1x * dz > e1z * dx || e3x * dz < e3z * dx) {
        return 0;
    }
    e2z = arg1->z2 - z0;
    e2x = arg1->x2 - x0;
    dz -= e2z;
    e1x -= e2x;
    dx -= e2x;
    e1z -= e2z;
    e3x -= e2x;
    e3z -= e2z;
    if (e1x * dz < e1z * dx || e3x * dz > e3z * dx) {
        return 0;
    }
    return 1;
}

s32 geom2d_point_in_rect(void *arg0, void *arg1) {
    if (((u16) (*(u16 *)((s8 *)(arg1) + (4))) < (u32) ((*(s32 *)(arg0)) - (*(s16 *)(arg1)))) || ((u16) (*(u16 *)((s8 *)(arg1) + (6))) < (u32) ((*(s32 *)((s8 *)(arg0) + (8))) - (*(s16 *)((s8 *)(arg1) + (2)))))) {
        return 0;
    }
    return 1;
}

f32 geom2d_dist_sq(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f12;

    temp_f12 = arg2 - arg0;
    temp_f0 = arg3 - arg1;
    return (temp_f12 * temp_f12) + (temp_f0 * temp_f0);
}

f32 geom2d_point_to_seg_dist_sq(f32 x1, f32 y1, f32 x2, f32 y2, f32 px, f32 py) {
    f32 dx = x2 - x1;
    f32 dy = y2 - y1;
    f32 t = (px - x1) * dx + (py - y1) * dy;

    if (t == 0.0f) {
        if (px == x1) {
            return geom2d_dist_sq(px, py, x1, y1);
        } else {
            return geom2d_dist_sq(px, py, x2, y2);
        }
    }
    t = t / (dx * dx + dy * dy);
    if (t < 0.0f) {
        return geom2d_dist_sq(px, py, x1, y1);
    }
    if (t > 1.0f) {
        return geom2d_dist_sq(px, py, x2, y2);
    }
    return geom2d_dist_sq(x1, y1, x1 + t * dx, y1 + t * dy);
}

s32 camutil_calc_lod_budget(void) {
    extern GlobalC76B0_u5 g_game_state;
    extern Global131550_u5 g_gfx_camera_state;

    GlobalC76B0_u5 *g = &g_game_state;
    s32 i;
    f32 sum = 0.0f;
    f32 min_d = -1.0f;
    EnemyPtr **ep;
    f32 ratio;
    f32 factor;
    s32 score;
    s8 *tbl;

    i = 0;
    while (1) {
        s32 next;
        QuadArea *q;
        f32 d;
        if (i >= 4) {
            break;
        }
        next = (i == 3) ? 0 : i + 1;
        q = g_game_state_hi.f290;
        d = geom2d_point_to_seg_dist_sq(
            (f32)q->pts[i].x, (f32)q->pts[i].z,
            (f32)q->pts[next].x, (f32)q->pts[next].z,
            (f32)g_gfx_camera_state.f80, (f32)g_gfx_camera_state.f88);
        if (min_d == -1.0f || d < min_d) {
            min_d = d;
        }
        i++;
    }

    min_d /= 1000000.0f;

    ep = g->f19D40;
    while (1) {
        EnemyPtr *e;
        u8 id;
        s32 idx;
        if (ep == g->f1828C) {
            break;
        }
        e = *ep;
        id = e->f08;
        if (id != 0) {
            if (id < 0x11) {
                idx = 0;
            } else if (id < 0x40) {
                idx = e->f08 - 0x10;
            } else {
                idx = 0;
            }
            if (e->f00 & 2) {
                sum += k_camutil_em_lod_weight_table[idx].f0;
            } else {
                sum += k_camutil_em_lod_weight_table[idx].f4;
            }
        }
        ep++;
    }

    {
        u32 dy, dx, dz;
        dy = g_gfx_camera_state.f90 - g_gfx_camera_state.f84;
        dy *= dy;
        dx = g_gfx_camera_state.f8C - g_gfx_camera_state.f80;
        dx *= dx;
        dz = g_gfx_camera_state.f94 - g_gfx_camera_state.f88;
        dz *= dz;
        ratio = ((f32)dy / ((f32)dx + (f32)dz)) * 1000.0f;
    }

    if (ratio < 2.25f) {
        factor = 0.9f;
    } else if (ratio < 16.0f) {
        factor = 0.75f;
    } else if (ratio < 100.0f) {
        factor = 0.55f;
    } else {
        factor = 0.45f;
    }

    if (g_gfx_camera_state.f90 < g_gfx_camera_state.f84) {
        factor *= 1.25f;
    }

    if (min_d < 1.25f) {
        factor += 0.35f;
    } else if (min_d < 2.5f) {
        factor += 0.3f;
    } else if (min_d < 4.0f) {
        factor += 0.25f;
    } else if (min_d < 9.0f) {
        factor += 0.2f;
    } else if (min_d < 64.0f) {
        factor += 0.15f;
    } else if (min_d < 144.0f) {
        factor += 0.1f;
    }

    score = 20;
    {
        s32 sub = (s32)(factor * sum);
        tbl = k_camutil_room_lod_bias_ptrs[g->f215F8][g->f215FA];
        score -= sub;
    }
    if (tbl != NULL) {
        score -= tbl[g->f215FC];
    }

    if (g_game_state.f19A5C & 0x00080000) {
        score -= 5;
    }
    if (g_game_state.f19A3C & 9) {
        score -= 5;
    }
    if (g_game_state.f19A5C & 0x10) {
        score -= 6;
    } else {
        score -= k_camutil_wpn_lod_penalty_table[g_stat_work_equipped_wpn_id];
    }

    if (score <= 0) {
        score = 1;
    } else if (score > 20) {
        score = 20;
    }

    return score;
}

void camutil_load_room_bg_image(void) {
    extern S_800c76b0_u6 g_game_state;

    S_800c76b0_u6 *g = &g_game_state;

    if (g_cam_cut_pending_flag != 2) {
        if (g->f19A3C & 0x20000000) {
            g->f19A3C &= ~0x20000000;
            return;
        }
        main_queue_bg_image(k_camutil_room_bg_rom_id_ptrs[g->f215F8][g->f215FA][g->f215FC]);
        main_request_bg_zbuf_clear();
    }
}

s32 camutil_bswap16(s32 arg0) {
    return ((arg0 & 0xFF) << 8) | ((u32) (arg0 << 0x10) >> 0x18);
}

s32 camutil_bswap32(u32 arg0) {
    return (arg0 << 0x18) | ((arg0 & 0xFF00) << 8) | ((arg0 >> 8) & 0xFF00) | (arg0 >> 0x18);
}
