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
    u8 pad[0x66];
    u16 f66;
} Sub89b7c;

typedef struct {
    u8 pad0[0x18288];
    Sub89b7c *f18288;
    u8 pad1[0x96D6];
    u8 f21962;
} G800c76b0;

typedef struct {
    s32 f00;
    u8 pad0[0x24];
    s16 f28;
    s16 f2a;
    s16 f2c;
    s16 f2e;
    u16 f30;
    s16 f32;
    u8 pad1[0xDD];
    s8 f111;
    u8 pad2[0xC];
    s16 f11e;
    u8 pad3[0x10];
    u16 f130;
    u16 f132;
    s8 f134;
    s8 f135;
    u16 f136;
} Arg89b7c;

extern G800c76b0 D_800c76b0;

void func_80089b7c(Arg89b7c *arg0) {
    if (arg0->f136 & 0x7FFF) {
        arg0->f136--;
        arg0->f130 += arg0->f134;
        arg0->f132 += arg0->f135;
        if (arg0->f136 == 0x8000) {
            s32 flags = arg0->f00;
            if (D_800c76b0.f21962 & 8) {
                flags |= 0x1062;
            }
            arg0->f00 = flags;
            arg0->f28 = 0;
            arg0->f11e = 0;
            arg0->f2c = 0;
            arg0->f2a = 0;
            arg0->f111 = 0x1E;
            arg0->f2e = 0;
            arg0->f30 = D_800c76b0.f18288->f66;
            arg0->f32 = 0x400;
        }
    }
}
