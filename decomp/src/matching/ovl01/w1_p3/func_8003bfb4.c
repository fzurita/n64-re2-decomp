typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s8 f0;
    u8 pad[0x17];
    s16 f18;
} S_3bfb4;
extern S_3bfb4 *D_800ebb94;
void func_8003bfb4(void) {
    S_3bfb4 *p = D_800ebb94;
    p->f0 = 0;
    p->f18 = 0;
}
