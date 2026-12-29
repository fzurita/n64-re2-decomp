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
    s16 pad;
} SVECTOR;

extern void func_80037780();

void ovl11_80167ba4(void *arg0) {
    SVECTOR sv;
    u8 *p0;
    u8 *p;

    sv.vx = 0;
    sv.vy = 0xC8;
    sv.vz = 0;
    p0 = *(u8 **)((u8 *)arg0 + 0x234);
    func_80037780(0x05032710, *(s16 *)((u8 *)arg0 + 0x66), p0 + 0x38, &sv);
    p = *(u8 **)((u8 *)arg0 + 0x234);
    if (*(s32 *)(p + 0x468) & 1) {
        func_80037780(0x050313E8, *(s16 *)((u8 *)arg0 + 0x66), p + 0x4A0, &sv);
    }
    p0 = *(u8 **)((u8 *)arg0 + 0x234);
    *(s32 *)(p0 + 0x60) = 0x404040;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1D8) = 0x484848;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x350) = 0x707070;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x7B8) = 0x707070;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0xD98) = 0x505050;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0xF10) = 0x484848;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1088) = 0x404040;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1200) = 0x505050;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1378) = 0x404040;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x14F0) = 0x404040;
}
