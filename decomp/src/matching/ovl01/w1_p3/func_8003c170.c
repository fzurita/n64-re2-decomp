typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[3];
    s8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fc;
} S_3c170;
extern S_3c170 *D_800ebb94;
void func_8003c170(void) {
    S_3c170 *p = D_800ebb94;
    p->f8 = 0;
    p->fc = 0;
    p->f3 = 0;
}
