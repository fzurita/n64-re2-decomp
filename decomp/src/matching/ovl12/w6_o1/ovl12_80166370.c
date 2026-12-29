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
    u8 pad0[4];
    u16 f4;
    u16 f6;
} Sub208;

typedef struct {
    u8 pad0[9];
    u8 f9;
} Sub2B4;

typedef struct {
    u8 pad0[0x207];
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0xA8];
    Sub2B4 sub;
} Obj_ovl12_80166370;

extern void func_800341dc(Sub208 *, s32);
extern s32 D_800c76b0;

void ovl12_80166370(Obj_ovl12_80166370 *arg0) {
    Sub2B4 *sub = &arg0->sub;
    Sub208 *s0 = arg0->f208;

    switch (sub->f9) {
    case 0:
        sub->f9 = 1;
        func_800341dc(s0, D_800c76b0);
        arg0->f207 = 0x5A;
    case 1:
        s0->f4 += 8;
        s0->f6 += 8;
        if (--arg0->f207 == 0) {
            sub->f9 = 2;
        }
        break;
    case 2:
        break;
    }
}
