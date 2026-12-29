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
    u16 a[5];
} RankTable;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x534];
        s32 f534;
        u8 pad538[0x1524];
        u32 f1A5C;
    } s18000;
    u8 pad19A60[0x65A0];
    struct {
        u8 pad00[0x1480];
        s32 f1480;
    } s20000;
} GameState;

typedef struct {
    u8 pad00[0x1E];
    u16 f1E;
    u16 f20;
} Ovl07Stat;

typedef struct {
    u8 pad00[0x170];
    struct {
        u8 pad00[0x156];
        u8 f156;
    } f170;
} Ovl07Save;

extern s32 func_8006bb0c(s32);
extern void func_80083758(void *, u32);
extern s32 func_800837ac(void *, u32);
extern s32 ovl07_801707d8(u8);

extern GameState D_800c76b0;
extern RankTable ovl07_D_801717f4;
extern s32 ovl07_D_80171b8c;
extern s32 ovl07_D_80171b98;
extern s32 ovl07_D_80171ba4;
extern u16 ovl07_D_80171ddc;
extern u8 ovl07_D_80171dde;
extern u8 ovl07_D_80171ddf;
extern u8 ovl07_D_80171de0;
extern u8 ovl07_D_80171de1;
extern u8 ovl07_D_80171de2;
extern u8 ovl07_D_80171de3;
extern u8 ovl07_D_80171de4;
extern u16 ovl07_D_80171df4;
extern Ovl07Stat ovl07_D_80171e80;
extern u8 ovl07_D_80171ea1;
extern Ovl07Save ovl07_D_80172098;
extern s8 ovl07_D_8017236c[];

