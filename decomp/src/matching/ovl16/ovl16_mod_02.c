/* Merged Pure-C TU: ovl16/ovl16_mod_02 (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0xC9];
    u8 f2B5;
    u8 pad2B6[0xE];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[2];
    s8 f2CC;
    u8 pad2CD[1];
    s8 f2CE;
} Work;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[4];
    u8 f0C;
    u8 pad0D[0x1DB];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7[0xD];
    u8 *f2C4;
    u16 f2C8;
    s8 f2CA;
    u8 pad2CB[3];
    s8 f2CE;
} Enemy16;
typedef struct {
    u8 pad00[0x4E];
    u16 f4E;
    u16 f50;
    u16 f52;
    u16 f54;
    u16 f56;
    u8 pad58[0x120];
} Part;
typedef struct Work_u7 Work_u7;
struct Work_u7 {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x18];
    Work_u7 *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x34];
    Work_u7 *f2C4;
    u16 f2C8;
    s8 f2CA;
    u8 pad2CB[3];
    s8 f2CE;
};
typedef struct Work_u8_2 Work_u8_2;
struct Work_u8_2 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1B4];
    s32 f1E8;
    u8 pad1EC[0xA0];
    u32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[0xE];
    Work_u8_2 *f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
};
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xCE];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
} Obj_ovl16_80164014;

extern const SVECTOR ovl16_D_80167004;
extern u16 ovl16_D_801673d4[];
extern s32 ovl16_D_80167540;
extern s32 D_800e9028;

extern s32 func_80040bb4();
extern s32 func_80077d18();
extern s32 ovl16_801628a0(void *);

void ovl16_801630f0(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_80032c6c(void *, s32, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern s32 func_8008a994(void *, s32, s32, s32);
    extern s32 ovl16_80162768(void *);
    extern void ovl16_80162f58(void *, s32, s32);

    arg0->f2CE = 4;
    arg0->f2C4 = ovl16_80162768(arg0);
    if (arg0->f2C4 != 0) {
        switch (arg0->f2B5) {
        case 1:
            arg0->f4 = 0x010E0000;
            break;
        case 2:
            arg0->f4 = 0x010F0000;
            break;
        }
    } else {
        switch (*((u8 *)arg0 + 6)) {
        case 0:
        case 3:
            arg0->f1E8 = 0x03002F00;
            arg0->f2CC = 0;
            arg0->f2C8 |= 2;
            if (++(*((u8 *)arg0 + 7)) >= 2) {
                *(u16 *)((u8 *)arg0 + 6) = 0x0400;
                goto L_init4;
            }
            *((u8 *)arg0 + 6) = 1;
        case 1:
            func_800334c8(arg0, arg1, arg2, 0);
            if (func_8008a994(arg0, arg1, arg2, 0x55) != 0) {
                *((u8 *)arg0 + 6) = 3;
            }
            func_80032b5c(arg0, 0);
            break;
        case 2:
            *((u8 *)arg0 + 6) += func_8008a994(arg0, arg1, arg2, 0x10400);
            break;
        L_init4:
            arg0->f1E8 = 0x01001F00;
        case 4:
            ovl16_80162f58(arg0, 12, 0);
            func_800334c8(arg0, arg1, arg2, 0);
            if (func_8008a994(arg0, arg1, arg2, 0x80) != 0) {
                if ((func_80033604() & 3) == 0) {
                    *(u16 *)((u8 *)arg0 + 6) = 0;
                }
            }
            func_80032c6c(arg0, 0, 0);
            break;
        }
    }
}

void ovl16_801632c0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032c6c();
    extern s32 func_80032dbc();
    extern s32 func_800334c8();
    extern s32 func_8008a994();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);

    case 1:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x60);
        func_800334c8(arg0, arg1, arg2, 0);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) /= 4;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) /= 4;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_8008a994(arg0, arg1, arg2, 0x100));
        func_80032c6c(arg0, 0, 0);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;

    case 3:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        func_8008a994(arg0, arg1, arg2, 0x100);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 5U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        return;
    }
}

void ovl16_8016342c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032dbc();
    extern s32 func_8008a994();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        if (temp_v0 != NULL) {
            func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x20);
        }
        if (func_8008a994(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
        }
        return;
    }
}

void ovl16_80163500(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8008a994();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void ovl16_80163580(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_8008a994();
    extern s32 ovl16_80162768();

    s32 temp_lo;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s1;
    u8 temp_v1;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_4;
    void *temp_v0_5;

    ; 
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) != NULL) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
            goto block_15;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
block_11:
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = ovl16_80162768(arg0);
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        func_8008a994(arg0, arg1, arg2, 0x100);
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) == NULL) {
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x79U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
                return;
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
block_15:
            temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
            if (func_80032e74(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x200) == 0) {
                temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                temp_v0_2 = (*(s32 *)((s8 *)(temp_a0) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)));
                temp_v0_3 = (*(s32 *)((s8 *)(temp_a0) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)));
                if (func_80040bb4(temp_v0_2 * temp_v0_2 + temp_v0_3 * temp_v0_3) < 0xFA0) {
                    temp_v0_4 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = func_80032e74(arg0, (*(s32 *)((s8 *)(temp_v0_4) + (0x28))), (*(s32 *)((s8 *)(temp_v0_4) + (0x30))), 0x40);
                } else {
                    temp_v0_5 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = func_80032e74(arg0, (*(s32 *)((s8 *)(temp_v0_5) + (0x28))), (*(s32 *)((s8 *)(temp_v0_5) + (0x30))), 0x10);
                    (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
                }
                (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x28;
                (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
                (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + var_s1);
                func_80032b5c(arg0, 0);
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01130000;
            }
            func_8008a994(arg0, arg1, arg2, 0x100);
            if ((var_s1 << 0x10) == 0) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
            }
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x21U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            }
            return;
        }
        break;
    case 1:
        goto block_11;
    case 2:
        goto block_15;
    }
}

void ovl16_801637c8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_800334c8();
    extern s32 func_8008a994();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) {
            if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x7D0U) {
                temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                if (func_80032e74(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x300) != 0) {
                    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
                } else {
                    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
                }
                return;
            }
        }
        func_800334c8(arg0, arg1, arg2, 1);
        func_80032b5c(arg0, 0);
        func_8008a994(arg0, arg1, arg2, 0x10100);
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x2E) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        return;
    }
}

void ovl16_801638d4(Enemy16 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032dbc();
    extern s32 func_80032e74();
    extern s32 func_80033144();
    extern s32 func_800334c8();
    extern s32 func_80036be4();
    extern s32 func_80037780();
    extern s32 func_80052bd0();
    extern s32 func_80052d10();
    extern s32 func_80059e00();
    extern s32 func_8008a994();
    extern s32 D_800e1130;

    SVECTOR sp10 = ovl16_D_80167004;
    u8 *p;
    u8 *target;
    u8 t;

    p = arg0->f234 + 0xD38;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 0;
        if (arg0->f2C8 & 2) {
            func_80032dbc(arg0, *(s32 *)(arg0->f2C4 + 0x28), *(s32 *)(arg0->f2C4 + 0x30), 0x10);
            *(u8 *)((u8 *)arg0 + 6) += func_80036be4(arg0, 6, 0xF, 1);
            break;
        }
        *(u8 *)((u8 *)arg0 + 6) += 1;
    case 1:
        if (ovl16_D_80167540 == 0) {
            ovl16_D_80167540 = arg0->f0C;
            arg0->f1F4 = 0;
            arg0->f2B6 = 1;
            arg0->f2CE = 3;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x07000300;
            arg0->f2C8 &= 0xFFFD;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        } else {
            arg0->f04 = 0x010F0000;
            break;
        }
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, *(s32 *)(arg0->f2C4 + 0x28), *(s32 *)(arg0->f2C4 + 0x30), 8);
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((u8 *)arg0 + 6) += 1;
        }
        func_80032b5c(arg0, 0);
        if (*(u8 *)((u8 *)arg0 + 0x1E9) == 0x11) {
            func_80037780(0x141800, 0, p + 0x38, &sp10);
            func_80077d18(5, arg0);
        }
        break;
    case 3:
        if (arg0->f2B6 == 0) {
            arg0->f04 = 0x010F0000;
        }
        break;
    }
    t = *(u8 *)((u8 *)arg0 + 7);
    *(u8 *)((u8 *)arg0 + 7) = t + 1;
    if ((u8)(t - 0x11) < 8) {
        if (arg0->f1F4 == 0) {
            target = arg0->f2C4;
            if (*(u8 *)(target + 0x26F) == 0) {
                if ((s16)func_80032e74(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), 0x100) == 0) {
                    if (arg0->f28C < ovl16_D_801673d4[*(u8 *)((u8 *)arg0 + 7) - 0x11]) {
                        *(Enemy16 **)(arg0->f2C4 + 0x250) = arg0;
                        *(s32 *)(arg0->f2C4 + 4) = 0x02000000;
                        *(u8 *)(arg0->f2C4 + 5) += func_80033144(arg0, &D_800e1130);
                        func_80052bd0(3, 0);
                        func_80052d10(4, 0xFF, 0x32, 2);
                        func_80052d10(0xA, 0x8C, 0x32, 2);
                        if (func_80059e00(0x19, 0) & 2) {
                            *(s32 *)((u8 *)&D_800e1130 + 4) = 0x03000000;
                        }
                        arg0->f2CA = 0x28;
                        arg0->f1F4 = 1;
                    }
                }
            }
        }
    }
}

void ovl16_80163bdc(Work_u7 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u7 *, s32);
    extern void func_80032dbc(Work_u7 *, s32, s32, s32);
    extern s16 func_80032e74(Work_u7 *, s32, s32, s32);
    extern s32 func_80033144(Work_u7 *, Work_u7 *);
    extern void func_800334c8(Work_u7 *, s32, s32, s32);
    extern s32 func_80036be4(Work_u7 *, s32, s32, s32);
    extern void func_80037780(s32, s32, void *, SVECTOR *);
    extern void func_80052bd0(s32, s32);
    extern void func_80052d10(s32, s32, s32, s32);
    extern s32 func_80059e00(s32, s32);
    extern s32 func_8008a994(Work_u7 *, s32, s32, s32);
    extern Work_u7 D_800e1130;

    SVECTOR sv;
    Part *part = &arg0->f234[13];

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b3 = 0;
        if (!(arg0->f2C8 & 2)) {
            arg0->f04.b.b2 += func_80036be4(arg0, 6, 0xF, 0);
            break;
        }
        arg0->f04.b.b2++;
    case 1:
        arg0->f1E8 = 0x0F000300;
        arg0->f2CE = 4;
        arg0->f1F4 = 0;
        arg0->f2C8 |= 2;
        arg0->f04.b.b2++;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 8);
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04.w = 0x010F0000;
        }
        func_80032b5c(arg0, 0);
        {
            u8 t = arg0->f04.b.b3++;
            Work_u7 *tgt = arg0->f2C4;
            if (tgt->f26F == 0 && arg0->f1F4 == 0 && (u8)(t - 1) < 5 &&
                func_80032e74(arg0, tgt->f28, tgt->f30, 0x154) == 0 &&
                arg0->f28C < 0xAF0U) {
                if (arg0->f2C4->f1F2 >= 0) {
                    arg0->f2C4->f250 = arg0;
                    arg0->f2C4->f04.w = 0x02000000;
                    arg0->f2C4->f04.b.b1 += func_80033144(arg0, &D_800e1130);
                    sv.vx = part->f4E;
                    sv.vy = part->f52 + 0xC8;
                    sv.vz = part->f56;
                    func_80037780(0x2400, 0, &D_800e9028, &sv);
                    func_80052bd0(5, 0);
                    func_80052d10(0xB, 0xC8, 0x28, 3);
                    if (func_80059e00(0xF, 0) & 2) {
                        D_800e1130.f04.w = 0x03000000;
                    }
                    arg0->f2CA = 0x28;
                    arg0->f1F4 = 1;
                }
            }
        }
        break;
    }
}

void ovl16_80163e48(Work_u8_2 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032c6c(void *, s32, s32);
    extern void func_80032dbc(void *, s32, s32, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern s32 func_8008a994(void *, s32, s32, s32);

    Work_u8_2 *tgt;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x06050300;
        arg0->f2CE = 4;
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        arg0->f2C8 |= 2;
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        }
        tgt = arg0->f2C4;
        func_80032dbc(arg0, tgt->f28, tgt->f30, 0x40);
        break;
    case 2:
        if (arg0->f28C < 2500) {
            arg0->f4 = 0x010F0000;
        }
        tgt = arg0->f2C4;
        func_80032dbc(arg0, tgt->f28, tgt->f30, 0x40);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            if (arg0->f28C > 8000) {
                arg0->f2B5 = 1;
                arg0->f4 = 0x01000000;
                return;
            }
            if (arg0->f28C < 2000) {
                arg0->f4 = 0x010F0000;
            } else {
                if (!(func_80033604() & 3)) {
                    arg0->f1E8 = 0;
                    *(u16 *)((u8 *)arg0 + 6) = 0x200;
                } else {
                    *(u16 *)((u8 *)arg0 + 6) = 0x200;
                }
            }
        }
        func_80032c6c(arg0, 0, 0);
        break;
    case 3:
        if (++(*((u8 *)arg0 + 7)) >= 6) {
            arg0->f1E8 = 0;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        }
        break;
    }
}

void ovl16_80164014(Obj_ovl16_80164014 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8008a994(void *, s32, s32, s32);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x04000F00;
        arg0->f2CE = 3;
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        arg0->f1F4 = 0;
        arg0->f2C8 &= 0xFFFD;
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f1E8 = 0x04000300;
            (*((u8 *)arg0 + 6))++;
        }
        break;
    case 2:
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f4 = 0x01040000;
        }
        break;
    }
    if (++(*((u8 *)arg0 + 7)) >= 11) {
        s32 r = ovl16_801628a0(arg0);
        arg0->f2C4 = r;
        if (r != 0) {
            arg0->f4 = 0x010F0000;
        }
    }
}

void ovl16_80164108(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032dbc();
    extern s32 func_800334c8();
    extern s32 func_8008a994();

    u32 temp_v1_2;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
    case 1:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032b5c(arg0, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        temp_v1_2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
        if (temp_v1_2 >= 0xFA1U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01140000;
        } else if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0 && temp_v1_2 < 0x7D0U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        }
        return;
    }
}

void ovl16_80164208(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032dbc();
    extern s32 func_800334c8();
    extern s32 func_80033604();
    extern s32 func_8008a994();
    extern s32 ovl16_80162f58();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x16000F00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) |= 2;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 1:
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) += 1;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) >= 6) {
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
            if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) >= 0x15) {
                if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) == 0x15) {
                    (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
                }
                ovl16_80162f58(arg0, 0x32, 0);
            } else {
                func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x32);
            }
        } else {
            if (func_80033604() & 2) {
                temp_v0 = (*(void **)((s8 *)(arg0) + (0x2C4)));
                func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x32);
            } else {
                func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x32);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_8008a994(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0xB4) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        } else if ((*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x898U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        break;
    }
}
