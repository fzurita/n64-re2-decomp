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
    s16 f00;
    s16 f02;
} Entry4;

typedef struct {
    u8 pad00[2];
    s16 f02;
    s8 f04[8];
    u8 f0C;
    u8 pad0D[6];
    s8 f13;
} Sub2B4;

typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1C2];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x9C];
    Sub2B4 f2B4;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80033648(Work *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl30_801631d4(Work *);
extern void ovl30_80163620(Work *, u32);
extern void ovl30_80163824(Work *);
extern void ovl30_80167374(Work *, s32, s32);
extern s32 ovl30_801676cc(Work *, s32);
extern Work D_800e1130;
extern Entry4 ovl30_D_80167d6c[];

void ovl30_80163404(Work *arg0, s32 arg1, s32 arg2) {
    Sub2B4 *sub = &arg0->f2B4;
    Work *player = &D_800e1130;
    u32 flags;
    s32 flg;

    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        flags = *arg0->f214;
        arg0->f05 = 2;
        arg0->f06.h = 0;
        if (sub->f0C == 0) {
            sub->f04[sub->f02] = (u8)arg0->f206 + 0xA + (func_80033604() & 7);
        }
        ovl30_801631d4(arg0);
        ovl30_80163824(arg0);
        sub->f0C = 0;
        sub->f13 = ((u8)arg0->f206 * 4) + 0x3C;
    } else {
        flags = *arg0->f214;
        if (arg0->f06.b.b1 == 0 && arg0->f1F6 != 0) {
            flg = 0;
            if (flags & 0x20000) {
                if (func_80032e74(arg0, player->f28, player->f30, 0x440) != 0) {
                    if (((0x5A0 >> (func_80033604() & 0xF)) & 1) == 0) {
                        flg = 1;
                    }
                }
                if (flg != 0) {
                    arg0->f06.b.b1 = 1;
                    sub->f0C = 1;
                } else {
                    func_80032dbc(arg0, player->f28, player->f30, 0x40);
                    arg0->f06.h = 1;
                    sub->f02 ^= 1;
                }
            }
        }
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if ((flags & 0x10000) && arg0->f206 == 0) {
        if (ovl30_801676cc(arg0, sub->f02) != 0) {
            func_80077d18(3, arg0);
            arg0->f206 = 0xF;
            arg0->f207 = 3;
            ovl30_80167374(&D_800e1130, 8, 0);
        }
    }
    ovl30_80163620(arg0, (ovl30_D_80167d6c[sub->f02].f00 + 1) & 0xFF);
}
