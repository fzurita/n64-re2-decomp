/* Merged Pure-C TU: ovl01/game/ovl01_mod_091 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
} Global76c84;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Ch76c84;
typedef struct {
    u16 v[7];
} Entry76c84;
typedef struct {
    u16 f0;
    u16 a[4];
    u16 b[4];
} Arg75140;
typedef struct {
    u8 pad_0[0x19A3C];
    s32 f_19A3C;
} S_800c76b0;
typedef struct {
    u8 pad_0[6];
    s8 f_6;
    s8 f_7;
} S_80119ea8;
typedef struct {
    u8 pad_0[8];
    u8 f_8;     /* 80119eec */
    u8 pad_9;
    s8 f_A;     /* 80119eee */
    u8 pad_B;
    s16 f_C;    /* 80119ef0 */
    u8 pad_E[2];
    u8 f_10;    /* 80119ef4 */
    u8 pad_11;
    s8 f_12;    /* 80119ef6 */
    u8 pad_13;
    s16 f_14;   /* 80119ef8 */
} S_80119ee4;
typedef struct {
    u8 pad[0x19A3C];
    s32 f19a3c;
} S77430G;
typedef struct {
    u8 f0;
    u8 pad0;
    s8 f2;
    u8 pad1[5];
} S77430Elem;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} S_800c76b0_u3;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad3;
    s16 f4;
    u8 pad6[2];
} S_snd;
typedef union {
    s32 w;
    struct {
        u16 hi;
        u16 lo;
    } h;
} U_vol;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} S_800c76b0_u4;
typedef struct {
    u8 pad0[0x14];
    s32 f14[4];
    s8 f24[3];
    u8 pad27[0x15];
} S_ch;
typedef union {
    s32 w;
    u8 b[4];
} SndEntry;
typedef struct {
    s8 f_0x0;
    s8 f_0x1;
} SndSlot2;
typedef struct {
    s8 f_0x0;
    s8 f_0x1;
    u8 pad_2[2];
    s16 f_0x4;
    s16 f_0x6;
    s16 f_0x8;
    u8 pad_A[8];
    s16 f_0x12;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1C;
    s16 f_0x20;
    u8 pad_22[2];
} SndChan;
typedef struct {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
} Obj;
typedef struct {
    u8 f00;
    u8 f01;
} SndSlot;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[2];
    s16 f04;
    s16 f06;
    s16 f08;
    u8 pad0A[8];
    s16 f12;
    f32 f14;
    f32 f18;
    f32 f1C;
    s16 f20;
    u8 pad22[2];
} SndCh;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x1A];
    s16 f52;
    u8 pad54[0x124];
} Part;
typedef struct {
    u8 pad00[8];
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x16E];
    u8 f1A2;
    u8 pad1A3[5];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *f234;
    u8 pad238[0x48];
    u32 f280;
} Obj_u8;
typedef union {
    s32 w;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
} SndEntry_u8;
typedef struct {
    u8 f00;
    u8 f01;
} SndMap;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[2];
    s16 f04;
    s16 f06;
    s16 f08;
    u8 pad0A[8];
    s16 f12;
    f32 f14;
    f32 f18;
    f32 f1C;
    s16 f20;
    u8 pad22[2];
} SndSlot_u8;
typedef struct {
    u8 pad00[0x19AE6];
    s16 f19AE6;
} GlobalC76B0;
typedef struct {
    u8 f00;
    u8 f01;
} Pair2;
typedef struct {
    u8 f00;             /* 0x00 */
    u8 f01;             /* 0x01 */
    u8 pad02[2];        /* 0x02 */
    s16 f04;            /* 0x04 */
    u8 pad06[0xC];      /* 0x06 */
    s16 f12;            /* 0x12 */
    u32 f14[3];         /* 0x14..0x1F (offset 0x14 from base = 0xDD - 0xD8 = 5*4 = 0x14!) */
    u16 f20;            /* 0x20 (offset 0x20 from base = 0xE0 - 0xD8 - 9? Wait!) */
    u16 pad22;
} S_7849c;
typedef struct {
    s32 f00;            /* 0x00 (*var_s3) */
    u8 f01_pad;         /* 0x04? Wait: var_s2 - 0x1F = +0x01 from var_s3!! */
    u8 pad[3];
} _chk;
typedef struct {
    u8 f00;             /* 0x00: wait *var_s3 is s32? No, var_s3 is s32* -> 0x00..0x03? Wait: var_s2 is +0x20, var_s2 - 0x1F = +0x01! So 0x00 is u8, 0x01 is u8, 0x04 is s16! */
    u8 f01;
    u8 pad02[2];
    s16 f04;
    u8 pad06[0xC];
    s16 f12;
    u8 f14[0xC];
    u16 f20;
    u16 pad22;
} Slot24;
typedef struct { u8 unk0; u8 unk1; } Entry;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Entry8;
typedef struct {
    u8 pad0[0xC];
    u8 fC;
} S_184a8;
typedef struct {
    u8 pad0[0x184A8];
    S_184a8 *f_184a8;
} S_800c76b0_u1;

