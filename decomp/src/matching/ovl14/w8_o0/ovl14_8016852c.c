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

extern s32 func_80037780();
extern s32 func_8004276c();
extern s32 D_800e9028;
void ovl14_8016852c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR sv;
    u8 *temp_s0;

    temp_s0 = *(u8 **)((s8 *)(arg0) + (0x234)) + (arg5 * 0x178);
    func_8004276c(temp_s0 + 0x38, arg6, &sv);
    sv.vx += (*(s16 *)(temp_s0 + 0x4E));
    sv.vy += (*(s16 *)(temp_s0 + 0x52));
    sv.vz += (*(s16 *)(temp_s0 + 0x56));
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16) arg4, &D_800e9028, &sv);
}
