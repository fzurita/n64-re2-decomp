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
    u8 pad00[4];
    s32 f04;
} PlayerWork;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x234];
        s16 f1C74;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
    u8 pad1F4[0x5C];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} TargetWork;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B0];
    u16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x34];
    TargetWork *f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
    s8 f2CF;
    u8 pad2D0[8];
    void *f2D8;
    u8 pad2DC[1];
    s8 f2DD;
    u16 f2DE;
    s16 f2E0;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern u32 func_80033144(Work *, void *);
extern s32 func_80036be4(Work *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern void ovl16_8016514c(void);
extern s32 ovl16_80166ee0(Work *);

extern GameState D_800c76b0;
extern u8 D_800e1130[];
extern s32 D_800e1134;

void ovl16_80164d34(Work *arg0, s32 arg1, s32 arg2) {
    static const SVECTOR init = { 0, 400, 0, 0 };
    SVECTOR sv = init;
    TargetWork *t;

    switch (arg0->f06) {
    case 0:
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f2DD = 0;
        arg0->f2DE = 0;
        arg0->f1F4 = 0;
        arg0->f2E0 = *(u16 *)((u8 *)arg0 + 0x2E);
        if (arg0->f2C8 & 2) {
            arg0->f1E8.w = 0x06000300;
            arg0->f06++;
        } else {
            arg0->f06 = 2;
            goto case_2;
        }
    case 1:
        arg0->f06 += func_8008a994(arg0, arg1, arg2, 0x10400);
        break;
    case 2:
    case_2:
        arg0->f2CE = 3;
        arg0->f2DD = -10;
        arg0->f2DE = 0;
        arg0->f2C8 &= ~2;
        func_80077d18(8, arg0);
        arg0->f06++;
    case 3:
        arg0->f06 += func_80036be4(arg0, 0x17, 0, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 6);
        break;
    case 4:
        arg0->f1E0 = 0x226;
        arg0->f1E2 = -0xF5;
        arg0->f2DD = -8;
        arg0->f2DE = 0x23;
        arg0->f2C -= 0x72F;
        arg0->f2C8 |= 0x200;
        arg0->f06++;
    case 5:
        arg0->f06 += func_80036be4(arg0, 0x18, 0, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x20);
        if (arg0->f2C4->f26F == 0 && (u32)(arg0->f1E8.b.b1 - 0xB) < 4U) {
            if ((u32)(ovl16_80166ee0(arg0) + 0xC7) < 0x38FU && arg0->f28C < 0x898U && arg0->f1F4 == 0) {
                arg0->f2D8 = ovl16_8016514c;
                arg0->f2CF = 0;
                arg0->f1F4 = 1;
                arg0->f2C4->f250 = arg0;
                func_80052bd0(0xA, 0);
                func_80052d10(0x16, 0xFF, 0x32, 3);
                func_80052d10(0xC, 0x37, 0x28, 0x16);
                func_80059e00(arg0->f2C4->f1F2 >= 0x6F ? 0x64 : 0x50, 0);
                func_80077d18(0xA, arg0);
                t = arg0->f2C4;
                if (t->f1F2 < 0) {
                    s32 off1 = 0x18000;
                    s32 mask1 = 0x04000100;
                    u8 *base_g;
                    u8 *gs;
                    u32 v;
                    s32 *p1134;
                    if (((u32)arg0 << 1) & 1U) { s32 u0 = *((s32 *)D_800e1130 + 2); s32 u1 = *((s32 *)D_800e1130 + 3); s32 u2 = *((s32 *)D_800e1130 + 4); s32 u3 = *((s32 *)D_800e1130 + 5); t = (TargetWork *)(off1 + mask1 + (u0 + u1 + u2 + u3) + (u0 ^ u3)); }
                    t->f1F2 = -1;
                    p1134 = &D_800e1134;
                    base_g = (u8 *)((u32)&D_800c76b0 | (((u32)arg0 << 2) & 1U));
                    gs = base_g + off1;
                    v = *(u32 *)(gs + 0x1A3C);
                    *p1134 = 0x03000000;
                    *(u32 *)(gs + 0x1A3C) = v | mask1;
                    *(s16 *)(gs + 0x1C74) = func_80033144(arg0, D_800e1130) & 0xFF;
                } else {
                    if (t->f1F2 < 0x28) {
                        t->f1F2 = 0x28;
                    }
                    *(s32 *)&arg0->f2C4->f04 = 0x02020000;
                    arg0->f2C4->f05 += func_80033144(arg0, D_800e1130);
                }
            }
        }
        break;
    case 6:
        arg0->f1E8.w = 0x181C0000;
        if (arg0->f2E0 - 0x60F < arg0->f2C) {
            arg0->f2DD = -0x3C;
            arg0->f1E2 = 0;
            arg0->f2DE = 0;
            arg0->f2C = arg0->f2E0;
            arg0->f2C8 &= ~0x200;
            arg0->f06++;
        } else {
            break;
        }
    case 7:
        if (func_80036be4(arg0, 0x19, 0, 0) != 0) {
            *(s32 *)&arg0->f04 = 0x010F0000;
        }
        break;
    }

    arg0->f2C += arg0->f1E2;
    func_80032b5c(arg0, 0);
    arg0->f1E0 += (s8)arg0->f2DD;
    arg0->f1E2 += arg0->f2DE;
    if ((s16)arg0->f1E0 < 0) {
        arg0->f2DD = 0;
        arg0->f1E0 = 0;
    }
}
