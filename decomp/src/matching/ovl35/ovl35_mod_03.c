/* Merged Pure-C TU: ovl35/ovl35_mod_03 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[0x60];
    s32 f60;
    u8 pad64[0x114];
} Part;
typedef struct {
    u8 pad00[5];
    u8 f05;
    s16 f06;
    u8 pad08[0x22C];
    Part *parts;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x4C];
    u8 f2BC;
    u8 f2BD;
    u8 pad2BE[7];
    u8 f2C5;
    u8 pad2C6[5];
    s8 f2CB;
    u8 pad2CC[2];
    u8 f2CE;
    u8 pad2CF[7];
    u8 f2D6;
    u8 f2D7;
} Work;

extern s32 ovl35_D_801667a8;
extern s32 ovl35_D_801667d4;
extern s32 ovl35_D_801667c8[];
extern s32 ovl35_D_801667e4[];
extern s32 ovl35_D_80166830;
extern u8 ovl35_D_80166780[];

extern s32 func_80033604(void);
extern s32 ovl35_80163620();
extern s32 func_80089d54();
extern s32 ovl35_80164684();
extern void ovl35_801643d4(Work *, s32, s32);
extern s32 func_80035b84();
extern s32 ovl35_801652c8();
extern s32 ovl35_80166270();
extern s32 ovl35_801665a0();
extern s32 ovl35_801625e0();

void ovl35_80164d80(s32 arg0) {
    extern s32 ovl35_801663a4();

    ovl35_80163620();
    ovl35_801663a4(arg0, 3, func_80033604() & 7);
}

void ovl35_80164dbc(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl35_801663a4();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_801663a4(arg0, 8, func_80033604() & 3);
        ovl35_801663a4(arg0, 8, (func_80033604() & 3) | 4);
        ovl35_80164684(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&ovl35_D_801667a8)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl35_80164e84(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_80164684();
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x14;
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&ovl35_D_801667a8)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl35_80164f14(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl35_D_801667d4)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 3) {
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(arg0) + (0x2D0))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x2D2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(arg0) + (0x2D4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void ovl35_80164fa0(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18(s32, Work *);
    extern void ovl35_801647ac(Work *, s32, s32);
    extern void ovl35_801663a4(Work *, s32, s32);

    u32 i;
    Part *p;

    if (arg0->f05 == arg0->f2D6) {
        arg0->f2D7 = 1;
    }
    arg0->f2CB -= 6;
    if (arg0->f2CB < 0) {
        arg0->f2CB = 0;
    }
    if (!(arg0->f2BD & 1) || arg0->f2CB != 0) {
        if (arg0->f2CE == 0) {
            ovl35_801663a4(arg0, 3, func_80033604() & 7);
            arg0->f2CE = 15;
        }
        ovl35_801643d4(arg0, arg1, arg2);
        return;
    }
    arg0->f26F |= 0x80;
    arg0->f2D6 = arg0->f05;
    if (arg0->f2CB == 0) {
        for (i = 3; i < 7; i++) {
            p = (Part *)((u32)arg0->parts + (u32)(i * sizeof(Part)));
            p->f60 = ovl35_D_801667c8[(s8)(arg0->f2CB / 10)];
        }
    }
    if (arg0->f2D7 == 0) {
        func_80077d18(3, arg0);
    }
    arg0->f2D7 = 0;
    if (arg0->f2BC == 0) {
        arg0->f06 = 0x200;
        return;
    }
    if (arg0->f2C5 != 0) {
        arg0->f06 = 0x300;
        return;
    }
    arg0->f06 = 0x100;
    ovl35_801647ac(arg0, arg1, arg2);
}

void ovl35_8016513c(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ((s32 (*)()) (ovl35_D_801667e4)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
    func_80035b84(arg0);
}

void ovl35_8016518c(void *arg0) {
    ((s32 (*)()) (&ovl35_D_80166830)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 ovl35_801651c0(s32 arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 ovl35_801647ac();

    ovl35_80166270(arg0, 0, (s32) ovl35_D_80166780[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    func_80077d18(6, arg0);
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        return ovl35_801652c8(arg0, arg1, arg2);
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        ovl35_801665a0(arg0, 0);
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    return ovl35_801647ac(arg0, arg1, arg2);
}

void ovl35_80165278(s32 arg0, s32 arg1, s32 arg2) {
    ovl35_801625e0();
    func_80089d54(arg0, arg1, arg2, 0x100);
}
