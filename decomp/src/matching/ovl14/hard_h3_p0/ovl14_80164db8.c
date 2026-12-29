#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SVec;

typedef struct {
    s32 x, y, z;
} Vec32;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Zone;

typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x178];
    u32 f1AC;
    u8 pad1B0[0x38];
    s8 f1E8;
    s8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xC8];
    Zone *f2C0;
    u8 pad2C4[4];
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
    u8 pad2CF[1];
    s16 f2D0;
    u8 pad2D2[2];
    s16 f2D4;
} EnemyWork;

typedef struct {
    u8 pad0[0x199B8];
    Zone *f199B8[1];
} GState;

extern s32 func_80036be4(void *, s32, s32, s32);
extern void func_80036d14(void *, s32, s32, s32);
extern void func_80036f64(void *, Vec32 *, s32);
extern u32 func_8006a42c(void *, Zone *);
extern void func_8006b28c(s32, s32, s32);
extern s32 ovl14_80161cf0(void *, SVec *);
extern void ovl14_80161e44(void *);
extern void ovl14_80162000(void *);
extern void ovl14_801620a4(void *);
extern GState D_800c76b0;
extern SVec ovl14_D_8016877c;

void ovl14_80164db8(EnemyWork *arg0) {
    SVec sp10 = ovl14_D_8016877c;
    Vec32 sp18;
    Zone **zp;
    s32 dist;
    s32 best;

    best = 0x7FFFFFFF;
    zp = (Zone **)&D_800c76b0;
    switch (arg0->f04.b.f06) {
    case 0:
        arg0->f1E8 = 1;
        arg0->f04.b.f06++;
    case 1:
        if (!(arg0->f2C8 & 2)) {
            arg0->f04.b.f06 += func_80036be4(arg0, 6, 0xF, 0);
            break;
        }
        arg0->f04.b.f06++;
    case 2:
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        func_8006b28c(0xF, 0x200, -1);
        zp = (Zone **)((u8 *)zp + 0x199B8);
        do {
            s32 d;
            switch ((u16)func_8006a42c(&arg0->f28, *zp)) {
            case 0:
                d = arg0->f28 - ((*zp)->x + (*zp)->w);
                if (d < 0) d = -d;
                dist = d;
                break;
            case 1:
                d = (*zp)->z - arg0->f30;
                if (d < 0) d = -d;
                dist = d;
                break;
            case 2:
                d = (*zp)->x - arg0->f28;
                if (d < 0) d = -d;
                dist = d;
                break;
            case 3:
                d = arg0->f30 - ((*zp)->z + (*zp)->h);
                if (d < 0) d = -d;
                dist = d;
                break;
            }
            if (dist < best) {
                best = dist;
                arg0->f2C0 = *zp;
            }
            do { do { do { zp++; } while (0); } while (0); } while (0);
        } while (*zp != NULL);
        arg0->f2D0 = arg0->f2C0->x + (arg0->f2C0->w >> 1);
        arg0->f2D4 = arg0->f2C0->z + (arg0->f2C0->h >> 1);
        arg0->f1E9 = 1;
        arg0->f1F4 = 0;
        arg0->f04.b.f06++;
    case 3:
        sp18.x = arg0->f2D0;
        sp18.y = arg0->f2C;
        sp18.z = arg0->f2D4;
        func_80036f64(arg0, &sp18, 0x40);
        if (arg0->f1AC & 1) {
            arg0->f1F6++;
        }
        if (arg0->f1F4 >= 0xB4) {
            arg0->f04.word = 0x01000000;
        }
        if (ovl14_80161cf0(arg0, &sp10) != 0) {
            ovl14_80161e44(arg0);
            arg0->f2C8 |= 0xC0;
            arg0->f00 |= 4;
            arg0->f04.b.f06++;
        }
        func_80036d14(arg0, 0, 0xF, 0);
        break;
    case 4:
        if (func_80036be4(arg0, 0x11, 0xF, 0) != 0) {
            ovl14_801620a4(arg0);
            arg0->f2C8 &= 0xFFBF;
            arg0->f04.b.f06++;
        } else {
            ovl14_80162000(arg0);
        }
        break;
    case 5:
        if (ovl14_80161cf0(arg0, &sp10) != 0) {
            arg0->f2CE = 1;
            arg0->f00 &= ~4;
            arg0->f2C8 &= 0xFFFD;
            ovl14_80161e44(arg0);
            arg0->f04.b.f06++;
        }
        func_80036d14(arg0, 0, 0xF, 0);
        break;
    case 6:
        if (func_80036be4(arg0, 0x11, 0xF, 0) != 0) {
            ovl14_801620a4(arg0);
            arg0->f04.word = 0x01150000;
            arg0->f2C8 &= 0xFF7F;
        } else {
            ovl14_80162000(arg0);
        }
        break;
    }
}
