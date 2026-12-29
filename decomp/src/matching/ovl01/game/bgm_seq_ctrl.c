/* Merged Pure-C TU: ovl01/game/ovl01_mod_206 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f0;
    s32 f4[4];
    s32 f14[4];
    s32 f24;
    s8 f28;
    u8 pad29[0x13];
} Entry3C;
typedef struct {
    s32 f00;
    s32 f04[4];
    s32 f14[4];
    s8 f24[4];
    s8 state;
    u8 pad29;
    u16 f2A;
    u16 f2C[4];
    u8 pad34[8];
} S_78c48;
typedef struct {
    s32 f0;
    s32 f4[4];
    s32 f14[4];
    s32 f24;
    s8 f28;
    u8 pad29[0x13];
} S_8011a37c;
typedef struct {
    s32 f0;
    s32 f4[4];
    s32 f14[4];
    s32 f24;
    s8 f28;
    u8 pad29[0x13];
} Slot78fc0;
typedef struct {
    u8 pad0[2];
    u16 f02;
    s32 f04[4];
    s32 f14[4];
    u8 f24[4];
    s8 f28;
    u8 pad1[0x3C - 0x29];
} S79194;
typedef struct {
    u8 pad0[2];
    u16 f02;
    s32 f04[4];
    s32 f14[4];
    u8 f24[4];
    s8 f28;
    u8 pad1[0x3C - 0x29];
} S79260;
typedef struct {
    s16 f00;
    s16 f02;
    u8 pad0[0x28 - 4];
    s8 f28;
    u8 pad1[0x3C - 0x29];
} S79344;
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x20];
    s8 unk28;
    u8 pad29[0x13];
} S_3C;

extern u8 D_80119e73;
extern u8 D_80119e74;

extern s32 func_800b21a8();
extern void func_800a1f40(s32);
extern void func_800a1f84(s32);
extern void func_800a1fc8(s32);
extern s32 func_800a8bc8(u16, u16, s32, s32);
extern s32 func_800b2098();
void bgmseq_apply_track_volumes(s16 arg0);

void bgmseq_stop_all_musyx(void) {
    func_800b21a8();
}

void bgmseq_release_slot(s16 arg0) {
    extern u8 func_800a21a8(s32);
    extern Entry3C D_8011a37c[];

    s32 i;

    if (D_8011a37c[arg0].f28 != 0) {
        for (i = 0; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (func_800a21a8(D_8011a37c[arg0].f4[i])) {
                func_800a1f40(D_8011a37c[arg0].f4[i]);
            }
            D_8011a37c[arg0].f4[i] = -1;
        }
        D_8011a37c[arg0].f28 = 0;
    }
}

void bgmseq_start_or_toggle(s16 arg0, u8 arg1, s32 arg2, s16 arg3) {
    extern u8 func_800a21a8(s32);
    extern S_78c48 D_8011a37c[];

    s32 i;

    if (D_8011a37c[arg0].state == 0) {
        return;
    }

    if (D_8011a37c[arg0].state > 0) {
        for (i = 0; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (D_8011a37c[arg0].f04[i] != -1) {
                if (func_800a21a8(D_8011a37c[arg0].f04[i])) {
                    func_800a1f40(D_8011a37c[arg0].f04[i]);
                }
            }
            D_8011a37c[arg0].f04[i] = func_800a8bc8(D_8011a37c[arg0].f2A, D_8011a37c[arg0].f2C[i], D_8011a37c[arg0].f14[i], 0);
            D_8011a37c[arg0].state = -2;
            if (arg3 != 0) {
                D_8011a37c[arg0].f24[i] = 0;
            } else {
                D_8011a37c[arg0].f24[i] = 0x7F;
            }
        }
        bgmseq_apply_track_volumes(arg0);
    }

    i = 0;
    if (arg1 == 0) {
        for (; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (D_8011a37c[arg0].state == -2 && func_800a21a8(D_8011a37c[arg0].f04[i])) {
                func_800a1f84(D_8011a37c[arg0].f04[i]);
            }
        }
        D_8011a37c[arg0].state = -1;
    } else if (arg1 == 1) {
        for (; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (D_8011a37c[arg0].state == -1 && func_800a21a8(D_8011a37c[arg0].f04[i])) {
                func_800a1fc8(D_8011a37c[arg0].f04[i]);
            }
        }
        D_8011a37c[arg0].state = -2;
    }
}

void bgmseq_fade_slot(s16 arg0, s32 arg1, s32 arg2) {
    extern u8 func_800a21a8(s32);
    extern void func_800a2218(s32, u16, s32, s32);
    extern S_8011a37c D_8011a37c[];

    s32 i;

    if (D_8011a37c[arg0].f28 != 0) {
        i = 0;
        arg2 <<= 4;
        while (i < 4) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (func_800a21a8(D_8011a37c[arg0].f4[i]) != 0) {
                func_800a2218(0, (u16)arg2, D_8011a37c[arg0].f4[i], 1);
                D_8011a37c[arg0].f28 = 1;
            }
            i++;
        }
    }
}

void bgmseq_resume_slot(s16 arg0) {
    extern u8 func_800a21a8(s32);
    extern Slot78fc0 D_8011a37c[];

    s32 i;

    if (D_8011a37c[arg0].f28 != 0) {
        i = 0;
        if (D_8011a37c[arg0].f28 == -1) {
            for (; i < 4; i++) {
                if (D_8011a37c[arg0].f14[i] == 0) {
                    break;
                }
                if (func_800a21a8(D_8011a37c[arg0].f4[i]) != 0) {
                    func_800a1fc8(D_8011a37c[arg0].f4[i]);
                }
            }
        }
        D_8011a37c[arg0].f28 = -2;
    }
}

void bgmseq_stop_slot(s16 arg0) {
    extern u8 func_800a21a8(s32);
    extern Entry3C D_8011a37c[];

    s32 i;

    if (D_8011a37c[arg0].f28 != 0) {
        for (i = 0; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (func_800a21a8(D_8011a37c[arg0].f4[i])) {
                func_800a1f40(D_8011a37c[arg0].f4[i]);
            }
            D_8011a37c[arg0].f4[i] = -1;
        }
        D_8011a37c[arg0].f28 = 1;
    }
}

void bgmseq_pause_slot(s16 arg0) {
    extern u8 func_800a21a8(s32);
    extern S79194 D_8011a37c[];

    s32 i = 0;

    if (D_8011a37c[arg0].f28 != 0) {
        do {
            if (D_8011a37c[arg0].f14[i] == 0) {
                return;
            }
            if (D_8011a37c[arg0].f28 == -2) {
                if (func_800a21a8(D_8011a37c[arg0].f04[i]) != 0) {
                    func_800a1f84(D_8011a37c[arg0].f04[i]);
                }
            }
            D_8011a37c[arg0].f28 = -1;
            i++;
        } while (i < 4);
    }
}

void bgmseq_apply_track_volumes(s16 arg0) {
    extern u8 func_800a21a8(s32);
    extern void func_800a2218(u8, s32, s32, s32);
    extern S79260 D_8011a37c[];

    s32 i = 0;

    if (D_8011a37c[arg0].f28 != 0) {
        do {
            u32 vol;
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            vol = (u32)(D_8011a37c[arg0].f02 * D_8011a37c[arg0].f24[i]) >> 7;
            if (func_800a21a8(D_8011a37c[arg0].f04[i]) != 0) {
                func_800a2218(vol, 0, D_8011a37c[arg0].f04[i], 0);
            }
            i++;
        } while (i < 4);
    }
}

void bgmseq_set_slot_volume(s16 arg0, s16 arg1, s16 arg2) {
    extern S79344 D_8011a37c[];

    S79344 *base = D_8011a37c;
    S79344 *p = &base[arg0];

    if (p->f28 != 0) {
        s16 avg = (arg1 + arg2) >> 1;
        p->f02 = avg;
        p->f00 = avg;
        bgmseq_apply_track_volumes(arg0);
    }
}

void bgmseq_set_master_volume(s16 arg0) {
    func_800b2098(((s32) (D_80119e73 * arg0) >> 7) & 0xFF, 0, 0, 1);
    func_800b2098(((s32) (D_80119e74 * arg0) >> 7) & 0xFF, 0, 1, 0);
}

u8 bgmseq_is_slot_playing(s16 arg0) {
    extern s32 func_800a21a8(s32);
    extern S_3C D_8011a37c[];

    if (D_8011a37c[arg0].unk28 == 0) {
        return 0;
    }
    return func_800a21a8(D_8011a37c[arg0].unk4);
}
