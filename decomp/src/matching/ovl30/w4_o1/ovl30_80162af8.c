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

extern s32 ovl30_80167bd8();
extern u8 ovl30_D_80167dbc[];

void ovl30_80162af8(void *arg0) {
    u32 i;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        return;
    }
    *(s16 *)((u8 *)arg0 + 0x1AA) = *(u8 *)((u8 *)arg0 + 0x1AB);
    *(s32 *)arg0 &= ~0x800;
    *(u8 *)((u8 *)arg0 + 0x25C) &= 0xFE;
    for (i = 0; i < 8; i++) {
        ovl30_80167bd8(arg0, ovl30_D_80167dbc[i], 0, 0);
    }
    for (i = 0x14; i < 0x17; i++) {
        u8 *p = *(u8 **)((u8 *)arg0 + 0x234) + i * 0x178;
        *(s32 *)p &= ~0x400;
    }
    *(s8 *)((u8 *)arg0 + 0x2C4) = 0;
    *(s8 *)((u8 *)arg0 + 0x2C5) = 1;
    *(s8 *)((u8 *)arg0 + 5) = 1;
    *(s16 *)((u8 *)arg0 + 6) = 0;
    *(u8 *)((u8 *)arg0 + 0x26F) &= 0x7F;
}
