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
    s8 a[3];
} S_b9c20;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[0];
    u8 pad1EC_x[0];
} S_dummy;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_bad;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_ok;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_fix;

/* wait: 0x1E8 + 4 = 0x1EC; 0x1EA is inside 0x1E8! */
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 f1E8;
        struct {
            u8 b0;
            u8 b1;
            u8 f1EA;
            u8 b3;
        } bytes;
    } u1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0;

extern void func_80032b5c(S_arg0 *, s32);
extern void func_800334c8(S_arg0 *, s32, s32, s32);
extern void func_80077f30(s32, s32, S_arg0 *);
extern void func_80089d54(S_arg0 *, s32, s32, s32);
extern S_b9c20 D_800b9c20;

void func_8007d608(S_arg0 *arg0) {
    S_b9c20 tab = D_800b9c20;
    u32 flags;

    switch (arg0->f6) {
    case 0: {
        u8 b = tab.a[arg0->f1ED];
        arg0->f6 = 1;
        arg0->u1E8.f1E8 = (b << 24) + 0x700;
    }
    case 1:
        func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        break;
    }
    if (arg0->u1E8.bytes.f1EA != 0) {
        arg0->f1E0 >>= 1;
    }
    if (arg0->f1A8 < arg0->f25E - 500) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}
