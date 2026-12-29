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
    u8 pad[0x19A78];
    u16 f19A78;
} S_c76b0;
extern s32 ovl35_80165f44();
extern S_c76b0 D_800c76b0;
extern void (*ovl35_D_80166670[])(void *, s32, s32);
void ovl35_801620a4(void *arg0, s32 arg1, s32 arg2) {
    u8 *temp_s0 = (u8 *)arg0 + 0x2B4;
    ovl35_80165f44(arg0);
    if (temp_s0[0x14] != 0) {
        temp_s0[0x14]--;
    }
    ovl35_D_80166670[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    temp_s0[0xC] = *(u8 *)((u8 *)arg0 + 5);
    temp_s0[0xD] = *(u8 *)((u8 *)arg0 + 6);
    temp_s0[0xE] = *(u8 *)((u8 *)arg0 + 7);
    *(u16 *)(temp_s0 + 0x1C) = *(u16 *)((u8 *)arg0 + 0x1E0);
    *(u16 *)(temp_s0 + 0x1E) = *(u16 *)((u8 *)arg0 + 0x1E2);
    *(u16 *)(temp_s0 + 0x20) = *(u16 *)((u8 *)arg0 + 0x1E4);
    if (D_800c76b0.f19A78 & 0x20) {
        temp_s0[0x14] = 0x3C;
    }
}
