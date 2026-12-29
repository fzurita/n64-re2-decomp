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
    u8 pad0[0x2195F];
    u8 f2195F;
} S_800c76b0;

typedef struct {
    u8 pad0[8];
    u8 f8;
} S_b54c;

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x41];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0xB4];
    s16 f2B4;
    s16 f2B6;
    s16 f2B8;
    u16 f2BA;
} S_arg0;

extern s32 func_80032e74(S_arg0 *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;
extern u8 D_8011b220[];
extern void (*D_8011b25c[])(S_arg0 *, u16);
extern S_b54c *D_8011b54c;

void func_8007c9b4(S_arg0 *arg0) {
    S_b54c *p = D_8011b54c;
    s32 res;
    u16 d;

    if (((u8 *)arg0)[6] == 0) {
        s32 val;
        arg0->f1ED = 0;
        val = (arg0->f1F2 << 12) / arg0->f1FE;
        if (D_800c76b0.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (val < 2000) {
            arg0->f1ED = 1;
        }
        if (val < 800) {
            arg0->f1ED = 2;
        }
    }
    if (p != NULL) {
        D_8011b25c[D_8011b220[p->f8 - 16]](arg0, arg0->f1AA);
    }
    res = func_80032e74(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    d = arg0->f2BA;
    if (d > 3000) {
        u32 val = 0x01010000;
        if (res != 0) {
            val = 0x010C0000;
        }
        arg0->f4 = val;
    } else if (d > 6000) {
        if (res != 0) {
            arg0->f4 = 0x010D0000;
        } else {
            arg0->f4 = 0x01020000;
        }
    }
}