void ovl07_80170104(void) {
    RankTable tbl;
    GameState *gs;
    u32 elapsed;
    u32 limit;
    u32 i;

    tbl = ovl07_D_801717f4;
    gs = &D_800c76b0;
    {
        s32 tmp = gs->s20000.f1480 + func_8006bb0c(-1);
        elapsed = tmp - gs->s18000.f534;
    }
    ovl07_D_80171de1 = elapsed / 216000;
    if (ovl07_D_80171de1 != 0) {
        if (ovl07_D_80171de1 >= 99) {
            ovl07_D_8017236c[0] = 0x20;
            ovl07_D_8017236c[1] = 0x20;
        } else {
            ovl07_D_8017236c[0] = (ovl07_D_80171de1 / 10) + 0x17;
            ovl07_D_8017236c[1] = (ovl07_D_80171de1 % 10) + 0x17;
        }
    } else {
        ovl07_D_8017236c[0] = 0x17;
        ovl07_D_8017236c[1] = 0x17;
    }
    ovl07_D_8017236c[2] = 0x24;
    ovl07_D_8017236c[5] = 0x24;
    limit = elapsed % 216000;
    ovl07_D_80171de2 = limit / 3600;
    limit = elapsed % 3600;
    ovl07_D_80171de3 = limit / 60;
    ovl07_D_8017236c[3] = (ovl07_D_80171de2 / 10) + 0x17;
    ovl07_D_8017236c[4] = (ovl07_D_80171de2 % 10) + 0x17;
    ovl07_D_8017236c[6] = (ovl07_D_80171de3 / 10) + 0x17;
    ovl07_D_8017236c[7] = (ovl07_D_80171de3 % 10) + 0x17;
    ovl07_D_80171de4 = ovl07_D_80171ea1;
    if (ovl07_D_80171de4 >= 99) {
        ovl07_D_8017236c[8] = 0x20;
        ovl07_D_8017236c[9] = 0x20;
    } else {
        ovl07_D_8017236c[8] = (ovl07_D_80171de4 / 10) + 0x17;
        ovl07_D_8017236c[9] = (ovl07_D_80171de4 % 10) + 0x17;
    }

    limit = 0x83D60;
    i = 0;
    while (elapsed > limit) {
        i++;
        limit += 0x34BC0;
        if (i >= 10) {
            i = 10;
            break;
        }
    }
    ovl07_D_80171dde = 100 - i * 10;

    if (ovl07_D_80171e80.f20 >= 20) {
        ovl07_D_80171ddf = 0;
    } else {
        ovl07_D_80171ddf = 100 - ovl07_D_80171e80.f20 * 5;
    }

    if (ovl07_D_80171e80.f1E >= 6) {
        ovl07_D_80171de0 = 0;
    } else {
        ovl07_D_80171de0 = 100 - ovl07_D_80171e80.f1E * 15;
    }

    ovl07_D_80171ddc = ovl07_D_80171dde + ovl07_D_80171ddf + ovl07_D_80171de0;
    if (D_800c76b0.s18000.f1A5C & 0x800000) {
        if (ovl07_D_80171ddc >= 50) {
            ovl07_D_80171ddc -= 50;
        } else {
            ovl07_D_80171ddc = 0;
        }
    }

    i = 0;
    while (ovl07_D_80171ddc < tbl.a[i]) {
        i++;
    }
    ovl07_D_80171ddc = i;

    if (!(D_800c76b0.s18000.f1A5C & 0x04000000)) {
        if (ovl07_D_80171dde == 100 && ovl07_D_80171ddc < 2) {
            if (ovl07_801707d8(0x11) == 0) {
                ovl07_D_80171b98 = 0x808080;
                ovl07_D_80171df4 |= 0xA0;
            } else {
                ovl07_D_80171b98 = 0;
                ovl07_D_80171df4 |= 0x20;
            }
        } else if (ovl07_801707d8(0x11) != 0) {
            ovl07_D_80171b98 = 0;
            ovl07_D_80171df4 |= 0x20;
        }

        if (D_800c76b0.s18000.f1A5C & 0x40000000) {
            if (ovl07_D_80171de0 == 100 && ovl07_D_80171ddc < 2) {
                if (ovl07_801707d8(0xF) == 0) {
                    ovl07_D_80171b8c = 0x808080;
                    ovl07_D_80171df4 |= 0x90;
                } else {
                    ovl07_D_80171b8c = 0;
                    ovl07_D_80171df4 |= 0x10;
                }
            } else if (ovl07_801707d8(0xF) != 0) {
                ovl07_D_80171b8c = 0;
                ovl07_D_80171df4 |= 0x10;
            }

            if (ovl07_D_80171ddf == 100 && ovl07_D_80171ddc < 2) {
                if (ovl07_801707d8(0x12) == 0) {
                    ovl07_D_80171ba4 = 0x808080;
                    ovl07_D_80171df4 |= 0xC0;
                } else {
                    ovl07_D_80171ba4 = 0;
                    ovl07_D_80171df4 |= 0x40;
                }
            } else if (ovl07_801707d8(0x12) != 0) {
                ovl07_D_80171ba4 = 0;
                ovl07_D_80171df4 |= 0x40;
            }

            if (func_800837ac(&ovl07_D_80172098.f170, 0x13) != 0) {
                if (func_800837ac(&ovl07_D_80172098.f170, 0x14) == 0 && ovl07_D_80172098.f170.f156 >= 2) {
                    func_80083758(&ovl07_D_80172098.f170, 0x14);
                    ovl07_D_80171df4 |= 0x200;
                }
            } else if (ovl07_D_80171ddc == 0) {
                func_80083758(&ovl07_D_80172098.f170, 0x13);
                ovl07_D_80171df4 |= 0x100;
            }

            if (func_800837ac(&ovl07_D_80172098, 0x9C) == 0 && func_800837ac(&ovl07_D_80172098.f170, 0x12) != 0) {
                ovl07_D_80171df4 |= 0x400;
            }
        } else {
            if (ovl07_801707d8(0xF) != 0) {
                ovl07_D_80171b8c = 0;
                ovl07_D_80171df4 |= 0x10;
            }
            if (ovl07_801707d8(0x12) != 0) {
                ovl07_D_80171ba4 = 0;
                ovl07_D_80171df4 |= 0x40;
            }
            if (func_800837ac(&ovl07_D_80172098, 0x9C) == 0) {
                func_80083758(&ovl07_D_80172098.f170, 0x12);
            }
        }
    }
}