extern u16 D_80119794[][7];
extern s32 D_80119d84;
extern s32 D_80119e78;
extern u8 *D_80119ea0;
extern u16 D_80119a50[][5];
extern u8 D_80119d04[];
extern u8 D_80119eaf;
extern u8 D_80119eec;
extern u8 D_80119ef4;
extern u8 D_80119e70;
extern u8 D_80119e71;
extern u8 D_80119e72;
extern U_vol D_80119e7c;
extern S_ch D_8011a37c[];
extern s16 D_800e8b5c[];
extern u8 D_80117118[];
extern u8 D_8011a28e;
extern s8 D_80119eab;
extern SndEntry *D_80119ed8;
extern SndEntry_u8 *D_80119ed4;
extern SndEntry_u8 *D_80119edc;
extern u8 D_80119e4c[4];
extern u8 D_80119e73;
extern s32 D_8011a2b0[];
extern s32 D_800b9a68;
extern u16 D_80116000[];
extern s32 D_80116070[];
extern u16 D_8011614c[];
extern u16 D_8011a378;
extern u8 D_80119e50[];
extern u8 D_80119e5c[];

extern void se_bank_remove_group(s32, s32);
extern void task_sleep(s32);
extern void bgmseq_stop_all_musyx(s32);
extern void bgmseq_set_master_volume(s16, s16);
extern void bgmseq_resume_slot(s8);
extern void bgmseq_pause_slot(s8);
extern void bgmseq_apply_track_volumes(s8);
extern s32 camutil_bswap16(s16);
u8 flr_get_footstep_type_at(s32, s32, u32);
void pad_rumble_add_ramp(u32, u32, u32, u32);
void esp_spawn_basic(u32, s16, void *, SVECTOR *);
extern s32 func_800aa940(s32, void *, void *, f32, s32, s32, u16, s32, u8);
extern void func_800b1db8(s32, u8);
extern s32 func_800b2298(u16, s32, s32);
extern s32 func_800b230c(s32);
extern void func_800b2344(s32);
extern void func_800b2528(s32, u8);
extern s32 gte_ratan(s32);
extern void rom_archive_load_entry(s32, s32, s32, void *);
u8 sndmgr_check_ch_priority(u8 arg0, s32 arg1);
s32 sndmgr_is_main_bgm_muted_init(s32 arg0);
s32 sndmgr_is_sub_bgm_muted_init(s32 arg0);

s32 sndmgr_load_main_bgm(void) {
    extern s8 se_bank_load_sample_slot(Arg75140, u32);
    extern u16 se_bank_push_group(u16, u16, u16);
    extern void bgmseq_release_slot(s8);
    extern void bgmseq_start_or_toggle(s8, s32, s32, s16);
    extern void bgmseq_stop_slot(s8);
    extern void bgmseq_set_slot_volume(s8, s16, s16);
    extern s16 bgmseq_is_slot_playing(s8, s32);
    extern u32 D_800c52dc;
    extern Global76c84 D_800c76b0;
    extern s8 D_80119ea8[];
    extern Ch76c84 D_80119ee4[];

    Arg75140 arg;
    u32 idx;
    u16 *src;
    s8 ch;

    if (!(D_800c76b0.f19A3C & 0x2000)) {
        D_80119e78 = 0;
        if (D_80119ee4[0].f2 >= 0) {
            if (D_80119ee4[0].f0 != 0) {
                if (bgmseq_is_slot_playing(D_80119ee4[0].f2, 0) != 0) {
                    bgmseq_stop_slot(D_80119ee4[0].f2);
                }
                D_80119ee4[0].f0 = 0;
            }
            bgmseq_release_slot(D_80119ee4[0].f2);
            D_80119ee4[0].f2 = -1;
        }
        if (D_80119ea8[5] >= 0) {
            se_bank_remove_group(1, 1);
            D_80119ea8[5] = -1;
        }
        if (*D_80119ea0 == 0xFF) {
            return -1;
        }
        if (D_80119ee4[1].f2 >= 0) {
            if (D_80119ee4[1].f0 != 0) {
                if (bgmseq_is_slot_playing(D_80119ee4[1].f2, 0) != 0) {
                    bgmseq_stop_slot(D_80119ee4[1].f2);
                }
                D_80119ee4[1].f0 = 0;
            }
            bgmseq_release_slot(D_80119ee4[1].f2);
            D_80119ee4[1].f2 = -1;
        }
        if (D_80119ee4[2].f2 >= 0) {
            if (D_80119ee4[2].f0 != 0) {
                if (bgmseq_is_slot_playing(D_80119ee4[2].f2, 0) != 0) {
                    bgmseq_stop_slot(D_80119ee4[2].f2);
                }
                D_80119ee4[2].f0 = 0;
            }
            bgmseq_release_slot(D_80119ee4[2].f2);
            D_80119ee4[2].f2 = -1;
        }
        if (D_80119ea8[6] >= 0) {
            se_bank_remove_group(2, 1);
            D_80119ea8[6] = -1;
        }
        if (D_80119ea8[7] >= 0) {
            se_bank_remove_group(3, 1);
            D_80119ea8[7] = -1;
        }
        idx = *D_80119ea0 & 0x3F;
        src = D_80119794[idx];
        arg.f0 = *src++;
        arg.a[0] = *src++;
        arg.a[1] = *src++;
        arg.a[2] = *src++;
        arg.a[3] = 0xFFFF;
        arg.b[0] = *src++;
        arg.b[1] = *src++;
        arg.b[2] = *src++;
        arg.b[3] = 0xFFFF;
        D_80119ea8[5] = se_bank_push_group(arg.f0, 1, 1);
        ch = se_bank_load_sample_slot(arg, D_800c52dc + 0x3400);
        D_80119ee4[0].f2 = ch;
        if (ch >= 0) {
            if (D_80119d84 != 0) {
                bgmseq_start_or_toggle(D_80119ee4[0].f2, 0, 1, sndmgr_is_main_bgm_muted_init(idx));
            }
            bgmseq_set_slot_volume(D_80119ee4[0].f2, D_80119ee4[0].f4, D_80119ee4[0].f4);
        }
        D_80119ee4[0].f0 = 0;
        return 0;
    }
    return 0;
}

