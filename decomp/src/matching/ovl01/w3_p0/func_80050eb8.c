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
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad1[0x32];
    u16 f66;
    u8 pad2[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u16 f130;
    u16 f132;
    s16 f134;
    u16 f136;
    u16 f138;
    u16 f13A;
    s16 f13C;
    s16 f13E;
} S50eb8;

void func_80050eb8(S50eb8 *arg0) {
    if (arg0->f66 & 0x400) {
        arg0->f13C = arg0->f132;
        arg0->f13E = arg0->f130;
        arg0->f12C = arg0->f138;
        arg0->f12E = arg0->f136;
    } else {
        arg0->f13C = arg0->f130;
        arg0->f13E = arg0->f132;
        arg0->f12C = arg0->f136;
        arg0->f12E = arg0->f138;
    }
    arg0->f120 = arg0->f28 + arg0->f13C;
    arg0->f124 = arg0->f2C + arg0->f134;
    arg0->f128 = arg0->f30 + arg0->f13E;
}
