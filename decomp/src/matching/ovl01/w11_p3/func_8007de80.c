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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x1B];
    s8 f1B;
    u8 pad1C[0x60];
} S_eff;

typedef struct {
    u8 pad0[0x1060];
    u8 f1060;
    u8 pad1061[0x47F];
    s32 f14E0;
} S_f234;

typedef struct {
    u32 f0;
    u8 pad4[2];
    union {
        s16 s;
        struct {
            u8 b0;
            u8 b1;
        } b;
    } f6;
    u8 f8;
    u8 pad9[0x19F];
    s16 f1A8;
    u8 pad1AA[0x3E];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x42];
    S_f234 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x58];
    u16 f2B8;
} S_arg0;

typedef struct {
    s32 w0;
    s32 w1;
} S_801103b8;

extern u8 func_80037780(s32, s32, void *, SVECTOR *);
extern void func_8005ab10(S_arg0 *, S_801103b8 *);
extern s32 func_8005ab48(S_arg0 *, u32, S_801103b8 *);
extern void func_8005bdf4(S_arg0 *, s32, s32);
extern void func_8005c3e8(S_arg0 *);
extern s32 func_80089d54(S_arg0 *, s32, s32, s32);
extern S_eff D_800ebda8[];
extern S_801103b8 D_801103b8[];
extern u8 D_80111024[];

void func_8007de80(S_arg0 *arg0, s32 arg1, s32 arg2) {
    s16 arr[5] = { 0, 14, 10, 0, 12 };
    SVECTOR sv;
    u8 saved;
    void *p;
    u32 idx;
    s32 res;

    if (arg0->f6.b.b1 == 0) {
        saved = arg0->f8;
        arg0->f6.b.b1 = 1;
        arg0->f1E8 = (arr[arg0->f1F0 >> 13] << 24) + 0x700;
        arg0->f8 = 1;
        func_8005bdf4(arg0, arg0->f234->f14E0, 3);
        arg0->f8 = saved;
        func_8005ab10(arg0, &D_801103b8[D_80111024[arg0->f0 >> 29]]);
        arg0->f2B8 &= 0xBFFF;
        if (arg0->f1A8 != 0 && arg0->f1A8 < arg0->f25E) {
            func_8005c3e8(arg0);
        }
        p = &arg0->f234->f1060;
        sv.vx = 0x8A;
        sv.vy = 0x267;
        sv.vz = 8;
        func_80037780(0x030A0E00, 0, p, &sv);
        D_800ebda8[func_80037780(0x01000E00, 0, p, &sv)].f1B = 1;
    }
    idx = arg0->f0 >> 29;
    res = func_8005ab48(arg0, idx | 0x20000, &D_801103b8[D_80111024[idx]]);
    if (res != 0 && res != 0xFF) {
        arg0->f2B8 |= 0x4000;
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f6.s = 0x100;
    }
}
