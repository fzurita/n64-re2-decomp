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
    u8 pad[0x1A5E0];
    s32 f1A5E0;
} S_800c76b0;

extern s32 ovl15_80162d84();
extern S_800c76b0 D_800c76b0;

void ovl15_8016273c(void *arg0) {
    ovl15_80162d84(arg0);
    if (*(u8 *)((u8 *)arg0 + 0x2B6) == 1 && (D_800c76b0.f1A5E0 - *(s32 *)((u8 *)arg0 + 0x30)) < 0x251C) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x5AU) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u8 *)((u8 *)arg0 + 0x2D4) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
}
