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
    s32 f0;
    u32 *f4;
    u32 f8[16];
    u8 f48[16][0x20];
    s32 f248;
} S87e30;

extern u32 func_8000a6c0(void *, s32, void *);
extern void func_8000cb60(s32, s32, s32);
extern u8 D_80129e94[][0x68];
extern u8 D_8012a034[];

void func_80087e30(S87e30 *arg0) {
    s32 i;
    u32 ret;

    if (D_8012a034[arg0->f0] != 1) {
        *arg0->f4 = 0xFFFF;
        return;
    }
    *arg0->f4 = 0;
    for (i = 0; i < 16; i++) {
        ret = func_8000a6c0(D_80129e94[arg0->f0], i, arg0->f48[i]);
        arg0->f8[i] = ret;
        if (ret < 5U) {
            if (ret != 0) {
                *arg0->f4 = ret;
            }
        }
    }
    func_8000cb60(arg0->f248, 0, 0);
}
