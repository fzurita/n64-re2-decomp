/* Merged Pure-C TU: ovl07/ovl07_mod_03 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 data[0x6EC];
} Copy6EC;
typedef struct {
    u8 pad00[0x18284];
    s32 f18284;
    u8 pad18288[0x17C2];
    u8 f19A4A;
    u8 pad19A4B[0x11];
    u32 f19A5C;
    u8 pad19A60[0x7820];
    union {
        Copy6EC block;
        struct {
            u8 pad00[0x6E2];
            u8 f21962;
            u8 f21963[8];
            u8 f2196B;
        } s;
    } u;
} GState;
typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} Entry;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Entry07;
typedef struct {
    u32 w[8];
} Chunk32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x200];
        s32 f200;
    } s18000;
} GameState;

extern s32 D_800c52d8;
extern s32 ovl07_D_80171848;
extern u16 ovl07_D_80171cd8[];
extern u8 ovl07_D_80171dda;
extern s16 D_800e9184;
extern s32 D_8010b6fc;
extern u8 D_800c56f4;
extern s32 ovl07_D_80171d50;
extern u16 *D_8010b6e0;
extern u16 *D_8010b6e4;
extern s32 D_801137d8;
extern s32 D_801137dc;

extern void func_80026910(u16);
extern void func_800274e4(s32, s32);
extern s32 func_800241e0(s32);

void ovl07_80171000(void) {
    extern GState D_800c76b0;

    extern void func_80004cfc(s32, void *, s32, void *);

    u8 saved_arr[9];
    u8 saved_62;
    s32 i;
    Copy6EC *buf;
    GState *g = &D_800c76b0;

    buf = (Copy6EC *)((D_800c52d8 + 7) & ~7);
    g->f18284 = D_800c52d8;
    func_80004cfc(0x1F94, buf, 0, &ovl07_D_80171848);

    buf = &buf[g->f19A4A];
    saved_62 = g->u.s.f21962;
    for (i = 0; i < 8; i++) {
        saved_arr[i] = D_800c76b0.u.s.f21963[i];
    }
    saved_arr[8] = D_800c76b0.u.s.f2196B;

    g->u.block = *buf;

    D_800c76b0.u.s.f21962 = saved_62;
    if (D_800c76b0.f19A5C & 0x40000000) {
        for (i = 0; i < 8; i++) {
            D_800c76b0.u.s.f21963[i] = saved_arr[i];
        }
        D_800c76b0.u.s.f2196B = saved_arr[8];
    } else {
        D_800c76b0.u.s.f2196B = 0xFF;
    }
}

void ovl07_80171240(u8 arg0) {
    s32 s0;
    func_80026910(ovl07_D_80171cd8[arg0]);
    if (s0 == -1) {
        ovl07_D_80171dda |= 1;
    }
}

s32 ovl07_80171294(s32 arg0, s32 arg1) {
    s16 *temp_v0;

    temp_v0 = (s16 *)((unsigned char *)&D_800e9184 + (arg0 * 0x2C));
    *temp_v0 = (s16) arg1;
    return (s32) temp_v0;
}

void ovl07_801712bc(u16 **arg0, u8 **arg1) {
    u16 *dst = *arg0;
    u8 *src = *arg1;
    u32 i;
    u32 j;

    for (i = 0; i < 40; i++) {
        for (j = 0; j < 8; j++) {
            *dst++ = ((src[i] >> j) & 1) ? 0xFFFF : 1;
        }
    }
    src += 40;
    *arg1 = src;
    *arg0 = dst;
}

void ovl07_80171320(s16 **arg0, u8 **arg1) {
    s16 *var_t0;
    u32 var_t1;
    u8 *var_a3;
    u8 temp_a0;
    u8 temp_v0;
    u8 temp_v1;
    void *var_a2;

    var_t1 = 0;
    var_a3 = *arg1;
    var_t0 = *arg0;
    var_a2 = var_a3 + 1;
    do {
        u32 b = (*(u8 *)((s8 *)(var_a2) + (1))) >> 3;
        u32 g = (*(u8 *)(var_a2)) >> 3;
        u32 r = (*var_a3) >> 3;
        var_a2 += 3;
        var_a3 += 3;
        var_t1 += 1;
        *var_t0 = ((b << 1) + (g << 6) + (r << 0xB)) | 1;
        var_t0 += 1;
    } while (var_t1 < 0x140U);
    *arg0 = var_t0;
    *arg1 = var_a3;
}

void ovl07_8017138c(s16 **arg0) {
    s16 *var_v1;
    u32 var_a1;

    var_v1 = *arg0;
    var_a1 = 0;
    do {
        *var_v1 = 0;
        var_a1 += 1;
        var_v1 += 1;
    } while (var_a1 < 0x140U);
    *arg0 = var_v1;
}

u32 ovl07_801713b0(u32 arg0) {
    extern Entry ovl07_D_80171ce4[];
    extern u32 ovl07_D_80172378;
    extern s32 ovl07_D_8017237c;

    extern void func_80004cfc(s32, s32, s32, s32);

    u32 i;
    u32 acc;

    acc = 0;
    for (i = 0; i < 9; i++) {
        if (arg0 >= acc && arg0 < acc + ovl07_D_80171ce4[i].f4) {
            if (ovl07_D_80172378 != i) {
                s32 type = ovl07_D_80171ce4[i].f8;
                s32 c2;
                do { c2 = 2; } while (0);
                if (type != c2) {
                    s32 dst = D_8010b6fc;
                    s32 *p;
                    if (type != 0) {
                        dst += 0x17700;
                    }
                    do { p = &ovl07_D_8017237c; } while (0);
                    *p = dst;
                    func_80004cfc(ovl07_D_80171ce4[i].f0, ovl07_D_8017237c, 0, 0);
                    ovl07_D_80172378 = i;
                }
            }
            return ovl07_D_80171ce4[i].f8;
        }
        acc += ovl07_D_80171ce4[i].f4;
    }
    return -1;
}

void ovl07_80171484(s32 arg0) {
    extern s32 func_8004cd88();

    s32 var_s0;
    s32 temp_s1;
    var_s0 = arg0 - 1;
    temp_s1 = (D_800c56f4 == 0);
    while (var_s0 != 0) {
        D_800c56f4 = temp_s1;
        func_8004cd88(1);
        var_s0 -= 1;
    }
}

void ovl07_801714e0(s32 arg0) {
    u32 var_s1;
    void *var_s0;

    var_s1 = 0;
    var_s0 = (void *)((s32)&ovl07_D_80171d50);
    do {
        var_s1 += 1;
        if (arg0 == (*(s32 *)(var_s0))) {
            ovl07_80171484((*(s32 *)((s8 *)(var_s0) + (4))));
        }
        var_s0 += 8;
    } while (var_s1 < 3U);
}

void ovl07_80171540(void) {
    extern void func_8004cd88(s32);
    extern GameState D_800c76b0;
    extern Entry07 ovl07_D_80171ce4[];
    extern s32 ovl07_D_80172378;
    extern u8 ovl07_D_8017237c[];

    u32 total;
    u32 i;
    u16 *src;
    u16 *dst;
    u64 *s;
    u64 *d;
    u32 j;
    u16 *line_ptr;

    ovl07_D_80172378 = -1;
    total = 0;
    func_800274e4(1, 0);
    for (i = 0; i < 9; i++) {
        total += ovl07_D_80171ce4[i].f4;
    }
    i = 0;
    while (1) {
        if (i < total) {
        if (D_800c56f4 == 0) {
            src = D_8010b6e0;
        } else {
            src = D_8010b6e4;
        }
        if (D_800c56f4 == 0) {
            dst = D_8010b6e4;
        } else {
            dst = D_8010b6e0;
        }
        s = (u64 *)(src + D_801137d8);
        d = (u64 *)dst;
        for (j = 0; j < ((u32)(D_801137d8 * (D_801137dc - 1)) >> 2); j += 4) {
            d[j + 0] = s[j + 0];
            d[j + 1] = s[j + 1];
            d[j + 2] = s[j + 2];
            d[j + 3] = s[j + 3];
        }
        line_ptr = dst + (D_801137d8 * D_801137dc - D_801137d8);
        switch (ovl07_801713b0(i)) {
        case 0:
            ovl07_801712bc(&line_ptr, ovl07_D_8017237c);
            break;
        case 1:
            ovl07_80171320(&line_ptr, ovl07_D_8017237c);
            break;
        case 2:
            ovl07_8017138c(&line_ptr);
            break;
        }
        func_8004cd88(1);
        ovl07_801714e0(i);
        i++;
        } else {
            break;
        }
    }
    D_800c76b0.s18000.f200 = func_800241e0(D_800c76b0.s18000.f200);
    func_8004cd88(1);
}
