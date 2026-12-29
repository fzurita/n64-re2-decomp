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
    u8 pad0[8];
    u8 f08;
} S558fcArg;

typedef struct {
    u8 pad0[0x19A60];
    s32 f19a60;
} S558fcGlob;

extern void func_800350e8(S558fcArg *);
extern void func_800351e8(S558fcArg *);
extern void func_80035c9c(S558fcArg *);
extern s32 func_800837ac(void *, s32);
extern S558fcGlob D_800c76b0;
extern s32 D_800e8ce0;

void func_800558fc(S558fcArg *arg0) {
    if (D_800c76b0.f19a60 >= 0) {
        u8 v = arg0->f08;
        if (v < 10 && (v & 1)) {
            func_800350e8(arg0);
            return;
        }
    }
    if (arg0->f08 == 14) {
        func_80035c9c(arg0);
    }
    if (arg0->f08 == 15) {
        if (func_800837ac(&D_800e8ce0, 0xFF) != 0) {
            func_800351e8(arg0);
        }
    }
}
