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
    s32 w[8];
} S32B;

typedef struct {
    s32 f0;
    u8 pad0[2];
    s8 f6;
    u8 pad1[0x25];
    s32 f2C;
    u8 pad2[0x34];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad3[0xB6];
    S32B f120;
    u8 pad4[0xA0];
    u16 f1E0;
    u8 pad5[6];
    s32 f1E8;
    u8 pad6[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad7[0x66];
    s16 f25E;
    u8 pad8[0x61];
    s8 f2C1;
    u16 f2C2;
    u8 pad9[8];
    u8 f2CC;
    u8 padA[9];
    s8 f2D6;
} Work17;

extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl17_80166cbc();
extern S32B ovl17_D_80167d10;
void ovl17_80165038(Work17 *arg0, s32 arg1, s32 arg2) {
    s32 var_a0;
    s16 temp_v1;
    s32 temp_t0;

    ovl17_80166cbc(arg0, arg0->f1F4, arg0->f1F6, 0);
    arg0->f1E0 += 0x28;
    if ((arg0->f2C + 0x190) >= arg0->f25E) {
        temp_t0 = arg0->f2CC;
        arg0->f66 = (s16) -(arg0->f2C2 + ((temp_t0 << 0xA) * (temp_t0 & 1)));
        arg0->f2C = arg0->f25E;
        arg0->f0 = (arg0->f0 & 0xEFFFFFFF) | 0x0C000000;
        arg0->f64 = 0;
        arg0->f68 = 0;
        arg0->f6 = 2;
        arg0->f1E8 = 0x09000300;
        func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f120 = ovl17_D_80167d10;
        var_a0 = 5;
        arg0->f2C1 = 0;
        if (arg0->f2D6 < 0) {
            var_a0 = 6;
        }
        func_80077d18(var_a0, arg0);
    }
}
