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
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad1[0x20F58 - 0x18288];
    u8 f20f58;
    u8 f20f59;
    u8 pad2[1];
    u8 f20f5b;
} S550ecG;

typedef struct {
    u8 pad[0xE];
    u8 fe;
} S550ecE;

typedef struct {
    u8 pad[0x2DD];
    u8 f2dd;
} S550ecObj;

extern void func_80027148(s32);
extern void func_8004cd88(s32);
extern void func_8004cdd4(void);
extern void func_8004cec4(s32);
extern s32 func_80053844(s32, s32, s32, s32);
extern void func_80077adc(s32, s32);
extern S550ecG D_800c76b0;
extern S550ecE D_800e9174;
extern s32 D_8010bfa8;
extern S550ecObj *D_8010d940;

void func_800550ec(s32 arg0) {
    S550ecObj *p = D_8010d940;

    if (arg0 != 0) {
        func_80077adc(0x02070000, 0);
        D_800c76b0.f20f5b = 1;
        while (func_80053844(0xC, 0xA, 0xFC, 0x8B) != 0) {
            func_8004cd88(1);
        }
    }
    D_800c76b0.f20f58 = 0;
    D_800c76b0.f20f59 = 0;
    D_800c76b0.f18284 -= 0x5320;
    func_80027148(p->f2dd);
    D_800e9174.fe = 2;
    D_8010bfa8 <<= 1;
    func_8004cec4(0);
    D_800e9174.fe = 2;
    func_8004cdd4();
}
