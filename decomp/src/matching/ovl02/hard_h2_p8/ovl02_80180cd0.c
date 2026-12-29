#include "common.h"

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GState;

typedef struct {
    u8 pad0[0xC];
    s16 f0C[0x28];
    u8 f5C[0x28];
    u8 f84[0x28];
    u8 padAC[0x66];
} MovieEntry;

extern s32 func_80004c9c(s32);
extern s32 func_80025b0c(void);
extern void func_80025b1c(s32);
extern void func_8009f47c(void);
extern void func_8009f5b0(void);
extern void ovl02_8017b60c(s32);
extern void ovl02_80180958(void);
extern void ovl02_80180be4(void);
extern void ovl02_8018152c(s32, s32, s32);

extern volatile s32 D_80012820;
extern s32 D_800c56f4;
extern GState D_800c76b0;
extern s32 D_800e9254;
extern s32 D_8010b6f8;
extern volatile s32 D_801344b0;
extern s32 D_801344c0;
extern MovieEntry D_80134510[];
extern s32 ovl02_D_80184b30[];
extern volatile u8 ovl02_D_80184b38;
extern volatile s32 ovl02_D_80185470;
extern volatile s32 ovl02_D_80185474;
extern volatile s32 ovl02_D_80185478;
extern volatile s32 ovl02_D_8018547c;
extern volatile s32 ovl02_D_80185480;
extern volatile s32 ovl02_D_80185484;
extern volatile s32 ovl02_D_80185488;
extern s32 ovl02_D_8018548c;
extern volatile s32 ovl02_D_80185490[2];

void ovl02_80180cd0(void) {
    s32 flag;
    s32 mode;
    s32 cont;

    ovl02_D_8018548c = func_80025b0c();
    ovl02_D_80185490[1] = 0;
    ovl02_D_80185490[0] = 0;
    D_80012820 = D_8010b6f8;
    ovl02_D_80185470 = 0;
    ovl02_D_80185474 = 0;
    ovl02_D_80185478 = 0;
    ovl02_D_80185480 = -1;
    ovl02_D_80185484 = -1;
    ovl02_D_80185488 = -1;
    ovl02_D_80184b38 = (D_800c56f4 != 0);
    ovl02_80180be4();
    func_8009f5b0();
    D_800c76b0.f19A3C |= 0x8000;
    do {
        flag = 0;
        if (D_80134510[D_801344b0].f0C[ovl02_D_80185470] == -1 ||
            func_80004c9c(D_80134510[D_801344b0].f0C[ovl02_D_80185470]) == 0) {
            flag = 1;
        }
        if (flag != 0) {
            s32 idx;
            D_80134510[D_801344b0].f0C[ovl02_D_80185470] = 0x9AF;
            idx = ovl02_D_80185470;
            D_80134510[D_801344b0].f84[idx] = 0x10;
        }
        ovl02_8017b60c(D_80134510[D_801344b0].f0C[ovl02_D_80185470]);
        if (ovl02_D_80185470 == 0) {
            mode = 1;
        } else {
            s32 last = 0;
            if (D_80134510[D_801344b0].f0C[ovl02_D_80185470 + 1] == -1 ||
                ovl02_D_80185470 + 1 == 0x28) {
                last = 1;
            }
            mode = last ? 4 : 2;
        }
        ovl02_8018152c(mode, D_80134510[D_801344b0].f84[ovl02_D_80185470], D_80134510[D_801344b0].f5C[ovl02_D_80185470]);
        ovl02_D_80185470++;
        cont = 0;
        if (ovl02_D_8018547c == 0) {
            cont = (D_80134510[D_801344b0].f0C[ovl02_D_80185470] != -1);
        }
    } while (cont != 0);
    ovl02_80180958();
    D_800e9254 = ovl02_D_80184b30[ovl02_D_80184b38];
    func_8009f47c();
    func_80025b1c(ovl02_D_8018548c);
    D_801344c0 = 4;
}
