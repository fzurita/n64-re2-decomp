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
    u8 pad0[0x19A3C];
    u32 f19A3C;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad3;
    s16 f4;
    u8 pad6[2];
} S_snd;

typedef struct {
    u8 pad0[0x14];
    s32 f14[4];
    s8 f24[3];
    u8 pad27[0x15];
} S_ch;

extern void func_80078c48(s8, s32, s32, s32);
extern void func_80078ee4(s8, s32, s32);
extern void func_80078fc0(s8);
extern void func_800790a4(s8);
extern void func_80079194(s8);
extern void func_80079260(s8);
extern void func_80079344(s8, s16, s16);
extern s16 func_80079418(s8, s32);
extern S_800c76b0 D_800c76b0;
extern s32 D_80119d84;
extern S_snd D_80119ee4[];
extern S_ch D_8011a37c[];

void func_800777d8(u32 arg0) {
    u32 idx;
    u32 cmd;
    u32 sub;
    u32 val;

    if (D_800c76b0.f19A3C & 0x2000) {
        return;
    }
    idx = arg0 >> 28;
    cmd = (arg0 >> 24) & 0xF;
    sub = arg0 >> 16;
    val = arg0 >> 8;
    if (D_80119ee4[idx].f1 == 0xFF || D_80119ee4[idx].f2 == -1) {
        return;
    }
    switch ((u8)cmd) {
    case 0:
        break;
    case 1:
        func_80079344(D_80119ee4[idx].f2, D_80119ee4[idx].f4, D_80119ee4[idx].f4);
        if (D_80119d84 != 0) {
            func_80078c48(D_80119ee4[idx].f2, 1, 1, 0);
        }
        D_80119ee4[idx].f0 = 1;
        break;
    case 2:
        if (D_80119ee4[idx].f0 != 0) {
            if (func_80079418(D_80119ee4[idx].f2, 0) != 0) {
                func_80079344(D_80119ee4[idx].f2, 0, 0);
                func_800790a4(D_80119ee4[idx].f2);
            }
            D_80119ee4[idx].f0 = 2;
        }
        break;
    case 3:
        func_80079344(D_80119ee4[idx].f2, D_80119ee4[idx].f4, D_80119ee4[idx].f4);
        if (D_80119d84 != 0) {
            func_80078fc0(D_80119ee4[idx].f2);
        }
        D_80119ee4[idx].f0 = 1;
        break;
    case 4:
        func_80079344(D_80119ee4[idx].f2, 0, 0);
        func_80079194(D_80119ee4[idx].f2);
        D_80119ee4[idx].f0 = 4;
        break;
    case 5:
        func_80078ee4(D_80119ee4[idx].f2, 0x7F, 0x5A);
        D_80119ee4[idx].f0 = 0x32;
        break;
    }
    if ((u8)val != 0) {
        s8 v = (u8)val - 1;
        if ((u8)sub != 0) {
            if (D_8011a37c[(u8)idx].f14[(u8)sub - 1] != 0) {
                D_8011a37c[(u8)idx].f24[(u8)sub - 1] = v;
                func_80079260(D_80119ee4[(u8)idx].f2);
            }
        } else {
            D_8011a37c[(u8)idx].f24[2] = v;
            D_8011a37c[(u8)idx].f24[1] = v;
            D_8011a37c[(u8)idx].f24[0] = v;
            func_80079260(D_80119ee4[(u8)idx].f2);
        }
    }
}
