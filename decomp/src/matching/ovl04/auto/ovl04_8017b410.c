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

extern s32 func_80025b0c();
extern s32 func_80026910();
extern s32 func_80026980();
extern s32 func_80026a88();
extern s32 func_8004cdd4();
extern s32 func_8004ce90();
extern s32 func_8004cec4();
extern s32 ovl04_8017cf0c();
extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_800e924c;
extern s32 D_8010bfa8;
extern s32 ovl04_D_80181eec;
extern s32 ovl04_D_80181ef0;
void ovl04_8017b410(void) {
    D_8010bfa8 = (D_8010bfa8 * 2) | 1;
    *(s32 *)((s32)&ovl04_D_80181eec) = func_80025b0c();
    *(s32 *)((s32)&ovl04_D_80181ef0) = D_800e924c;
    func_8004ce90(0);
    ovl04_8017cf0c();
    func_8004cec4(0);
    D_800e9120 = -1;
    D_800e911c = -1;
    D_8010bfa8 = (s32) ((u32) D_8010bfa8 >> 1);
    func_80026980(*(s32 *)((s32)&ovl04_D_80181eec), -1);
    func_80026910(*(s32 *)((s32)&ovl04_D_80181ef0));
    func_80026a88();
    func_8004cdd4();
}
