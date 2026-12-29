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
    u8 data[0x6EC];
} SaveData;

typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x17C2];
    u8 f19A4A;
    u8 pad19A4B[0x7835];
    SaveData f21280;
} S_800c76b0;

extern void func_80004cfc(s32, void *, s32, void *);
extern s32 D_800c52d8;
extern S_800c76b0 D_800c76b0;
extern s32 ovl03_D_80160440;

void ovl03_8015bac8(void) {
    s32 raw;
    SaveData *buf;
    u8 saved;

    raw = D_800c52d8;
    D_800c76b0.f18284 = raw;
    buf = (SaveData *)((raw + 7) & ~7);
    func_80004cfc(0x1F94, buf, 0, &ovl03_D_80160440);
    saved = D_800c76b0.f21280.data[0x6E2];
    buf += D_800c76b0.f19A4A;
    D_800c76b0.f21280 = *buf;
    D_800c76b0.f21280.data[0x6E2] = saved;
}
