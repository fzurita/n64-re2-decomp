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
    u8 pad0[0xC808];
    s16 fC808[0x400];
    s16 *fD008;
} S_arg0;

extern s16 *func_8004c564(s16 *, s32, S_arg0 *);
extern s16 *func_8004c70c(s16 *, s32, S_arg0 *);
extern s32 func_800844cc(s32);

void func_8004c4a0(S_arg0 *arg0) {
    if (arg0->fD008 != arg0->fC808) {
        s16 *p = arg0->fC808;
        s16 *end = arg0->fD008;
        do {
            s32 val = (s16)func_800844cc(*p++);
            val += func_800844cc(*p++) << 16;
            if (func_800844cc(*p) & 0x200) {
                p = func_8004c70c(p, val, arg0);
            } else {
                p = func_8004c564(p, val, arg0);
            }
        } while ((u32)p < (u32)end);
    }
}
