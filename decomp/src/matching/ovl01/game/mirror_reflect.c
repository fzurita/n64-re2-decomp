/* Merged Pure-C TU: ovl01/game/ovl01_mod_056 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
} S49fa0Ent;
typedef struct {
    u32 f00;
    s32 f04;
    S49fa0Ent arr[1];
} S49fa0Hdr;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 b[8];
} Unaligned8;
typedef struct {
    u32 f0;
    u32 pad4;
    MATRIX f8;
    Unaligned8 f28;
    u8 pad30[8];
    MATRIX f38;
    Unaligned8 f58;
    u8 pad60[4];
    u32 f64;
    u8 pad68[0xA9];
    u8 f111;
    u8 f112;
    u8 pad113;
    Unaligned8 f114;
    u16 f11C;
    u16 f11E;
    u8 pad120[4];
    Unaligned8 f124;
    u32 f12C;
    u32 f130;
    u32 f134;
    u32 f138;
    u32 f13C;
    u32 f140;
    u8 pad144[0x34];
} Part4a0a8;
typedef struct {
    u8 pad0[0x1A3];
    u8 f1A3;
    u8 pad1A4[0x90];
    Part4a0a8 *f234;
    u8 pad238[8];
    Part4a0a8 *f240;
} Obj4a0a8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Mat32;
typedef struct {
    u8 pad0[0x19A42];
    s16 f19A42;
    s16 f19A44;
    s16 f19A46;
} S_800c76b0;
typedef struct {
    s32 c0;
    s32 c1;
    s32 c2;
    s32 c3;
} MirrorPlaneVec;
typedef struct {
    u32 f00;
    u8 pad0[0x28 - 4];
    u8 f28;
    u8 pad1[0x234 - 0x29];
    void *f234;
} S4a3e0Arg;
typedef struct {
    u8 pad0[0x24];
    u8 *f24;
} S4a3e0Sub;
typedef struct {
    u8 pad0[0x1827C];
    S4a3e0Sub *f1827c;
    u8 pad1[0x19A41 - 0x18280];
    u8 f19a41;
    u8 pad2[0x215FC - 0x19A42];
    s16 f215fc;
} S4a3e0Glob;
typedef struct {
    u32 f00;
    u8 pad0[0x48];
    s32 f4c;
    u8 pad1[0x178 - 0x50];
} S4a490Item;
typedef struct {
    u8 pad0[0x1A3];
    u8 f1a3;
    u8 pad1[0x234 - 0x1A4];
    S4a490Item *f234;
} S4a490Obj;
typedef struct {
    u8 pad[0x24];
    u8 *f24;
} S4a490Room;
typedef struct {
    u8 pad0[0x1827C];
    S4a490Room *f1827c;
    u8 pad1[0x19A41 - 0x18280];
    u8 f19a41;
    u8 pad2[0x215FC - 0x19A42];
    s16 f215fc;
} S4a490Glob;
typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} S_Sub;
typedef struct {
    u8 pad0[0x1827C];
    S_Sub *unk1827C;
    u8 pad1[0x19A41 - 0x18280];
    u8 unk19A41;
    s16 unk19A42;
    u8 pad2[0x215FC - 0x19A44];
    s16 unk215FC;
} S_800c76b0_u1;
typedef struct {
    s32 unk0;
    s32 unk4[3];
    s32 unk10[4];
} S_Sp50;
typedef struct {
    union {
        struct {
            s16 ob[3];
            s16 flag;
        } s;
        struct {
            s16 x;
            s16 y;
            u32 z_flag;
        } p;
    } v;
    s16 tc[2];
    s8 n[3];
    u8 padF;
} Vtx4a5bc;
typedef struct {
    Vtx4a5bc *src;
    u8 pad4[8];
    s16 vtx_idx;
    s16 count;
} Entry4a5bc;
typedef struct {
    s32 cnt;
    u32 pad4;
    Entry4a5bc *entries;
} Hdr4a5bc;
typedef struct {
    u8 pad0[0x48];
    Vtx4a5bc *f48;
} ObjA4a5bc;
typedef struct {
    u8 pad0[0xC8];
    Hdr4a5bc *fC8;
    u8 padCC[0x6C];
    u16 f138;
} ObjB4a5bc;

extern u32 g_t64rq_cur_draw_flags;
extern s16 g_mirror_normal_disp_table[2][30];

extern void gte_mtx_transpose(MATRIX *, MATRIX *);
extern void gte_apply_matrix_lv_asm(MATRIX *, VECTOR *, VECTOR *);
extern void gte_mul_matrix0_asm(MATRIX *, MATRIX *, MATRIX *);
extern void skelanim_render_actor(S4a3e0Arg *, void *, u32, void *);
extern void camutil_set_mirror_matrix(s32 *, s32 *);
void mirror_cull_actor_parts(S4a490Obj *arg0);

s32 mirror_alloc_passthrough_a(s32 arg0, s32 arg1) {
    return arg1;
}

s32 mirror_alloc_passthrough_b(s32 arg0, s32 arg1) {
    return arg1;
}

void mirror_reloc_model_ptrs(S49fa0Hdr *arg0) {
    s32 cnt = arg0->f04;
    S49fa0Ent *p = arg0->arr;
    u32 base = (u32)p;

    do {
        p->f00 += base;
        p->f08 += base;
        p->f10 += base;
        p->f18 += base;
        p++;
        cnt--;
    } while (cnt != 0);
}

void mirror_calc_rel_matrix(MATRIX *arg0, MATRIX *arg1, MATRIX *arg2) {
    MATRIX mat;
    VECTOR v;

    gte_mtx_transpose(arg0, &mat);
    gte_mul_matrix0_asm(&mat, arg1, arg2);
    v.vx = arg1->t[0] - arg0->t[0];
    v.vy = arg1->t[1] - arg0->t[1];
    v.vz = arg1->t[2] - arg0->t[2];
    gte_apply_matrix_lv_asm(&mat, &v, &v);
    arg2->t[0] = v.vx;
    arg2->t[1] = v.vy;
    arg2->t[2] = v.vz;
}

void mirror_pre_pass_noop(void) {

}

void mirror_clone_actor_parts(Obj4a0a8 *arg0) {
    Part4a0a8 *src = arg0->f234;
    Part4a0a8 *dst = arg0->f240;
    s32 cnt = arg0->f1A3;

    do {
        dst->f0 = src->f0;
        dst->f8 = src->f8;
        dst->f38 = src->f38;
        dst->f64 = src->f64;
        dst->f12C = src->f12C;
        dst->f11C = src->f11C;
        dst->f111 = src->f111;
        dst->f112 = src->f112;
        dst->f11E = src->f11E;
        dst->f124 = src->f124;
        dst->f114 = src->f114;
        dst->f58 = src->f58;
        dst->f28 = src->f28;
        dst->f130 = src->f130;
        dst->f134 = src->f134;
        dst->f138 = src->f138;
        dst->f13C = src->f13C;
        dst->f140 = src->f140;
        src++;
        dst++;
        cnt--;
    } while (cnt != 0);
}

void mirror_reflect_cam_matrix(Mat32 *arg0, Mat32 *arg1, u8 arg2, s16 arg3) {
    *arg1 = *arg0;
    if (arg2 == 1) {
        arg1->f4 = arg0->f4 + (arg3 - arg0->f4) * 2;
        arg1->f10 = arg0->f10 + (arg3 - arg0->f10) * 2;
    } else if (arg2 == 0) {
        arg1->fC = arg0->fC + (arg3 - arg0->fC) * 2;
        arg1->f18 = arg0->f18 + (arg3 - arg0->f18) * 2;
    } else {
        arg1->f8 = arg0->f8 + (arg3 - arg0->f8) * 2;
        arg1->f14 = arg0->f14 + (arg3 - arg0->f14) * 2;
    }
}

u8 mirror_is_point_visible(void *arg0_, u32 arg1, void *arg2_) {
    extern S_800c76b0 g_game_state;

    s32 arg0 = (s32)arg0_;
    s32 arg2 = (s32)arg2_;
    S_800c76b0 *g = &g_game_state;
    s32 off = (arg1 * 8) & 0x3F8;
    s32 a = ((MirrorPlaneVec *)(arg2 - off))->c2 - g->f19A42;
    s32 b = ((MirrorPlaneVec *)(arg0 - off))->c3 - g->f19A42;

    if ((a ^ b) < 0) {
        return 0;
    }
    {
        s32 v0 = *(s32 *)(off + arg2);
        s32 v1 = *(s32 *)(off + arg0 + 4);
        return (u32)((((v0 - v1) * b) / (a + b) + v1) - g->f19A46) < (u32)(g->f19A44 - g->f19A46);
    }
}

void mirror_render_actor(S4a3e0Arg *arg0) {
    extern S4a3e0Glob g_game_state;

    s32 pad[24];
    (void)pad;

    if (g_game_state.f19a41 == 2 || mirror_is_point_visible(g_game_state.f1827c->f24 + (g_game_state.f215fc << 5), g_game_state.f19a41, &arg0->f28)) {
        mirror_cull_actor_parts(arg0);
        g_t64rq_cur_draw_flags |= 1;
        skelanim_render_actor(arg0, arg0->f234, arg0->f00, &arg0->f28);
        g_t64rq_cur_draw_flags &= ~1;
    }
}

void mirror_cull_actor_parts(S4a490Obj *arg0) {
    extern S4a490Glob g_game_state;

    S4a490Item *p = arg0->f234;
    s32 count = arg0->f1a3;
    u8 f41 = g_game_state.f19a41;
    u8 *base = g_game_state.f1827c->f24 + (g_game_state.f215fc << 5);

    do {
        if (p->f00 & 0x8000) {
            p->f00 &= ~0x4000;
            if (mirror_is_point_visible(base, f41, &p->f4c) == 0) {
                p->f00 |= 0x4000;
            }
        }
        count--;
        p++;
    } while (count != 0);
}

void mirror_setup_reflected_cam(void) {
    extern S_800c76b0_u1 g_game_state;

    u8 pad[64];
    S_Sp50 sp50;

    mirror_reflect_cam_matrix(g_game_state.unk1827C->unk24 + (g_game_state.unk215FC << 5), &sp50, g_game_state.unk19A41, g_game_state.unk19A42);
    camutil_set_mirror_matrix(sp50.unk4, sp50.unk10);
}

void mirror_post_pass_noop(void) {

}

void mirror_displace_mesh_normals(ObjA4a5bc *arg0, ObjB4a5bc *arg1) {
    Hdr4a5bc *hdr = arg1->fC8;
    Vtx4a5bc *dst_base = arg0->f48;
    Entry4a5bc *entry = hdr->entries;
    s32 scale;
    s32 cnt;
    s32 delta[3];

    if (dst_base == NULL || entry == NULL) {
        if (entry != NULL) {
            hdr->entries = NULL;
        }
        return;
    }
    {
        u16 idx = arg1->f138;
        s32 col = idx & 0x7FFF;
        s32 row = idx >> 15;
        scale = g_mirror_normal_disp_table[row][col];
    }
    cnt = hdr->cnt;
    for (;;) {
        Vtx4a5bc *src;
        Vtx4a5bc *dst;
        s32 n;
        if (--cnt == -1) {
            break;
        }
        src = entry->src;
        n = entry->count;
        dst = &dst_base[entry->vtx_idx];
        for (;;) {
            if (n == 0) {
                goto inner_done;
            }
            n -= 3;
            delta[0] = (src->n[0] * scale) >> 6;
            delta[1] = (src->n[1] * scale) >> 6;
            delta[2] = (src->n[2] * scale) >> 6;

            dst->v.p.z_flag = src->v.p.z_flag;
            dst->v.s.ob[0] = src->v.s.ob[0] + delta[0];
            dst->v.s.ob[1] = src->v.s.ob[1] + delta[1];
            dst->v.s.ob[2] = src->v.s.ob[2] + delta[2];
            dst->v.s.flag = src->v.s.flag;
            dst++;
            src++;

            dst->v.p.z_flag = src->v.p.z_flag;
            dst->v.s.ob[0] = src->v.s.ob[0] + delta[0];
            dst->v.s.ob[1] = src->v.s.ob[1] + delta[1];
            dst->v.s.ob[2] = src->v.s.ob[2] + delta[2];
            dst->v.s.flag = src->v.s.flag;
            dst++;
            src++;

            dst->v.p.z_flag = src->v.p.z_flag;
            dst->v.s.ob[0] = src->v.s.ob[0] + delta[0];
            dst->v.s.ob[1] = src->v.s.ob[1] + delta[1];
            dst->v.s.ob[2] = src->v.s.ob[2] + delta[2];
            dst->v.s.flag = src->v.s.flag;
            dst++;
            src++;
        }
        inner_done:
        entry++;
    }
}
