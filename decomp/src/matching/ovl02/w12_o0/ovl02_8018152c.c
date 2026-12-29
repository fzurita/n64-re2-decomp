#include "common.h"

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[0x10E];
} S_80134510; /* size 0x112 */

extern s32 func_8000c9e0(void *, void *, s32);
extern void func_8000ec60(s32);
extern s32 func_8009ec1c(void *, s32);
extern void ovl02_8017b598(s32);
extern void ovl02_8017b5e8(void *);
extern void ovl02_8017b7a8(void);
extern s32 ovl02_8017d0f0(void);
extern void ovl02_801806f4(void);
extern void ovl02_80180b10(void);
extern s32 ovl02_80180c10(void);
extern void ovl02_80181020(void);
extern s32 ovl02_801813d8(void);
extern void ovl02_80181414(s32);

extern volatile s32 D_801344b0;
extern volatile s32 D_801344c4;
extern s32 D_801344c8;
extern volatile s32 D_801344d0;
extern volatile s32 D_801344d8;
extern s32 D_801344dc;
extern volatile s32 D_801344fc;
extern S_80134510 D_80134510[];
extern s32 ovl02_D_80184b30[];
extern volatile u8 ovl02_D_80184b38;
extern s32 ovl02_D_80184b3c;
extern volatile s32 ovl02_D_8018547c;
extern s32 ovl02_D_80185490[];
extern s32 ovl02_D_80185710;
extern s32 ovl02_D_80185828;
extern s32 ovl02_D_80186c98;

void ovl02_8018152c(s32 arg0, s32 arg1, u8 arg2) {
    ovl02_8017b7a8();
    if (ovl02_8017d0f0() != 0) {
        ovl02_80181020();
        ovl02_D_80186c98 = 0;
        ovl02_801813d8();
        if (arg0 == 1) {
            ovl02_801813d8();
            D_801344d0 = 1;
            D_801344fc = ovl02_D_80184b38 ^ 1;
            func_8009ec1c(&ovl02_D_80184b3c, ovl02_D_80184b30[ovl02_D_80184b38 ^ 1]);
            func_8000c9e0(&D_801344dc, NULL, 1);
            if (ovl02_D_80185490[D_801344fc] == 0) {
                ovl02_80181414(ovl02_D_80184b30[D_801344fc]);
                ovl02_D_80185490[D_801344fc] = 1;
            }
            ovl02_80180b10();
            func_8000ec60(ovl02_D_80184b30[ovl02_D_80184b38 ^ 1]);
        }
        while (ovl02_801813d8() != 0) {
            ovl02_801806f4();
            D_801344d0 = 1;
            if (D_801344c4 == 0) {
                D_801344c8 = 4;
            }
            {
                s32 stop = (!(D_80134510[D_801344b0].f2 & 0x8000) && ovl02_80180c10());
                if (stop) {
                    ovl02_D_8018547c = 1;
                    while (D_801344c4 != 3) {
                    }
                    goto exit_movie;
                }
            }
            func_8000c9e0(&D_801344dc, NULL, 1);
            if (ovl02_D_80185490[D_801344fc] == 0) {
                ovl02_80181414(ovl02_D_80184b30[D_801344fc]);
                ovl02_D_80185490[D_801344fc] = 1;
            }
            if (arg2 != 0xFF) {
                arg2 -= 2;
                if (arg2 == 0) {
                    goto after_loop;
                }
            }
        }
        D_801344d0 = 1;
        ovl02_8017b5e8(&ovl02_D_80185710);
        func_8000c9e0(&D_801344dc, NULL, 1);
        if (arg0 == 4 && arg1 == 0) {
            while (D_801344c4 != 3) {
            }
        }
after_loop:
        if (arg1 != 0) {
            D_801344d8 = arg1 * 2;
            while (D_801344c4 != 3) {
            }
            while (D_801344c4 == 3) {
                ovl02_801806f4();
            }
        }
    }
exit_movie:
    ovl02_8017b598(ovl02_D_80185828);
}
