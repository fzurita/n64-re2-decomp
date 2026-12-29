/* Merged Pure-C TU: ovl01/game/ovl01_mod_098 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19a3c;
    u8 pad1[0x40];
    u32 f19a80;
} S84510;
typedef struct {
    u8 pad[0x7800];
    void *ptr;
} Unk8456c;
typedef struct {
    u8 pad0[0x24];
    u8 *f24;
    u8 pad28[0x42];
    u16 f6A;
} CamData8457C;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x74];
    CamData8457C *f1827C;
    u8 pad18280[0x10];
    s32 f18290;
    u8 pad18294[0x17AD];
    u8 f19A41;
    u8 pad19A42[0x1A];
    s32 f19A5C;
    u8 pad19A60[0x7B9C];
    s16 f215FC;
} Sys8457C;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    s16 m[3][3];
    s16 pad;
    Vec3i t;
} Mat8457C;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[4];
} SprInfo8457C;
typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u8 pad1A[7];
    u8 f21;
    u8 pad22[2];
    s16 f24;
    s16 f26;
    s16 f28;
    u8 pad2A[2];
    s16 f2C;
    s16 f2E;
    s16 f30;
    u8 pad32[2];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0xA];
    s32 f44;
    s32 f48;
    Mat8457C f4C;
    u8 pad6C[4];
    SprInfo8457C *f70;
    u8 pad74[8];
} Slot8457C;
typedef struct {
    u8 pad0[0x7800];
    void *f7800;
} Buf8457C;
typedef struct {
    u8 pad_0[3];
    u8 f_0x3;
    u32 f_0x4;
    u32 f_0x8;
    u32 f_0xC;
    u32 f_0x10;
    u32 f_0x14;
    u32 f_0x18;
    u32 f_0x1C;
    u32 f_0x20;
    void *f_0x24;
} Poly84A84;
typedef struct {
    u8 pad_0[4];
    u16 f_0x4;
    u16 f_0x6;
    u8 pad_8[0x14];
    u8 f_0x1C;
    u8 pad_1D;
    u8 f_0x1E;
    u8 pad_1F[0x13];
    u16 f_0x32;
    u8 f_0x34[6];
    u16 f_0x3A;
    u8 pad_3C[0x38];
    u8 *f_0x74;
} Obj84A84;
typedef struct {
    u16 f_0x0;
    u16 f_0x2;
} TblC860;
typedef struct {
    u8 pad[0x1C];
} Tex4128;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 tag;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
    void *tex;
} QuadPkt;
typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
    u8 pad08[0x14];
    u8 f1C;
    u8 pad1D[0x15];
    u16 f32;
    u8 pad34[6];
    u16 f3A;
    u8 pad3C[0x38];
    u8 *f74;
} Arg84E04;
typedef struct {
    u8 u;
    u8 v;
    s8 x;
    s8 y;
} Entry4;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} G800c76b0;
typedef struct {
    u16 f0;
    u16 f2;
} Entry11c860;
typedef struct {
    u8 raw[0x1C];
} Entry124128;

extern Mat8457C g_cam_view_mtx;
extern Mat8457C g_cam_mirror_view_mtx;
extern Slot8457C g_esp_slot_pool[96];
extern Slot8457C g_esprnd_work_slots_base[];
extern u8 g_esprnd_quad_pool_half_end[];

extern void gte_rot_matrix_yxz(s32 *, Mat8457C *);
extern void gte_comp_matrix_asm(Mat8457C *, Mat8457C *, Mat8457C *);
extern void gte_set_rot_matrix(Mat8457C *);
extern void gte_set_trans_matrix(Mat8457C *);
extern void prim_reset_rdp_cache(void);
extern s32 prim_draw_ft4_batch_sorted(s32, void *, void *);
extern u8 mirror_is_point_visible(void *, s32, Vec3i *);
extern s32 geom2d_point_in_quad(Vec3i *, s32);
extern void gte_calc_cam_dist(s32 *);
extern s16 gte_read_screen_z(void);
extern void gte_rot_trans_pers3(SVECTOR *, SVECTOR *, SVECTOR *);
extern void gte_read_sxy3_packed(void *, void *, void *);
extern s32 prim_draw_poly_ft4_quad(s32, void *, s32);
s32 esprnd_build_all_effects(void);
u16 esprnd_emit_billboard_quads(Poly84A84 *arg0, Obj84A84 *arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void esprnd_emit_oriented_quads(Arg84E04 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void esprnd_render_if_enabled(void) {
    extern S84510 g_game_state;

    s32 pad[2];
    (void)pad;
    if (!(g_game_state.f19a80 & 0x80000) || (g_game_state.f19a3c & 0x04000100) != 0x04000000) {
        esprnd_build_all_effects();
    }
}

void esprnd_reset_quad_cursor(void) {
    extern Unk8456c g_esprnd_quad_pool_buf;

    g_esprnd_quad_pool_buf.ptr = &g_esprnd_quad_pool_buf;
}

s32 esprnd_build_all_effects(void) {
    extern Sys8457C g_game_state;
    extern Buf8457C g_esprnd_quad_pool_buf;

    Mat8457C m1;
    Mat8457C m2;
    Mat8457C m3;
    Vec3i pos2;
    s32 sp90;
    s32 sp94;
    u32 sp98;
    s32 sp9C;
    Slot8457C *p;
    u8 *dst;
    Sys8457C *g;
    Mat8457C *mat0;
    Mat8457C *mat1;
    u8 *end_buf;
    s32 mode, a2, a6;

    prim_reset_rdp_cache();
    g = &g_game_state;
    dst = (u8 *)&g_esprnd_quad_pool_buf;
    {
        u8 *cam = (u8 *)g->f1827C;
        sp98 = ((CamData8457C *)(cam + (g_game_state.f215FC << 5)))->f6A >> 7;
    }
    p = g_esprnd_work_slots_base;
    sp90 = g->f18290;
    mat0 = &g_cam_view_mtx;
    mat1 = &g_cam_mirror_view_mtx;
    end_buf = g_esprnd_quad_pool_half_end;
    gte_set_rot_matrix(mat0);
    gte_set_trans_matrix(mat0);
loop:
    p--;
    {
        u16 flags;
        mode = p->f34;
        a2 = p->f36;
        a6 = p->f38;
        m2.t.x = mode;
        m2.t.y = a2;
        m2.t.z = a6;
        if (((u32)a2 << 1) & 1U) { a2 += 1; }
        flags = p->f18;
        if (flags != 0) {
            SprInfo8457C *info = &p->f70[p->f21];
            s32 cnt = info->f01;
            if ((flags & 0xA000) == 0xA000 && geom2d_point_in_quad(&m2.t, sp90) != 0) {
                if (cnt != 0) {
                    mode = 0x2C;
                    if (flags & 0x1000) {
                        mode = 0x2E;
                    }
                    a2 = info->f03;
                    a6 = info->f00;
                    if (flags & 0x200) {
                        m2.t.x = p->f2C + p->f24;
                        m2.t.y = p->f2E + p->f26;
                        m2.t.z = p->f30 + p->f28;
                        gte_rot_matrix_yxz(&p->f44, &m2);
                        gte_comp_matrix_asm(&p->f4C, &m2, &m3);
                        gte_comp_matrix_asm(mat0, &m3, &m1);
                        gte_set_rot_matrix(&m1);
                        gte_set_trans_matrix(&m1);
                        if (g_game_state.f19A5C & 0x10000) {
                            if ((u32)(cnt * 0x50) + (u32)dst < (u32)end_buf) {
                                esprnd_emit_oriented_quads(p, a2, cnt, sp98, sp94, mode, a6);
                                pos2.x = p->f34;
                                pos2.y = p->f36;
                                pos2.z = p->f38;
                                if (mirror_is_point_visible(g->f1827C->f24 + (g_game_state.f215FC << 5), g->f19A41, &pos2) != 0) {
                                    gte_comp_matrix_asm(mat1, &m3, &m1);
                                    gte_set_rot_matrix(&m1);
                                    gte_set_trans_matrix(&m1);
                                    goto call_e04;
                                }
                                sp9C = 1;
                            } else {
                                p->f18 = 0;
                            }
                        } else if (dst + cnt * 0x28 < end_buf) {
                        call_e04:
                            esprnd_emit_oriented_quads(p, a2, cnt, sp98, sp94, mode, a6);
                            sp9C = 1;
                        } else {
                            p->f18 = 0;
                        }
                    } else {
                        if (sp9C != 0) {
                            gte_set_rot_matrix(mat0);
                            gte_set_trans_matrix(mat0);
                            sp9C = 0;
                        }
                        if (g_game_state.f19A5C & 0x10000) {
                            s32 sz = cnt * 0x28;
                            u8 *next = dst + sz;
                            if (next + sz < end_buf) {
                                if (esprnd_emit_billboard_quads(dst, p, a2, cnt, sp98, sp94, mode, a6) != 0) {
                                    dst = next;
                                }
                                pos2.x = p->f34;
                                pos2.y = p->f36;
                                pos2.z = p->f38;
                                if (mirror_is_point_visible(g->f1827C->f24 + (g_game_state.f215FC << 5), g->f19A41, &pos2) != 0) {
                                    gte_set_rot_matrix(mat1);
                                    gte_set_trans_matrix(mat1);
                                    if (esprnd_emit_billboard_quads(dst, p, a2, cnt, sp98, sp94, mode, a6) != 0) {
                                        dst += sz;
                                    }
                                    sp9C = 1;
                                }
                            } else {
                                p->f18 = 0;
                            }
                        } else {
                            u8 *next = dst + cnt * 0x28;
                            if (next >= end_buf) {
                                p->f18 = 0;
                            } else if (esprnd_emit_billboard_quads(dst, p, a2, cnt, sp98, sp94, mode, a6) != 0) {
                                dst = next;
                            }
                        }
                    }
                }
            }
        }
    }
    if (p != g_esp_slot_pool) {
        goto loop;
    }
    g_esprnd_quad_pool_buf.f7800 = dst;
    g_game_state.f18204 = prim_draw_ft4_batch_sorted(g_game_state.f18204, &g_esprnd_quad_pool_buf, dst);
    return g_game_state.f18204;
}

u16 esprnd_emit_billboard_quads(Poly84A84 *arg0, Obj84A84 *arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    extern void gte_rot_trans_pers(void *);
    extern void gte_read_sxy_packed(s32 *);
    extern TblC860 k_esprnd_tex_clut_table[];
    extern Tex4128 g_esprnd_tex_descriptors[];

    struct { s32 a; s32 b; } sp;
    u32 w_scaled;
    u32 h_scaled;
    u32 sp1C;
    u32 x0;
    u32 y0;
    u32 step_x;
    u32 step_y;
    s32 scale;
    s32 t_scale;
    u32 tmp2;
    s32 dy_g;
    u32 m_hi;
    s32 flags;
    u16 code;
    s32 id;
    u32 sub;
    u8 *p;

    id = arg1->f_0x1C;
    gte_rot_trans_pers(&arg1->f_0x34);
    tmp2 = arg1->f_0x3A;
    t_scale = (s32)(arg2 * tmp2) * arg4;
    sp1C = arg2 << 8;
    sp.b = arg3;
    p = arg1->f_0x74 + (arg7 * 4);
    flags = arg1->f_0x32 >> 1;
    flags -= 0x20;
    flags &= 0x60;

    if (gte_read_screen_z() < 0) {
        return 0;
    }
    gte_calc_cam_dist(&sp.a);
    if ((sp.a >> 9) == 0) {
        return 0;
    }
    if ((u32)sp.a > 0x7FFFU) {
        sp.a = 0x7FFF;
    }
    gte_read_sxy_packed(&sp.b);
    dy_g = sp.a << 4;
    scale = t_scale / dy_g;
    m_hi = arg1->f_0x4;
    w_scaled = (u32)scale * m_hi;
    step_x = w_scaled / arg2;
    h_scaled = (u32)scale * arg1->f_0x6;
    x0 = (u32)sp.b & 0xFFFF0000U;
    y0 = (u32)sp.b << 16;
    sp.b = scale;
    step_y = h_scaled / arg2;

    if (step_x > 0x1FFFFU) {
        arg2--;
    }
    if (step_y > 0x1FFFFU) {
        sp1C -= 0x100;
    }

    sub = arg1->f_0x1E;
    if (id == 3 || id == 4) {
        if (sub & 1) {
            code = 2;
            if (sub == 0x1D) {
                code = 0x10;
            }
        } else {
            code = 0x21;
            if (sub != 0x12) {
                code = 0x22;
                flags = 0;
            }
        }
    } else if (id == 2 && sub == 0xD) {
        code = 2;
    } else if (id == 0x1A && sub == 9) {
        code = 0x10;
    } else {
        code = k_esprnd_tex_clut_table[id].f_0x2;
    }

loop:
    {
        u32 u0, v0, ya;
        arg0->f_0x3 = code;
        t_scale = (s8)p[2];
        m_hi = t_scale * (s32)step_x;
        tmp2 = (s8)p[3];
        dy_g = (s32)tmp2 * (s32)step_y;
        sub = x0 + m_hi;
        sp.b = sub;
        t_scale = sub + w_scaled;
        m_hi = 0xFFFF0000U;
        t_scale &= m_hi;
        sub &= m_hi;
        *(s32 *)((u32)&sp.b | (((u32)arg0 << 1) & 1U)) = sub;
        ya = y0 + dy_g;
        tmp2 = ya + h_scaled;
        tmp2 >>= 16;
        sp.a = ya;
        ya >>= 16;
        {
            u32 c4 = sub | ya;
            do { *(s32 *)((u32)&sp.a | (((u32)arg0 << 1) & 1U)) = ya; } while (0);
            arg0->f_0xC = (u32)t_scale | ya;
            sub |= tmp2;
            arg0->f_0x1C = (u32)t_scale | tmp2;
            arg0->f_0x4 = c4;
            arg0->f_0x14 = sub;
        }

        u0 = (u32)p[0] << 24;
        t_scale = u0 + (arg2 << 24);
        sp.b = u0;
        v0 = p[1];
        p += 4;
        arg0->f_0x24 = &g_esprnd_tex_descriptors[id];
        { u32 s8 = sp1C << 8; v0 <<= 16; do { tmp2 = v0 + s8; } while (0); }
        {
            u32 c8 = u0 | v0 | flags;
            u32 c10 = u0 | tmp2;
            u32 c18;
            do { sp.a = v0; } while (0);
            c18 = (u32)t_scale | v0;
            arg0->f_0x8 = c8;
            arg0->f_0x20 = (u32)t_scale | tmp2;
            arg0->f_0x10 = c10;
            arg0->f_0x18 = c18;
        }
        ((s16 *)arg0)[0x11] = 1;
        ((s16 *)arg0)[0xD] = gte_read_screen_z();
        arg0++;
        if (--arg3 != 0) {
            goto loop;
        }
    }

    if (((u32)arg0 << 1) & 1U) {
        s32 dm = (s32)arg2 * (s32)arg0;
        if (arg0->f_0x10) {
            arg0->f_0xC = x0 + (u32)dm;
        }
    }
    return 1;
}

void esprnd_emit_oriented_quads(Arg84E04 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern G800c76b0 g_game_state;

    extern void gte_rot_trans_pers(SVECTOR *);
    extern void gte_read_sxy_packed(void *);
    extern Entry11c860 k_esprnd_tex_clut_table[];
    extern Entry124128 g_esprnd_tex_descriptors[];

    QuadPkt pkt;
    SVECTOR v[4];
    s32 sx, sy;
    u32 dx, dy;
    union {
        u16 s;
        u8 b[2];
    } clut;
    Entry4 *p;
    s32 tpage;
    QuadPkt *pp = &pkt;
    u32 a, d, c, b;

    {
        s32 tx, ty;
        c = arg0->f3A * (arg3 >> 4);
        p = (Entry4 *)arg0->f74 + arg6;
        tx = ((s32)c * arg0->f04) >> 12;
        tpage = arg0->f32 >> 1;
        tpage -= 0x20;
        tpage &= 0x60;
        ty = ((s32)c * arg0->f06) >> 12;
        clut.s = k_esprnd_tex_clut_table[arg0->f1C].f2;
        sx = tx;
        dx = (u32)(arg1 * tx) >> 12;
        v[0].vz = 0;
        v[1].vz = 0;
        v[2].vz = 0;
        v[3].vz = 0;
        sy = ty;
        dy = (u32)(arg1 * ty) >> 12;
        arg1--;
    }
loop:
    a = (p->x * sx) >> 12;
    c = (p->y * sy) >> 12;
    b = a + dx;
    d = c + dy;
    v[0].vx = a;
    v[2].vx = a;
    v[1].vx = b;
    v[3].vx = b;
    v[0].vy = c;
    v[1].vy = c;
    v[2].vy = d;
    v[3].vy = d;

    a = p->u << 24;
    c = p->v << 16;
    b = a + (arg1 << 24);
    d = c + (arg1 << 16);

    gte_rot_trans_pers(&v[0]);
    if (((u32)p << 1) & 1U) { pp->uv2 = d; }
    gte_read_sxy_packed(&pp->xy0);
    {
        s32 z = gte_read_screen_z();
        if (gte_read_screen_z() < 0) {
            return;
        }
        gte_rot_trans_pers3(&v[1], &v[2], &v[3]);
        if (((u32)z >> 9) == 0) {
            return;
        }
        if ((u32)z > 0x7FFFU) {
            return;
        }
        pp->uv0 = a | c | tpage;
        pp->uv1 = b | c;
        pp->uv2 = a | d;
        pp->uv3 = b | d;
        pp->tag = arg5 | ~0xFF;
        ((s16 *)&pp->uv2)[1] = z;
        gte_read_sxy3_packed(&pp->xy1, &pp->xy2, &pp->xy3);
        pp->tex = &g_esprnd_tex_descriptors[arg0->f1C];
        ((s16 *)&pp->uv3)[1] = 1;
        ((u8 *)&pp->tag)[3] = clut.b[1];
        g_game_state.f18204 = prim_draw_poly_ft4_quad(g_game_state.f18204, pp, 0);
        p++;
        if (--arg2 != 0) {
            goto loop;
        }
    }
}

void esprnd_init_quad_pool(void) {
    extern s32 g_esprnd_quad_pool_buf;

    s32 *var_v0;
    s32 var_v1;

    var_v0 = &g_esprnd_quad_pool_buf;
    var_v1 = 0x300;
    do {
        (*(s16 *)((s8 *)(var_v0) + (0x22))) = 0;
        var_v1 -= 1;
        var_v0 += 0xA;
    } while (var_v1 != 0);
    esprnd_reset_quad_cursor();
}
