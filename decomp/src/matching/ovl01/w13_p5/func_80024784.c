typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }

typedef struct {
    u8 pad0[0x21270];
    s16 f21270;
} Sys24784;

typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0x82];
    s16 f94;
} Cam24784;

typedef struct {
    u8 pad0[0x16];
    u8 f16;
} Tex24784;

typedef struct {
    u16 v;
} WrapU16;

extern Tex24784 D_800c4eb8;
extern s32 D_800c4ec8;
extern Tex24784 D_800c4f08;
extern s32 D_800c4f30;
extern s32 D_800c4f48;
extern s32 D_800c56e8;
extern Sys24784 D_800c76b0;
extern Cam24784 D_800e9174;
extern u8 D_800e923c;
extern WrapU16 D_800e924a;
extern u32 D_801137d8;
extern u32 D_801137dc;

Gfx *func_80024784(Gfx *gdl, u32 arg1) {
    D_800c4ec8 = D_800c56e8 - (D_800c76b0.f21270 * (s32)(D_801137d8 << 1));
    switch (D_800e923c) {
    case 2:
    case 4:
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xFF100000 | ((D_801137d8 - 1) & 0xFFF), arg1);
        GBI(gdl++, 0xED000000, (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF));
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, (D_800e924a.v << 16) | D_800e924a.v);
        GBI(gdl++, 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2), 0);
        break;
    case 0:
    case 3:
        GBI(gdl++, 0xE200001C, 0);
        GBI(gdl++, 0xE3000A01, 0x200000);
        GBI(gdl++, 0x0A000000, (u32)&D_800c4eb8);
        break;
    case 5:
        GBI(gdl++, 0xED000000, 0x5003C0);
        GBI(gdl++, 0xFF10013F, arg1);
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, 0);
        GBI(gdl++, 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2), 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE200001C, 0x504240);
        GBI(gdl++, 0xFCFF97FF, 0xFF2CFE7F);
        GBI(gdl++, 0xE3000A01, 0);
        if (D_800e9174.f10 != -32768 && D_800e9174.f10 != 32767) {
            if (D_800e9174.f10 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (D_800e9174.f10 >> 7)) & 0xFF);
            }
            if (D_800c4eb8.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&D_800c4f30);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&D_800c4eb8);
        }
        GBI(gdl++, 0xE7000000, 0);
        if (D_800e9174.f94 != -32768 && D_800e9174.f94 != 32767) {
            if (D_800e9174.f94 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (D_800e9174.f94 >> 7)) & 0xFF);
            }
            if (D_800c4f08.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&D_800c4f48);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&D_800c4f08);
        }
        GBI(gdl++, 0xE7000000, 0);
        break;
    }
    return gdl;
}
