typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB;
} Entry;

typedef struct {
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f00;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    s16 f0A;
    void *f0C;
    u16 f10;
    u16 f12;
} Sprite;

typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
} GState;

typedef struct {
    u8 pad00[0x7A0];
    u16 f7A0;
    u16 f7A2;
    u8 pad7A4[0x10];
    u16 f7B4;
    u16 f7B6;
} Unk0c1c;

extern void func_80047b04(Sprite *, u8);
extern GState D_800c76b0;
extern Entry ovl03_D_801608c8[];
extern Unk0c1c ovl03_D_80160c1c;
extern Sprite ovl03_D_80160c38[52][2];
extern s32 ovl03_D_80161480;
extern s32 ovl03_D_8016149c;
extern Entry *ovl03_D_801614d4;

void ovl03_8015e1d0(void) {
    u32 i;
    u32 j;

    ovl03_D_801614d4 = ovl03_D_801608c8;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x34; j++) {
            Sprite *sp = &ovl03_D_80160c38[j][i];
            sp->f00.w = 0x808080;
            sp->f00.b.b3 = 0;
            sp->f0C = &ovl03_D_8016149c;
            sp->f04 = ovl03_D_801614d4[j].f0;
            sp->f06 = ovl03_D_801614d4[j].f2;
            sp->f10 = ovl03_D_801614d4[j].f4;
            sp->f12 = ovl03_D_801614d4[j].f6;
            sp->f08 = ovl03_D_801614d4[j].f8;
            sp->f09 = ovl03_D_801614d4[j].f9;
            if (j < 0x2C) {
                sp->f0A = 0;
            } else if (j == 0x30) {
                sp->f0A = 0x140;
            } else if (j >= 0x31) {
                sp->f0C = &ovl03_D_80161480;
                sp->f0A = 0;
            } else {
                sp->f0A = 0x100;
            }
            func_80047b04(sp, ovl03_D_801614d4[j].fA);
        }
    }
    if (D_800c76b0.f19A3C & 1) {
        ovl03_D_80160c1c.f7A0 += 0x10;
        ovl03_D_80160c1c.f7B4 += 0x10;
        ovl03_D_80160c1c.f7A2 -= 4;
        ovl03_D_80160c1c.f7B6 -= 4;
    }
}