s32 sndmgr_load_sub_bgm(void) {
    extern s8 se_bank_load_sample_slot(Arg75140, void *);
    extern u8 se_bank_push_group(u16, s32, s32);
    extern void bgmseq_release_slot(s32);
    extern void bgmseq_start_or_toggle(s32, s32, s32, s32);
    extern void bgmseq_stop_slot(s32);
    extern void bgmseq_set_slot_volume(s32, s32, s32);
    extern s16 bgmseq_is_slot_playing(s32, s32);
    extern S_800c76b0 D_800c76b0;
    extern u8 *D_800c52dc;
    extern S_80119ea8 D_80119ea8;
    extern S_80119ee4 D_80119ee4;

    Arg75140 arg;
    u32 idx;
    u8 id1, id2;
    u16 *p;

    if (D_800c76b0.f_19A3C & 0x2000) {
        return 0;
    }

    if (D_80119ee4.f_A >= 0) {
        if (D_80119ee4.f_8 != 0) {
            if (bgmseq_is_slot_playing(D_80119ee4.f_A, 0) != 0) {
                bgmseq_stop_slot(D_80119ee4.f_A);
                while (bgmseq_is_slot_playing(D_80119ee4.f_A, 0) != 0) {
                    task_sleep(1);
                }
            }
            D_80119eec = 0;
        }
        bgmseq_release_slot(D_80119ee4.f_A);
        D_80119ee4.f_A = -1;
    }

    if (D_80119ee4.f_12 >= 0) {
        if (D_80119ee4.f_10 != 0) {
            if (bgmseq_is_slot_playing(D_80119ee4.f_12, 0) != 0) {
                bgmseq_stop_slot(D_80119ee4.f_12);
                while (bgmseq_is_slot_playing(D_80119ee4.f_12, 0) != 0) {
                    task_sleep(1);
                }
            }
            D_80119ef4 = 0;
        }
        bgmseq_release_slot(D_80119ee4.f_12);
        D_80119ee4.f_12 = -1;
    }

    if (D_80119ea8.f_6 >= 0) {
        se_bank_remove_group(2, 1);
        D_80119ea8.f_6 = -1;
    }
    if (D_80119ea8.f_7 >= 0) {
        se_bank_remove_group(3, 1);
        D_80119ea8.f_7 = -1;
    }

    idx = D_80119ea0[1];
    if (idx == 0xFF) {
        return -1;
    }

    id1 = D_80119d04[(idx & 0x3F) * 2];
    id2 = D_80119d04[(idx & 0x3F) * 2 + 1];

    if (id1 != 0xFF) {
        p = D_80119a50[id1];
        arg.f0 = *p++;
        arg.a[0] = *p++;
        arg.a[1] = *p++;
        arg.a[3] = 0xFFFF;
        arg.a[2] = 0xFFFF;
        arg.b[0] = *p;
        arg.b[1] = p[1];
        arg.b[3] = 0xFFFF;
        arg.b[2] = 0xFFFF;
        D_80119ea8.f_6 = se_bank_push_group(arg.f0, 2, 1);
        D_80119ee4.f_A = se_bank_load_sample_slot(arg, D_800c52dc + 0x9400);
        if (D_80119ee4.f_A >= 0) {
            if (D_80119d84 != 0) {
                s16 v = sndmgr_is_sub_bgm_muted_init(id1);
                bgmseq_start_or_toggle(D_80119ee4.f_A, 0, 1, v);
            }
            bgmseq_set_slot_volume(D_80119ee4.f_A, D_80119ee4.f_C, D_80119ee4.f_C);
        }
        D_80119eec = 0;
    }

    id1 = (u8)id2;
    if (id1 != 0xFF) {
        p = D_80119a50[id1];
        arg.f0 = *p++;
        arg.a[0] = *p++;
        arg.a[1] = *p++;
        arg.b[0] = *p;
        arg.b[1] = p[1];
        D_80119eaf = se_bank_push_group(arg.f0, 3, 1);
        D_80119ee4.f_12 = se_bank_load_sample_slot(arg, D_800c52dc + 0xC400);
        if (D_80119ee4.f_12 >= 0) {
            if (D_80119d84 != 0) {
                s16 v = sndmgr_is_sub_bgm_muted_init(id1);
                bgmseq_start_or_toggle(D_80119ee4.f_12, 0, 1, v);
            }
            bgmseq_set_slot_volume(D_80119ee4.f_12, D_80119ee4.f_14, D_80119ee4.f_14);
        }
        D_80119ef4 = 0;
    }

    return 0;
}

