typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { u8 pad0[0x18538]; u8 f18538; } S_800c76b0;
typedef struct {
    s16 f0; u8 pad2[0xE]; u8 f10[3]; u8 f13;
    union { u16 h[4]; u32 w[2]; } f14; u8 pad1C[0x10];
} Slot275c0;
extern S_800c76b0 D_800c76b0;
extern Slot275c0 D_800e9184[];
void func_800275c0(s32 arg0, s16 arg1, s32 arg2, u16 *arg3) {
    Slot275c0 *p;
    s32 val;
    u32 idx;
    p = &D_800e9184[arg0];
    val = ((unsigned int)(arg2 | (p->f13 << 24)) | (((unsigned int)(arg2 | (p->f13 << 24)) << 1) & 1U));
    p->f0 = arg1;
    idx = D_800c76b0.f18538;
    do { *(s32 *)((u8 *)p + 0x10 + idx * 0x10) = val; } while (0);
    if (arg3 != NULL) {
        p->f14.h[0] = arg3[0];
        p->f14.h[1] = arg3[1];
        p->f14.h[2] = arg3[2];
        p->f14.h[3] = arg3[3];
        return;
    }
    p->f14.w[0] = 0;
    p->f14.w[1] = 0x014000F0;
}
