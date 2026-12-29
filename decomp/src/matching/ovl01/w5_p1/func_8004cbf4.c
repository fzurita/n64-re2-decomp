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
    u8 pad0[0x14];
    s32 f14;
    u8 pad1[0x40];
} Ctx4cbf4;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Arg4cbf4;

extern void func_80004550(Ctx4cbf4 *, s32);
extern void func_80004594(Ctx4cbf4 *, s32);
extern void func_800045dc(Ctx4cbf4 *, s32, s32, s32);
extern s32 D_8010b6fc;

s32 func_8004cbf4(Arg4cbf4 *arg0) {
    Ctx4cbf4 sp10;
    s32 ret;

    if (arg0->f4 != 0) {
        func_80004550(&sp10, D_8010b6fc);
        func_800045dc(&sp10, arg0->f0, arg0->f8, arg0->f4);
        ret = sp10.f14;
        func_80004594(&sp10, 2);
        return ret;
    }
    return 0;
}