void sndmgr_fade_out_bgm(s32 arg0, s32 arg1) {
    extern void bgmseq_fade_slot(s32, s32, s32);
    extern S77430G D_800c76b0;
    extern S77430Elem D_80119ee4[3];

    if (!(D_800c76b0.f19a3c & 0x2000)) {
        D_80119e72 = arg1;
        D_80119e70 = 1;
        D_80119e71 = arg0;
        if (D_80119ee4[0].f0 == 1) {
            bgmseq_fade_slot(D_80119ee4[0].f2, 0x7F, D_80119e71);
        }
        if (D_80119ee4[1].f0 == 1) {
            bgmseq_fade_slot(D_80119ee4[1].f2, 0x7F, D_80119e71);
        }
        if (D_80119ee4[2].f0 == 1) {
            bgmseq_fade_slot(D_80119ee4[2].f2, 0x7F, D_80119e71);
        }
    }
}

void sndmgr_update_bgm_fade(void) {
    extern void bgmseq_stop_slot(s8);
    extern s16 bgmseq_is_slot_playing(s8, s32);
    extern S_800c76b0_u3 D_800c76b0;
    extern S_snd D_80119ee4[3];

    s32 i;

    if (D_800c76b0.f19A3C & 0x2000) {
        return;
    }
    switch (D_80119e70) {
    case 0:
        if (D_80119ee4[0].f0 >= 6) {
            if (--D_80119ee4[0].f0 == 5) {
                D_80119ee4[0].f0 = 0;
                if (bgmseq_is_slot_playing(D_80119ee4[0].f2, 0) != 0) {
                    bgmseq_stop_slot(D_80119ee4[0].f2);
                }
            }
        }
        if (D_80119ee4[1].f0 >= 6) {
            if (--D_80119ee4[1].f0 == 5) {
                D_80119ee4[1].f0 = 0;
                if (bgmseq_is_slot_playing(D_80119ee4[1].f2, 0) != 0) {
                    bgmseq_stop_slot(D_80119ee4[1].f2);
                }
            }
        }
        if (D_80119ee4[2].f0 >= 6) {
            if (--D_80119ee4[2].f0 == 5) {
                D_80119ee4[2].f0 = 0;
                if (bgmseq_is_slot_playing(D_80119ee4[2].f2, 0) != 0) {
                    bgmseq_stop_slot(D_80119ee4[2].f2);
                }
            }
        }
        break;
    case 1:
        D_80119e71--;
        if (D_80119e72 == 0x18) {
            D_80119e7c.h.hi = (D_80119e7c.h.hi * 98) / 100;
            D_80119e7c.h.lo = (D_80119e7c.h.lo * 98) / 100;
            bgmseq_set_master_volume(D_80119e7c.h.hi, D_80119e7c.h.lo);
        }
        if (D_80119e71 == 1) {
            i = 3;
            do {
                i--;
                if (D_80119ee4[i].f0 != 0) {
                    D_80119ee4[i].f0 = 0;
                    if (bgmseq_is_slot_playing(D_80119ee4[i].f2, 0) != 0) {
                        bgmseq_stop_slot(D_80119ee4[i].f2);
                    }
                }
            } while (i != 0);
            if (D_80119e72 == 0x18) {
                D_80119e7c.w = 0x007F007F;
                bgmseq_set_master_volume(D_80119e7c.h.hi, D_80119e7c.h.lo);
            }
            D_80119e70 = 2;
        }
        break;
    case 2:
        if (!(D_800c76b0.f19A3C & 0x02000000)) {
            bgmseq_stop_all_musyx(0);
        }
        D_80119e71 = 0;
        D_80119e70 = 0;
        break;
    }
}

