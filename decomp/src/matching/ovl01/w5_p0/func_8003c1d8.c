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
    u8 v[8];
} S8_3c1d8;

typedef struct {
    u8 pad0[0x22];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94;

extern void func_8003d144(void);
extern s32 func_800609e0(s32 *, s32, S8_3c1d8 *, s32);
extern S8_3c1d8 D_800b8748;
extern S_800ebb94 *D_800ebb94;

void func_8003c1d8(void) {
    s32 sp10[3];
    S8_3c1d8 sp20;
    S_800ebb94 *p = D_800ebb94;

    sp20 = D_800b8748;
    sp10[0] = p->f34;
    sp10[1] = p->f36 - 0x64;
    sp10[2] = p->f38;
    if (func_800609e0(sp10, p->f22, &sp20, 0x2002000A) != 0) {
        func_8003d144();
    }
}
