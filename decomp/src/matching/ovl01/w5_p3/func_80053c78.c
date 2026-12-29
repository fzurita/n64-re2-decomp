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
    u8 pad0[4];
    u8 f4[12][30];
    u8 f16c[12][30];
} S53c78;

extern void func_80082474(void *, void *, s32);
extern S53c78 *D_8010d940;

void func_80053c78(void) {
    u32 i;
    S53c78 *p = D_8010d940;

    for (i = 0; i < 11U; i++) {
        func_80082474(p->f4[i], p->f4[i + 1], 30);
        func_80082474(p->f16c[i], p->f16c[i + 1], 30);
    }
    for (i = 0; i < 30U; i++) {
        p->f4[11][i] = 0x20;
        p->f16c[11][i] = 0;
    }
}