void sndmgr_exec_bgm_cmd(u32 arg0) {
    extern void bgmseq_start_or_toggle(s8, s32, s32, s32);
    extern void bgmseq_fade_slot(s8, s32, s32);
    extern void bgmseq_stop_slot(s8);
    extern void bgmseq_set_slot_volume(s8, s16, s16);
    extern s16 bgmseq_is_slot_playing(s8, s32);
    extern S_800c76b0_u4 D_800c76b0;
    extern S_snd D_80119ee4[];

    u32 idx;
    u32 cmd;
    u32 sub;
    u32 val;

    if (D_800c76b0.f19A3C & 0x2000) {
        return;
    }
    idx = arg0 >> 28;
    cmd = (arg0 >> 24) & 0xF;
    sub = arg0 >> 16;
    val = arg0 >> 8;
    if (D_80119ee4[idx].f1 == 0xFF || D_80119ee4[idx].f2 == -1) {
        return;
    }
    switch ((u8)cmd) {
    case 0:
        break;
    case 1:
        bgmseq_set_slot_volume(D_80119ee4[idx].f2, D_80119ee4[idx].f4, D_80119ee4[idx].f4);
        if (D_80119d84 != 0) {
            bgmseq_start_or_toggle(D_80119ee4[idx].f2, 1, 1, 0);
        }
        D_80119ee4[idx].f0 = 1;
        break;
    case 2:
        if (D_80119ee4[idx].f0 != 0) {
            if (bgmseq_is_slot_playing(D_80119ee4[idx].f2, 0) != 0) {
                bgmseq_set_slot_volume(D_80119ee4[idx].f2, 0, 0);
                bgmseq_stop_slot(D_80119ee4[idx].f2);
            }
            D_80119ee4[idx].f0 = 2;
        }
        break;
    case 3:
        bgmseq_set_slot_volume(D_80119ee4[idx].f2, D_80119ee4[idx].f4, D_80119ee4[idx].f4);
        if (D_80119d84 != 0) {
            bgmseq_resume_slot(D_80119ee4[idx].f2);
        }
        D_80119ee4[idx].f0 = 1;
        break;
    case 4:
        bgmseq_set_slot_volume(D_80119ee4[idx].f2, 0, 0);
        bgmseq_pause_slot(D_80119ee4[idx].f2);
        D_80119ee4[idx].f0 = 4;
        break;
    case 5:
        bgmseq_fade_slot(D_80119ee4[idx].f2, 0x7F, 0x5A);
        D_80119ee4[idx].f0 = 0x32;
        break;
    }
    if ((u8)val != 0) {
        s8 v = (u8)val - 1;
        if ((u8)sub != 0) {
            if (D_8011a37c[(u8)idx].f14[(u8)sub - 1] != 0) {
                D_8011a37c[(u8)idx].f24[(u8)sub - 1] = v;
                bgmseq_apply_track_volumes(D_80119ee4[(u8)idx].f2);
            }
        } else {
            D_8011a37c[(u8)idx].f24[2] = v;
            D_8011a37c[(u8)idx].f24[1] = v;
            D_8011a37c[(u8)idx].f24[0] = v;
            bgmseq_apply_track_volumes(D_80119ee4[(u8)idx].f2);
        }
    }
}

void sndmgr_set_bank_param_be(u32 arg0) {
    s16 *p;
    u32 idx = D_80117118[(arg0 >> 24) - 1];
    p = &D_800e8b5c[idx];
    p += (arg0 >> 16) & 0xFF;
    *p = camutil_bswap16((s16)arg0);
}

void sndmgr_queue_sfx_3d(u32 arg0, s32 *arg1) {
    extern SndEntry *D_80119ecc[];

    extern s8 D_80119ea8[];
    extern SndSlot2 D_80119efc[];
    extern SndChan D_80119f2c[];

    u32 bank;
    u32 idx;
    u32 vol;
    SndEntry *ent;
    u32 ch;
    u32 cnt;
    u32 pri;
    u32 flag;
    u32 extra;
    u32 b0 = arg0 >> 24;

    if (D_80119ea8[b0] != -1) {
        bank = b0;
        ent = D_80119ecc[bank];
        idx = (arg0 >> 16) & 0xFF;
        ent += idx;
        vol = arg0 & 0xFF;
        if (ent->w != -1) {
            if (ent->b[0] & 0x80) {
                bank = ent->b[0] & 0x7F;
            }
            ch = ent->b[3] & 0x1F;
            extra = ent->b[2] >> 4;
            cnt = ent->b[3] >> 5;
            flag = ent->b[1] & 0x7F;
            pri = ent->b[2] & 0xF;
            if (!sndmgr_check_ch_priority(ch, pri)) {
                SndChan *sc;
                D_80119efc[ch].f_0x0 = pri & 7;
                D_80119efc[ch].f_0x1 = ch;
                sc = (SndChan *)((u32)(ch * sizeof(SndChan)) + (u32)D_80119f2c);
                sc->f_0x1 = idx;
                sc->f_0x0 = 1;
                sc->f_0x4 = bank;
                sc->f_0x6 = flag;
                sc->f_0x8 = extra;
                if (arg1 != 0) {
                    sc->f_0x14 = (f32)arg1[0];
                    sc->f_0x18 = (f32)arg1[1];
                    sc->f_0x1C = (f32)arg1[2];
                }
                sc->f_0x12 = vol;
                if (D_8011a28e != 0) {
                    sc->f_0x20 = 1;
                } else {
                    sc->f_0x20 = 0;
                }
                while (cnt != 0) {
                    cnt--;
                    ch++;
                    D_80119efc[ch].f_0x0 = pri & 7;
                    D_80119efc[ch].f_0x1 = ch;
                    D_80119f2c[ch].f_0x1 = idx;
                    D_80119f2c[ch].f_0x0 = 1;
                    extra++;
                    D_80119f2c[ch].f_0x4 = bank;
                    D_80119f2c[ch].f_0x6 = flag;
                    D_80119f2c[ch].f_0x8 = extra;
                    if (D_8011a28e != 0) {
                        D_80119f2c[ch].f_0x20 = 1;
                    } else {
                        D_80119f2c[ch].f_0x20 = 0;
                    }
                    if (arg1 != 0) {
                        D_80119f2c[ch].f_0x14 = (f32)arg1[0];
                        D_80119f2c[ch].f_0x18 = (f32)arg1[1];
                        D_80119f2c[ch].f_0x1C = (f32)arg1[2];
                    }
                    D_80119f2c[ch].f_0x12 = vol;
                }
            }
        }
    }
}

