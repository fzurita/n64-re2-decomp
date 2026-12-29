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
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x7BB8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} S_800c76b0;

extern void func_80026910(u16);
extern void func_80026a88(void);
extern S_800c76b0 D_800c76b0;
extern u8 D_800e9183;
extern u16 **D_8011c3b0[];

void func_80084420(void) {
    S_800c76b0 *g = &D_800c76b0;

    if (D_800e9183 != 2) {
        if (g->f19A3C & 0x20000000) {
            g->f19A3C &= ~0x20000000;
            return;
        }
        func_80026910(D_8011c3b0[g->f215F8][g->f215FA][g->f215FC]);
        func_80026a88();
    }
}
