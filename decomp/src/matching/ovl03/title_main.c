/* Merged Pure-C TU: ovl03/ovl03_mod_01 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad[0x19A3C];
    s32 f19A3C;
} S_c76b0;
typedef struct {
    u8 pad[0xCD];
    u8 fCD;
} S_e9174;
typedef struct {
    s32 w[5];
    s32 f14;
    s32 w6;
} Block28;
typedef struct {
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0;
typedef struct {
    u8 pad0[0xE];
    s8 fE;
    u8 padF[0xBC];
    s8 fCB;
} S_800e9174;
typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    u8 pad9[3];
    s8 fC;
    s8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c;
typedef struct {
    u8 pad0[0x1825E];
    u16 f1825E;
} S_c76b0_u7;
typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    u8 pad4[0xA];
    s16 fE;
    s16 f10;
    s16 f12;
} S_160c1c;
typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad[0x11];
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c_u8;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25E];
        u16 f25E;
        u8 pad260[0x17DC];
        u32 f1A3C;
        u8 pad1A40[0xB];
        u8 f1A4B;
        u8 pad1A4C[0x10];
        u32 f1A5C;
    } s18000;
} GameState;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[8];
    u16 f0E;
    s16 f10;
    s16 f12;
} Ovl03State;
typedef struct {
    u8 pad[5];
    u8 f5;
    u8 f6;
} S_80160c1c_u10;
typedef struct {
    u8 data[0x6EC];
} SaveData;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x17C2];
    u8 f19A4A;
    u8 pad19A4B[0x7835];
    SaveData f21280;
} S_800c76b0_u11;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GState;
typedef struct {
    u8 pad0[0x2];
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    s8 f09;
    u8 padA[0x2];
    s8 f0C;
} Ovl03Work;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 f0D;
} S_c1c;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1[0x2];
    u16 f1825E;
    u8 pad2[0x8];
    u32 f18268;
    u8 pad3[0x19A3C - 0x1826C];
    u32 f19A3C;
} S_c76b0_u13;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x258];
        u32 f258;
        u8 pad25C[2];
        u16 f25E;
        u8 pad260[8];
        u32 f268;
        u8 pad26C[0x17F0];
        u32 f1A5C;
    } s18000;
} GameState_u14;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u8 f04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    s8 f0D;
} Ovl03State_u14;

extern s32 D_800e90f8;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_8010bfa8;
extern s32 ovl03_D_80160b38;
extern u8 D_800e923f;
extern u8 D_800e9243;
extern s32 D_800c52d8;
extern s32 ovl03_D_80161510;
extern Block28 ovl03_D_80161480;
extern s32 ovl03_D_801614b8;
extern s32 ovl03_D_80161520;
extern void (*ovl03_D_80160b4c[])(void);
extern u8 ovl03_D_80160c1d;
extern s32 D_801317c8;
extern s32 ovl03_D_80160410;
extern u16 ovl03_D_80160b64[];
extern s32 ovl03_D_80160440;
extern s32 ovl03_D_801614e0;
extern s32 ovl03_D_801614e4;
extern s32 D_8010b6f8;
extern s32 ovl03_D_801614e8;
extern s32 ovl03_D_8016150c;

extern s32 pad_ctrl_set_repeat_config();
extern s32 bgm_ctrl_stop_all_and_unload();
extern s32 bgm_ctrl_load_player_se_bank();
extern s32 fmvplay_start_movie();
extern void main_queue_bg_image(s32);
extern void main_queue_video_mode(s32);
extern void title_init_sprites(void);
extern void prim_reset_rdp_cache(void);
extern s32 mode_ovl_load_and_chain();
extern void title_draw_flash_overlay();
extern void title_menu_randomizer(void);
extern void title_menu_violence(void);
extern void title_menu_blood_color(void);
extern void title_menu_option_toggle(void);
extern s32 title_draw_blood_color_menu();
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void title_draw_difficulty_menu(s32);
extern s32 sram_read_header_word(s32);
extern void title_draw_character_menu(s32);
void title_load_menu_sprites(void);
void title_load_main_graphics(void);
void title_draw_confirm_fade(void);
void title_menu_main(void);
void title_menu_difficulty(void);
void title_menu_character(void);

void title_main(void) {
    extern s32 task_sleep();
    extern s32 title_draw_logo();
    extern u8 ovl03_D_80160c1c;

    D_800e911c = -1;
    D_800e9120 = -1;
    D_8010bfa8 = 1;
    D_800e90f8 = 1;
    pad_ctrl_set_repeat_config(0x5000, 0xA02);
    ovl03_D_80160c1c = 0;
    do {
        if ((u8) ovl03_D_80160c1c >= 2U) {
            title_draw_logo();
        }
        ((s32 (*)()) (&ovl03_D_80160b38)[ovl03_D_80160c1c])();
        task_sleep(1);
    } while (1);
}

void title_state_boot(void) {
    extern s32 task_sleep();
    extern S_c76b0 D_800c76b0;
    extern S_e9174 D_800e9174;
    extern u8 ovl03_D_80160c1c;

    bgm_ctrl_stop_all_and_unload();
    bgm_ctrl_load_player_se_bank(0x11, 0);
    D_800e9174.fCD = 2;
    task_sleep(1);
    if (D_800c76b0.f19A3C & 2) {
        title_load_menu_sprites();
        while (D_800e9174.fCD != 0) {
            task_sleep(1);
        }
        title_load_main_graphics();
        fmvplay_start_movie(0);
        while (D_800c76b0.f19A3C & 0x200) {
            task_sleep(1);
        }
        if (D_800e9243 == 2) {
            D_800c76b0.f19A3C &= ~2;
        }
    } else {
        title_load_menu_sprites();
        title_load_main_graphics();
    }
    D_800e923f = 1;
    if (D_800c76b0.f19A3C & 8) {
        ovl03_D_80160c1c = 3;
        return;
    }
    ovl03_D_80160c1c = 1;
}

void title_load_menu_sprites(void) {
    extern s32 prim_load_rom_tex();
    extern s32 ovl03_D_8016149c;

    ovl03_D_80161510 = prim_load_rom_tex(D_800c52d8, &ovl03_D_8016149c, 0x14CC, 1);
}

void title_load_main_graphics(void) {
    extern s32 prim_load_rom_tex(s32, Block28 *, s32, s32);
    extern Block28 ovl03_D_8016149c;

    s32 r = prim_load_rom_tex(D_800c52d8, &ovl03_D_8016149c, 0x14CC, 1);
    ovl03_D_80161480 = ovl03_D_8016149c;
    ovl03_D_80161510 = r;
    ovl03_D_80161480.f14 += 0x100;
    main_queue_video_mode(0);
    main_queue_bg_image(0x14BA);
}

void title_state_init_menu(void) {
    extern void fade_set_bg_clear_mode(s32, s32);
    extern void fade_start_channel(s32, s32, s32, s32);
    extern void fade_set_channel_rect(s32, s32, s32, s32);
    extern void prim_load_rom_tex(void *, void *, s32, s32);
    extern S_800c76b0 D_800c76b0;
    extern S_800e9174 D_800e9174;
    extern S_80160c1c ovl03_D_80160c1c;

    main_queue_video_mode(0);
    prim_load_rom_tex(&ovl03_D_80161520, &ovl03_D_801614b8, 0x14D7, 0);
    D_800e9174.fCB = 1;
    D_800e9174.fE = 0;
    ovl03_D_80160c1c.f16 = -0x2E;
    ovl03_D_80160c1c.f5 = 0;
    ovl03_D_80160c1c.f6 = 0;
    ovl03_D_80160c1c.f7 = 0;
    ovl03_D_80160c1c.f8 = 1;
    ovl03_D_80160c1c.f1 = 0;
    ovl03_D_80160c1c.f2 = 0;
    ovl03_D_80160c1c.f3 = 0;
    ovl03_D_80160c1c.f4 = 0;
    ovl03_D_80160c1c.fE = 0;
    ovl03_D_80160c1c.fC = 0;
    ovl03_D_80160c1c.fD = 0;
    ovl03_D_80160c1c.f14 = 0;
    ovl03_D_80160c1c.f18 = -1;
    if (D_800c76b0.f19A3C & 2) {
        D_800c76b0.f19A3C &= ~2;
        title_load_main_graphics();
        fade_start_channel(0x100, 0, 7, 1);
        fade_set_channel_rect(0, 0x7F80, 0, 0);
        ovl03_D_80160c1c.f16 = 0xF0;
        ovl03_D_80160c1c.f1 = 5;
    } else {
        fade_set_bg_clear_mode(0, 0);
        title_load_main_graphics();
        fade_start_channel(0x200, 0, 7, 1);
        fade_set_channel_rect(0, 0x7C00, 0, 0);
        ovl03_D_80160c1c.f12 = -0x400;
        ovl03_D_80160c1c.f10 = 0x7C00;
        ovl03_D_80160c1c.f1 = 1;
    }
    title_init_sprites();
    ovl03_D_80160c1c.f0++;
}

void title_state_run_menu(void) {
    prim_reset_rdp_cache();
    ovl03_D_80160b4c[ovl03_D_80160c1d]();
}

void title_exit_to_game(void) {
    mode_ovl_load_and_chain(7);
}

void title_substate_fade_in(void) {
    extern s32 fade_start_channel();
    extern s32 fade_set_channel_rect();
    extern s32 fade_is_channel_done();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 title_draw_backdrop_ui();
    extern S_c76b0_u7 D_800c76b0;
    extern S_160c1c ovl03_D_80160c1c;

    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, (s16)ovl03_D_80160c1c.f10, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }
    if ((D_800c76b0.f1825E & 0x9FF) || (fade_is_channel_done(0) != 0)) {
        if (D_800c76b0.f1825E & 0x9FF) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
        }
        ovl03_D_80160c1c.f12 = -0x1000;
        ovl03_D_80160c1c.fE = 0;
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        ovl03_D_80160c1c.f3 = 0;
    }
    title_draw_backdrop_ui();
}

void title_substate_logo_intro(void) {
    extern void fade_set_bg_clear_mode();
    extern S_80160c1c_u8 ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f2) {
    case 0:
        fade_set_bg_clear_mode(0, 0);
        ovl03_D_80160c1c.f14 = 0x36;
        ovl03_D_80160c1c.f18 = 0x16;
        ovl03_D_80160c1c.f16 = 0;
        ovl03_D_80160c1c.f2 = 1;
    case 1:
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        break;
    case 2:
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        break;
    }
    title_draw_flash_overlay();
}

void title_substate_menu_loop(void) {
    extern void rom_archive_load_entry(u16, void *, u32, void *);
    extern void fade_start_channel(s32, s32, s32, s32);
    extern void fade_set_channel_rect(s32, s32, s32, s32);
    extern s32 fade_is_channel_done(s32);
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_backdrop_ui(void);
    extern void title_draw_logo(void);
    extern GameState D_800c76b0;
    extern Ovl03State ovl03_D_80160c1c;

    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, ovl03_D_80160c1c.f10, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }
    ovl03_D_80160c1c.f0E++;
    if (ovl03_D_80160c1c.f0E >= 1800) {
        if (ovl03_D_80160c1c.f0E == 1800) {
            ovl03_D_80160c1c.f12 = 0x100;
            ovl03_D_80160c1c.f10 = 0;
        } else if (fade_is_channel_done(0) != 0) {
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 0, 0);
            D_800c76b0.s18000.f1A3C |= 0x2000;
            if (D_800c76b0.s18000.f1A4B & 1) {
                D_800c76b0.s18000.f1A5C |= 0x80000000;
            } else {
                D_800c76b0.s18000.f1A5C &= 0x7FFFFFFF;
            }
            rom_archive_load_entry(ovl03_D_80160b64[D_800c76b0.s18000.f1A4B], &D_801317c8, 0x80000000, &ovl03_D_80160410);
            D_800c76b0.s18000.f1A4B++;
            if (D_800c76b0.s18000.f1A4B >= 6) {
                D_800c76b0.s18000.f1A4B = 0;
            }
            ovl03_D_80160c1c.f01 = 3;
        }
        if (D_800c76b0.s18000.f25E & 0x9FF) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            ovl03_D_80160c1c.f0E = 0;
            ovl03_D_80160c1c.f12 = -0x1000;
            ovl03_D_80160c1c.f03 = 0;
        }
    } else {
        if (D_800c76b0.s18000.f25E != 0) {
            ovl03_D_80160c1c.f0E = 0;
        }
        switch (ovl03_D_80160c1c.f02) {
        case 0:
            title_menu_main();
            break;
        case 1:
            title_menu_difficulty();
            break;
        case 2:
            title_menu_option_toggle();
            break;
        case 3:
            title_menu_character();
            break;
        case 4:
            title_menu_violence();
            break;
        case 5:
            title_menu_blood_color();
            break;
        case 6:
            ovl03_D_80160c1c.f01 = ovl03_D_80160c1c.f05 + 2;
            if (ovl03_D_80160c1c.f01 != 4) {
                sndmgr_queue_sfx_3d(0x04000000, 0);
                fade_start_channel(0x100, -0x800, 7, 1);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_confirm_fade();
                    title_draw_logo();
                    task_sleep(1);
                }
                fade_start_channel(0x200, 0x800, 7, 1);
                fade_set_channel_rect(0, 0x200, 0x1085, 0);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_confirm_fade();
                    title_draw_logo();
                    task_sleep(1);
                }
            } else {
                sndmgr_queue_sfx_3d(0x04060000, 0);
                fade_start_channel(0x200, 0x1800, 7, 1);
                fade_set_channel_rect(0, 0x200, 0x1085, 0);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_logo();
                    title_draw_confirm_fade();
                    task_sleep(1);
                }
            }
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
            task_sleep(1);
        case 7:
            title_menu_randomizer();
            break;
        }
    }
    title_draw_backdrop_ui();
}

void title_draw_confirm_fade(void) {
    extern s32 title_draw_main_menu();
    extern s32 title_draw_backdrop_ui();
    extern S_80160c1c_u10 ovl03_D_80160c1c;

    title_draw_backdrop_ui();
    if (ovl03_D_80160c1c.f5 == 1) {
        title_draw_blood_color_menu(ovl03_D_80160c1c.f6);
        title_draw_main_menu(1, 1, 0x1B, 0);
    } else {
        title_draw_main_menu(ovl03_D_80160c1c.f6, ovl03_D_80160c1c.f6, 0, 0);
    }
}

void title_load_default_save(void) {
    extern void rom_archive_load_entry(s32, void *, s32, void *);
    extern S_800c76b0_u11 D_800c76b0;

    s32 raw;
    SaveData *buf;
    u8 saved;

    raw = D_800c52d8;
    D_800c76b0.f18284 = raw;
    buf = (SaveData *)((raw + 7) & ~7);
    rom_archive_load_entry(0x1F94, buf, 0, &ovl03_D_80160440);
    saved = D_800c76b0.f21280.data[0x6E2];
    buf += D_800c76b0.f19A4A;
    D_800c76b0.f21280 = *buf;
    D_800c76b0.f21280.data[0x6E2] = saved;
}

void title_menu_main(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern GState D_800c76b0;
    extern Ovl03Work ovl03_D_80160c1c;

    D_800c76b0.f19A3C &= ~0x20;
    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f03 = 1;
    case 1:
        if (D_800c76b0.f19A3C < 0) {
            if ((D_800c76b0.f1825C & 0x4000) && ovl03_D_80160c1c.f06 < 2) {
                ovl03_D_80160c1c.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((D_800c76b0.f1825C & 0x1000) && ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 > 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        title_draw_main_menu(ovl03_D_80160c1c.f06, 0, 0, 0);
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            switch (ovl03_D_80160c1c.f06) {
            case 0:
                ovl03_D_80160c1c.f05 = 0;
                ovl03_D_80160c1c.f02 = 6;
                ovl03_D_80160c1c.f03 = 0;
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, 0xFF, 0);
                pad_rumble_add_ramp(4, 0xFF, 0x3C, 0xA);
                break;
            case 1:
                sndmgr_queue_sfx_3d(0x04060000, 0);
                ovl03_D_80160c1c.f06 = 0;
                ovl03_D_80160c1c.f02 = 1;
                ovl03_D_80160c1c.f03 = 0;
                ovl03_D_80160c1c.f0C = 0;
                break;
            case 2:
                ovl03_D_80160c1c.f05 = 2;
                ovl03_D_80160c1c.f02 = 6;
                ovl03_D_80160c1c.f03 = 0;
                break;
            }
        }
        break;
    }
}

void title_menu_difficulty(void) {
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern S_c76b0_u13 D_800c76b0;
    extern S_c1c ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614e0 = 0;
        ovl03_D_80160c1c.f03 = 1;
        ovl03_D_801614e4 = ovl03_D_80160c1c.f0D;
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if ((D_800c76b0.f1825E & 0x4000) && ovl03_D_80160c1c.f06 == 0) {
            ovl03_D_80160c1c.f06++;
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
        if ((D_800c76b0.f1825E & 0x1000) && ovl03_D_80160c1c.f06 != 0) {
            ovl03_D_80160c1c.f06--;
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.f1825E & 0x8000) && ovl03_D_80160c1c.f0D == 1) {
                ovl03_D_80160c1c.f0D = 0;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((D_800c76b0.f1825E & 0x2000) && ovl03_D_80160c1c.f0D == 0) {
                ovl03_D_80160c1c.f0D = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 >= 0x31) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.f18268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
            ovl03_D_80160c1c.f0D = ovl03_D_801614e4;
        }
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                if (ovl03_D_80160c1c.f0D == 1) {
                    D_800c76b0.f19A3C |= 0x20;
                }
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 3;
                sndmgr_queue_sfx_3d(0x04060000, 0);
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, 0xFF, 0);
                pad_rumble_add_ramp(4, 0xFF, 0x3C, 0xA);
            }
        }
        break;
    case 3:
        ovl03_D_801614e0 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        if (--ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }

    title_draw_difficulty_menu(ovl03_D_80160c1c.f06);
    title_draw_main_menu(1, 1, 0x1B, ovl03_D_801614e0);
}

void title_menu_character(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern GameState_u14 D_800c76b0;
    extern Ovl03State_u14 ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_8016150c = 0;
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614e8 = 0;
        ovl03_D_80160c1c.f03 = 1;
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if (D_800c76b0.s18000.f25E & 0x4000) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25E & 0x1000) {
            if (ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.s18000.f25E & 0x8000) && ovl03_D_8016150c != 0) {
                ovl03_D_8016150c--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((D_800c76b0.s18000.f25E & 0x2000) && ovl03_D_8016150c == 0) {
                ovl03_D_8016150c = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if ((u8)(ovl03_D_80160c1c.f07 - 1) >= 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.s18000.f268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.s18000.f268 & 0x1000) || (D_800c76b0.s18000.f258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                ovl03_D_80160c1c.f05 = 1;
                if (sram_read_header_word(D_8010b6f8) & 1) {
                    ovl03_D_80160c1c.f02 = 7;
                } else {
                    ovl03_D_80160c1c.f02 = 4;
                }
                if (ovl03_D_8016150c & 1) {
                    D_800c76b0.s18000.f1A5C |= 0x80000000;
                } else {
                    D_800c76b0.s18000.f1A5C &= 0x7FFFFFFF;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case 3:
        ovl03_D_801614e8 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        ovl03_D_80160c1c.f09--;
        if (ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }
    title_draw_character_menu(ovl03_D_80160c1c.f06);
    title_draw_main_menu(1, 1, 0x1B, ovl03_D_801614e8);
}
