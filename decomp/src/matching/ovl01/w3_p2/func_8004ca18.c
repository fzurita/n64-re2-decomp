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
    u16 f0;
    u8 pad2[0x1BA];
    s32 f1BC;
    void *f1C0;
    s16 f1C4;
    u8 pad1C6[2];
    s16 f1C8;
    u8 pad1CA[0x1BA];
    s32 f384;
    void *f388;
    s16 f38C;
} S_8010b328;

extern void func_80006d30(void *, void *, s32);
extern s32 D_800c24a0;
extern s32 D_800c34a0;
extern S_8010b328 D_8010b328;
extern s32 D_80139b20;
extern s32 D_80139b30;

void func_8004ca18(void) {
    func_80006d30(&D_80139b30, &D_80139b20, 1);
    D_8010b328.f1BC = 4;
    D_8010b328.f384 = 5;
    D_8010b328.f1C0 = &D_800c24a0;
    D_8010b328.f388 = &D_800c34a0;
    D_8010b328.f0 = 0;
    D_8010b328.f1C8 = 0;
    D_8010b328.f1C4 = 0;
    D_8010b328.f38C = 0;
}