void sndmgr_queue_actor_sfx(u8 arg0, Obj *arg1) {
    extern SndSlot D_80119efc[];
    extern SndCh D_80119f2c[];

    SndEntry *p;
    s32 ch;
    s32 pri;
    s32 vol;
    u32 pan;
    u32 cnt;
    u32 attr;

    if (arg1->f00 & 0x2000) {
        arg0 += 0x10;
    }
    vol = 3;
    if (D_80119ed8 == 0) {
        return;
    }
    p = &D_80119ed8[arg0];
    if (p->w == -1) {
        return;
    }
    if (D_80119eab == -1) {
        return;
    }
    if (p->b[0] & 0x80) {
        vol = p->b[0] & 0x7F;
    }
    ch = p->b[3] & 0x1F;
    pri = p->b[2] & 0xF;
    if (sndmgr_check_ch_priority(ch, pri) != 0) {
        return;
    }
    attr = p->b[1];
    pan = p->b[2];
    cnt = p->b[3];
    D_80119efc[ch].f00 = pri & 7;
    D_80119efc[ch].f01 = ch;
    {
        SndCh *c = (SndCh *)((u32)(ch * 0x24) + (u32)D_80119f2c);
        c->f00 = 1;
        c->f01 = arg0;
        c->f04 = vol;
        pan >>= 4;
        cnt >>= 5;
        attr &= 0x7F;
        c->f06 = attr;
        c->f08 = pan;
        c->f14 = (f32)arg1->f28;
        c->f18 = (f32)arg1->f2C;
        c->f1C = (f32)arg1->f30;
        c->f12 = 1;
        if (D_8011a28e != 0) {
            c->f20 = 1;
        } else {
            c->f20 = 0;
        }
    }
    while (cnt != 0) {
        cnt--;
        ch++;
        D_80119efc[ch].f00 = pri & 7;
        D_80119efc[ch].f01 = ch;
        pan++;
        if (D_8011a28e != 0) {
            D_80119f2c[ch].f20 = 1;
        } else {
            D_80119f2c[ch].f20 = 0;
        }
        D_80119f2c[ch].f01 = arg0;
        D_80119f2c[ch].f00 = 1;
        D_80119f2c[ch].f04 = vol;
        D_80119f2c[ch].f06 = attr;
        D_80119f2c[ch].f08 = pan;
        D_80119f2c[ch].f14 = (f32)arg1->f28;
        D_80119f2c[ch].f18 = (f32)arg1->f2C;
        D_80119f2c[ch].f1C = (f32)arg1->f30;
        D_80119f2c[ch].f12 = 1;
    }
    if (((u32)arg1 << 1) & 1U) {
        ((void (*)(u32, u32, u32))sndmgr_check_ch_priority)(pan, cnt, attr);
        pri = arg1->f00;
        arg1->f28 = pri;
    }
}

