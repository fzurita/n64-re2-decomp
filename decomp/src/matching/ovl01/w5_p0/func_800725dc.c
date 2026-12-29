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
    u8 pad[0x146E];
    u8 f146E;
} S_80113ad0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg725dc;

extern void func_800750b0(s32);
extern S_80113ad0 D_80113ad0;
extern u8 D_80119e73;

s32 func_800725dc(Arg725dc *arg0) {
    if (D_80113ad0.f146E == 0xFF) {
        D_80113ad0.f146E = D_80119e73;
        D_80119e73 = (D_80119e73 * arg0->f1C[1]) / 100;
    } else {
        D_80119e73 = D_80113ad0.f146E;
        D_80113ad0.f146E = 0xFF;
    }
    func_800750b0(0);
    arg0->f1C += 2;
    return 1;
}
