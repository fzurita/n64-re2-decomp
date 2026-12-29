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
    u8 pad0[0xE];
    u16 fe;
    s16 f10;
    u8 pad1[1];
    u8 f13;
    u8 pad2[4];
    u16 f18;
    u8 pad3[4];
    u8 f1e;
    u8 pad4[1];
    u8 f20;
    u8 f21;
    u8 pad5[0x70 - 0x22];
    u8 *f70;
} S3a154;

extern u32 func_80033604(void);
extern S3a154 *D_800ebb94;

void func_8003a154(void) {
    S3a154 *p = D_800ebb94;
    u8 *q;
    p->f21 = p->f13;
    p->f18 = 0x8003;
    q = D_800ebb94->f70;
    q += D_800ebb94->f21 * 8;
    D_800ebb94->f20 = q[2];
    if (D_800ebb94->f1e != 6) {
        D_800ebb94->f10 = (func_80033604() & 3) * 5;
        D_800ebb94->fe -= ((u8)(func_80033604() & 0xFF) % 3U) * 10;
    }
}
