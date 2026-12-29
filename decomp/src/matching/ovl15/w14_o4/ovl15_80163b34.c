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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x20];
        u32 f1A80;
    } s18000;
    u8 pad19A84[0x657C];
    struct {
        u8 pad00[0x15FC];
        s16 f15FC;
    } s20000;
} GameState;

typedef struct {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    s32 f44;
    u8 pad48[0x10];
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
    void *f70;
    u8 pad74[0x702C];
    s32 f70A0;
} CutWork;

typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x1D];
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u8 pad214[0x20];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xA];
    s8 f2C0;
    u8 pad2C1[1];
    s8 f2C2;
    s8 f2C3;
    s16 f2C4;
    s16 f2C6;
    u8 pad2C8[1];
    s8 f2C9;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032ef4(Work *, s32, s32);
extern void func_80035b84(Work *);
extern void func_80036b2c(s32 *, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80050f38(CutWork *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(s32, s32 *);
extern void func_80077d18(s32, Work *);
extern void func_80082200(void *, s32, s32);
extern void func_80083758(void *, u32);
extern s32 func_800837ac(void *, u32);
extern void func_800838c0(void *, void *, void *, void *);
extern void func_80083c14(s32);
extern void ovl15_80164d08(Work *, s32);
extern void ovl15_80165814(Work *);
extern void ovl15_80165c54(Work *, void *);

extern GameState D_800c76b0;
extern CutWork D_800e1c60;
extern s32 D_800e8eb8;
extern s32 D_800e9028;
extern u8 D_800e9182;
extern u8 D_800e9183;
extern s32 ovl15_D_80166350;
extern s16 ovl15_D_80166352;
extern s16 ovl15_D_80166354;

void ovl15_80163b34(Work *arg0) {
    SVECTOR sv;
    CutWork *cut = &D_800e1c60;
    u8 *parts;

    parts = arg0->f234;
    func_80082200(&sv, 0, 8);
    switch (arg0->f06) {
    case 0:
        func_80077d18(4, arg0);
        func_80035b84(arg0);
        D_800c76b0.s18000.f1A5C |= 0x100;
        if ((D_800c76b0.s20000.f15FC == 6 || D_800c76b0.s20000.f15FC == 0xD) && arg0->f30 < -0x33F4) {
            arg0->f2B4 |= 0x40;
            D_800c76b0.s18000.f1A80 |= 0x80400;
            func_80083c14(5);
            D_800e9183 = 1;
        } else {
            arg0->f2B4 &= ~0x40;
        }
        D_800c76b0.s18000.f1A5C |= 4;
        arg0->f2C2 = 0xD;
        arg0->f2C3 = 1;
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        arg0->f2B4 |= 2;
        arg0->f00 |= 0x80A;
        arg0->f26F |= 0x80;
        arg0->f212 = 0xE5E;
        cut->f70 = &D_800e9028;
        cut->f28 = cut->f58;
        cut->f2C = cut->f5C;
        cut->f30 = cut->f60;
        func_800838c0(&cut->f28, &cut->f64, &cut->f44, &sv);
        func_80052bd0(8, 3);
        func_80052d10(0x32, 0xFF, 0, 0);
        func_80050f38(cut);
        ovl15_80165c54(arg0, parts + 0xA48);
        D_800e9182 = 4;
        ovl15_80165814(arg0);
        ovl15_80164d08(arg0, 0);
        func_80077adc(0x020F0001, &arg0->f28);
        arg0->f207 = 9;
        arg0->f2C9 = 1;
        ovl15_D_80166350 = arg0->f66 + 0xA0;
        if (arg0->f66 == 0xC00) {
            if (arg0->f30 >= -0xBB7) {
                arg0->f30 = -0xBB8;
            }
            if (arg0->f1E8 == 2) {
                arg0->f66 += (arg0->f1E9 << 9) / 150;
            }
            if (arg0->f1E8 == 3) {
                arg0->f66 += ((arg0->f1E9 << 9) / 150) + 0x200;
            }
        }
        if (arg0->f28 >= -0x5AFE) {
            arg0->f30 -= 0x3E8;
        }
        arg0->f1E0 = -0x1F4;
        arg0->f06++;
        ovl15_D_80166354 = 0x28;
    case 1:
        if (func_80036c68(arg0, 9, 0, 0) != 0) {
            if (arg0->f2B4 & 0x40) {
                arg0->f2B4 &= ~0x40;
                if ((D_800c76b0.s18000.f1A5C & 0x40000000) && func_800837ac(&D_800e8eb8, 0x10U) != 0) {
                    func_80083c14(0xD);
                } else {
                    func_80083c14(6);
                }
                D_800e9183 = 1;
                D_800c76b0.s18000.f1A80 &= ~0x80400;
            }
            arg0->f06++;
        }
        if (arg0->f1E9 == 0x1F) {
            D_800c76b0.s18000.f1A5C |= 4;
            arg0->f2C3 = 1;
        }
        if (arg0->f207 > 0) {
            arg0->f207--;
        } else {
            cut->f00 = 0;
        }
        arg0->f1E0 += ovl15_D_80166354;
        if (ovl15_D_80166354 != 0) {
            ovl15_D_80166354 -= 2;
        }
        func_80032b5c(arg0, 0x800);
        if (ovl15_D_80166350 == 0xCA0) {
            if (arg0->f28 != -0x64C8) {
                func_80036b2c(&arg0->f28, -0x64C8, 0xC8);
            }
        } else {
            if (arg0->f30 != 0x258) {
                func_80036b2c(&arg0->f30, 0x258, 0xC8);
            }
        }
        func_80032ef4(arg0, ovl15_D_80166352, 0x4B);
        if (arg0->f212 >= 0xD97) {
            arg0->f212 -= 0x14;
        } else {
            arg0->f212 = 0xD96;
        }
        break;
    case 2:
        arg0->f2B4 &= ~4;
        arg0->f06++;
        break;
    case 3:
        arg0->f1AA |= 0x4000;
        func_80083758(&cut->f70A0, 0x1EU);
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        D_800e9182 = 2;
        D_800c76b0.s18000.f1A5C &= ~0x100;
        break;
    }
}
