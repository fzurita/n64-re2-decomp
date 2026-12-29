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
    u8 pad0[1];
    u8 f1;
    u8 pad1[6];
} S8c25cElem;

extern void func_8004bf6c(s32, s32, s32, u32);
extern s32 func_800837ac(void *, s32);
extern s32 D_800e8d78;
extern S8c25cElem D_8012ffa8[];

void func_8008c25c(s32 arg0, s32 arg1, s32 arg2, u32 arg3) {
    s32 v = 0;

    if (arg3 < 100U) {
        v = D_8012ffa8[arg3].f1 & 0xF;
    }
    arg2 |= 0x4000;
    if (v != 0 && func_800837ac(&D_800e8d78, v) != 0) {
        func_8004bf6c(arg0, arg1, arg2, v + 0x91);
    } else {
        func_8004bf6c(arg0, arg1, arg2, arg3);
    }
}
