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

typedef struct {
    u8 pad0[2];
    u8 count;
} Header6d7ac;

typedef struct {
    u8 pad0[0x1827C];
    Header6d7ac *f1827C;
} GlobalC76B0;

typedef struct {
    s32 f00;
    u8 pad04[0x10];
    s32 f14[3];
    u8 pad20[0x1C1];
    u8 f1E1;
    u8 pad1E2[0x186];
} Entry6d7ac;

extern void func_80037780(u32, s32, s32 *, SVECTOR *);
extern GlobalC76B0 D_800c76b0;
extern Entry6d7ac D_800e18f8[];

void func_8006d7ac(void) {
    SVECTOR sv;
    u32 count = D_800c76b0.f1827C->count;
    u32 i = 0;

    while (i < count) {
        Entry6d7ac *cur = &D_800e18f8[i++];
        if (cur->f00 & 1) {
            u32 v = cur->f1E1;
            if (v & 0x80) {
                v = (v & 0x60) >> 5;
                sv.vx = 0;
                sv.vy = -90;
                sv.vz = 0;
                if (v == 0) {
                    v = 1;
                }
                func_80037780((((v * 8) + 7) << 16) | 0x05002800, 0, cur->f14, &sv);
            }
        }
    }
}
