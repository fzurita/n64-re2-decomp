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

extern s32 func_80032d14();
extern void func_800837d0();
extern u8 D_800e1130[];
void ovl23_801630b0(void *arg0, s32 arg1) {
    SVECTOR sv;
    u8 *pl;
    s16 z;
    s16 az;

    pl = D_800e1130;
    sv.vx = arg1;
    sv.vy = 0;
    sv.vz = 0;
    func_800837d0((*(s16 *)((s8 *)(arg0) + (0x66))), &sv, &sv);
    sv.vx += (*(s16 *)((s8 *)(arg0) + (0x2A)));
    az = (*(s16 *)((s8 *)(arg0) + (0x32)));
    (*(s32 *)(pl + 0x28)) = sv.vx;
    z = sv.vz + az;
    (*(s32 *)(pl + 0x30)) = z;
    sv.vz = z;
    (*(s16 *)(pl + 0x66)) = func_80032d14((*(s16 *)(pl + 0x2A)), (*(s16 *)(pl + 0x32)), (*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32)))) - 0x32;
}
