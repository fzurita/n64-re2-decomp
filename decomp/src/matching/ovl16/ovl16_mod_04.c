/* Merged Pure-C TU: ovl16/ovl16_mod_04 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[4];
    s32 f04;
} SubWork;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
} PlayerWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x288];
        PlayerWork *f288;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x136];
    u16 f1AA;
    u8 pad1AC[0x36];
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x43];
    u8 f2B5;
    u8 pad2B6[6];
    s32 f2BC;
    u8 pad2C0[4];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
} Work16;
typedef struct {
    u8 pad0[6];
    u8 f06;
} Work16Hdr;
typedef struct Work16_u1 Work16_u1;
struct Work16_u1 {
    u8 pad0[4];
    union {
        u32 w;
        u8 b[4];
    } rno;
    u8 pad8[0x22];
    s16 pos_x;
    u8 pad2C[6];
    s16 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x18A];
    s16 hp;
    u8 pad1F4[0x98];
    u32 dist;
    u8 pad290[0x25];
    u8 f2B5;
    u8 pad2B6[0xE];
    Work16_u1 *target;
    u16 flags;
    u8 f2CA;
};
typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[6];
    u8 fC;
    u8 padD[0x261];
    u8 f26E;
    u8 pad26F[0x46];
    s8 f2B5;
    u8 pad2B6[0xE];
    void *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
} Work;
typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x22E];
    s16 f25E;
    u8 pad260[0xC];
    u16 f26C;
    s8 f26E;
    u8 pad26F[0x4D];
    s32 f2BC;
    u8 pad2C0[4];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[1];
    u8 f2CB;
} Work_u3;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u6;
typedef struct {
    u8 raw[8];
} Entry8;
typedef struct Target {
    u8 pad0[0x66];
    s16 f66;
} Target;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    SVECTOR_u6 f1E0;
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E[0x56];
    Target *f2C4;
    u16 f2C8;
    u8 pad2CA[0x1];
    u8 f2CB;
} Work_u6;
typedef struct {
    s16 a, b, c, d;
} Vec8;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    u8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[1];
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
} Work_u7;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
} Target_u8;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x13C];
    s16 f170;
    s16 f172;
    u8 pad174[0x6C];
    SVECTOR f1E0;
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x79];
    u8 f26F;
    u8 pad270[0x54];
    Target_u8 *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
    u8 pad2CC[2];
    u8 f2CE;
    u8 pad2CF[7];
    s16 f2D6;
} EnemyWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u10;
typedef struct {
    s32 f0;
    s32 f4;
} Table8;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
} Target_u10;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    SVECTOR_u10 spd;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E[0x56];
    Target_u10 *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
} Work_u10;
typedef struct {
    s16 a[4];
} Elem8;
typedef struct {
    u32 f0;
    u8 pad4[2];
    u8 f6;
    u8 f7;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[1];
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
    u8 pad2CF[0x11];
    s16 f2E0;
} Work_u11;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} SVECTOR_u1;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } Work_u1;

extern GameState D_800c76b0;
extern SVECTOR ovl16_D_8016700c;
extern s32 ovl16_D_801674f8;
extern s32 ovl16_D_80167540;
extern s32 ovl16_D_80167514;
extern s32 ovl16_D_8016752c;
extern s32 D_800e9028;

extern void func_8008383c(s32, s32, SVECTOR *, SVECTOR *);
extern s32 ovl16_80162768(void *);
extern u32 func_80036ea0(u32, u32, u32, u32);
extern s32 func_80032e74();
extern void func_80032b5c(EnemyWork *, s32);
extern void func_800334c8(EnemyWork *, s32, s32, s32);
extern s32 func_80035b84();
extern s32 ovl16_801630bc();
extern s32 func_80036be4();
extern s32 func_80036d14();
extern s32 func_80037780();
extern s32 func_8004276c();
void ovl16_80165974(Work_u3 *arg0);

void ovl16_80165294(Work16 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern void func_80036e70(void *);
    extern s32 func_8008a994(void *, s32, s32, s32);

    SVECTOR sv;

    switch (((Work16Hdr *)arg0)->f06) {
    case 0:
        arg0->f1E8 = 0x03000000;
        arg0->f2BC = 0;
        arg0->f2CE = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        ((Work16Hdr *)arg0)->f06++;
    case 1:
        func_8008a994(arg0, arg1, arg2, 0x1000);
        if ((arg0->f1AA & 0xF) == 1) {
            if (arg0->f270 != 0) {
                arg0->f2CE = 5;
                arg0->f1E8 = 0x0C000000;
                arg0->f1F4 = -1;
                ((Work16Hdr *)arg0)->f06++;
            }
        } else if (arg0->f2B5 == 2 || (arg0->f2C4 = ovl16_80162768(arg0)) != 0) {
            arg0->f2CE = 5;
            arg0->f1E8 = 0x0C000000;
            arg0->f1F4 = -1;
            ((Work16Hdr *)arg0)->f06++;
        }
        break;
    case 2:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f1E8 = 0x0D000000;
            ((Work16Hdr *)arg0)->f06++;
        }
        break;
    case 3:
        sv = ovl16_D_8016700c;
        arg0->f2C += 0xA8C;
        func_8008383c(arg0->f66, arg0->f70, &sv, &sv);
        D_800c76b0.s18000.f288->f66 = (func_80032d14(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
        func_80036e70(arg0);
        ((Work16Hdr *)arg0)->f06++;
    case 4:
        arg0->f1E8 = 0x0D000000;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        func_8008a994(arg0, arg1, arg2, 0x1000);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f1E8 = 0x0D000000;
            ((Work16Hdr *)arg0)->f06++;
        }
        break;
    case 5:
        arg0->f2CE = 4;
        arg0->f2C = 0;
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f04 = 0x01000000;
        }
        break;
    }
    arg0->f1F4++;
}

void ovl16_80165528(Work16_u1 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14(s16, s16, s16, s16);
    extern u32 func_80033604(void);
    extern void (*ovl16_D_80167498[])(Work16_u1 *, s32, s32);

    Work16_u1 *target;
    s16 ang;
    s32 dir;

    target = arg0->target;
    if (target->hp < 0 || arg0->rno.b[0] == 7) {
        arg0->rno.w = 0x010E0000;
    } else {
        ang = (func_80032d14(arg0->pos_x, arg0->pos_z, target->pos_x, target->pos_z) - arg0->rot_y) & 0xFFF;
        if (ang >= 0x801) {
            ang = 0x1000 - ang;
        }
        dir = func_80036ea0(ang, 0x100, 0x200, 0x600);
        switch (func_80036ea0(arg0->dist, 2500, 4500, 6500)) {
        case 0:
            switch ((s16)dir) {
            case 0:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (func_80033604() & 1) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            case 1:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (func_80033604() & 3) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            case 2:
            case 3:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (func_80033604() & 3) {
                    arg0->rno.w = 0x01020000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            }
            break;
        case 1:
            switch ((s16)dir) {
            case 0:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01130000;
                } else {
                    arg0->rno.w = 0x01080000;
                }
                break;
            case 1:
                if (arg0->f2CA == 0) {
                    arg0->rno.w = 0x01080000;
                } else if (func_80033604() & 1) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01130000;
                }
                break;
            case 2:
            case 3:
                arg0->rno.w = 0x01020000;
                break;
            }
            break;
        case 2:
            switch ((s16)dir) {
            case 0:
                if (arg0->flags & 1) {
                    arg0->rno.w = 0x01130000;
                } else if (!(func_80033604() & 2)) {
                    arg0->rno.w = 0x01130000;
                } else if ((func_80033604() & 7) < 6) {
                    arg0->rno.w = 0x010A0000;
                } else {
                    arg0->rno.w = 0x01080000;
                }
                break;
            case 1:
                if (!(func_80033604() & 3)) {
                    arg0->rno.w = 0x01020000;
                } else if (!(func_80033604() & 1)) {
                    arg0->rno.w = 0x01130000;
                } else if (arg0->target->hp < 101) {
                    arg0->rno.w = 0x010A0000;
                } else {
                    arg0->rno.w = 0x01130000;
                }
                break;
            case 2:
            case 3:
                arg0->rno.w = 0x01060000;
                break;
            }
            break;
        case 3:
            if (arg0->dist < 10000 || arg0->f2B5 != 2) {
                arg0->f2B5 = 2;
                switch ((s16)dir) {
                case 0:
                case 1:
                case 2:
                    if ((func_80033604() & 7) < 5) {
                        arg0->rno.w = 0x010A0000;
                    } else {
                        arg0->rno.w = 0x01140000;
                    }
                    break;
                case 3:
                    arg0->rno.w = 0x010C0000;
                    break;
                }
            } else {
                arg0->rno.w = 0x010C0000;
            }
            break;
        }
    }
    if (arg0->rno.b[1] != 15) {
        ovl16_D_80167498[arg0->rno.b[1]](arg0, arg1, arg2);
    }
    arg0->flags &= ~1;
}

void ovl16_801658a8(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 D_800e1130;

    if (arg0->f5 != 0xFF) {
        if (((u32)arg0 << 1) & 1U) { arg0->f5 = 0; }
        arg0->f2CB = arg0->f5;
        arg0->f2C4 = &D_800e1130;
        if (ovl16_D_80167540 == arg0->fC) {
            ovl16_D_80167540 = 0;
        }
        arg0->f5 = 0xFFU;
        arg0->f2B5 = 2;
        ovl16_80165974(arg0);
        if (arg0->f26E != 0) {
            arg0->f0 &= ~0xE;
            arg0->f2C8 &= 0xFD0F;
        }
    }
    ((s32 (*)(Work *, s32, s32)) (&ovl16_D_801674f8)[arg0->f26E])(arg0, arg1, arg2);
}

void ovl16_80165974(Work_u3 *arg0) {
    extern u32 func_80033144(void *, s32);

    s32 res;

    if (arg0->f2C8 & 0x40) {
        arg0->f26E = 0;
        return;
    }
    if (arg0->f2BC != 0 || arg0->f2C < arg0->f25E) {
        arg0->f26E = 5;
        return;
    }
    res = func_80033144(arg0, arg0->f2C4) & 0xFF;
    switch (arg0->f2CB) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if (res != 0) {
            arg0->f26E = 4;
        } else {
            arg0->f26E = 3;
        }
        break;
    case 10:
        if (res != 0) {
            arg0->f26C |= 0x20;
        } else {
            arg0->f26C &= ~0x20;
        }
        arg0->f26E = 6;
        break;
    case 11:
        if (res != 0) {
            arg0->f26E = 4;
        } else {
            arg0->f26E = 3;
        }
        break;
    case 4:
    case 12:
    case 14:
    case 15:
        arg0->f26E = 1;
        break;
    case 17:
        if (res != 0) {
            arg0->f26C |= 0x20;
        } else {
            arg0->f26C &= ~0x20;
        }
        arg0->f26E = 6;
        break;
    case 1:
    case 2:
    case 3:
    case 13:
    case 16:
    case 18:
    case 19:
        arg0->f26E = 0;
        break;
    }
}

void ovl16_80165a84(void *arg0) {
    extern s32 func_80033604();

    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x9C4U) {
        if (func_80032e74((*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 0x140) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01130000;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 1);
        } else if (func_80033604() & 1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010C0000;
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
    } else {
        if (func_80032e74((*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 0x1E0) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01140000;
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010C0000;
        }
    }
}

void ovl16_80165b24(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80077d18();
    extern s32 ovl16_80162ba4();
    extern s32 ovl16_D_801673e8;
    extern s32 ovl16_D_80167498;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) >= 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, (s32 *)((unsigned char *)&ovl16_D_801673e8 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 1);
            ((s32 (*)(void *, s32, s32)) (&ovl16_D_80167498)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFE);
        }
    } else {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
    }
}

void ovl16_80165bf0(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032ef4(Work_u6 *, s16, s32);
    extern void func_80077d18(s32, Work_u6 *);
    extern void func_800837d0(s16, SVECTOR_u6 *, SVECTOR_u6 *);
    extern s32 func_8008a994(Work_u6 *, s32, s32, s32);
    extern void ovl16_80162ba4(Work_u6 *, Entry8 *, s32);
    extern Entry8 ovl16_D_801673e8[];

    SVECTOR_u6 sp10;

    if (arg0->f26C & 0x20) {
        switch (arg0->state.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 1);
            arg0->f1E0.vx = 0x64;
            arg0->f1E0.vz = 0;
            arg0->f1E0.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->state.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0.vx > 0) {
                arg0->f1E0.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->state.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                ovl16_80165a84(arg0);
            } else {
                arg0->state.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->state.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
            arg0->f1E0.vx = 0x64;
            arg0->f1E0.vz = 0;
            arg0->f1E0.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66 + 0x800, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->state.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0.vx > 0) {
                arg0->f1E0.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->state.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                ovl16_80165a84(arg0);
            } else {
                arg0->state.w = 0x03000000;
            }
            break;
        }
    }
}

void ovl16_80165e2c(Work_u7 *arg0, s32 arg1, s32 arg2) {
    extern void func_80036e70(Work_u7 *);
    extern void func_80077d18(s32, Work_u7 *);
    extern s32 func_8008a994(Work_u7 *, s32, s32, s32);
    extern void ovl16_801629c0(Work_u7 *);
    extern void ovl16_80162ba4(Work_u7 *, Vec8 *, s32);
    extern Vec8 ovl16_D_801673e8[];

    s32 pad[2];
    s32 tmp;

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        switch (arg0->f207) {
        case 0:
            arg0->f1E0 = 150;
            break;
        case 1:
            arg0->f1E4 = -150;
            break;
        case 2:
            arg0->f1E0 = -150;
            break;
        case 3:
            arg0->f1E4 = 150;
            break;
        }
        if (arg0->f206 == 0) {
            tmp = 4;
        } else {
            tmp = arg0->f206;
        }
        if (arg0->f207 - tmp < 0) {
            arg0->f1E8 = 0x11000000;
        } else {
            arg0->f1E8 = 0x12000000;
        }
        arg0->f07 = 1;
        arg0->f1F4 = 4;
        arg0->f2C8 |= 2;
        goto lbl_anim;
    case 2:
        arg0->f2C += 0x4F5;
        arg0->f66 = (arg0->f206 << 10) - 0x800;
        func_80036e70(arg0);
        arg0->f07++;
    case 3:
        arg0->f1E8 = 0x13000000;
        func_8008a994(arg0, arg1, arg2, 0x400);
        if (arg0->f2C >= 0) {
            arg0->f2BC = 0;
            ovl16_801629c0(arg0);
            arg0->f1E8 = 0x13000000;
            arg0->f00 &= ~8;
            arg0->f07++;
            goto lbl_anim;
        }
        break;
    case 5:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= 0x7F;
            arg0->f00 &= ~0xC;
            arg0->f06++;
            break;
        }
        arg0->f1E8 = 0x10000000;
        arg0->f07++;
    case 1:
    case 4:
    case 6:
    lbl_anim:
        arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
        break;
    case 7:
        arg0->f2CE = 3;
        arg0->f26F &= 0x7F;
        arg0->f00 &= ~0xC;
        ovl16_80165a84(arg0);
        break;
    }
    if (arg0->f2C + arg0->f1E2 + 0x48 < 0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = arg0->f25E;
    }
}

void ovl16_80166104(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void func_80032ef4(EnemyWork *, s16, s32);
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, EnemyWork *);
    extern void func_800837d0(s32, SVECTOR *, SVECTOR *);
    extern s32 func_8008a994(EnemyWork *, s32, s32, s32);
    extern void ovl16_80162ba4(EnemyWork *, SVECTOR *, s32);
    extern SVECTOR ovl16_D_801673e8[];

    s32 pad[8];

    switch (arg0->f07) {
        case 0:
            arg0->f26F |= 0x80;
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
            arg0->f1E0.vx = 50;
            arg0->f1E0.vz = 0;
            arg0->f1E0.vy = 0;
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &arg0->f1E0);
            func_80032ef4(arg0, arg0->f2C4->f66 + 0x800, 0x80);
            arg0->f1F4 = func_80033604() & 0x11;
            arg0->f170 = -0x2A0;
            arg0->f172 = 0;
            arg0->f1E8 = 0x09000000;
            arg0->f07 = 1;
            arg0->f2C8 |= 2;
        case 1:
            arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
            if (arg0->f2D6 >= -799) {
                arg0->f2D6 -= 40;
            }
            arg0->f2CE = 3;
            arg0->f28 += arg0->f1E0.vx;
            arg0->f30 += arg0->f1E0.vz;
            break;
        case 2:
            if (arg0->f1F2 < 0) {
                arg0->f07 = 0;
                arg0->f06++;
            } else {
                arg0->f1F4--;
                if (arg0->f1F4 <= 0) {
                    arg0->f1E8 = 0x10000300;
                    arg0->f1F4 = 0;
                    arg0->f07 = 3;
                }
            }
            break;
        case 3:
            arg0->f1F4++;
            if (arg0->f2D6 < -500) {
                arg0->f2D6 += 80;
            }
            func_800334c8(arg0, arg1, arg2, 0);
            if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f2D6 = -500;
                arg0->f2CE = 3;
                arg0->f26F &= 0x7F;
                ovl16_80165a84(arg0);
            }
            func_80032b5c(arg0, 0);
            break;
    }
}

void ovl16_80166368(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032ef4();
    extern f32 func_80077d18();
    extern void func_800837d0();
    extern s32 func_8008a994();
    extern s32 ovl16_80162ba4();
    extern s32 ovl16_D_801673e8;

    u8 temp_v1;
    void *temp_a1;
    void *temp_a1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, (s32 *)((unsigned char *)&ovl16_D_801673e8 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        temp_a1 = (unsigned char *)(arg0) + 0x1E0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        func_800837d0((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1, temp_a1);
        func_80032ef4(arg0, (*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), 0x80);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000300;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);

    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) += func_8008a994(arg0, arg1, arg2, 0x400);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 4) {
            temp_a1_2 = (unsigned char *)(arg0) + 0x1E0;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
            (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
            func_800837d0((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1_2, temp_a1_2);
        }
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + (*(s16 *)((s8 *)(arg0) + (0x1E0))));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) + (*(s16 *)((s8 *)(arg0) + (0x1E4))));
        return;
    case 2:
        if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
block_16:
        if (func_8008a994(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            ovl16_80165a84(arg0);
        }
        return;
    case 3:
        goto block_16;
    }
}

void ovl16_8016656c(Work_u10 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032ef4(Work_u10 *, s16, s32);
    extern void func_80077d18(s32, Work_u10 *);
    extern void func_800837d0(s16, SVECTOR_u10 *, SVECTOR_u10 *);
    extern s32 func_8008a994(Work_u10 *, s32, s32, s32);
    extern void ovl16_80162ba4(Work_u10 *, Table8 *, s32);
    extern Table8 ovl16_D_801673e8[];

    SVECTOR_u10 sp10;

    if (arg0->f26C & 0x20) {
        switch (arg0->f04.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 1);
            arg0->spd.vx = 0x64;
            arg0->spd.vz = 0;
            arg0->spd.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->spd.vx > 0) {
                arg0->spd.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->spd, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->f04.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 < 0) {
                arg0->f04.w = 0x03000000;
            } else {
                goto do_5a84;
            }
            break;
        }
    } else {
        switch (arg0->f04.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
            arg0->spd.vx = 0x64;
            arg0->spd.vz = 0;
            arg0->spd.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66 + 0x800, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->spd.vx > 0) {
                arg0->spd.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->spd, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->f04.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                do_5a84:
                ovl16_80165a84(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    }
}

void ovl16_801667a8(Work_u11 *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18(s32, void *);
    extern s32 func_8008a994(void *, s32, s32, s32);
    extern void ovl16_801629c0(void *);
    extern void ovl16_80162ba4(void *, void *, s32);
    extern Elem8 ovl16_D_801673e8[];

    s32 pad[2];

    switch (arg0->f7) {
    case 0:
        arg0->f26F |= 0x80;
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E8 = 0x13000000;
        arg0->f2C8 |= 2;
        arg0->f2C += 1350;
        arg0->f7++;
    case 1:
        func_8008a994(arg0, arg1, arg2, 0x1000);
        *((u8 *)arg0 + 0x1E9) = 0;
        if (arg0->f2C < 0) {
            break;
        }
        arg0->f2BC = 0;
        ovl16_801629c0(arg0);
        arg0->f1E8 = 0x13000000;
        arg0->f0 &= ~8;
        arg0->f7++;
    case 2:
        arg0->f7 += func_8008a994(arg0, arg1, arg2, 0x400);
        break;
    case 3:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= 0x7F;
            arg0->f0 &= ~0xC;
            arg0->f6++;
            break;
        }
        arg0->f1E8 = 0x10000000;
        arg0->f7++;
    case 4:
        arg0->f7 += func_8008a994(arg0, arg1, arg2, 0x1000);
        break;
    case 5:
        arg0->f2CE = 3;
        arg0->f26F &= 0x7F;
        arg0->f0 &= ~0xC;
        ovl16_80165a84(arg0);
        break;
    }
    if (arg0->f2C + arg0->f1E2 + 0x48 < arg0->f2E0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = arg0->f2E0;
    }
}

void ovl16_801669e4(void *arg0) {
    extern s32 D_800e1130;

    extern s32 func_80033144();

    if (((*(s32 *)((s8 *)(arg0) + (0x2BC))) != 0) || ((*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x25E))))) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 5;
        return;
    }
    if (func_80033144(arg0, &D_800e1130) & 0xFF) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

void ovl16_80166a54(void *arg0, s32 arg1, s32 arg2) {
    extern s32 D_800e1130;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = &D_800e1130;
        func_80035b84();
        ovl16_801630bc(arg0);
        ovl16_801669e4(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&ovl16_D_80167514)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void ovl16_80166ae8(void *arg0) {
    extern f32 func_80077d18();
    extern s32 ovl16_80162ba4();
    extern u8 ovl16_D_801673e8[];

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        ovl16_D_80167540 = 0;
        func_80077d18(8, arg0);
        ovl16_80162ba4(arg0, ovl16_D_801673e8 + (*(u8 *)((s8 *)arg0 + 0x2CB) * 8), 0);
        *(s32 *)arg0 |= 2;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += func_80036d14(arg0, 0x14, 0, 0);
        if (*(s16 *)((s8 *)arg0 + 0x2D6) >= -0x3E7) {
            *(s16 *)((s8 *)arg0 + 0x2D6) -= 0x32;
        }
        break;
    case 2:
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case 3:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2B7) = 1;
            *(u8 *)((s8 *)arg0 + 6) += 1;
        }
        break;
    case 4:
    case 5:
        break;
    }
}

void ovl16_80166bf0(void *arg0) {
    extern s32 func_80077d18();
    extern s32 ovl16_80162ba4();
    extern s32 ovl16_D_801673e8;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        func_80077d18(8, arg0);
        ovl16_80162ba4(arg0, (s32 *)((unsigned char *)&ovl16_D_801673e8 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80036d14(arg0, 0x15, 0xF, 0));
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) < -0x64) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2D6))) + 0x19);
            return;
        }
        return;
    case 2:
        (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        break;
    }
}

void ovl16_80166cd4(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        ovl16_801667a8(arg0, arg1, arg2);
        break;
    case 1:
        func_80077d18(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        break;
    case 2:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    }
}

void ovl16_80166d84(void *arg0) {
    ((s32 (*)()) (&ovl16_D_8016752c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl16_80166db8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR_u1 sv;
    void *temp_s0;

    temp_s0 = (s8 *)(*(s32 *)((s8 *)arg0 + 0x234)) + (arg5 * 0x178);
    func_8004276c((s8 *)temp_s0 + 0x38, arg6, &sv);
    sv.vx += *(u16 *)((s8 *)temp_s0 + 0x4E);
    sv.vy += *(u16 *)((s8 *)temp_s0 + 0x52);
    sv.vz += *(u16 *)((s8 *)temp_s0 + 0x56);
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16)arg4, &D_800e9028, &sv);
}

void ovl16_80166e8c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

s16 ovl16_80166ee0(Work_u1 *arg0) {
    extern Work_u1 D_800e1130;
    extern s32 func_80032d14(s32, s32, s32, s32);

    s16 d;
    s16 r;
    d = (func_80032d14(arg0->x, arg0->z, D_800e1130.x, D_800e1130.z) - arg0->rot_y) & 0xFFF;
    r = d;
    if (d > 0x800) {
        r = d | 0xF000;
    }
    {
        s32 t;
        do {
            t = (s16)r;
        } while (0);
        return t;
    }
}
