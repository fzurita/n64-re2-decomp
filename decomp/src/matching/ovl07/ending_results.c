/* Merged Pure-C TU: ovl07/ovl07_mod_01 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x1827C];
    void *f1827C;
    u8 pad18280[4];
    s32 f18284;
    u8 pad18288[0x17D4];
    s32 f19A5C;
    u8 pad19A60[0x14];
    s8 f19A74;
    s8 f19A75;
} GState;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
} ImgInfo;
typedef struct {
    u8 pad0[6];
    s8 f06;
    u8 pad7;
    s32 f08;
} ObjDF8;
typedef struct {
    s32 w[0x13B];
} Copy4EC;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25C];
        u16 f025C;
        u8 pad25E[0x17DE];
        u32 f1A3C;
        u8 pad1A40[0x1C];
        u32 f1A5C;
    } s18000;
} GameState;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    s16 f6;
} Struct9EE4;
typedef struct {
    u8 f0;
    u8 pad[11];
} Struct1AAC;
typedef struct {
    s32 w[315];
} Copy1260;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02;
    u8 f03;
    u16 f04;
    u16 f06;
    u32 f08;
} SlotC;
typedef struct {
    u16 tpage;
    u16 clut;
    u8 u;
    u8 v;
    u8 uw;
    u8 vh;
    u8 w;
    u8 h;
} GlyphA;
typedef struct {
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 code;
        } c;
    } color;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    u16 pad1A;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    u16 pad22;
    u32 tex;
} PolyFT4;
typedef struct {
    u8 pad0[0x204];
    s32 f204;
} Ovl07Disp;
typedef struct {
    u16 v[10];
} Arr10;
typedef struct {
    u16 f00;
    u16 f02;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
} EntryA;
typedef struct {
    u8 pad00[0x9C];
    u8 f9C;
    u8 pad9D[7];
    u32 fA4;
} State1AAC;
typedef struct {
    union {
        u32 w;
        struct { u8 r, g, b, code; } c;
    } f00;
    s16 x0, y0;
    u8 u0, v0;
    s16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    s16 pad1A;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad22;
    s32 f24;
} PolyFT4_u7;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
} OtStruct;
typedef struct {
    u16 a[5];
} RankTable;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x534];
        s32 f534;
        u8 pad538[0x1524];
        u32 f1A5C;
    } s18000;
    u8 pad19A60[0x65A0];
    struct {
        u8 pad00[0x1480];
        s32 f1480;
    } s20000;
} GameState_u9;
typedef struct {
    u8 pad00[0x1E];
    u16 f1E;
    u16 f20;
} Ovl07Stat;
typedef struct {
    u8 pad00[0x170];
    struct {
        u8 pad00[0x156];
        u8 f156;
    } f170;
} Ovl07Save;
typedef struct {
    u8 id;
    u8 qty;
    u8 pad[2];
} Slot;
typedef struct {
    u8 pad00[0x398];
    Slot inv[11];
    Slot box[64];
} Ovl07Dat;

extern void (*ovl07_D_80171860[])(void);
extern u8 ovl07_D_80171dd9;
extern s32 D_800c52d8;
extern s32 D_800e90f8;
extern u8 D_800e9174[];
extern u8 ovl07_D_80171770[];
extern ImgInfo ovl07_D_80171d68;
extern ImgInfo ovl07_D_80171d84;
extern ImgInfo ovl07_D_80171da0;
extern ImgInfo ovl07_D_80171dbc;
extern s8 ovl07_D_80171dda;
extern u16 ovl07_D_80171df4;
extern ObjDF8 ovl07_D_80171df8;
extern s16 D_800e9184;
extern s32 D_8010b6f8;
extern u8 D_80119e70;
extern u16 *D_80119ea0;
extern Struct9EE4 D_80119ee4[];
extern u8 ovl07_D_80171dd8;
extern u32 ovl07_D_80171df0;
extern u8 ovl07_D_80171b48;
extern u8 ovl07_D_80171c20[];
extern Arr10 ovl07_D_801717cc;
extern Arr10 ovl07_D_801717e0;
extern RankTable ovl07_D_801717f4;
extern s32 ovl07_D_80171b8c;
extern s32 ovl07_D_80171b98;
extern s32 ovl07_D_80171ba4;
extern u8 ovl07_D_80171de1;
extern u8 ovl07_D_80171de2;
extern u8 ovl07_D_80171de3;
extern u8 ovl07_D_80171de4;
extern u8 ovl07_D_80171ea1;
extern Ovl07Save ovl07_D_80172098;

extern s32 rom_archive_load_entry(s32, s32, s32, void *);
extern void main_queue_video_mode(s32);
extern void gfx_cam_set_projection(s32);
extern s32 prim_load_rom_tex(s32, ImgInfo *, s32, s32);
extern void pad_ctrl_set_repeat_config(s32, s32);
extern void bgm_ctrl_load_room_se_bank(s32);
extern void sndmgr_fade_out_bgm(s32, s32);
extern s32 main_reset_global_game_state();
extern s32 mode_ovl_load_and_chain();
extern s32 fade_start_channel();
extern s32 fade_is_channel_done();
extern void mode_ovl_load_and_spawn(s32, s32);
extern void sndmgr_load_main_bgm(void);
extern void sndmgr_load_sub_bgm(void);
extern void sndmgr_exec_bgm_cmd(u32);
extern u32 sram_read_header_word(s32);
extern void sram_write_header_word(s32, u32);
extern void fmvplay_start_movie(s32);
extern void ending_prep_next_scenario_save(void);
extern void ending_load_backdrop(s32);
extern void ending_set_fade_level(s32, s32, s32, s32);
extern void ending_run_credits_scroll(void);
extern void prim_reset_rdp_cache(void);
extern s32 n64_sched_wait_retrace(s32);
extern void bitflag_set(void *, u32);
extern s32 bitflag_test(void *, u32);
void ending_init(void);
void ending_draw_result_labels(void);
void ending_draw_clear_stats(void);
void ending_set_label_flags(u32 arg0, s8 arg1, u8 arg2);
void ending_calc_rank_and_unlocks(void);
s32 ending_find_unlocked_weapon(u8 arg0);

void ending_main(void) {
    extern s32 task_sleep();

    ending_init();
    do {
        ovl07_D_80171860[ovl07_D_80171dd9]();
        ending_draw_result_labels();
        task_sleep(1);
    } while (1);
}

void ending_init(void) {
    extern void fade_set_bg_clear_mode(s32, s32);
    extern GState D_800c76b0;
    extern Copy4EC D_800e8b30;
    extern s8 ovl07_D_80171ddb;
    extern s16 ovl07_D_80171ddc;
    extern s8 ovl07_D_80171dde;
    extern s8 ovl07_D_80171ddf;
    extern s8 ovl07_D_80171de0;
    extern s32 ovl07_D_80171de8;
    extern s32 ovl07_D_80171dec;
    extern Copy4EC ovl07_D_80171e80;

    s32 pad[4];
    s32 sz;

    main_queue_video_mode(0);
    sndmgr_fade_out_bgm(0xB4, 0x18);
    D_800e90f8 = 1;
    D_800c76b0.f19A5C &= ~0x10;
    fade_set_bg_clear_mode(2, 1);
    D_800e9174[0xF] = 0;
    pad_ctrl_set_repeat_config(0xF01C, 0x803);
    gfx_cam_set_projection(0xC8);
    D_800e9174[0xE] = 0;
    ovl07_D_80171dda = 0;
    D_800c76b0.f18284 = (D_800c52d8 + 0x10007) & ~7;
    D_800c76b0.f18284 = (prim_load_rom_tex(D_800c76b0.f18284, &ovl07_D_80171d68, 0x15BE, 1) + 7) & ~7;
    D_800c76b0.f18284 = (prim_load_rom_tex(D_800c76b0.f18284, &ovl07_D_80171d84, 0x15BF, 1) + 7) & ~7;
    D_800c76b0.f18284 = (prim_load_rom_tex(D_800c76b0.f18284, &ovl07_D_80171da0, 0x15C0, 1) + 7) & ~7;
    D_800c76b0.f18284 = (prim_load_rom_tex(D_800c76b0.f18284, &ovl07_D_80171dbc, 0x15C1, 1) + 7) & ~7;
    {
        s32 p = ovl07_D_80171d68.f18;
        D_800c76b0.f18284 = (D_800c76b0.f18284 + 7) & ~7;
        D_800c76b0.f19A75 = 0x10;
        D_800c76b0.f19A74 = 8;
        ovl07_D_80171dbc.f18 = p;
        ovl07_D_80171da0.f18 = p;
        ovl07_D_80171d84.f18 = p;
    }
    sz = rom_archive_load_entry(0x758, D_800c76b0.f18284, 1, ovl07_D_80171770);
    ovl07_D_80171df8.f06 = 0;
    D_800c76b0.f1827C = &ovl07_D_80171df8;
    {
        s32 cur = D_800c76b0.f18284;
        ovl07_D_80171df8.f08 = cur;
        cur += sz;
        D_800c76b0.f18284 = cur;
        bgm_ctrl_load_room_se_bank(cur);
    }
    ovl07_D_80171dd9 = 1;
    if (D_800c76b0.f19A5C & 0x02000000) {
        ovl07_D_80171ddb = 0x11;
    } else {
        ovl07_D_80171ddb = 0;
    }
    ovl07_D_80171de8 = 0;
    ovl07_D_80171df4 = 0x2000;
    ovl07_D_80171dec = 0;
    ovl07_D_80171e80 = D_800e8b30;
    ovl07_D_80171ddc = 0;
    ovl07_D_80171dde = 0;
    ovl07_D_80171ddf = 0;
    ovl07_D_80171de0 = 0;
    ending_calc_rank_and_unlocks();
}

void ending_exit_to_title(void) {
    extern s32 fade_set_bg_clear_mode();
    extern s32 task_sleep();

    s32 var_s0;

    var_s0 = 60;
    do {
        var_s0 -= 1;
        fade_set_bg_clear_mode(2, 1);
        task_sleep(1);
    } while (var_s0 != 0);
    main_reset_global_game_state();
    fade_set_bg_clear_mode(2, 1);
    mode_ovl_load_and_chain(1);
}

void ending_state_fade_in(void) {
    extern s32 fade_set_bg_clear_mode();
    extern s32 ovl07_D_80171dec;

    u16 temp_v0;

    if (*(u16 *)((s32)&ovl07_D_80171df4) & 1) {
        if (fade_is_channel_done(0) != 0) {
            *(s8 *)((s32)&ovl07_D_80171dd9) = 1;
            *(u16 *)((s32)&ovl07_D_80171df4) ^= 1;
        }
    } else {
        fade_start_channel(0x200, -0x100, 7, 1);
        (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 0;
        temp_v0 = *(u16 *)((s32)&ovl07_D_80171df4) | 1;
        *(u16 *)((s32)&ovl07_D_80171df4) = temp_v0;
        if (temp_v0 & 0x800) {
            fade_set_bg_clear_mode(0, 0);
            *(u16 *)((s32)&ovl07_D_80171df4) ^= 0x800;
        } else {
            fade_set_bg_clear_mode(2, 1);
        }
        if ((*(u16 *)((void *)((s32)&ovl07_D_80171df4))) & 0x1000) {
            ending_set_label_flags(*(s32 *)((s32)&ovl07_D_80171dec), 1, 0);
            *(s32 *)((s32)&ovl07_D_80171dec) = 0;
            (*(u16 *)((void *)((s32)&ovl07_D_80171df4))) = (u16) ((*(u16 *)((void *)((s32)&ovl07_D_80171df4))) ^ 0x1000);
        }
    }
}

void ending_state_fade_out(void) {
    extern s32 fade_set_bg_clear_mode();

    u16 temp_a0;
    u16 temp_v1;
    u16 temp_v1_2;

    temp_a0 = *(u16 *)((s32)&ovl07_D_80171df4);
    if (temp_a0 & 2) {
        if ((D_800e9184 < 0) || (D_800e9184 == 0x7FFF)) {
            temp_v1 = temp_a0 ^ 2;
            *(u16 *)((s32)&ovl07_D_80171df4) = temp_v1;
            if (temp_v1 & 4) {
                *(u16 *)((s32)&ovl07_D_80171df4) = temp_a0 ^ 6;
                *(s8 *)((s32)&ovl07_D_80171dd9) = 3;
            } else if (temp_v1 & 8) {
                *(u16 *)((s32)&ovl07_D_80171df4) = temp_a0 ^ 0xA;
                (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 1;
            } else {
                (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 0;
            }
            temp_v1_2 = (*(u16 *)((void *)((s32)&ovl07_D_80171df4)));
            if (temp_v1_2 & 0x2000) {
                (*(u16 *)((void *)((s32)&ovl07_D_80171df4))) = (u16) (temp_v1_2 ^ 0x2000);
                ending_set_label_flags(-1, 0, 1);
            }
            fade_set_bg_clear_mode(2, 1);
        }
    } else {
        fade_start_channel(0x200, 0x100, 7, 1);
        (*(s8 *)((void *)((s32)&ovl07_D_80171dd9))) = 2;
        *(u16 *)((s32)&ovl07_D_80171df4) |= 2;
    }
}

void ending_state_sequence(void) {
    extern void task_sleep(s32);
    extern GameState D_800c76b0;
    extern Copy1260 D_800e8b30;
    extern Struct1AAC ovl07_D_80171aac[];
    extern u8 ovl07_D_80171ddb;
    extern u16 ovl07_D_80171ddc;
    extern u32 ovl07_D_80171de8;
    extern u32 ovl07_D_80171dec;
    extern Copy1260 ovl07_D_80171e80;

    s16 sp10[2] = { 600, 1200 };
    u16 sp18;

    switch (ovl07_D_80171ddb) {
    case 0:
        if (D_80119e70 == 0) {
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                fmvplay_start_movie(0xE);
            }
            sp18 = 0x26FF;
            D_80119ea0 = &sp18;
            D_80119ee4[0].f1 = 0;
            D_80119ee4[0].f4 = 100;
            D_80119ee4[0].f6 = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            ovl07_D_80171ddb = 1;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 1:
        if (ovl07_D_80171de8 == 300) {
            ending_run_credits_scroll();
            ovl07_D_80171ddb = 3;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 2:
        break;
    case 3:
        if (!(D_800c76b0.s18000.f1A3C & 0x200)) {
            if (!(D_800c76b0.s18000.f1A5C & 0x40000000)) {
                ovl07_D_80171df4 |= 0x800;
                sndmgr_fade_out_bgm(180, 24);
            }
            ovl07_D_80171ddb = 4;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 4:
        if (D_80119e70 == 0) {
            if (!(D_800c76b0.s18000.f1A5C & 0x40000000)) {
                sp18 = 0xFFFF;
                D_80119ea0 = &sp18;
                D_80119ee4[0].f1 = 0;
                D_80119ee4[0].f4 = 100;
                D_80119ee4[0].f6 = 100;
                sndmgr_load_main_bgm();
            }
            if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                ending_load_backdrop(1);
            } else {
                ending_load_backdrop(0);
            }
            ending_set_fade_level(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ending_state_fade_in();
            sp18 = 0x26FF;
            D_80119ea0 = &sp18;
            D_80119ee4[0].f1 = 0;
            D_80119ee4[0].f4 = 100;
            D_80119ee4[0].f6 = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            ovl07_D_80171ddb = 5;
            ovl07_D_80171de8 = 0;
            ovl07_D_80171dd8 = 0;
        }
        break;
    case 5:
        if (D_800c76b0.s18000.f025C & 0x800) {
            if (ovl07_D_80171de8 < 300U) {
                if (ovl07_D_80171dd8 == 0) {
                    ovl07_D_80171de8 = 480;
                }
            } else {
                if (ovl07_D_80171dd8 == 0) {
                    ovl07_D_80171de8 = 480;
                }
                if (ovl07_D_80171dd8 == 1) {
                    ovl07_D_80171de8 = 1201;
                }
            }
        }
        if (ovl07_D_80171de8 == 480 && ovl07_D_80171dd8 == 0) {
            ovl07_D_80171aac[ovl07_D_80171ddc + 4].f0 = 5;
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                    ovl07_D_80171aac[12].f0 = 5;
                } else {
                    ovl07_D_80171aac[11].f0 = 5;
                }
            } else {
                if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                    ovl07_D_80171aac[10].f0 = 5;
                } else {
                    ovl07_D_80171aac[9].f0 = 5;
                }
            }
            ending_set_label_flags(0x0003E000, 5, 0);
            ovl07_D_80171df0 = 0x10101000;
            ovl07_D_80171dd8 = 1;
            ovl07_D_80171de8 = 0;
        }
        if (ovl07_D_80171de8 >= 1201U) {
            if (ovl07_D_80171df4 & 0x80) {
                ovl07_D_80171df4 |= 0x3000;
                ovl07_D_80171dec = 0x01BC0000;
                ovl07_D_80171ddb = 6;
            } else {
                sndmgr_fade_out_bgm(180, 24);
                ovl07_D_80171ddb = 7;
                ovl07_D_80171df4 |= 0x2008;
            }
            ending_state_fade_out();
            ovl07_D_80171de8 = 0;
        }
        break;
    case 6:
        if (ovl07_D_80171de8 >= 301U && (D_800c76b0.s18000.f025C & 0x800)) {
            ovl07_D_80171de8 = 901;
        }
        if (ovl07_D_80171de8 >= 901U) {
            sndmgr_fade_out_bgm(180, 24);
            ovl07_D_80171df4 |= 0x2008;
            ending_state_fade_out();
            ovl07_D_80171ddb = 7;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 7:
        if (D_80119e70 == 0) {
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                s32 id = D_8010b6f8;
                D_800c76b0.s18000.f1A5C &= ~0x40000000;
                sram_write_header_word(D_8010b6f8, sram_read_header_word(id) | 1);
            } else {
                D_800c76b0.s18000.f1A5C |= 0x40000000;
            }
            if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                D_800c76b0.s18000.f1A5C &= ~0x80000000U;
            } else {
                D_800c76b0.s18000.f1A5C |= 0x80000000U;
            }
            ending_prep_next_scenario_save();
            D_800c76b0.s18000.f1A3C &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            {
                u32 f = D_800c76b0.s18000.f1A5C;
                D_800c76b0.s18000.f1A5C = (f & 0x40000000) ? (f & ~0x40000000) : (f | 0x40000000);
            }
            if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                D_800c76b0.s18000.f1A5C &= ~0x80000000U;
            } else {
                D_800c76b0.s18000.f1A5C |= 0x80000000U;
            }
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                sp18 = 0xFFFF;
                D_80119ea0 = &sp18;
                D_80119ee4[0].f1 = 0;
                D_80119ee4[0].f4 = 100;
                D_80119ee4[0].f6 = 100;
                sndmgr_load_main_bgm();
                sp18 = 0xFF33;
                D_80119ea0 = &sp18;
                D_80119ee4[1].f1 = 0;
                D_80119ee4[1].f4 = 100;
                D_80119ee4[1].f6 = 100;
                D_80119ee4[2].f1 = 0;
                D_80119ee4[2].f4 = 100;
                D_80119ee4[2].f6 = 100;
                sndmgr_load_main_bgm();
                sndmgr_load_sub_bgm();
                ovl07_D_80171ddb = 8;
                ovl07_D_80171de8 = 0;
            } else {
                ending_exit_to_title();
            }
        }
        break;
    case 8:
        if (ovl07_D_80171df4 & 0x100) {
            ending_load_backdrop(2);
            ending_set_fade_level(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(0x11000000);
            ovl07_D_80171ddb = 9;
        } else {
            ovl07_D_80171ddb = 11;
        }
        ovl07_D_80171de8 = 0;
        ovl07_D_80171dd8 = 1;
        break;
    case 9:
        if ((D_800c76b0.s18000.f025C & 0x800) && ovl07_D_80171de8 >= 181U && ovl07_D_80171dd8 == 1) {
            ovl07_D_80171de8 = 341;
        }
        if (ovl07_D_80171de8 == 40 && ovl07_D_80171dd8 == 0) {
            ending_set_label_flags(0x02000000, 1, 0);
            ovl07_D_80171dd8 = 1;
        }
        if (ovl07_D_80171de8 >= 341U) {
            ending_set_label_flags(0x02000000, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ending_state_fade_out();
            ovl07_D_80171ddb = 10;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 10:
        if (ovl07_D_80171de8 == 60) {
            D_800e8b30 = ovl07_D_80171e80;
            D_800c76b0.s18000.f1A3C |= 8;
            ending_prep_next_scenario_save();
            D_800c76b0.s18000.f1A3C &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            ovl07_D_80171ddb = 11;
            ovl07_D_80171de8 = 0;
            D_800c76b0.s18000.f1A3C &= ~8;
        }
        break;
    case 11:
        if (ovl07_D_80171df4 & 0x200) {
            ending_load_backdrop(4);
            ending_set_fade_level(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(0x11000000);
            ovl07_D_80171ddb = 12;
        } else {
            ovl07_D_80171ddb = 14;
        }
        ovl07_D_80171de8 = 0;
        ovl07_D_80171dd8 = 1;
        break;
    case 12:
        if ((D_800c76b0.s18000.f025C & 0x800) && ovl07_D_80171de8 >= 181U && ovl07_D_80171dd8 == 1) {
            ovl07_D_80171de8 = 341;
        }
        if (ovl07_D_80171de8 == 40 && ovl07_D_80171dd8 == 0) {
            ending_set_label_flags(0x04000000, 1, 0);
            ovl07_D_80171dd8 = 1;
            ovl07_D_80171de8 = 0;
        }
        if (ovl07_D_80171de8 >= 341U) {
            ending_set_label_flags(0x04000000, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ending_state_fade_out();
            ovl07_D_80171ddb = 13;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 13:
        if (ovl07_D_80171de8 == 60) {
            D_800e8b30 = ovl07_D_80171e80;
            D_800c76b0.s18000.f1A3C |= 9;
            ending_prep_next_scenario_save();
            D_800c76b0.s18000.f1A3C &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            ovl07_D_80171ddb = 14;
            ovl07_D_80171de8 = 0;
            D_800c76b0.s18000.f1A3C &= ~8;
            D_800c76b0.s18000.f1A3C &= ~1;
        }
        break;
    case 14:
        if (ovl07_D_80171df4 & 0x400) {
            ending_load_backdrop(3);
            ending_set_fade_level(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(0x21000000);
            ovl07_D_80171ddb = 15;
            ovl07_D_80171de8 = 0;
            ovl07_D_80171dd8 = 1;
        } else {
            ending_exit_to_title();
        }
        break;
    case 15:
        if (ovl07_D_80171de8 == 40 && ovl07_D_80171dd8 == 0) {
            ending_set_label_flags(0x08000000, 5, 0);
        }
        if (ovl07_D_80171de8 == 60) {
            ending_set_label_flags(0x20000000, 1, 0);
        }
        if (ovl07_D_80171de8 == 240) {
            ending_set_label_flags(0x28000000, 0, 0);
            ending_set_label_flags(0x10000000, 5, 0);
        }
        if (ovl07_D_80171de8 == 260) {
            ending_set_label_flags(0x40000000, 1, 0);
        }
        if (ovl07_D_80171de8 >= 441U) {
            ending_set_label_flags(0x40000000, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ending_state_fade_out();
            ovl07_D_80171ddb = 16;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 16:
        if (ovl07_D_80171de8 == 30) {
            ending_set_label_flags(0x50000000, 0, 0);
            ending_exit_to_title();
        }
        break;
    case 17:
        if (D_80119e70 == 0) {
            sp18 = 0x30FF;
            D_80119ea0 = &sp18;
            D_80119ee4[0].f1 = 0;
            D_80119ee4[0].f4 = 100;
            D_80119ee4[0].f6 = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            ending_state_fade_in();
            ovl07_D_80171df0 = 0x10101000;
            ovl07_D_80171ddb = 18;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 18:
        if (ovl07_D_80171de8 == 180) {
            ending_set_label_flags(1, 5, 0);
        }
        if (ovl07_D_80171de8 == 200) {
            ending_set_label_flags(4, 1, 0);
        }
        if (ovl07_D_80171de8 == 500) {
            ending_set_label_flags(4, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ending_state_fade_out();
        }
        if (ovl07_D_80171de8 == 640) {
            ending_set_label_flags(2, 5, 0);
        }
        if (ovl07_D_80171de8 == 660) {
            ending_set_label_flags(8, 1, 0);
        }
        if (ovl07_D_80171de8 == 1060) {
            ending_set_label_flags(8, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ending_state_fade_out();
            sndmgr_fade_out_bgm(180, 24);
        }
        if (ovl07_D_80171de8 == 1200) {
            ending_exit_to_title();
        }
        break;
    }
    ovl07_D_80171de8++;
}

void ending_draw_result_labels(void) {
    extern s32 prim_draw_poly_ft4_quad(s32, PolyFT4 *, s32);
    extern Ovl07Disp D_800df6b0;
    extern GlyphA ovl07_D_80171870[];
    extern SlotC ovl07_D_80171aac[31];
    extern u32 ovl07_D_80171cc8[];

    PolyFT4 poly;
    PolyFT4 *p = &poly;
    SlotC *sp;
    u8 *txt;
    s32 i;
    s32 k;
    u32 col;
    u16 x, y;
    u16 tp_base = 0x80;
    GlyphA *g;

    p->pad1A = 0;
    sp = ovl07_D_80171aac;
    i = 31;
    do {
        i--;
        if (sp->f01 & 0x20) {
            sp->f00 = 0;
        }
        if (sp->f00 & 1) {
            txt = ovl07_D_80171c20;
            for (k = 0; sp->f03 != k; txt++) {
                if (*txt == 0xFF) {
                    k++;
                }
            }
            col = 0x2C;
            if (sp->f00 & 8) {
                col = 0x2E;
                sp->f08 -= ovl07_D_80171df0;
                if (sp->f08 > 0x80807FFFU) {
                    sp->f00 = 0;
                    sp->f08 = 0;
                }
            }
            if (sp->f00 & 4) {
                col = 0x2E;
                sp->f08 += ovl07_D_80171df0;
                if (sp->f08 > 0x80807FFFU) {
                    sp->f00 &= ~4;
                    sp->f08 = 0x80808000U;
                    col = 0x2C;
                }
            }
            col += sp->f08;
            x = sp->f04;
            y = sp->f06;
            while (*txt != 0xFF) {
                u8 u1, v1;
                s16 x1, y1;
                s32 w, h;
                s32 b;
                prim_reset_rdp_cache();
                g = &ovl07_D_80171870[*txt];
                w = g->w;
                h = g->h;
                u1 = g->u + g->uw;
                v1 = g->v + g->vh;
                p->color.word = col;
                x1 = x + w;
                y1 = y + h;
                b = p->color.c.b;
                if (b != 0) {
                    p->color.c.b = (b - 1) * 2;
                }
                p->x0 = x;
                p->y0 = y;
                p->u0 = g->u;
                p->v0 = g->v;
                p->clut = g->clut * 8;
                p->x1 = x1;
                p->y1 = y;
                p->u1 = u1;
                p->v1 = g->v;
                p->tpage = tp_base + g->tpage;
                txt++;
                p->x2 = x;
                p->y2 = y1;
                p->u2 = g->u;
                p->v2 = v1;
                p->x3 = x1;
                p->y3 = y1;
                p->u3 = u1;
                p->v3 = v1;
                p->tex = ovl07_D_80171cc8[(p->tpage - 0x88) >> 1];
                p->color.c.code = 4;
                D_800df6b0.f204 = prim_draw_poly_ft4_quad(D_800df6b0.f204, p, 0);
                x += g->w;
            }
        }
        sp++;
    } while (i != 0);
    if (ovl07_D_80171b48 & 1) {
        ending_draw_clear_stats();
    }
}

void ending_draw_clear_stats(void) {
    extern s32 prim_draw_poly_ft4_quad(s32, PolyFT4_u7 *, s32);
    extern OtStruct D_800df6b0;
    extern EntryA ovl07_D_80171870[];
    extern State1AAC ovl07_D_80171aac;
    extern s32 ovl07_D_80171cc8[];
    extern u8 ovl07_D_8017236c[];

    PolyFT4_u7 poly;
    Arr10 x_arr = ovl07_D_801717cc;
    Arr10 y_arr = ovl07_D_801717e0;
    PolyFT4_u7 *p = &poly;
    u32 color = ovl07_D_80171aac.fA4;
    s32 i;

    if (ovl07_D_80171aac.f9C & 0xC) {
        color |= 0x2E;
    } else {
        color |= 0x2C;
    }

    i = 10;
    p->pad1A = 0;
    do {
        EntryA *e;
        u8 u1, v1;
        s16 x1, y1;
        s32 b;

        i--;
        prim_reset_rdp_cache();
        e = &ovl07_D_80171870[ovl07_D_8017236c[i]];
        {
        u32 f8 = e->f08;
        u32 tx = x_arr.v[i];
        u32 f9 = e->f09;
        u32 ty = y_arr.v[i];
        u32 f4 = e->f04;
        u32 f6 = e->f06;
        u32 f5 = e->f05;
        u32 f7 = e->f07;
        p->f00.w = color;
        u1 = f4 + f6;
        v1 = f5 + f7;
        x1 = tx + f8;
        y1 = ty + f9;
        }
        b = p->f00.c.b;
        if (b != 0) {
            p->f00.c.b = (b - 1) * 2;
        }
        p->x0 = x_arr.v[i];
        p->y0 = y_arr.v[i];
        p->u0 = e->f04;
        p->v0 = e->f05;
        p->clut = e->f02 * 8;
        p->x1 = x1;
        p->y1 = y_arr.v[i];
        p->u1 = u1;
        p->v1 = e->f05;
        p->tpage = e->f00 + 0x80;
        p->x2 = x_arr.v[i];
        p->y2 = y1;
        p->u2 = e->f04;
        p->u3 = u1;
        p->v2 = v1;
        p->x3 = x1;
        p->y3 = y1;
        p->v3 = v1;
        p->f24 = ovl07_D_80171cc8[(p->tpage - 0x88) >> 1];
        p->f00.c.code = 4;
        D_800df6b0.f204 = prim_draw_poly_ft4_quad(D_800df6b0.f204, p, 0);
    } while (i != 0);
}

void ending_set_label_flags(u32 arg0, s8 arg1, u8 arg2) {
    extern s32 ovl07_D_80171aac;

    u32 var_a3;
    void *var_v1;

    var_v1 = (void *)((s32)&ovl07_D_80171aac);
    var_a3 = 0;
    do {
        if ((arg0 >> var_a3) & 1) {
            (*(s8 *)(var_v1)) = arg1;
        } else if (arg2) {
            (*(s8 *)(var_v1)) = 0;
        }
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x20) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a3 += 1;
        var_v1 += 0xC;
    } while (var_a3 < 0x1FU);
}

void ending_calc_rank_and_unlocks(void) {
    extern GameState_u9 D_800c76b0;
    extern u16 ovl07_D_80171ddc;
    extern u8 ovl07_D_80171dde;
    extern u8 ovl07_D_80171ddf;
    extern u8 ovl07_D_80171de0;
    extern Ovl07Stat ovl07_D_80171e80;
    extern s8 ovl07_D_8017236c[];

    RankTable tbl;
    GameState_u9 *gs;
    u32 elapsed;
    u32 limit;
    u32 i;

    tbl = ovl07_D_801717f4;
    gs = &D_800c76b0;
    {
        s32 tmp = gs->s20000.f1480 + n64_sched_wait_retrace(-1);
        elapsed = tmp - gs->s18000.f534;
    }
    ovl07_D_80171de1 = elapsed / 216000;
    if (ovl07_D_80171de1 != 0) {
        if (ovl07_D_80171de1 >= 99) {
            ovl07_D_8017236c[0] = 0x20;
            ovl07_D_8017236c[1] = 0x20;
        } else {
            ovl07_D_8017236c[0] = (ovl07_D_80171de1 / 10) + 0x17;
            ovl07_D_8017236c[1] = (ovl07_D_80171de1 % 10) + 0x17;
        }
    } else {
        ovl07_D_8017236c[0] = 0x17;
        ovl07_D_8017236c[1] = 0x17;
    }
    ovl07_D_8017236c[2] = 0x24;
    ovl07_D_8017236c[5] = 0x24;
    limit = elapsed % 216000;
    ovl07_D_80171de2 = limit / 3600;
    limit = elapsed % 3600;
    ovl07_D_80171de3 = limit / 60;
    ovl07_D_8017236c[3] = (ovl07_D_80171de2 / 10) + 0x17;
    ovl07_D_8017236c[4] = (ovl07_D_80171de2 % 10) + 0x17;
    ovl07_D_8017236c[6] = (ovl07_D_80171de3 / 10) + 0x17;
    ovl07_D_8017236c[7] = (ovl07_D_80171de3 % 10) + 0x17;
    ovl07_D_80171de4 = ovl07_D_80171ea1;
    if (ovl07_D_80171de4 >= 99) {
        ovl07_D_8017236c[8] = 0x20;
        ovl07_D_8017236c[9] = 0x20;
    } else {
        ovl07_D_8017236c[8] = (ovl07_D_80171de4 / 10) + 0x17;
        ovl07_D_8017236c[9] = (ovl07_D_80171de4 % 10) + 0x17;
    }

    limit = 0x83D60;
    i = 0;
    while (elapsed > limit) {
        i++;
        limit += 0x34BC0;
        if (i >= 10) {
            i = 10;
            break;
        }
    }
    ovl07_D_80171dde = 100 - i * 10;

    if (ovl07_D_80171e80.f20 >= 20) {
        ovl07_D_80171ddf = 0;
    } else {
        ovl07_D_80171ddf = 100 - ovl07_D_80171e80.f20 * 5;
    }

    if (ovl07_D_80171e80.f1E >= 6) {
        ovl07_D_80171de0 = 0;
    } else {
        ovl07_D_80171de0 = 100 - ovl07_D_80171e80.f1E * 15;
    }

    ovl07_D_80171ddc = ovl07_D_80171dde + ovl07_D_80171ddf + ovl07_D_80171de0;
    if (D_800c76b0.s18000.f1A5C & 0x800000) {
        if (ovl07_D_80171ddc >= 50) {
            ovl07_D_80171ddc -= 50;
        } else {
            ovl07_D_80171ddc = 0;
        }
    }

    i = 0;
    while (ovl07_D_80171ddc < tbl.a[i]) {
        i++;
    }
    ovl07_D_80171ddc = i;

    if (!(D_800c76b0.s18000.f1A5C & 0x04000000)) {
        if (ovl07_D_80171dde == 100 && ovl07_D_80171ddc < 2) {
            if (ending_find_unlocked_weapon(0x11) == 0) {
                ovl07_D_80171b98 = 0x808080;
                ovl07_D_80171df4 |= 0xA0;
            } else {
                ovl07_D_80171b98 = 0;
                ovl07_D_80171df4 |= 0x20;
            }
        } else if (ending_find_unlocked_weapon(0x11) != 0) {
            ovl07_D_80171b98 = 0;
            ovl07_D_80171df4 |= 0x20;
        }

        if (D_800c76b0.s18000.f1A5C & 0x40000000) {
            if (ovl07_D_80171de0 == 100 && ovl07_D_80171ddc < 2) {
                if (ending_find_unlocked_weapon(0xF) == 0) {
                    ovl07_D_80171b8c = 0x808080;
                    ovl07_D_80171df4 |= 0x90;
                } else {
                    ovl07_D_80171b8c = 0;
                    ovl07_D_80171df4 |= 0x10;
                }
            } else if (ending_find_unlocked_weapon(0xF) != 0) {
                ovl07_D_80171b8c = 0;
                ovl07_D_80171df4 |= 0x10;
            }

            if (ovl07_D_80171ddf == 100 && ovl07_D_80171ddc < 2) {
                if (ending_find_unlocked_weapon(0x12) == 0) {
                    ovl07_D_80171ba4 = 0x808080;
                    ovl07_D_80171df4 |= 0xC0;
                } else {
                    ovl07_D_80171ba4 = 0;
                    ovl07_D_80171df4 |= 0x40;
                }
            } else if (ending_find_unlocked_weapon(0x12) != 0) {
                ovl07_D_80171ba4 = 0;
                ovl07_D_80171df4 |= 0x40;
            }

            if (bitflag_test(&ovl07_D_80172098.f170, 0x13) != 0) {
                if (bitflag_test(&ovl07_D_80172098.f170, 0x14) == 0 && ovl07_D_80172098.f170.f156 >= 2) {
                    bitflag_set(&ovl07_D_80172098.f170, 0x14);
                    ovl07_D_80171df4 |= 0x200;
                }
            } else if (ovl07_D_80171ddc == 0) {
                bitflag_set(&ovl07_D_80172098.f170, 0x13);
                ovl07_D_80171df4 |= 0x100;
            }

            if (bitflag_test(&ovl07_D_80172098, 0x9C) == 0 && bitflag_test(&ovl07_D_80172098.f170, 0x12) != 0) {
                ovl07_D_80171df4 |= 0x400;
            }
        } else {
            if (ending_find_unlocked_weapon(0xF) != 0) {
                ovl07_D_80171b8c = 0;
                ovl07_D_80171df4 |= 0x10;
            }
            if (ending_find_unlocked_weapon(0x12) != 0) {
                ovl07_D_80171ba4 = 0;
                ovl07_D_80171df4 |= 0x40;
            }
            if (bitflag_test(&ovl07_D_80172098, 0x9C) == 0) {
                bitflag_set(&ovl07_D_80172098.f170, 0x12);
            }
        }
    }
}

s32 ending_find_unlocked_weapon(u8 arg0) {
    extern Ovl07Dat ovl07_D_80171e80;

    s32 i;
    u8 id;

    i = 11;
    do {
        i--;
        id = ovl07_D_80171e80.inv[i].id;
        if (id == arg0 && ((id != 17 && id != 15) || ovl07_D_80171e80.inv[i].qty == 255)) {
            return ++i;
        }
    } while (i != 0);
    i = 64;
    do {
        i--;
        id = ovl07_D_80171e80.box[i].id;
        if (id == arg0 && ((id != 17 && id != 15) || ovl07_D_80171e80.box[i].qty == 255)) {
            return (++i) << 16;
        }
    } while (i != 0);
    return 0;
}
