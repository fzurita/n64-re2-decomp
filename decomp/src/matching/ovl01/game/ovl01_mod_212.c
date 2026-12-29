typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad[0x80];
    s32 a[3];
    s32 b[3];
} S_82d10;
extern S_82d10 D_80131550;
void func_80082d10(s32 *arg0, s32 *arg1) {
    arg0[0] = D_80131550.a[0];
    arg0[1] = D_80131550.a[1];
    arg0[2] = D_80131550.a[2];
    arg1[0] = D_80131550.b[0];
    arg1[1] = D_80131550.b[1];
    arg1[2] = D_80131550.b[2];
}
