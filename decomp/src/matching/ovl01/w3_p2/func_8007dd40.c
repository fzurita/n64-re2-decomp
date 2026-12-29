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
    u8 pad[8];
    u8 f8;
} Sub250;

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3E];
    u8 f1EA;
    u8 pad1EB[5];
    u16 f1F0;
    u8 pad1F2[0x5E];
    Sub250 *f250;
    u8 pad254[0x64];
    u16 f2B8;
} Arg7dd40;

typedef void (*Fn7dd40)(Arg7dd40 *, u16);

extern u8 D_8011b220[];
extern Fn7dd40 D_8011b2a4[];

void func_8007dd40(Arg7dd40 *arg0) {
    if (!(arg0->f2B8 & 0x4000)) {
        arg0->f6 = 0x300;
        return;
    }
    if (!(arg0->f1F0 & 0xA000) || (arg0->f1EA == 0)) {
        D_8011b2a4[D_8011b220[arg0->f250->f8 - 0x10]](arg0, arg0->f1AA);
    }
}
