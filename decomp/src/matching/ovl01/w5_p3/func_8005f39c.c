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
    u8 pad0[6];
    u16 f6;
    u8 pad1[0x28 - 8];
    u8 f28[0x66 - 0x28];
    s16 f66;
    u8 pad2[0x1AA - 0x68];
    u16 f1aa;
    u8 pad3[0x1E8 - 0x1AC];
    s32 f1e8;
    u8 pad4[4];
    u16 f1f0;
    u8 pad5[0x214 - 0x1F2];
    s32 *f214;
    u8 pad6[0x234 - 0x218];
    u8 *f234;
} S5f39c;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void func_80037780(s32, s32, void *, void *);
extern void func_8005bea0(S5f39c *);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(S5f39c *, s32, s32, s32);
extern void func_8008d090(void);

void func_8005f39c(S5f39c *arg0, s32 arg1, s32 arg2) {
    Vec3s sp10;
    s32 v;

    if (*((u8 *)arg0 + 7) == 0) {
        *((u8 *)arg0 + 7) = 1;
        arg0->f1e8 = 0x10000700;
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f6 = 0x100;
    }
    v = *arg0->f214;
    if (v & 0x100000) {
        func_80077adc((v & 0xF0000) | 0x01000001, arg0->f28);
    }
    if ((*arg0->f214 & 0x200000) && (arg0->f1f0 & 1)) {
        if ((arg0->f1aa & 0xFFF) == 0xD) {
            u8 *p = arg0->f234;
            sp10.x = 0x64;
            sp10.y = 0xDC;
            sp10.z = 0;
            func_80037780(0x02070800, arg0->f66, p + 0x1060, &sp10);
        } else {
            func_8005bea0(arg0);
        }
        arg0->f1f0 &= ~1;
    }
    if (*arg0->f214 & 0x400000) {
        func_8008d090();
        arg0->f1f0 |= 1;
    }
}
