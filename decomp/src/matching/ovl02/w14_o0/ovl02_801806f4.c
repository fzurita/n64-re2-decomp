#include "common.h"

typedef struct {
    u8 pad0[0xAC];
    u16 fAC;
    u16 fAE;
    u8 padB0[2];
    s16 fB2[16];
    s16 fD2[16];
    s16 fF2[4];
    s16 fFA[4];
    s16 f102[4];
    s16 f10A[4];
} S_80134510;

extern void func_800b431c(s32);
extern s32 func_800b3704(s32, s32, s32, s32, s32, s32, s32);
extern void ovl02_801806cc(s32);
extern s32 ovl02_801805f0(s32, s32, s32);

extern volatile s32 D_801344b0;
extern volatile s32 D_801344d4;
extern S_80134510 D_80134510[];
extern u8 D_80119e74;
extern volatile s32 ovl02_D_80185474;
extern volatile s32 ovl02_D_80185478;
extern volatile s32 ovl02_D_80185480;
extern volatile s32 ovl02_D_80185484;
extern volatile s32 ovl02_D_80185488;

void ovl02_801806f4(void) {
    if ((D_801344d4 & ~1) == D_80134510[D_801344b0].fD2[ovl02_D_80185474]) {
        s32 handle;
        if (ovl02_D_80185484 != -1) {
            func_800b431c(ovl02_D_80185484);
        }
        handle = func_800b3704(
            D_80134510[D_801344b0].fB2[ovl02_D_80185474],
            D_80134510[D_801344b0].fAC,
            0x7F,
            ((u32)(D_80134510[D_801344b0].fAE * D_80119e74) / 100U) & 0xFF,
            0x3F,
            0x3F,
            0
        );
        ovl02_D_80185484 = ovl02_D_80185480;
        ovl02_D_80185480 = handle;
        ovl02_D_80185474++;
    }
    if ((D_801344d4 & ~1) == D_80134510[D_801344b0].fFA[ovl02_D_80185478]) {
        if (ovl02_D_80185488 != -1) {
            ovl02_801806cc(ovl02_D_80185488);
        }
        ovl02_D_80185488 = ovl02_801805f0(
            D_80134510[D_801344b0].fF2[ovl02_D_80185478],
            D_80134510[D_801344b0].f10A[ovl02_D_80185478],
            D_80134510[D_801344b0].f102[ovl02_D_80185478]
        );
        ovl02_D_80185478++;
    }
}
