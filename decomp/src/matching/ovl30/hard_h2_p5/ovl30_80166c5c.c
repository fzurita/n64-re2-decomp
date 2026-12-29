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

extern s32 func_8003331c();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern s32 func_80089d54();
extern s32 ovl30_80167374();

void ovl30_80166c5c(void *arg0, s32 arg1, s32 arg2) {
    s8 *p250; u32 i; s32 off; s8 *p; s8 *q;
    p250 = *(s8 **)((s8 *)arg0 + 0x250);
    switch (*(u8 *)((s8 *)arg0 + 5)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 5) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F2) = -1;
        *(u8 *)((s8 *)arg0 + 0x25C) |= 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((*(u8 *)(p250 + 0x1E9) - 1) << 0x10) + 0x06000F00;
        func_80052bd0(8, 0);
        func_80052c6c(0x14, 0xFA, 4);
        func_80052d10(0x23, 0xFA, 0x3C, 0x18);
        func_80052bd0(3, 0x1E);
        func_80052bd0(2, 0x28);
        func_80052bd0(3, 0x3C);
        func_80052c6c(8, 0xFA, 0x3C);
        func_80052c6c(0x23, 0x50, 0x44);
        func_80052bd0(2, 0x44);
        func_80052bd0(2, 0x4B);
        func_80052bd0(3, 0x50);
        func_80052bd0(3, 0x64);
        func_80052c6c(6, 0xFA, 0x64);
        func_80052bd0(2, 0x6A);
        func_80052c6c(8, 0xFA, 0x6E);
        func_80052d10(0x3C, 0xFA, 0, 0x76);
    case 1:
        *(u16 *)((s8 *)arg0 + 0x66) += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        *(u16 *)((s8 *)arg0 + 0x66) -= 0x800;
        *(u8 *)((s8 *)arg0 + 5) += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    }
    if (**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) {
        ovl30_80167374(arg0, 8, 0);
        
        *(s32 *)(*(s8 **)((s8 *)arg0 + 0x234) + 0xBC0) &= ~1;
        if (*(u8 *)((s8 *)arg0 + 8) & 1) {
            for (i = 15; i < 19U; i++) {
                q = *(s8 **)((s8 *)arg0 + 0x234) + i * 0x178;
                *(s32 *)q &= ~1;
            }
        }
        q = *(s8 **)((s8 *)arg0 + 0x234);
        *(s32 *)(q + 0x130) = 0x40;
        *(s32 *)(q + 0x134) = 0x101020;
        *(s32 *)q |= 0x80;
        { s8 *p1 = *(s8 **)((s8 *)arg0 + 0x234);
        q = p1 + 0xD38;
        *(s32 *)(p1 + 0xD38) |= 0x80;
        *(s32 *)(q + 0x130) = 0x40;
        *(s32 *)(q + 0x134) = 0x101020; }
        { s8 *p2 = *(s8 **)((s8 *)arg0 + 0x234);
        q = p2 + 0x1318;
        *(s32 *)(p2 + 0x1318) |= 0x80;
        *(s32 *)(q + 0x130) = 0x40;
        *(s32 *)(q + 0x134) = 0x101020; }

    }
}
