/* Merged Pure-C TU: ovl02/ovl02_mod_02 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u8 pad0C[0x106];
} S_80134510;
typedef struct {
    s32 f0;
    s32 f4;
} Pair;
typedef struct {
    s32 f0;
    s32 f4;
} LayerBase;
typedef struct {
    u8 *Rdbfr;
    s32 Infile;
    u8 *Rdptr;
    u8 pad0C[0x0C];
    s32 Rdmax;
} LayerData;
typedef struct {
    u8 *buf;
    s32 f4;
    u8 *cur;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Stream;

extern u32 ovl02_D_80184b24;
extern u32 ovl02_D_80184b28;
extern s32 ovl02_D_80184b2c;
extern s32 ovl02_D_80184b3c[];
extern s32 D_8010b6e0;
extern s32 D_8010b6e4;
extern volatile s32 D_801344b0;
extern S_80134510 D_80134510[];
extern Pair ovl02_D_80184b30;
extern LayerBase ovl02_D_80185824;
extern s32 ovl02_D_8018581c;

extern s32 ovl02_8017b44c();
extern void func_8000f020(void);
extern void func_8009e9b0(u16, u16, u16, u16, s32);
extern void func_8009ec98(u16, u16, u16, u16, s32);
extern void ovl02_8017b410(void);
extern s32 ovl02_8017b4d4(s32);
extern void ovl02_801800f0(void);
extern s32 ovl02_8017bbe8();

s32 ovl02_8017b50c(s32 arg0, s32 *arg1, u32 arg2) {
    u32 var_s0;

    var_s0 = arg2;
    if (ovl02_D_80184b28 == 0) {
        ovl02_8017b44c();
    }
    *arg1 = ovl02_D_80184b24 + (0x1000 - ovl02_D_80184b28);
    ovl02_D_80184b28 -= var_s0;
    if ((u32) ovl02_D_80184b2c < var_s0) {
        var_s0 = (u32) ovl02_D_80184b2c;
    }
    ovl02_D_80184b2c -= var_s0;
    return (s32) var_s0;
}

s32 ovl02_8017b598(void) {
    return 0;
}

void ovl02_8017b5a0(u64 *arg0, u32 arg1, u32 arg2) {
    u32 n = arg1 >> 3;
    u32 i;
    for (i = 0; i < n; i++) {
        arg0[i] = (u64)arg2;
    }
    func_8000f020();
}

void ovl02_8017b5e8(s32 *arg0) {
    ovl02_D_80184b3c[0] = arg0[0];
    ovl02_D_80184b3c[1] = arg0[1];
    ovl02_D_80184b3c[2] = arg0[2];
}

void ovl02_8017b60c(s32 arg0) {
    extern LayerBase *ovl02_D_80186c94;

    ovl02_801800f0();
    ovl02_8017b410();
    ovl02_D_80186c94 = &ovl02_D_80185824;
    ovl02_D_80184b30.f0 = D_8010b6e0;
    ovl02_D_80184b30.f4 = D_8010b6e4;
    ovl02_D_80185824.f4 = ovl02_8017b4d4(arg0);
    func_8009e9b0(
        D_80134510[D_801344b0].f4,
        D_80134510[D_801344b0].f6,
        D_80134510[D_801344b0].f8,
        D_80134510[D_801344b0].fA,
        1
    );
    func_8009ec98(
        D_80134510[D_801344b0].f4,
        D_80134510[D_801344b0].f6,
        D_80134510[D_801344b0].f8,
        D_80134510[D_801344b0].fA,
        1
    );
}

void ovl02_8017b7a0(void) {

}

void ovl02_8017b7a8(void) {
    s32 temp_v1;
    void *temp_v0;

    temp_v0 = *(void **)0x80186C94;
    (*(s32 *)((s8 *)(temp_v0) + (0x10))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (0x14))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (0xC))) = 0;
    temp_v1 = (*(s32 *)(temp_v0)) + 0x800;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = temp_v1;
    (*(s32 *)((s8 *)(temp_v0) + (0x18))) = temp_v1;
    ovl02_8017bbe8(0);
}

void ovl02_8017b7e8(void) {
    extern LayerData *ovl02_D_80186c94;

    s32 Buffer_Level;

    Buffer_Level = ovl02_8017b50c(ovl02_D_80186c94->Infile, ovl02_D_80186c94, 2048);
    ovl02_D_80186c94->Rdptr = ovl02_D_80186c94->Rdbfr;

    if (ovl02_D_8018581c) {
        ovl02_D_80186c94->Rdmax -= 2048;
    }

    if (Buffer_Level < 2048) {
        if (Buffer_Level < 0) {
            Buffer_Level = 0;
        }
        while (Buffer_Level & 3) {
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
        }
        while (Buffer_Level < 2048) {
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 1;
            ovl02_D_80186c94->Rdbfr[Buffer_Level++] = 0xB7;
        }
    }
}

u8 ovl02_8017b8f4(void) {
    extern Stream *ovl02_D_80186c94;

    while (ovl02_D_80186c94->cur >= ovl02_D_80186c94->buf + 0x800) {
        ovl02_8017b50c(ovl02_D_80186c94->f4, ovl02_D_80186c94, 0x800);
        ovl02_D_80186c94->cur -= 0x800;
        ovl02_D_80186c94->f18 -= 0x800;
    }
    return *ovl02_D_80186c94->cur++;
}
