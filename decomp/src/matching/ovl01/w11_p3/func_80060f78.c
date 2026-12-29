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
    s32 x;
    s32 y;
    s32 z;
} VECTOR;

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x100];
    s16 f134;
    u8 pad136[4];
    u16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E;
    u8 f26F;
} S_pl;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2D8];
    S_pl *arr[2];
    u8 pad19D40[0x7C20];
    u16 f21960;
} S_800c76b0;

extern u32 func_80040bb4(s32);
extern s32 func_80059e00(s32, s32);
extern S_800c76b0 D_800c76b0;

S_pl *func_80060f78(VECTOR *arg0, u32 arg1, s32 arg2) {
    S_pl *pl;
    S_pl **pp;
    s32 i;
    S_pl *ret;
    s32 cnt;
    s32 dx, dz;

    ret = NULL;
    i = 0;
    cnt = 1;
    if (D_800c76b0.f19A5C & 0x10000000) {
        cnt = 2;
    }
    pp = D_800c76b0.arr;
    do {
        pl = *pp;
        if (!(pl->f0 & 1) || pl->f26F != 0 || pl->f1F2 < 0 || (pl->f1AA & 0xC000)) {
            pp++;
            i++;
        } else {
            pl->f26C &= 0xFF00;
            if ((u32)((pl->f2C + pl->f134 + pl->f13A) - arg0->y) < (u32)(pl->f13A * 2)) {
                dx = arg0->x - pl->f28;
                dz = arg0->z - pl->f30;
                if (func_80040bb4(dx * dx + dz * dz) < arg1) {
                    ret = pl;
                    ret->f4 = 0x02000000;
                    if (i != 0) {
                        ret->f1F2 -= arg2;
                        D_800c76b0.f21960 -= arg2;
                        if (ret->f1F2 < 0) {
                            ret->f4 = 0x03000000;
                        }
                    } else if (func_80059e00(arg2, 0) == 2) {
                        ret->f4 = 0x03000000;
                    }
                }
            }
            i++;
            pp++;
        }
    } while (--cnt != 0);
    if (((u32)arg0 << 1) & 1U) {
        pp = (S_pl **)((u32)pp + (u32)arg0);
        pp = (S_pl **)((u32)pp + (u32)arg0);
        pp = (S_pl **)((u32)pp + (u32)arg0);
        i += (s32)arg0;
        i += (s32)arg0;
        i += (s32)arg0;
        if (pp && i) ret = NULL;
    }
    return ret;
}
