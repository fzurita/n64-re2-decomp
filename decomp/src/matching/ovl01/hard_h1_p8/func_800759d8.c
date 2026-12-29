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
    u8 pad0[0x28];
    s8 f28;
    u8 pad29[0x13];
} S_ch;

typedef struct {
    u16 f0;
    s16 f2;
    s16 f4;
    u8 pad6[0xC];
    s8 f12;
    s8 f13;
    u8 pad14[6];
    s8 f1A;
    s8 f1B;
    s8 f1C;
    u8 pad1D;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
} S_80119db8;

extern s32 func_80004930(s32);
extern s32 func_80004c9c(s32);
extern s32 func_80004cfc(s32, u32, s32, void *);
extern void func_80075c78(void);
extern void *func_8008af80(s32);
extern void func_800aa4f8(void *, void *, void *, void *, void *, f32, f32, f32, s32, s32);
extern s32 func_800ab580(s32, s32, s32, s32, s32, s32);
extern void func_800b2694(S_80119db8 *);
extern void func_800b3f54(s32, s32);
extern void func_800b40c4(s32);
extern s32 D_800b9a00;
extern s32 D_800b9a0c;
extern s32 D_800b9a18;
extern f32 D_80119d88;
extern f32 D_80119d94;
extern f32 D_80119da0;
extern s32 D_80119dac;
extern S_80119db8 D_80119db8;
extern s32 D_8011a370;
extern s32 D_8011a374;
extern S_ch D_8011a37c[15];
extern u32 D_8011a700;
extern s32 D_8011a704;
extern u32 D_8011a708;
extern u32 D_8011a70c;
extern u32 D_8011a714;
extern u16 D_8013a168;
extern s32 D_8013a170;

void func_800759d8(void) {
    s32 i;

    D_8011a370 = 0;
    D_8011a374 = 0;
    D_8013a168 = 0;
    for (i = 0xE; i >= 0; i--) {
        D_8011a37c[i].f28 = 0;
    }
    if (func_800ab580(0x5622, 0x20, 0x18, 0xE, 0x3E8, 0x180000) != 0) {
        while (1) {
        }
    }
    func_800b40c4(1);
    D_80119db8.f0 = 0xA0;
    D_80119db8.f1A = 2;
    D_80119db8.f1B = 0x64;
    D_80119db8.f1C = 1;
    D_80119db8.f1E = 0xF5C;
    D_80119db8.f20 = 0x1999;
    D_80119db8.f22 = 0x800;
    D_80119db8.f24 = 0x68;
    D_80119db8.f2 = 0x65;
    D_80119db8.f4 = 0x9D;
    D_80119db8.f12 = 0x64;
    D_80119db8.f13 = 0x64;
    func_800b2694(&D_80119db8);
    D_8011a714 = (u32)func_8008af80(func_80004c9c(0x7BC) + func_80004c9c(0x7BD) + func_80004c9c(0x7BE) + 0x30);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a700 = D_8011a714;
    D_8011a714 += func_80004cfc(0x7BC, D_8011a714, 0, &D_800b9a00);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a70c = D_8011a714;
    D_8011a714 += func_80004cfc(0x7BD, D_8011a714, 0, &D_800b9a0c);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a708 = D_8011a714;
    D_8011a714 += func_80004cfc(0x7BE, D_8011a714, 0, &D_800b9a18);
    if (D_8011a714 & 0xF) {
        D_8011a714 = (D_8011a714 + 0xF) & ~0xF;
    }
    D_8011a704 = func_80004930(0x7BF);
    func_800b3f54(func_80004930(0x7BB), 0);
    func_800aa4f8(&D_8013a170, &D_80119d88, &D_80119d94, &D_80119da0, &D_80119dac, 5000.0f, 20000.0f, 20000.0f, 0, 0x7F);
    func_80075c78();
}
