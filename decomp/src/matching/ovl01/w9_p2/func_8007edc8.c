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

extern void func_80032dbc(void *, s32, s32, s32);

typedef struct {
    u8 pad0[0x19C60];
    s16 f19C60;
} S_800c76b0;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
} Sub_b54c;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x28];
    s32 f30;
    u8 pad34[0x178];
    u32 f1AC;
    u8 pad1B0[0x44];
    s16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
    u8 pad264[0x56];
    u16 f2BA;
} Arg_7edc8;

extern S_800c76b0 D_800c76b0;
extern Sub_b54c *D_8011b54c;
extern u16 D_8011b560;

void func_8007edc8(Arg_7edc8 *arg0) {
    Sub_b54c *p = D_8011b54c;
    u32 d = D_8011b560;

    if (((u8 *)arg0)[6] == 0) {
        arg0->f1F4 = 60;
    }
    if (arg0->f1F4 != 0) {
        arg0->f1F4--;
    }
    if (arg0->f2BA < 200) {
        arg0->f4 = 0x010B0000;
        return;
    }
    if (arg0->f1F4 < 30 && arg0->f2BA > 1000) {
        arg0->f4 = 0x010D0000;
        return;
    }
    if (arg0->f2BA > 700 && D_800c76b0.f19C60 > 100) {
        arg0->f4 = 0x010D0000;
    }
    if (arg0->f1F4 == 0) {
        arg0->f4 = 0x010D0000;
    }
    if (d < 1500 && !(arg0->f1AC & 1)) {
        func_80032dbc(arg0, p->f28, arg0->f30, 0x30);
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, -0x30);
    }
}
