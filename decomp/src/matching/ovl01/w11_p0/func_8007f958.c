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
    u16 a[3];
} U16x3;

typedef struct {
    u8 pad0[0x1A8];
    s16 f1A8;
    u8 pad1AA[0x36];
    s32 f1E0;
    u8 pad1E4[4];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x19];
    s8 f207;
    u8 pad208[0x14];
    s32 f21C;
    s32 f220;
    u8 pad224[0x38];
    u8 f25C;
    u8 pad25D[1];
    s16 f25E;
    u8 pad260[0x58];
    u16 f2B8;
    u16 f2BA;
} Obj7f958;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E1];
    u8 f1E8_b;
} Obj7f958_b;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GlobalC76B0;

extern s32 func_80032e74(void *, s32, s32, s32);
extern u32 func_80089d54(void *, s32, s32, s32);
extern U16x3 D_800b9c10;
extern GlobalC76B0 D_800c76b0;

void func_8007f958(Obj7f958 *arg0, s32 arg1, s32 arg2) {
    U16x3 tbl;

    tbl = D_800b9c10;
    switch (((Obj7f958_b *)arg0)->f06) {
    case 0:
        arg0->f1E8 = ((u32)tbl.a[arg0->f1ED] << 24) + 0x700;
        ((Obj7f958_b *)arg0)->f06 = 1;
        arg0->f25C &= 0xED;
        if (arg0->f2B8 & 0x2000) {
            arg0->f1E8 = 0x06000700;
            ((Obj7f958_b *)arg0)->f06 = 4;
            arg0->f1E0 = 0;
            arg0->f25C |= 0x12;
            if (arg0->f1A8 != 0 && arg0->f1A8 < arg0->f25E - 500) {
                arg0->f1E8 = ((u32)tbl.a[arg0->f1ED] << 24) + 0x700;
                ((Obj7f958_b *)arg0)->f06 = 1;
            }
            break;
        }
    case 1:
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    case 2:
        {
            s16 r = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 1);
            arg0->f1E8 = 0x09000700;
            if (r < 0) {
                arg0->f1E8 = 0x0B000700;
            }
        }
        ((Obj7f958_b *)arg0)->f06 = 3;
        arg0->f207 = 0;
    case 3:
        if (func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200) != 0) {
            if (arg0->f207 == 0) {
                arg0->f207 = 1;
                ((Obj7f958_b *)arg0)->f1E8_b++;
            }
        }
        break;
    case 4:
        ((Obj7f958_b *)arg0)->f06 += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 5:
        arg0->f25C &= 0xED;
        if (arg0->f2BA > 6000) {
            arg0->f25C |= 0x12;
        }
        arg0->f1E8 = 0x06000700;
        break;
    case 6:
        ((Obj7f958_b *)arg0)->f06 += func_80089d54(arg0, arg1, arg2, 0x10200);
        break;
    case 7:
        ((Obj7f958_b *)arg0)->f06 = 0;
        arg0->f2B8 &= ~0x2000;
        break;
    }
}
