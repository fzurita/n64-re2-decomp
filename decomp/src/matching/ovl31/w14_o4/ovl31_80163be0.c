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
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A85];
        u8 f1A85;
        u8 pad1A86[0x22];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x7B];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1E8];
    u16 f1F0;
    u8 pad1F2[0x9A];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    u8 f2BA;
    u8 pad2BB[7];
    s8 f2C2;
    u8 pad2C3[0xB];
    u8 f2CE;
    u8 pad2CF[3];
    u8 f2D2;
    u8 pad2D3[1];
    u16 f2D4;
    u8 f2D6;
    u8 f2D7;
    u8 f2D8;
} Work;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);

extern GameState D_800c76b0;
extern u8 ovl31_D_8016c2d0;

void ovl31_80163be0(Work *arg0) {
    s32 pad[14];
    u32 dist;
    s16 c1, c2, c3, c4;

    dist = arg0->f28C;
    c1 = func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x5F4);
    c2 = func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x2C8);
    c3 = func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x338);
    c4 = func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x100);

    if (!(arg0->f2B6 & 0x20)) {
        if (D_800c76b0.s18000.f1CEF == 0) {
            if (c3 == 0 && dist < 0xCE4U && arg0->f2BA == 0) {
                arg0->f04 = 0x010E0000;
                if (arg0->f2D6 != 0) {
                    arg0->f2D6--;
                }
            }
            if (arg0->f2D8 == 0 && c4 == 0 && dist < 0xED8U &&
                (arg0->f2D6 == 0 || D_800c76b0.s18000.f1C72 < 0x1E)) {
                arg0->f04 = 0x010F0000;
                arg0->f2D6 = (func_80033604() & 3) + 3;
                return;
            }
        }
        if (c3 != 0) {
            arg0->f2D4++;
        }
        if (ovl31_D_8016c2d0 >= 3 && c3 != 0 && arg0->f2CE == 0) {
            arg0->f04 = 0x01100000;
            arg0->f2D2 = (func_80033604() & 1) + 1;
        }
        if (ovl31_D_8016c2d0 != 0 && c1 != 0 && arg0->f2CE < 0x2DU && arg0->f2D4 >= 0x65U) {
            arg0->f04 = 0x01100000;
            arg0->f2D2 = (func_80033604() & 1) + 1;
        }
        if (c2 == 0 && dist >= 0xBB9U && arg0->f2CE == 0 && (arg0->f1F0 & 0x800)) {
            arg0->f04 = 0x01050000;
            arg0->f2D7++;
            if (D_800c76b0.s18000.f1A85 == 5) {
                arg0->f04 = 0x010C0000;
            }
        }
        if (arg0->f2D7 >= 5U && ovl31_D_8016c2d0 != 0) {
            arg0->f04 = 0x01100000;
            arg0->f2D2 = (func_80033604() & 3) + 1;
        }
        if (arg0->f2D4 >= 0xC9U) {
            if (arg0->f1F0 & 0x800) {
                arg0->f04 = 0x01050000;
            } else {
                arg0->f04 = 0x01040000;
            }
            if ((func_80033604() & 3) && ovl31_D_8016c2d0 != 0) {
                arg0->f04 = 0x01100000;
                arg0->f2D2 = (func_80033604() & 1) + 1;
            }
        }
        if (dist >= 0x1F41U && arg0->f2CE == 0 && !(arg0->f1F0 & 0x800)) {
            arg0->f04 = 0x01040000;
        }
        if (c3 == 0 && dist < 0x9C4U && D_800c76b0.s18000.f1C72 < 0) {
            arg0->f04 = 0x010A0000;
        }
    } else {
        arg0->f2D4++;
        if (ovl31_D_8016c2d0 >= 3) {
            arg0->f04 = 0x01110000;
            arg0->f2D4 = 0;
            if (arg0->f2D2 != 0) {
                arg0->f2D2--;
            }
        }
        if (arg0->f2D2 == 0 && c2 == 0) {
            arg0->f04 = 0x01050000;
            arg0->f2D4 = 0;
            if (dist >= 0x1F41U || !(func_80033604() & 3)) {
                arg0->f04 = 0x010B0000;
                arg0->f2C2 = 5;
            }
        }
        if (arg0->f2D4 >= 0x97U) {
            arg0->f04 = 0x01050000;
            if (dist >= 0x1F41U) {
                arg0->f04 = 0x010B0000;
                arg0->f2C2 = 5;
            }
            if (ovl31_D_8016c2d0 != 0) {
                arg0->f04 = 0x01110000;
                arg0->f2D4 = 0;
                if (arg0->f2D2 != 0) {
                    arg0->f2D2--;
                }
            }
        }
    }
}
