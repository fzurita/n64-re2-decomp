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
    u8 pad00[4];
    u8 f04;
    u8 pad05[8];
    u8 f0D;
    u8 pad0E[0x27E];
    s32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[0x12];
    u16 f2C8;
} Work;

typedef struct {
    u8 pad00[0x19A78];
    union {
        u32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } f19A78;
    u8 pad19A7C[9];
    u8 f19A85;
    u8 pad19A86[0x1EC];
    s16 f19C72;
    u8 pad19C74[0xC4];
    void *f19D38[2];
} GState;

extern u32 func_80036ea0(s32, s32, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1130;

void *ovl14_801628a0(Work *arg0) {
    u32 cond;

    if (D_800c76b0.f19C72 >= 0) {
        if (arg0->f04 == 7) {
            arg0->f2B5 = 0;
            return NULL;
        }
        if (arg0->f2C8 & 1) {
            arg0->f2B5 = 1;
            return &D_800e1130;
        }
        if (arg0->f0D < 2) {
            arg0->f2B5 = 2;
            return D_800c76b0.f19D38[arg0->f0D];
        }
        switch (func_80036ea0(arg0->f28C, 3000, 5000, 7000)) {
        case 0:
            cond = D_800c76b0.f19A85;
            break;
        case 1:
            cond = D_800c76b0.f19A78.w & 0x17;
            break;
        case 2:
        case 3:
            cond = D_800c76b0.f19A78.h.lo & 5;
            break;
        default:
            return NULL;
        }
        if (cond != 0) {
            arg0->f2B5 = 2;
            return &D_800e1130;
        }
    }
    return NULL;
}
