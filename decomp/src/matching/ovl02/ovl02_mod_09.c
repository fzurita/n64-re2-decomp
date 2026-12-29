/* Merged Pure-C TU: ovl02/ovl02_mod_09 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 w[20];
} Copy80;
typedef struct {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u8 padC[0x112 - 0xC];
} S_80134510;
typedef struct {
    u32 cap;
    u32 *buf;
    u32 head;
    u32 tail;
} RingBuf;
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

extern s32 D_80000300;
extern Copy80 D_80012c30;
extern Copy80 D_800134f0;
extern Copy80 D_801129c8;
extern Copy80 D_80112978;
extern volatile s32 D_801344b0;
extern s32 D_8010b6d0;
extern volatile s32 D_80012820;
extern s32 D_800c56f4;
extern GState D_800c76b0;
extern s32 D_800e9254;
extern s32 D_8010b6f8;
extern s32 D_801344c0;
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

extern void func_8000e980();
extern s32 func_8000e9d0();
extern s32 func_8004d138();
extern s32 func_8004d030();
extern s32 func_80004c9c(s32);
extern s32 func_80025b0c(void);
extern void func_80025b1c(s32);
extern void func_8009f47c(void);
extern void func_8009f5b0(void);
extern void ovl02_8017b60c(s32);
extern void ovl02_80180958(void);
extern void ovl02_8018152c(s32, s32, s32);

void ovl02_80180a20(s32 arg0, s32 arg1) {
    Copy80 mode;
    Copy80 *src;

    if (D_80000300 == 2) {
        src = &D_800134f0;
    } else {
        src = &D_80012c30;
    }
    mode = *src;
    mode.w[2] = 0x108;
    mode.w[10] = 0x838;
    mode.w[15] = 0x418;
    mode.w[8] = 0x1A6;
    mode.w[11] = 0x300;
    mode.w[16] = 0x300;
    mode.w[7] = 0x6802F0;
    mode.w[12] = 0x7301AD;
    mode.w[17] = 0x7501AF;
    D_801129c8 = mode;
}

void ovl02_80180b10(void) {
    extern S_80134510 D_80134510[];

    ovl02_80180a20(D_80134510[D_801344b0].f8, D_80134510[D_801344b0].fA);
    D_80112978 = D_801129c8;
    func_8000e980(&D_80112978);
    func_8000e9d0(2);
    func_8000e9d0(8);
    func_8000e9d0(0x20);
    func_8000e9d0(0x40);
}

void ovl02_80180be4(void) {
    extern s32 ovl02_D_80185498;

    *(s32 *)((s32)&ovl02_D_80185498) = func_8004d138(D_8010b6d0, 0);
}

u32 ovl02_80180c10(void) {
    extern RingBuf **ovl02_D_80185498;

    RingBuf *rb;
    u32 t1, t0, a3, v0, a1, a0;
    s32 idx;
    u16 *v1;
    u32 mask;

    func_8004d030(D_8010b6d0);
    rb = *ovl02_D_80185498;
    t1 = rb->tail;
    t0 = rb->head;
    mask = 0x1000;
    for (a3 = 0; ; a3++) {
        s32 flag;
        if (t1 == t0) {
            v0 = 0;
        } else if (t0 < t1) {
            v0 = t1 - t0;
        } else {
            v0 = rb->cap - (t0 - t1);
        }
        v1 = NULL;
        if (v0 >= a3) {
            a1 = rb->tail;
            a0 = a3 + 1;
            if (a1 < a0) {
                idx = rb->cap - (a0 - a1);
            } else {
                idx = a1 - a0;
            }
            v1 = (u16 *)&rb->buf[idx];
        }
        if (v1 != NULL) {
            flag = (u16)(v1[1] & mask);
        } else {
            flag = 0;
        }
        if (flag == 0) {
            break;
        }
    }
    return a3;
}

void ovl02_80180cd0(void) {
    extern MovieEntry D_80134510[];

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
