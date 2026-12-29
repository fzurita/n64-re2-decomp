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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

extern void func_80040e58();
extern void func_800424ec();

void ovl23_801625b0(void *arg0, s32 arg1) {
    MATRIX mtx;
    u8 *p;
    u8 *m;

    m = (u8 *)arg0 + 0x14;
    p = *(u8 **)((u8 *)arg0 + 0x234);
    func_80040e58((u8 *)arg0 + 0x64, m);
    func_800424ec(m, p + 8, &mtx);
    p += arg1 * 0x18F8 + 0x468;
    func_800424ec(&mtx, p - 0x2E8, &mtx);
    func_800424ec(&mtx, p - 0x170, &mtx);
    func_800424ec(&mtx, p + 8, &mtx);
    *(s32 *)((u8 *)arg0 + 0x28) -= mtx.t[0] - *(s32 *)(p + 0x4C);
    *(s32 *)((u8 *)arg0 + 0x30) -= mtx.t[2] - *(s32 *)(p + 0x54);
}