void sndmgr_play_footstep_sfx(u16 arg0, u16 arg1, Obj_u8 *arg2) {
    extern GlobalC76B0 D_800c76b0;
    extern s8 D_80119ea8[];
    extern SndMap D_80119efc[];
    extern SndSlot_u8 D_80119f2c[];

    SVECTOR sp10;
    s16 sp1E;
    Part *p;
    s32 ch;
    SndEntry_u8 *tbl;
    s32 fp;
    s32 prio;
    SndSlot_u8 *slot;

    if (arg2->f08 == 0xD) {
        tbl = D_80119edc;
        fp = 4;
        ch = (arg1 != 4);
        sp1E = 0xB;
    } else {
        fp = 2;
        sp1E = flr_get_footstep_type_at(arg2->f28, arg2->f30, arg2->f1A2);
        tbl = D_80119ed4;
        if (arg2->f08 >= 0x10) {
            ch = (arg1 == 4) ? 2 : 3;
        } else {
            ch = (arg1 != 4);
        }
    }

    if (arg2->f1A8 != 0) {
        tbl = D_80119ed4;
        p = arg2->f234;
        p++;
        sp10.vy = arg2->f1A8 - p->f52;
        fp = 2;
        sp1E = 0x1A;
        if (arg1 == 4) {
            sp10.vz = -0xA0;
        } else {
            sp10.vz = 0xA0;
        }
        if (arg2->f08 == 0xF) {
            if (sp10.vy < 500) {
                s32 one = 1;
                if (arg0 == 0) {
                    pad_rumble_add_ramp(one, 0x82, 0x64, 0);
                    pad_rumble_add_ramp(9, 0x55, 0xA, one);
                }
                if (arg0 == one) {
                    pad_rumble_add_ramp(3, 0x32, 0x64, 0);
                    pad_rumble_add_ramp(5, 0x55, 0, 3);
                }
            }
            sp10.vy += 0x64;
            if (arg0 == 0) {
                sp10.vx = 0x64;
                esp_spawn_basic(0x1A000E00, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                esp_spawn_basic(0x1A000C00, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                esp_spawn_basic(0x1A000C00, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
            if (arg0 == 1) {
                sp10.vx = 0x12C;
                esp_spawn_basic(0x1A001200, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                esp_spawn_basic(0x1A000E00, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                esp_spawn_basic(0x1A000E00, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
        } else {
            if (sp10.vy < 1200 && arg2->f08 < 0x10) {
                if (arg0 == 0) {
                    pad_rumble_add_ramp(1, 0x82, 0x64, 0);
                    pad_rumble_add_ramp(9, 0x55, 0xA, 1);
                }
                if (arg0 == 1) {
                    pad_rumble_add_ramp(3, 0x32, 0x64, 0);
                    pad_rumble_add_ramp(5, 0x55, 0xA, 3);
                }
            }
            if (arg0 == 0) {
                sp10.vx = 0xC8;
                esp_spawn_basic(0x1A000E00, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                esp_spawn_basic(0x1A000C00, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                esp_spawn_basic(0x1A000C00, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
            if (arg0 == 1) {
                sp10.vx = 0x258;
                esp_spawn_basic(0x1A001600, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                esp_spawn_basic(0x1A001100, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                esp_spawn_basic(0x1A001100, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
        }
    }

    {
        s32 idx = sp1E & 0x7F;
        if (arg2->f280 != 0) {
            arg0 = 6;
        } else {
            arg0 += idx;
        }
    }

    tbl += arg0;
    if (tbl->w == -1) {
        return;
    }
    if (D_80119ea8[fp] == -1) {
        return;
    }

    prio = tbl->b.b2 & 0xF;
    prio--;
    if (sndmgr_check_ch_priority(ch, (u8)prio) != 0) {
        ch = 0x17;
    }

    {
        u32 v6 = tbl->b.b1 & 0x7F;
        u32 v8 = tbl->b.b2 >> 4;
        D_80119efc[ch].f00 = prio & 7;
        D_80119efc[ch].f01 = ch;

        slot = &D_80119f2c[ch];
        if (D_8011a28e != 0) {
            slot->f20 = 1;
        } else {
            slot->f20 = 0;
        }
        slot->f01 = arg0;
        slot->f00 = 1;
        slot->f04 = fp;
        slot->f06 = v6;
        slot->f08 = v8;
    }
    slot->f14 = (f32)arg2->f28;
    slot->f18 = (f32)arg2->f2C;
    slot->f1C = (f32)arg2->f30;
    slot->f12 = 1;
}

static inline Slot24 *slot_end(Slot24 *base) { return base + 24; }

static inline Pair2 *pair_end(Pair2 *base) { return base + 24; }

void sndmgr_flush_sfx_queue(void) {
    extern u16 *D_8011a294[];

    extern Pair2 D_80119efc[24];
    extern Slot24 D_80119f2c[24];

    Slot24 *q = slot_end(D_80119f2c);
    s32 i = 24;

    do {
        u8 ch;
        q--;
        i--;
        ch = D_80119efc[i].f01;
        if (q->f00 != 0) {
            if (D_80119e73 != 0) {
                s16 bank = q->f04;
                u16 *tbl = D_8011a294[bank];
                if (tbl != 0) {
                    u8 idx = q->f01;
                    u16 snd = tbl[idx];
                    if (ch < 16) {
                        if (q->f12 != 0) {
                            D_8011a2b0[ch] = func_800aa940(0, q->f14, q->f14, 40000.0f, 0, 0, snd, 0x7F, (D_80119e73 * 0x1F) / 100);
                        } else {
                            D_8011a2b0[ch] = func_800b2298(snd, 0xFF, 0x3F);
                        }
                        if (q->f04 != 0 && q->f04 != 4) {
                            if (D_8011a2b0[ch] != -1 && q->f20 != 0) {
                                func_800b1db8(D_8011a2b0[ch], D_80119e4c[3]);
                            }
                        }
                        q->f00 = 0;
                    } else if (bank == 2 && idx == 0) {
                        func_800b2528(D_8011a2b0[ch], ((u32)((16 - q->f00) * 0x2FA)) / 100U);
                        q->f00++;
                        if (q->f00 == 16) {
                            q->f00 = 0;
                        }
                        D_80119efc[i].f00 = 0;
                    } else {
                        if (func_800b230c(D_8011a2b0[ch]) != -1) {
                            func_800b2344(D_8011a2b0[ch]);
                        }
                        if (q->f12 != 0) {
                            D_8011a2b0[ch] = func_800aa940(0, q->f14, q->f14, 40000.0f, 0, 0, snd, 0x7F, (D_80119e73 * 0x1F) / 100);
                        } else {
                            D_8011a2b0[ch] = func_800b2298(snd, 0xFF, 0x3F);
                        }
                        if (q->f04 != 0 && q->f04 != 4) {
                            if (D_8011a2b0[ch] != -1 && q->f20 != 0) {
                                func_800b1db8(D_8011a2b0[ch], D_80119e4c[3]);
                            }
                        }
                        q->f00 = 0;
                    }
                }
            } else {
                q->f00 = 0;
            }
        }
        if (&D_80119efc[i] < ((Pair2 *)((u32)D_80119efc | (((u32)D_80119efc << 1) & 1U)) + 22) || func_800b230c(D_8011a2b0[ch]) == -1) {
            D_80119efc[i].f00 = 0;
        }
    } while (i != 0);
    sndmgr_update_bgm_fade();
}

u8 sndmgr_check_ch_priority(u8 arg0, s32 arg1) {
    extern Entry D_80119efc[];

    u8 val = D_80119efc[arg0].unk0;
    u32 bits = arg1 & 7;
    if (bits < val) {
        return 1;
    }
    if (val == bits && (arg1 & 8)) {
        return 1;
    }
    return 0;
}

s32 sndmgr_atan2_angle(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;
    s32 ang;

    if (dx != 0) {
        ang = gte_ratan((dy << 0xC) / dx);
        if (dx < 0) {
            return (0x800 - ang) & 0xFFF;
        }
        return (0x1000 - ang) & 0xFFF;
    }
    if (dy <= 0) {
        return 0x400;
    }
    return 0xC00;
}

void sndmgr_set_bgm_paused(s32 arg0) {
    extern Entry8 D_80119ee4[3];
    extern void bgmseq_set_slot_volume(s8, s16, s16);
    extern s16 bgmseq_is_slot_playing(s8, s32);

    s32 i = 3;

    do {
        i--;
        if (arg0 != 0) {
            if (D_80119ee4[i].f0 == 5) {
                bgmseq_set_slot_volume(D_80119ee4[i].f2, D_80119ee4[i].f4, D_80119ee4[i].f4);
                if (D_80119d84 != 0) {
                    bgmseq_resume_slot(D_80119ee4[i].f2);
                }
                D_80119ee4[i].f0 = 1;
            }
        } else {
            if (D_80119ee4[i].f0 == 1 && bgmseq_is_slot_playing(D_80119ee4[i].f2, 0) != 0) {
                bgmseq_set_slot_volume(D_80119ee4[i].f2, 0, 0);
                bgmseq_pause_slot(D_80119ee4[i].f2);
                D_80119ee4[i].f0 = 5;
            }
        }
    } while (i != 0);
}

void sndmgr_load_door_edh_bank(void) {
    extern s32 D_800c52dc;
    extern S_800c76b0_u1 D_800c76b0;
    extern s8 D_80119ea8;
    extern s32 D_80119ecc;
    extern s32 *D_8011a294;
    extern s8 se_bank_push_group(s32, s32, s32);

    s32 buf;
    s32 idx;

    buf = (D_800c52dc + 0x300F) & ~0xF;
    idx = D_800c76b0.f_184a8->fC;
    if (D_80119ea8 >= 0) {
        se_bank_remove_group(0, 1);
        D_80119ea8 = -1;
        D_80119ecc = buf;
    }
    do {
        rom_archive_load_entry(D_80116000[idx], buf, 1, &D_800b9a68);
        D_80119ea8 = se_bank_push_group(D_8011614c[idx], 0, 1);
        D_8011a294 = &D_80116070[idx];
    } while (D_80119ea8 == -1);
    D_8011a378 = 1;
}

s32 sndmgr_is_main_bgm_muted_init(s32 arg0) {
    s32 i;
    for (i = 0; D_80119e50[i] != 0xFF; i++) {
        if (D_80119e50[i] == arg0) {
            return 1;
        }
    }
    return 0;
}

s32 sndmgr_is_sub_bgm_muted_init(s32 arg0) {
    s32 i;

    for (i = 0; D_80119e5c[i] != 0xFF; i++) {
        if (D_80119e5c[i] == arg0) {
            return 1;
        }
    }
    return 0;
}
