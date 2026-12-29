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
    u8 pad[0x19A3C];
    s32 f19a3c;
} S77430G;

typedef struct {
    u8 f0;
    u8 pad0;
    s8 f2;
    u8 pad1[5];
} S77430Elem;

extern void func_80078ee4(s32, s32, s32);
extern S77430G D_800c76b0;
extern u8 D_80119e70;
extern u8 D_80119e71;
extern u8 D_80119e72;
extern S77430Elem D_80119ee4[3];

void func_80077430(s32 arg0, s32 arg1) {
    if (!(D_800c76b0.f19a3c & 0x2000)) {
        D_80119e72 = arg1;
        D_80119e70 = 1;
        D_80119e71 = arg0;
        if (D_80119ee4[0].f0 == 1) {
            func_80078ee4(D_80119ee4[0].f2, 0x7F, D_80119e71);
        }
        if (D_80119ee4[1].f0 == 1) {
            func_80078ee4(D_80119ee4[1].f2, 0x7F, D_80119e71);
        }
        if (D_80119ee4[2].f0 == 1) {
            func_80078ee4(D_80119ee4[2].f2, 0x7F, D_80119e71);
        }
    }
}
