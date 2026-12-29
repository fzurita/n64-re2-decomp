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
    s16 a[3];
} S16x3;

typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x1A0];
    s16 f1A8;
    u8 pad1AA[2];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[6];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1C];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x2A];
    u16 f2BA;
} Arg7d154;

typedef struct {
    u8 pad0[6];
    u8 f06;
} Arg7d154_06;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern void func_80077f30(s32, s32, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern S16x3 D_800b9c18;

void func_8007d154(Arg7d154 *arg0) {
    S16x3 tbl;
    s32 flags;

    tbl = D_800b9c18;
    switch (((Arg7d154_06 *)arg0)->f06) {
    case 0:
        arg0->f1E8 = (tbl.a[arg0->f1ED] << 24) + 0x700;
        ((Arg7d154_06 *)arg0)->f06 = 1;
        arg0->f1F4 = 60;
        arg0->f1F6 = 60;
    case 1:
        func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        if (arg0->f2BA < 1500 && (arg0->f1AC & 1)) {
            if (--arg0->f1F4 == 0) {
                arg0->f04 = 0x01040000;
            }
        } else {
            arg0->f1F4 = 60;
        }
        if (arg0->f28C < 1500) {
            if (--arg0->f1F6 == 0) {
                arg0->f04 = 0x01040000;
            }
        } else {
            arg0->f1F6 = 60;
        }
        break;
    }
    if (arg0->f1A8 < arg0->f25E - 500) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}
