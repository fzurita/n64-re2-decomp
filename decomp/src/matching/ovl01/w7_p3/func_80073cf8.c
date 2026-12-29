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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot4;

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x659C];
    u8 f20000[0xF6D];
    u8 f20F6D;
    u8 pad20F6E[0x306];
    s32 f21274;
    u8 pad21278[0x5A0];
    Slot4 f21818[4];
} S_800c76b0;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} S_800fe288;

extern void func_8004ac04(s32, s32, s32, s32);
extern void func_8008c568(void);
extern S_800c76b0 D_800c76b0;
extern S_800fe288 D_800fe288;
extern s32 D_8013a120;

void func_80073cf8(void) {
    S_800c76b0 *p = &D_800c76b0;
    s32 mode = p->f20F6D;

    if (mode == 0) {
        u8 st = D_800fe288.fD00C;
        if (!(st & 0x80)) {
            if (!(st & 1)) {
                p->f21818[D_8013a120].f0 = 0;
                p->f21818[D_8013a120].f2 = 0;
                func_8008c568();
            } else {
                p->f21818[D_8013a120].f1 = 1;
            }
            p->f21274 = 0;
        }
    } else {
        D_8013a120 = mode - 1;
        if (!(D_800fe288.fD00C & 0x80)) {
            if (--p->f21818[D_8013a120].f1 == 0) {
                func_8004ac04(0, 0x100, 9, 0xFF000000);
                p->f19A60 |= 0xFF000000;
            } else {
                p->f21274 = 0;
            }
            p->f20F6D = 0;
        }
    }
}
