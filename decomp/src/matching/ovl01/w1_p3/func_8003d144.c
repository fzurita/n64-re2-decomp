typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[2];
    s8 f2;
    s8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fc;
    u8 pade[4];
    u16 f12;
} S_3d144;
extern S_3d144 *D_800ebb94;
void func_8003d144(void) {
    S_3d144 *p;
    D_800ebb94->f2 = 0x40;
    p = D_800ebb94;
    p->f8 = 0;
    p->f3 = 0;
    p->fc = 0;
    D_800ebb94->f12 &= ~2;
}
