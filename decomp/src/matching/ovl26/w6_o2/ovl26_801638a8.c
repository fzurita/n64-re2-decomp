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
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

extern void func_80037780();
extern void func_80077d18();
extern s32 func_80089d54();
extern void ovl26_801639d0();
void ovl26_801638a8(void *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;
    u8 *parts;
    u8 *p2;
    u16 a;
    u16 b;
    u32 c;

    p = (u8 *)arg0 + 0x2B4;
    switch ((*(u8 *)((s8 *)(arg0) + (7)))) {
    case 0:
        if (p[0x13] == 0) {
            break;
        }
    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        p[0x12] = 2;
        p[0x13] = 0;
        p[0x14] = 0x20;
        parts = (*(u8 **)((s8 *)(arg0) + (0x234)));
        a = (*(u16 *)((s8 *)(arg0) + (0x66)));
        c = (*(u8 *)((s8 *)(arg0) + (0x2CD)));
        b = (*(u16 *)(parts + 0xD92));
        p2 = parts + 0x1060;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        func_80037780(((*(u8 *)((s8 *)(arg0) + (0x2C0))) << 0x10) | 0x1D000C00, (s16)(a + b + (c << 0xB)), p2, &sv);
        func_80077d18(3, arg0);
        break;
    case 2:
        if (p[0x13] != 0) {
            ovl26_801639d0(arg0, arg1, arg2);
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
}
