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
    u8 pad[0x1C];
    u8 *f1c;
} Arg6e1bc;

extern s32 (*D_80113898[])(Arg6e1bc *);

s32 func_8006e1bc(Arg6e1bc *arg0, u8 *arg1, u8 arg2) {
    u8 *end = arg1 + arg2;
    s32 res = D_80113898[*arg1](arg0);

    arg1 = arg0->f1c;
    while (arg1 != end) {
        u32 op = *(u16 *)arg1;
        s32 v;
        arg1 += 2;
        arg0->f1c = arg1;
        v = D_80113898[*arg1](arg0);
        arg1 = arg0->f1c;
        if (op != 0) {
            res |= v;
        } else {
            res &= v;
        }
    }
    return res;
}
