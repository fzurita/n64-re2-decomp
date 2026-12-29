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
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s32 f10;
} S25a60;

typedef struct {
    u8 pad[0x21270];
    s16 f21270;
} G800c76b0;

extern void func_8000e210(S25a60 *);
extern u16 D_800c4eb6;
extern S25a60 D_800c4eb8;
extern S25a60 D_800c4f08;
extern s32 D_800c56e8;
extern G800c76b0 D_800c76b0;
extern s32 D_8010b6f8;
extern s32 D_801137d8;

void func_80025a60(void) {
    s16 v;

    D_800c4eb8.f02 = 0x800;
    D_800c4eb8.f06 = 0x800;
    D_800c4f08.f02 = 0x800;
    D_800c4f08.f06 = 0x800;
    D_800c4f08.f10 = D_8010b6f8;
    D_800c4eb8.f10 = D_800c56e8 - (D_800c76b0.f21270 * (D_801137d8 << 1));
    v = D_800c4eb6 << 2;
    D_800c4eb8.f0a = v;
    D_800c4eb8.f0e = v;
    D_800c4f08.f0a = v;
    D_800c4f08.f0e = v;
    func_8000e210(&D_800c4eb8);
    func_8000e210(&D_800c4f08);
}
