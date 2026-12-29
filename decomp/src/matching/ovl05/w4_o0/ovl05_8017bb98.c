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
    u8 pad[0x1825E];
    u16 unk1825E;
} S_800c76b0;

extern f32 func_80077adc();
extern S_800c76b0 D_800c76b0;
extern void (*ovl05_D_8017e548[])(void);
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c9;
extern u8 ovl05_D_8017e5cc;
void ovl05_8017bb98(void) {
    if ((ovl05_D_8017e5bf & 0xC) == 0) {
        if (D_800c76b0.unk1825E & 0x100) {
            func_80077adc(0x04050000, 0);
            ovl05_D_8017e5c9 = 2;
            return;
        }
        ovl05_D_8017e548[ovl05_D_8017e5cc]();
    }
}
