/* Merged Pure-C TU: ovl01/game/ovl01_mod_001 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x21270];
    s16 f21270;
} Sys24784;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0x82];
    s16 f94;
} Cam24784;
typedef struct {
    u8 pad0[0x16];
    u8 f16;
} Tex24784;
typedef struct {
    u16 v;
} WrapU16;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[8];
    void *f10;
    u8 pad14[4];
    void *f18;
    u8 pad1c[0x14];
    Gfx *f30;
    s32 f34;
} Task24d60;
typedef struct {
    u8 pad0[0x10];
    Gfx dl[0x2FFE];
    u8 pad18000[0x200];
    Gfx *f18200;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[8];
    void *f10;
    u8 pad14[4];
    void *f18;
    u8 pad1C[0x14];
    Gfx *f30;
    s32 f34;
} Task25130;
typedef struct {
    u8 pad0[0x18204];
    Gfx *f18204;
    Gfx *f18208;
} GlobalC76B0_u5;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x28];
    Gfx *f30;
    s32 f34;
} Task25350;
typedef struct {
    u32 f0;
    u32 f4;
    u64 *f8;
    u32 fC;
    u64 *f10;
    u32 f14;
    u64 *f18;
    u32 f1C;
    u64 *f20;
    u32 f24;
    u64 *f28;
    u64 *f2C;
    u64 *f30;
    u32 f34;
    u64 *f38;
    u32 f3C;
} Task;
typedef struct {
    s32 f00;
    s32 f04;
    void *f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    void *f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    void *f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} S254f4;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x28];
    Gfx *f30;
    s32 f34;
} Task25600;
typedef struct {
    s32 f00;
    s32 f04;
    void *f08;
    s32 f0c;
    void *f10;
    s32 f14;
    void *f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    void *f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} S2584c;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s32 f10;
} S25a60;
typedef struct {
    u8 pad[0x21270];
    s16 f21270;
} G800c76b0;
typedef struct {
    s32 v[10];
} Elem25b1c;
typedef struct Entry28 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Entry28;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    s32 f_0xC;
    s32 f_0x10;
    s32 f_0x14;
    s32 f_0x18;
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
} S_28;
typedef struct {
    u8 pad[0x28];
    u64 *f28;
    u64 *f2C;
} Task_u1;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Unk25ef0B;
typedef struct {
    s32 f0;
    Unk25ef0B *f4;
} Unk25ef0A;
typedef struct { s32 f0; u8 pad[0x10]; s32 f14; } S_768c;
typedef struct { s32 f0; S_768c *f4; } S_7678;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s32 f10;
    u8 pad0[2];
    s8 f16;
    s8 f17;
    u8 pad1[4];
    s16 f1C;
    s16 f1E;
    s32 f20;
} S_buf;
typedef struct {
    u8 pad[0x14];
    s32 f14;
    s32 f18;
} Arg2;
typedef struct { u8 pad[0x16]; s8 f16; s8 f17; } S_4eb8;
typedef struct {
    u8 pad[0x21270];
    s16 f21270;
} Unk2607c;

extern u32 D_801137dc;
extern u8 D_800e923c;
extern u32 D_8010b6fc;
extern s32 D_800c4ec8;
extern s32 D_800c4f30;
extern s32 D_800c4f48;
extern s32 D_800c56e8;
extern Cam24784 D_800e9174;
extern WrapU16 D_800e924a;
extern s32 D_0001f7c0;
extern s32 D_000bc630;
extern s32 D_800c4eb4;
extern s32 D_800c4f60;
extern s32 D_800c4f6c;
extern u8 D_800c56f4;
extern s32 D_8001f7c0;
extern s32 D_800bc630;
extern s32 D_800d0fe0;
extern s32 D_800de460;
extern s32 D_800efcc8;
extern s32 D_801344c0;
extern u8 D_80018a80[];
extern u8 D_80018b50[];
extern u64 D_800c56f8[];
extern s32 D_800c6058;
extern u64 D_800c6378[];
extern s32 D_800c69b8;
extern s32 D_800e910c;
extern s32 D_8010b6e8;
extern s32 D_8010b6d0;
extern s32 D_800c52d8;
extern s32 D_800c52dc;
extern u16 D_800c4eb6;
extern s32 D_8010b6f8;
extern s32 D_800c7640;
extern s32 D_800c4f70;
extern s32 D_800c4f74;
extern s32 D_800c56e0;
extern s32 D_800c764c;
extern s32 D_800c7650;
extern s32 D_800c7654;
extern s32 D_800c7658;
extern s32 D_800c765c;
extern s32 D_800c7660;
extern s32 D_800c7664;
extern s32 D_800c7668;
extern s32 D_800c766c;
extern s32 D_800c7670;
extern s32 D_801314cc;
extern s32 D_800e924c;
extern s32 D_800c7674;
extern u32 D_800c4ea4;
extern s32 D_800c52c8;
extern Unk25ef0B D_800c7680;
extern S_768c D_800c768c;
extern s32 D_800c4f34;
extern s32 D_800c4f4c;

extern void rom_archive_init(void);
extern void n64_sched_apply_vi_features(void);
extern void func_8000e350(s32);
extern void arena_set_align_mode(s32);
extern s32 arena_malloc_wrap(s32);
extern void t64rq_init_bucket_pool(void);
extern s32 arena_alloc_intsafe(s32);
extern s32 pad_ring_init_all(s32);
extern s32 arena_alloc_top_down(s32);
extern void func_8000e210(S25a60 *);
extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gfx_cam_update_viewport(void);
extern s32 main_queue_bg_image();
extern s32 main_request_bg_zbuf_clear();
extern s32 n64_sched_set_prof_limit();
void gfx_set_video_mode(s32 arg0);

Gfx *gfx_clear_framebuffers(Gfx *gdl) {
    extern u32 D_8010b6e0;
    extern u32 D_8010b6e4;
    extern u32 D_801137f0;
    extern u32 D_801137f4;

    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFF100000 | ((D_801137f0 - 1) & 0xFFF);
        _g->w1 = D_8010b6e0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137f0 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137f4 * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0x00300000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x0F0A4000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | (((D_801137f0 - 1) & 0x3FF) << 14) | (((D_801137f4 - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFF100000 | ((D_801137f0 - 1) & 0xFFF);
        _g->w1 = D_8010b6e4;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | (((D_801137f0 - 1) & 0x3FF) << 14) | (((D_801137f4 - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    return gdl;
}

Gfx *gfx_clear_zbuffer(Gfx *g) {
    extern u32 D_800c4f18[1];

    extern u32 D_801137d8;

    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
        _g->w1 = D_800c4f18[0];
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0x00300000;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x0F0A4000;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xF7000000;
        _g->w1 = 0xFFFDFFFD;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    return g;
}

Gfx *gfx_draw_bg_zbuffer(Gfx *gdl) {
    extern u32 D_801137d8;

    extern s32 D_800c4f08;

    switch (D_800e923c) {
        case 0:
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3001001;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE200001C;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3000A01;
                _g->w1 = 0x00200000;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0x0A000000;
                _g->w1 = (u32)&D_800c4f08;
            }
            break;
        case 3:
        case 4:
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE7000000;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
                _g->w1 = D_8010b6fc;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xED000000;
                _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) |
                         ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3000A01;
                _g->w1 = 0x00300000;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xFCFFFFFF;
                _g->w1 = 0xFFFE793C;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE200001C;
                _g->w1 = 0x0F0A4000;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xF7000000;
                _g->w1 = 0xFFFCFFFC;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) |
                         (((D_801137dc - 1) & 0x3FF) << 2);
                _g->w1 = 0;
            }
            break;
        case 1:
        case 2:
        case 5:
            break;
    }
    return gdl;
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
Gfx *gfx_draw_bg_color(Gfx *gdl, u32 arg1) {
    extern u32 D_801137d8;
    extern Tex24784 D_800c4eb8;

    extern Tex24784 D_800c4f08;
    extern Sys24784 D_800c76b0;

    D_800c4ec8 = D_800c56e8 - (D_800c76b0.f21270 * (s32)(D_801137d8 << 1));
    switch (D_800e923c) {
    case 2:
    case 4:
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xFF100000 | ((D_801137d8 - 1) & 0xFFF), arg1);
        GBI(gdl++, 0xED000000, (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF));
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, (D_800e924a.v << 16) | D_800e924a.v);
        GBI(gdl++, 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2), 0);
        break;
    case 0:
    case 3:
        GBI(gdl++, 0xE200001C, 0);
        GBI(gdl++, 0xE3000A01, 0x200000);
        GBI(gdl++, 0x0A000000, (u32)&D_800c4eb8);
        break;
    case 5:
        GBI(gdl++, 0xED000000, 0x5003C0);
        GBI(gdl++, 0xFF10013F, arg1);
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, 0);
        GBI(gdl++, 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2), 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE200001C, 0x504240);
        GBI(gdl++, 0xFCFF97FF, 0xFF2CFE7F);
        GBI(gdl++, 0xE3000A01, 0);
        if (D_800e9174.f10 != -32768 && D_800e9174.f10 != 32767) {
            if (D_800e9174.f10 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (D_800e9174.f10 >> 7)) & 0xFF);
            }
            if (D_800c4eb8.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&D_800c4f30);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&D_800c4eb8);
        }
        GBI(gdl++, 0xE7000000, 0);
        if (D_800e9174.f94 != -32768 && D_800e9174.f94 != 32767) {
            if (D_800e9174.f94 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (D_800e9174.f94 >> 7)) & 0xFF);
            }
            if (D_800c4f08.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&D_800c4f48);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&D_800c4f08);
        }
        GBI(gdl++, 0xE7000000, 0);
        break;
    }
    return gdl;
}

void gfx_build_main_3d_task(void) {
    extern u32 D_8010b6e0;
    extern u32 D_8010b6e4;
    extern u32 D_801137d8;
    extern s32 D_8001b740;
    extern s32 D_800bb680;
    extern Task24d60 *D_800c56ec;

    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800efc60;
    extern s32 D_800efd30;

    Gfx *g;
    u32 fb;

    D_800c56ec->f10 = &D_8001b740;
    D_800c56ec->f18 = &D_800bb680;
    g = D_800c56ec->f30;
    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efc60;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efd30;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = D_8010b6fc;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF);
    }
    if (D_800c4f60 != 0) {
        g = gfx_draw_bg_zbuffer(g);
        {
            Gfx *_g = g++;
            _g->w0 = 0xE7000000;
            _g->w1 = 0;
        }
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = D_800c56f4 ? D_8010b6e0 : D_8010b6e4;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF);
    }
    if (D_800c4f60 != 0 || D_800e923c == 2 || D_800e923c == 3) {
        if (D_800c56f4 == 0) {
            fb = D_8010b6e4;
        } else {
            fb = D_8010b6e0;
        }
        g = gfx_draw_bg_color(g, fb);
        {
            Gfx *_g = g++;
            _g->w0 = 0xE7000000;
            _g->w1 = 0;
        }
        D_800c4f60 = 0;
        D_800c4f6c = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
        _g->w1 = D_800c56f4 ? D_8010b6e0 : D_8010b6e4;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE1000000;
        _g->w1 = (u32)&D_000bc630;
        _g = g++;
        _g->w0 = 0xDD0007FF;
        _g->w1 = (u32)&D_0001f7c0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efc60;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFE000000;
        _g->w1 = D_8010b6fc;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)D_800c76b0.dl;
    }
    {
        Gfx *_g = D_800c76b0.f18200++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = D_800c76b0.f18200++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    D_800c56ec->f04 = 6;
    D_800c56ec->f34 = 0;
}

void gfx_build_overlay_2d_task(void) {
    extern u32 D_801137d8;
    extern Task25130 *D_800c56f0;

    extern GlobalC76B0_u5 D_800c76b0;
    extern s32 D_800efc60;

    Gfx *g;

    D_800c56f0->f10 = &D_8001f7c0;
    D_800c56f0->f18 = &D_800bc630;
    g = D_800c56f0->f30;

    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efcc8;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFE000000;
        _g->w1 = D_8010b6fc;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)&D_800d0fe0;
    }
    {
        Gfx *_g = D_800c76b0.f18204++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efc60;
    }
    {
        Gfx *_g = D_800c76b0.f18204++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = D_800c76b0.f18204++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)&D_800de460;
    }
    {
        Gfx *_g = D_800c76b0.f18208++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = D_800c76b0.f18208++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }

    D_800c56f0->f04 = 6;
    D_800c56f0->f34 = 0;
}

void gfx_build_bg_zbuf_task(void) {
    extern Task25350 *D_800c7648;

    extern Gfx D_800efc60[];
    extern Gfx D_800efd30[];

    Gfx *g = D_800c7648->f30;

    {
        Gfx *_g = g;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)D_800efc60;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)D_800efd30;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = D_8010b6fc;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF) | 0x800000);
    }

    if (D_801344c0 == 0) {
        g = gfx_draw_bg_zbuffer(g);
    }

    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }

    D_800c7648->f04 = 6;
    D_800c7648->f34 = 0;
}

void gfx_init_main_3d_ostask(Task *arg0) {
    extern Task *D_800c56ec;

    extern u64 *D_800c4ea0;
    extern u64 D_800c52e0[];
    extern u64 *D_800c56e4;

    D_800c56ec = arg0;
    arg0->f0 = 1;
    arg0->f8 = (u64 *)D_80018a80;
    arg0->fC = (u32)(D_80018b50 - D_80018a80);
    arg0->f14 = 0x1000;
    arg0->f1C = 0x800;
    arg0->f20 = D_800c52e0;
    arg0->f24 = 0x400;
    arg0->f28 = D_800c4ea0;
    arg0->f2C = D_800c56e4;
    arg0->f30 = D_800c56f8;
    arg0->f38 = NULL;
    arg0->f3C = 0;
}

void gfx_init_overlay_2d_ostask(S254f4 *arg0) {
    extern S254f4 *D_800c56f0;

    extern s32 D_800c4ea0;
    extern s32 D_800c52e0;
    extern s32 D_800c56e4;

    u8 *p = D_80018a80;
    D_800c56f0 = arg0;
    arg0->f00 = 1;
    arg0->f0c = D_80018b50 - p;
    arg0->f14 = 0x1000;
    arg0->f1c = 0x800;
    arg0->f20 = &D_800c52e0;
    arg0->f08 = p;
    arg0->f24 = 0x400;
    arg0->f28 = D_800c4ea0;
    arg0->f2c = D_800c56e4;
    arg0->f30 = &D_800c6058;
    arg0->f38 = 0;
    arg0->f3c = 0;
}

void gfx_init_bg_zbuf_ostask(Task *arg0) {
    extern u64 D_8001b740[];
    extern u64 D_800bb680[];
    extern Task *D_800c7648;

    extern u64 *D_800c4ea0;
    extern u64 *D_800c56e4;

    D_800c7648 = arg0;
    arg0->f0 = 1;
    arg0->f8 = (u64 *)D_80018a80;
    arg0->fC = (u32)(D_80018b50 - D_80018a80);
    arg0->f14 = 0x1000;
    arg0->f1C = 0x800;
    arg0->f10 = D_8001b740;
    arg0->f18 = D_800bb680;
    arg0->f20 = NULL;
    arg0->f24 = 0;
    arg0->f28 = D_800c4ea0;
    arg0->f2C = D_800c56e4;
    arg0->f30 = D_800c6378;
    arg0->f38 = NULL;
    arg0->f3C = 0;
}

void gfx_build_bg_color_task(void) {
    extern Task25600 *D_800c763c;
    extern s32 D_800efc60;
    extern s32 D_800efd30;
    extern u32 D_8010b6e0;
    extern u32 D_8010b6e4;
    extern u32 D_801137d8;

    Gfx *g = D_800c763c->f30;
    u32 fb;

    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efc60;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efd30;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = D_800c56f4 ? D_8010b6e4 : D_8010b6e0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF);
    }
    if (D_801344c0 == 0) {
        if (D_800c56f4 == 0) {
            fb = D_8010b6e0;
        } else {
            fb = D_8010b6e4;
        }
        g = gfx_draw_bg_color(g, fb);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
        _g->w1 = D_800c56f4 ? D_8010b6e4 : D_8010b6e0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    D_800c763c->f04 = 6;
    D_800c763c->f34 = 0;
}

void gfx_init_bg_color_ostask(S2584c *arg0) {
    extern s32 D_8001b740;
    extern s32 D_800bb680;
    extern s32 D_800c4ea0;
    extern s32 D_800c56e4;
    extern S2584c *D_800c763c;

    u8 *p = D_80018a80;
    D_800c763c = arg0;
    arg0->f00 = 1;
    arg0->f0c = D_80018b50 - p;
    arg0->f14 = 0x1000;
    arg0->f1c = 0x800;
    arg0->f10 = &D_8001b740;
    arg0->f08 = p;
    arg0->f18 = &D_800bb680;
    arg0->f28 = D_800c4ea0;
    arg0->f2c = D_800c56e4;
    arg0->f20 = 0;
    arg0->f24 = 0;
    arg0->f30 = &D_800c69b8;
    arg0->f38 = 0;
    arg0->f3c = 0;
}

void gfx_task_system_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 D_800c4ea0;
    extern s32 D_800c56e4;
    extern s16 *D_8010b6e0;
    extern s16 *D_8010b6e4;

    extern void main_queue_video_mode(s32);
    extern s32 D_801137f0;
    extern s32 D_801137f4;

    s32 i;
    s16 *p;
    s32 tmp;

    rom_archive_init();
    main_queue_video_mode(0xC);
    D_800e910c = -1;
    D_800c56e8 = D_8010b6e8;
    gfx_set_video_mode(0xC);
    n64_sched_apply_vi_features();
    func_8000e350(1);

    i = D_801137f0 * D_801137f4 * 2;
    if (D_8010b6e0 > D_8010b6e4) p = D_8010b6e4; else p = D_8010b6e0;
    while (--i != -1) {
        *p++ = 0;
    }

    arena_set_align_mode(3);
    tmp = arena_malloc_wrap(0x3A98);
    D_800c4ea0 = tmp;
    D_800c56e4 = tmp + 0x3A98;
    arena_set_align_mode(1);
    gfx_init_main_3d_ostask(arg0);
    gfx_init_overlay_2d_ostask(arg1);
    gfx_init_bg_zbuf_ostask(arg2);
    gfx_init_bg_color_ostask(arg3);
    t64rq_init_bucket_pool();
    D_8010b6d0 = pad_ring_init_all(arena_alloc_intsafe(1));
    arena_set_align_mode(3);
    D_800c52d8 = arena_alloc_top_down(0xAF800);
    D_800c52dc = arena_alloc_top_down(0x5C000);
    arena_set_align_mode(1);
}

void gfx_init_bg_sprites(void) {
    extern S25a60 D_800c4eb8;
    extern S25a60 D_800c4f08;
    extern G800c76b0 D_800c76b0;

    extern s32 D_801137d8;

    s16 v;

    D_800c4eb8.f02 = 0x800;
    D_800c4eb8.f06 = 0x800;
    D_800c4f08.f02 = 0x800;
    D_800c4f08.f06 = 0x800;
    D_800c4f08.f10 = D_8010b6f8;
    D_800c4eb8.f10 = D_800c56e8 - (D_800c76b0.f21270 * (D_801137d8 << 1));
    v = D_800c4eb6 << 2;
    D_800c4eb8.f0a = v;
    D_800c4eb8.f0e = v;
    D_800c4f08.f0a = v;
    D_800c4f08.f0e = v;
    func_8000e210(&D_800c4eb8);
    func_8000e210(&D_800c4f08);
}

s32 gfx_get_video_mode_idx(void) {
    return D_800c7640;
}

void gfx_apply_video_mode_entry(s32 arg0) {
    extern Elem25b1c D_800c4f80[];

    n64_sched_vi_configure_mode(
        D_800c4f80[arg0].v[0],
        D_800c4f80[arg0].v[1],
        D_800c4f80[arg0].v[2],
        D_800c4f80[arg0].v[3],
        D_800c4f80[arg0].v[4],
        D_800c4f80[arg0].v[5],
        D_800c4f80[arg0].v[6],
        D_800c4f80[arg0].v[7],
        D_800c4f80[arg0].v[8],
        D_800c4f80[arg0].v[9],
        D_800c4f70,
        D_800c4f74
    );
}

void gfx_set_video_mode(s32 arg0) {
    extern Entry28 D_800c4f80[];
    extern u32 D_801137f0;
    extern u32 D_801137f4;
    extern u32 D_801137d8;

    u32 area;
    Entry28 *p;

    area = D_801137f0 * D_801137f4;
    while (area < (u32)((D_800c4f80[arg0].f0 - D_800c4f80[arg0].fC - D_800c4f80[arg0].f8) *
                        (D_800c4f80[arg0].f4 - D_800c4f80[arg0].f14 - D_800c4f80[arg0].f10))) {
        arg0--;
    }
    D_800c7640 = arg0;
    gfx_apply_video_mode_entry(arg0);
    gfx_cam_update_viewport();
    D_800c4f60 = 1;
    D_800c4eb4 = ((D_801137d8 * D_801137dc) + 0x1FF) >> 9;
    gfx_init_bg_sprites();
    D_800c56e0 = D_800c7640;
    D_800c764c = D_800c4f80[D_800c7640].f0;
    D_800c7650 = D_800c4f80[D_800c7640].f4;
    D_800c7654 = D_800c4f80[D_800c7640].f8;
    D_800c7658 = D_800c4f80[D_800c7640].fC;
    D_800c765c = D_800c4f80[D_800c7640].f10;
    D_800c7660 = D_800c4f80[D_800c7640].f14;
    D_800c7664 = D_800c4f80[D_800c7640].f18;
    D_800c7668 = D_800c4f80[D_800c7640].f1C;
    D_800c766c = D_800c4f80[D_800c7640].f20;
    D_800c7670 = D_800c4f80[D_800c7640].f24;
}

void gfx_request_screen_reset(void) {
    if (D_801314cc != 0) {
        D_801344c0 = 1;
    }
}

void gfx_reload_video_and_bg(void *arg0) {
    extern s32 main_queue_video_mode();

    main_queue_video_mode(D_800c56e0);
    main_queue_bg_image(D_800e924c);
    main_request_bg_zbuf_clear();
}

void gfx_commit_custom_video_mode(void) {
    extern S_28 D_800c4f80[];

    S_28 *base = D_800c4f80;
    S_28 *temp_v0;

    temp_v0 = &base[D_800c7640];
    temp_v0->f_0x0 = D_800c764c;
    temp_v0->f_0x4 = D_800c7650;
    temp_v0->f_0x8 = D_800c7654;
    temp_v0->f_0xC = D_800c7658;
    temp_v0->f_0x10 = D_800c765c;
    temp_v0->f_0x14 = D_800c7660;
    temp_v0->f_0x18 = D_800c7664;
    temp_v0->f_0x1C = D_800c7668;
    temp_v0->f_0x20 = D_800c766c;
    temp_v0->f_0x24 = D_800c7670;
    gfx_reload_video_and_bg(base);
}

void gfx_apply_vi_frame_rate(void) {
    n64_sched_set_prof_limit(D_800c7674);
}

void gfx_update_rsp_fifo_ptrs(void) {
    extern u32 D_800c4ea0;
    extern u32 D_800c56e4;
    extern Task_u1 *D_800c56ec;
    extern Task_u1 *D_800c56f0;
    extern Task_u1 *D_800c763c;
    extern Task_u1 *D_800c7648;

    D_800c56e4 = D_800c4ea0 + D_800c4ea4;
    D_800c56ec->f28 = (u64 *)D_800c4ea0;
    D_800c56ec->f2C = (u64 *)D_800c56e4;
    D_800c56f0->f28 = (u64 *)D_800c4ea0;
    D_800c56f0->f2C = (u64 *)D_800c56e4;
    D_800c7648->f28 = (u64 *)D_800c4ea0;
    D_800c7648->f2C = (u64 *)D_800c56e4;
    D_800c763c->f28 = (u64 *)D_800c4ea0;
    D_800c763c->f2C = (u64 *)D_800c56e4;
}

void gfx_submit_pak_cmd_read(void) {
    extern void sipak_send_request_msg(Unk25ef0A *);
    extern Unk25ef0A D_800c7678;

    D_800c7680.f8 = 0;
    D_800c7678.f0 = 2;
    D_800c7678.f4 = &D_800c7680;
    D_800c7680.f0 = D_800c52c8;
    sipak_send_request_msg(&D_800c7678);
}

void gfx_submit_pak_cmd_write(void) {
    extern void sipak_send_request_msg(S_7678 *);
    extern S_7678 D_800c7678;

    D_800c768c.f14 = 0;
    D_800c7678.f0 = 3;
    D_800c7678.f4 = &D_800c768c;
    D_800c768c.f0 = D_800c52c8;
    sipak_send_request_msg(&D_800c7678);
}

void gfx_config_bg_fade_slot(u16 arg0, u16 arg1, Arg2 *arg2) {
    extern S_buf D_800c4eb8;
    extern S_buf D_800c4f08;

    S_buf *p;

    if (arg0 != 0) {
        p = &D_800c4f08;
        D_800c4f4c = arg2->f18;
    } else {
        p = &D_800c4eb8;
        D_800c4f34 = arg2->f18;
        D_800c56e8 = arg2->f14;
    }
    p->f10 = arg2->f14;
    p->f16 = arg1;
    if (arg1 == 0) {
        p->f17 = 2;
    } else if (arg1 == 2) {
        p->f17 = 1;
    }
    D_800c4f08.f1E = 0x400;
    D_800c4eb8.f1E = 0x400;
    D_800c4f08.f1C = 0x400;
    D_800c4eb8.f1C = 0x400;
    D_800c4f08.f20 = 0;
    D_800c4eb8.f20 = 0;
    D_800c4f08.f2 = 0x500;
    D_800c4eb8.f2 = 0x500;
    D_800c4f08.fE = 0x3C0;
    D_800c4eb8.fE = 0x3C0;
    D_800c4f08.fA = 0x3C0;
    D_800c4eb8.fA = 0x3C0;
    D_800c4f08.f6 = 0x500;
    D_800c4eb8.f6 = 0x500;
}

void gfx_reset_bg_sprite_format(void) {
    extern S_4eb8 D_800c4eb8;
    extern S_4eb8 D_800c4f08;

    D_800c4f08.f17 = 2;
    D_800c4eb8.f17 = 2;
    D_800c4f08.f16 = 0;
    D_800c4eb8.f16 = 0;
    gfx_init_bg_sprites();
}

void gfx_set_active_bg_image(s32 arg0) {
    extern s32 D_800c4f18;
    extern Unk2607c D_800c76b0;
    extern s32 D_801137d8;

    D_800c56e8 = arg0;
    D_800c4ec8 = arg0 - D_800c76b0.f21270 * (D_801137d8 << 1);
    D_800c4f18 = D_8010b6f8;
}
