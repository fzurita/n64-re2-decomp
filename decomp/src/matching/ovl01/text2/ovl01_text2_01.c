/* Merged Pure-C TU: ovl01/text2/ovl01_text2_01 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} DmaReq;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} DmaEntry;

extern u16 D_80143fcc;
extern s32 D_80143fd0;
extern s32 D_80143fdc;
extern DmaReq *D_80143fec;
extern u8 D_8015b000;
extern s32 D_8015b010;
extern s32 D_8015b028;

extern void func_8000cb60(void *, s32, s32);
extern s32 func_80135cb0(s32, s32);
extern void func_80007320(s32, s32);
extern void func_8000c9e0(void *, s32, s32);
extern void func_80011390(void);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);

void func_800b4540(void) {
    extern volatile u8 D_8015afc0;
    extern DmaReq D_8015afd0[4];

    u8 i;

    if (D_8015b000 != 0) {
        func_8000cb60(&D_8015b010, 0, 0);
    }
    if (D_8015afc0 != 0) {
        for (i = 0; i < D_8015afc0; i++) {
            D_80143fd0 += 0xC;
            D_80143fdc = func_80135cb0(D_80143fdc, D_80143fd0);
            D_80143fec[D_80143fcc].f4 = D_8015afd0[i].f4;
            D_80143fec[D_80143fcc].f0 = D_8015afd0[i].f8;
            D_80143fec[D_80143fcc++].f8 = D_8015afd0[i].f0;
        }
        D_8015afc0 = 0;
        D_8015b000 = 1;
    } else {
        D_8015b000 = 0;
    }
}

void func_800b467c(s32 arg0, s32 arg1, s32 arg2) {
    extern void func_80006d30(void *, void *, s32);
    extern void (*D_80143fd4)(void);
    extern volatile u8 D_8015afc0;
    extern volatile DmaReq D_8015afd0[4];

    hwDisableIrq();
    if (D_80143fd4 == NULL) {
        func_80006d30(&D_8015b010, &D_8015b028, 1);
        D_8015afc0 = 0;
        D_80143fd4 = func_800b4540;
    }
    if (D_8015afc0 < 4U) {
        D_8015afd0[D_8015afc0].f0 = arg0;
        D_8015afd0[D_8015afc0].f4 = arg1;
        D_8015afd0[D_8015afc0].f8 = (arg2 + 0xF) & ~0xF;
        D_8015afc0++;
        func_80007320(arg0, arg2);
        hwEnableIrq();
        func_8000c9e0(&D_8015b010, 0, 1);
        func_80011390();
        return;
    }
    hwEnableIrq();
}

void func_800b47b8(void) {
    extern s32 D_80143fd4;
    extern u8 D_8015afc0;
    extern s32 func_80006d30();

    if (D_80143fd4 == 0) {
        func_80006d30(&D_8015b010, &D_8015b028, 1);
        D_8015afc0 = 0;
        D_80143fd4 = (s32) &func_800b4540;
    }
}

void func_800b480c(void) {
    extern s32 D_80143fd4;

    D_80143fd4 = 0;
}

void func_800b4818(s32 arg0, s32 arg1, s32 arg2) {
    extern void func_80006d30(void *, void *, s32);
    extern void (*D_80143fd4)(void);
    extern volatile u8 D_8015afc0;
    extern volatile DmaEntry D_8015afd0[4];

    hwDisableIrq();
    if (D_80143fd4 == NULL) {
        func_80006d30(&D_8015b010, &D_8015b028, 1);
        D_8015afc0 = 0;
        D_80143fd4 = func_800b4540;
    }
    if (D_8015afc0 < 4) {
        D_8015afd0[D_8015afc0].f0 = arg0;
        D_8015afd0[D_8015afc0].f4 = arg1;
        D_8015afd0[D_8015afc0].f8 = (arg2 + 15) & ~15;
        D_8015afc0++;
        func_80007320(arg0, arg2);
    }
    hwEnableIrq();
}
