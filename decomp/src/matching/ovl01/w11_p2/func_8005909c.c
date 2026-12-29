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
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x66 - 8];
    u16 f66;
    u8 pad68[0x1E8 - 0x68];
    u32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s16 f1F4;
    u8 pad1F6[0x214 - 0x1F6];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x26F - 0x224];
    u8 f26F;
} Obj5909c;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x19A7A - 0x19A60];
    u16 f19A7A;
} GlobalC76B0;

extern void func_80032b5c(Obj5909c *, s32);
extern void func_800334c8(Obj5909c *, s32, s32, s32);
extern void func_800551e0(void);
extern void func_80077f30(s32, s32, Obj5909c *);
extern void func_80082200(void *, s32, s32);
extern void func_80089d54(Obj5909c *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void func_8005909c(Obj5909c *arg0) {
    u8 sp10[2] = { 0, 3 };
    u8 sp18[8];
    u32 flg;

    func_80082200(sp18, 0, 8);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x700;
        *((u8 *)arg0 + 6) = 1;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f26F |= 0x80;
    case 1:
        if (arg0->f66 & 0x200) {
            arg0->f66 += (arg0->f66 >> 2) & 0xFF;
        } else {
            arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
        }
        if (!(arg0->f66 & 0x3E0)) {
            arg0->f66 &= 0xFF00;
            *((u8 *)arg0 + 6) = 2;
            arg0->f1F4 = 45;
        }
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    case 2:
        func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        if (--arg0->f1F4 == -1) {
            func_800551e0();
            arg0->f04 = 0x01000000;
        }
        func_80032b5c(arg0, 0);
        break;
    }

    flg = *arg0->f214;
    if (flg & 0x4000) {
        func_80077f30(0, (((flg & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 2;
    }
}
