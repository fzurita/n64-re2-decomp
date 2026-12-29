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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x11EE];
    s16 f11EE;
    u8 pad11F0[2];
    s16 f11F2;
    u8 pad11F4[2];
    s16 f11F6;
} Sub234;

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x1EC];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x68];
    s8 f2C8;
} Work;

typedef struct {
    u8 pad0[0x19A85];
    u8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GlobalC76B0;

extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80033144(void *, void *);
extern s32 func_80036c68(void *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, void *);
extern s32 ovl22_80161e10(void *, s32, s32, s32, s32);
extern void ovl22_80162114(s32);
extern GlobalC76B0 D_800c76b0;
extern Work D_800e1130;
extern s32 D_800e1134;
extern s32 D_800e9028;

void ovl22_80164000(Work *arg0) {
    SVECTOR sv;
    Sub234 *s2 = arg0->f234;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        (*((u8 *)arg0 + 6))++;
        arg0->f0 |= 4;
    case 1:
        *((u8 *)arg0 + 6) += func_80036c68(arg0, 12, 15, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
        if (ovl22_80161e10(arg0, 12, 47, 50, 550) != 0) {
            func_80077d18(2, arg0);
            D_800e1134 = 0x02000000;
            D_800c76b0.f19A85 += func_80033144(arg0, &D_800e1130);
            sv.vx = s2->f11EE;
            sv.vy = s2->f11F2;
            sv.vz = s2->f11F6;
            if (sv.vy < arg0->f25E - 3000) {
                sv.vy = arg0->f25E - 3000;
            }
            func_80037780(0x2400, 0, &D_800e9028, &sv);
            sv.vy += 100;
            func_80037780(0x2B00, 0, &D_800e9028, &sv);
            func_80052bd0(3, 0);
            func_80052c6c(8, 0xFF, 0);
            func_80052d10(4, 0xFF, 40, 8);
            ovl22_80162114(40);
        }
        break;
    case 2:
        arg0->f2C8 = 50;
        arg0->f4 = 0x01010000;
        arg0->f0 &= ~4;
        break;
    }
}
