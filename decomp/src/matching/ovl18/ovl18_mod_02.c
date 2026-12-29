/* Merged Pure-C TU: ovl18/ovl18_mod_02 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[9];
    u8 f09;
} Sub;
typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0xA8];
    s16 f1E0;
    u8 pad1E2[0x8D];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u32 f290;
    u8 pad294[0x20];
    Sub sub;
} Work;
typedef struct {
    u8 pad00[0x19D3C];
    Work *f19D3C;
} GState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x4E];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *parts;
    u8 pad238[0x26];
    s16 f25E;
} Work_u6;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} Entry6;

extern u8 ovl18_D_80162d54[];
extern GState D_800c76b0;
extern Work D_800e1130;
extern s32 D_800e9028;
extern Entry6 ovl18_D_80162d6c[];

extern s32 func_8003247c();
extern s32 func_800341dc();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern u8 func_80033144(Work *, Work *);
extern void func_80052bd0(s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80080e00(Work *, s32, s32);
extern void ovl18_80162c6c(Work *, u8);
extern void func_80037780(s32, s32, void *, SVECTOR *);
void ovl18_80162b9c(Work_u6 *arg0, u8 arg1, s32 arg2);

void ovl18_80162938(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        s32 x;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        x = (*(s32 *)((s8 *)(arg0) + (0x208)));
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) == 0) {
            func_800341dc(x, 0xBF10BF00);
        } else {
            (*(s32 *)(arg0)) |= 0x400;
        }
        func_80077d18(7, arg0);
        ovl18_80162b9c(arg0, 0, ovl18_D_80162d54[(*(u8 *)((s8 *)(arg0) + (5)))]);
        return;
    }
    func_8003247c(arg0);
}

s32 ovl18_801629d0(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;
    s32 var_v0;

    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x2C))) + 0x1E);
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x20);
    (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) + 0x40);
    func_80089d54(arg0, arg1, arg2, 0x400);
    if (((*(s16 *)((s8 *)(arg0) + (0x25E))) <= (*(s32 *)((s8 *)(arg0) + (0x2C)))) || (var_v0 = (*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x1A8))), (var_v0 != 0))) {
        var_v0 = func_8003247c(arg0);
    }
    return var_v0;
}

void ovl18_80162a54(void) {

}

void ovl18_80162a5c(void) {

}

void ovl18_80162a64(void) {

}

s32 ovl18_80162a6c(Work *arg0, s32 arg1) {
    Sub *s;
    Work *target;
    u32 dist;

    s = &arg0->sub;
    if (arg1 == 0) {
        target = &D_800e1130;
        dist = arg0->f28C;
    } else {
        target = D_800c76b0.f19D3C;
        dist = arg0->f290 & 0x3FFFFFFF;
    }
    if (dist < (u32)(target->f136 + 10) && (u32)(target->f2C - arg0->f2C) < 3000U && s->f09 == 0 && !(target->f26F & 0x80)) {
        if (arg1 == 0) {
            ovl18_80162c6c(target, func_80033144(arg0, target));
            func_80059e00(1, 1);
            func_80052bd0(3, 0);
        } else {
            func_80080e00(arg0, 1, 1);
        }
        ovl18_80162b9c(arg0, 0, 1);
        s->f09 = 1;
        arg0->f1E0 = 90;
        arg0->rot_y += 0x800;
        return 1;
    }
    return 0;
}

void ovl18_80162b9c(Work_u6 *arg0, u8 arg1, s32 arg2) {
    SVECTOR sv;
    Part *p;
    Entry6 *e;
    s32 ang;

    p = arg0->parts;
    p += arg1;
    e = &ovl18_D_80162d6c[arg2 & 0x7F];
    ang = arg0->rot_y + e->c;
    sv.vx = p->f4E;
    sv.vy = p->f52;
    if ((arg2 & 0x80) && arg0->f1A8 < arg0->f25E) {
        sv.vy = arg0->f1A8 + 10;
    }
    sv.vz = p->f56;
    func_80037780((e->a << 24) | (e->b << 16) | e->d, (s16)ang, &D_800e9028, &sv);
}
