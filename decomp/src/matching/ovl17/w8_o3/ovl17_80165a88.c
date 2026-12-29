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
    u8 pad0[0x19A78];
    u16 f_19A78;
} GlobalC76B0;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 x;
    s16 pad0;
    s16 z;
    s16 pad1;
} OffTbl;

extern void func_80037780();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e9028;
extern OffTbl ovl17_D_80167f84[];

void ovl17_80165a88(void *arg0) {
    SVECTOR sv;
    u32 i;
    u8 *p;

    if (*(u8 *)((u8 *)arg0 + 0x2D2) != 0) {
        D_800c76b0.f_19A78 &= ~0x20;
    }
    if (*(s8 *)((u8 *)arg0 + 0x2D6) <= 0) {
        p = *(u8 **)((u8 *)arg0 + 0x234);
        for (i = 0; i < 8; i++) {
            sv.vx = *(s16 *)(p + 0x4E) + ovl17_D_80167f84[i].x;
            sv.vy = *(s16 *)((u8 *)arg0 + 0x1A8);
            sv.vz = *(s16 *)(p + 0x56) + ovl17_D_80167f84[i].z;
            func_80037780(0x1A002000, *(s16 *)((u8 *)arg0 + 0x66), &D_800e9028, &sv);
        }
        *(s8 *)((u8 *)arg0 + 0x2DA) = 1;
        *(s8 *)((u8 *)arg0 + 0x2DB) = 1;
    }
}
