/* Merged Pure-C TU: ovl10/ovl10_mod_01 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x3];
    u8 f08;
} SubWork;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x247];
    SubWork *f19CD0;
    u8 pad19CD4[0x68];
    SubWork *f19D3C;
    u8 pad19D40[0x7C22];
    u8 f21962;
} GState;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
} Ovl10Work;
typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad9[0x1A1];
    u16 f1AA;
} SubWork_u2;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x26C];
    SubWork_u2 *f19CD0;
} GState_u2;
typedef struct {
    /* 0x00 */ s16 f00;
    /* 0x02 */ u16 f02;
    /* 0x04 */ s16 f04;
    /* 0x06 */ s16 f06;
    /* 0x08 */ u8 pad08[0x2C];
    /* 0x34 */ s8 f34;
    /* 0x35 */ s8 f35;
    /* 0x36 */ s16 f36;
    /* 0x38 */ u16 f38;
} Ovl10Work_u2;
typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad4[0x34];
    s16 unk38;
} Ovl10Struct;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u8 pad08[0x2C];
    u8 f34;
} Ovl10State;
typedef struct {
    u32 f00;
    u8 pad04[0x6C];
    void *f70;
    u8 pad74[0x2F4];
} Work368;
typedef struct {
    u8 pad0[2];
    u8 f02;
} RoomData;
typedef struct {
    u8 pad0[0x1827C];
    RoomData *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1C];
    u32 f19A80;
    u8 pad19A84[0x24C];
    u8 *f19CD0;
    u8 pad19CD4[0x574];
    Work368 f1A248[2];
    u8 pad1A918[0x704A];
    u8 f21962;
} GState_u4;
typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1C;
} Matrix;
typedef struct {
    u8 pad0[0x38];
    Matrix mat;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad9[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part *f234;
} Work;
typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
    u8 pad19AE8[0x1CC];
    Part *f19CB4;
    u8 pad19CB8[0x18];
    Work *f19CD0;
    u8 pad19CD4[0x68];
    Work *f19D3C;
} GState_u5;
typedef struct {
    s32 f00;
    s32 f04;
    u16 f08;
    u16 f0A;
    u16 f0C;
    u16 f0E;
    u16 f10;
    s16 f12;
    u16 pad14;
    s16 f16;
    s16 f18;
    u16 pad1A;
} CutData;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} CamWork;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    CamWork cam;
    u8 pad24[4];
    s32 f28;
    u16 f2C;
    u16 f2E;
    s32 f30;
    u8 f34;
    u8 pad35;
    s16 f36;
    u8 pad38[4];
    CutData *f3C;
} Ovl10Work_u5;
typedef struct {
    u8 pad0[0x19AE6];
    u16 unk19AE6;
    u8 pad1[0x1CC];
    u8 *unk19CB4;
} S_800c76b0;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u16 f2C;
    s16 f2E;
    s32 f30;
    s16 f34;
    s16 f36;
    s32 f38;
    void *f3C;
} S_ovl10;
typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0xA4];
    u32 *f250;
} Work10;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0C[0x288];
    Work10 *enemies[1];
} PlayerArea;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x28C];
        Work10 **f28C;
        u8 pad290[0x17AC];
        u32 f1A3C;
        u8 pad1A40[0x40];
        u32 f1A80;
        u8 pad1A84[0x24C];
        u32 *f1CD0;
        u8 pad1CD4[0x68];
        Work10 *f1D3C;
        u8 pad1D40[0x62C0];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState;
typedef struct {
    u8 pad0[0x34];
    u8 f34;
} Ovl10Data;
typedef struct {
    u8 pad00;
    u8 f01;
    u8 pad02[2];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 pad0D[3];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[2];
    s16 f26;
} Light;
typedef struct {
    u8 pad00[0x2C];
    Light *lights;
} LightTbl;
typedef struct {
    u8 pad00[0x12];
    u16 f12;
    u16 pad14;
    u16 f16;
    u16 pad18;
    u16 f1A;
} Ovl10Dat;
typedef struct {
    u8 pad00[0x16];
    u16 f16;
    u16 pad18;
    u16 f1A;
    u16 pad1C;
    u16 f1E;
} Mat;
typedef struct {
    u8 pad00[0x38];
    Mat mat;
} Obj;
typedef struct {
    u8 pad00[0x1827C];
    LightTbl *f1827C;
    u8 pad18280[0x1A34];
    Obj *f19CB4;
    u8 pad19CB8[0x7944];
    s16 f215FC;
} GState_u8;
typedef struct { s16 a, b; } Elem19;
typedef struct { s32 hdr; Elem19 arr[4]; } Table19;
typedef struct { u8 pad[0x18290]; Table19 *ptr; } Global19;
typedef struct {
    u8 pad[0x14];
    u16 f14;
} Sub3C;
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
    u8 pad6[0x28];
    s16 f2E;
    s32 f30;
    u8 pad34;
    u8 f35;
    u8 pad36[6];
    Sub3C *f3C;
} StructE700;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7[3];
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[0x19];
    u16 f26;
} Light_u1;
typedef struct {
    u8 pad0[0x2C];
    Light_u1 *f2C;
} Sub1827C;
typedef struct {
    u8 pad0[0x1827C];
    Sub1827C *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x7BBC];
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
    u8 pad6[0x28];
    s16 f2E;
    u8 pad30[5];
    u8 f35;
    s16 f36;
} State10;
typedef struct {
    u8 pad0[0x10F56];
    s16 f10F56;
} BigBuf;
typedef struct { u8 pad0[0x1827C]; void *f1827C; u8 pad1[0x215FC - 0x18280]; s16 f215FC; } S_c76b0;
typedef struct { u8 pad[0x27C]; void *f27C; } S_off;
typedef struct {
    u8 header[4];
    u8 r;
    u8 g;
    u8 b;
    u8 pad_07[0x1B];
    u16 intensity;
    u8 pad_24[4];
} GameOverFadeLight;
typedef struct {
    u8 pad_00[0x2C];
    GameOverFadeLight *lights;
} GameOverLightBank;
typedef struct { u16 f0; u16 f2; s16 f4; } S_17e700;
typedef struct {
    u8 pad[0x19A3C];
    u32 unk19A3C;
} S_800c76b0_u1;
typedef struct {
    u8 pad0[0x234];
    Part *f234;
} Work_u1;
typedef struct {
    u8 pad0[0x19CB4];
    Part *f19CB4;
    u8 pad19CB8[0x18];
    Work_u1 *f19CD0;
    u8 pad19CD4[0x68];
    Work_u1 *f19D3C;
} GState_u1;
typedef struct {
    u8 pad0[0x16];
    s16 f16;
    s16 f18;
} CutData_u1;
typedef struct {
    s16 f00;
    u8 pad02[6];
    CamWork cam;
    u8 pad24[4];
    s32 f28;
    s16 f2C;
    u16 f2E;
    s32 f30;
    u8 f34;
    u8 pad35;
    u16 f36;
    u8 pad38[4];
    CutData_u1 *f3C;
} Ovl10Work_u1;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S_e8e0;
typedef struct {
    u32 hi;
    u32 lo;
} Gfx;
typedef struct {
    u8 pad0[0x18208];
    Gfx *f18208;
    u8 pad1[0x19A3C - 0x1820C];
    u32 f19A3C;
} S_800c76b0_u2;
typedef struct {
    s32 f00;
    u8 pad04[6];
    s16 f0A;
    u8 pad0C[0xA];
    s16 f16;
    u8 pad18[0x18];
    s32 *f30;
} Elem34;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec;
typedef struct {
    u8 pad00[2];
    s16 f02;
    s8 f04;
    s8 f05;
    u8 pad06[2];
    Elem34 elems[2][256];
    SVec sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GState_u2_2;
typedef struct {
    u8 pad00[0x7354];
    Elem34 elems[3][2][128];
} Ovl10Buf_u2;
typedef struct {
    u8 f00;
    u8 pad01[3];
    u8 f04[12];
    u8 f10[12];
    u8 f1C[12];
    u8 f28[8];
    s32 f30;
} Elem34_u3;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec_u3;
typedef struct {
    u16 f00;
    s16 f02;
    u8 f04;
    u8 f05;
    u8 pad06[2];
    Elem34_u3 elems[2][256];
    SVec_u3 sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf_u3;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x4];
    u8 xy0[0xC];
    u8 xy1[0xC];
    u8 xy2[0xC];
    u8 xy3[0xC];
} Poly52;
typedef struct {
    s16 f00;
    s16 f02;
    u8 pad04[0x4];
    Poly52 polys[512];
    SVECTOR grid[17][17];
} WaterWork;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u5;
typedef struct {
    u8 pad0[0x34];
} Poly34;
typedef struct {
    u16 f00;
    s16 f02;
    u8 pad04[4];
    Poly34 polys[0x200];
    SVECTOR_u5 verts[17][17];
    s16 heights[17][17];
} WaterGrid;
typedef struct {
    u8 f00;
    u8 pad01[3];
    u8 f04[12];
    u8 f10[6];
    s16 f16;
    u8 f18[4];
    u8 f1C[12];
    u8 f28[8];
    s32 f30;
} Elem34_u7;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec_u7;
typedef struct {
    u16 f00;
    s16 f02;
    u8 f04;
    u8 f05;
    s16 f06;
    Elem34_u7 elems[2][256];
    SVec_u7 sv[17][17];
    s16 dist[17][17];
    s16 pad7352;
    Elem34_u7 elems2[3][256];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf_u7;
typedef struct {
    u8 pad0[0x19A3C];
    s32 unk19A3C;
    u8 pad1[0x1C];
    s32 unk19A5C;
    u8 pad2[0x2DC];
    u8 *unk19D3C;
} S_800c76b0_u8;
typedef struct {
    u8 pad0[0x18000];
    u8 pad1[0x1A88];
    u8 f1A88;
} GState_u3;

extern u8 g_gameover_killer_id;
extern void (*k_gameover_state_tbl[])(void);
extern s32 k_gameover_voice_id_table;
extern void *g_bgm_stage_voice_table_ptr;
extern u16 k_gameover_kill_delay_tbl[];
extern u8 k_gameover_killer_em_ids[];
extern s32 k_gte_identity_mtx;
extern s32 g_player_actor;
extern PlayerArea g_player_pos;
extern Ovl10Dat g_gameover_cam_origin;
extern Table19 k_gameover_default_cam_cut;
extern s32 g_gameover_saved_video_mode;
extern s16 g_cam_view_mtx;
extern u16 g_vram_tex_page_id;
extern Gfx *g_gfx_bg_zbuf_scratch_addr;
extern s32 k_gameover_blood_lookat_vecs[];
extern void (*k_gameover_blood_phase_tbl[])();
extern u8 g_gameover_banner_tex_loaded;
extern void *g_snd_sfx_id_table_wpn_ptr;
extern u8 k_gameover_death_sfx_leon;
extern u8 k_gameover_death_sfx_claire;
extern u8 k_gameover_death_sfx_hunk;
extern u8 k_gameover_death_sfx_tofu;
extern u8 k_gameover_death_sfx_ada;
extern u8 k_gameover_death_sfx_sherry;
extern u8 g_gameover_sfx_load_ctx;

extern void task_sleep(s32);
extern void rom_voice_play(s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void main_request_bg_layout_reset(void);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, s32);
extern void esp_kill_non_persistent(void);
extern void esp_kill_all(void);
extern void pad_rumble_add_large(s32, s32, s32);
extern void sndmgr_exec_bgm_cmd(u32);
extern u8 actor_same_facing_hemi(void *, Work *);
extern s32 gte_sqrt_u32(s32);
extern s32 gfx_get_video_mode_idx(void);
extern s32 task_exit();
extern s32 bgm_ctrl_stop_all_and_unload();
extern s32 gte_rcos(s32);
extern s32 gte_rsin(s32);
extern void prim_set_uv4_gt4(Elem34 *, u16, u16, u16, u16, u16, u16, u16, u16);
extern void gte_read_sxy_packed(void *);
extern void gte_read_sxy3_packed(void *, void *, void *);
extern void prim_reset_rdp_cache(void);
extern u8 actor_rand_u8(void);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern s32 esp_swizzle_blood_clut();
extern s32 prim_load_rom_tex();
extern void se_bank_push_group(s32, s32, s32);
extern void rom_archive_load_entry(s32, s32, s32, void *);
void gameover_dispatch_state(void);
void gameover_setup_kill_camera(void);
void gameover_setup_default_camera(void);
void gameover_cull_distant_enemies(void);
void gameover_setup_death_lights(void);
void gameover_reset_camera_cuts(void);
void gameover_update_orbit_camera(void);
void gameover_init_blood_mesh(void);
void gameover_render_blood_overlay(void);
void gameover_build_banner_grid(void);
void gameover_build_splatter_grids(void);
void gameover_draw_blood_splatters(void);
void gameover_load_banner_texture(void);
void gameover_load_death_sfx(s32 arg0);

void gameover_main(void) {
    extern GState g_game_state;
    extern Ovl10Work g_gameover_work;

    g_gameover_work.f02 = 0;
    g_gameover_work.f04 = 0;
    g_gameover_killer_id = g_game_state.f19CD0->f08;
    if (g_game_state.f19A5C & 0x10000000) {
        if (g_game_state.f19D3C->f04 == 3) {
            if (g_game_state.f19D3C->f08 & 4) {
                g_gameover_killer_id = 0xF;
            } else {
                g_gameover_killer_id = 0xE;
            }
        }
    } else {
        g_gameover_killer_id = g_game_state.f19A88;
    }
    if ((((g_game_state.f21962 & 0xC) >> 3) == 0) || (g_gameover_killer_id == 0xF)) {
        g_game_state.f19A3C &= ~0x100;
    }
    while (1) {
        gameover_dispatch_state();
        task_sleep(1);
    }
}

void gameover_dispatch_state(void) {
    extern u16 g_gameover_state_idx;

    k_gameover_state_tbl[g_gameover_state_idx]();
}

void gameover_state_init(void) {
    extern GState_u2 g_game_state;
    extern Ovl10Work_u2 g_gameover_work;

    s8 idx = 0xE;

    g_gameover_work.f06 = 0x400;
    g_gameover_work.f00 = 0;
    g_gameover_work.f04 = 0;
    g_gameover_work.f34 = 0;
    g_gameover_work.f36 = 0;
    g_gameover_work.f35 = 0;
    if (g_game_state.f19A3C & 0x100) {
        u8 c = g_game_state.f19CD0->f08;
        if (c == 0x34 && !(g_game_state.f19CD0->f1AA & 1)) {
            idx = 0xF;
        } else if (c < 0x20) {
            idx = 1;
        } else {
            if (c == 0x39) {
                c = 0x2E;
            }
            while (k_gameover_killer_em_ids[idx] != c && idx > 0) {
                idx--;
            }
        }
        g_gameover_work.f38 = k_gameover_kill_delay_tbl[idx];
    }
    g_game_state.f19A60 |= 0x02000000;
    g_game_state.f19A5C |= 0x140;
    if (g_game_state.f19A3C & 4) {
        g_bgm_stage_voice_table_ptr = &k_gameover_voice_id_table;
        rom_voice_play(1, 0);
        g_game_state.f19A5C |= 0x20;
        pad_rumble_add_small(5, 5);
        pad_rumble_add_small(5, 0xF);
        pad_rumble_add_small(0xA, 0x19);
        pad_rumble_add_ramp(0x28, 0xC8, 0xFA, 5);
    } else {
        g_game_state.f19A5C &= ~0x08000000;
    }
    g_gameover_work.f02 += 2;
}

void gameover_state_delay(void) {
    extern Ovl10Struct g_gameover_work;

    if (--g_gameover_work.unk38 < 0) {
        g_gameover_work.unk2++;
    }
}

void gameover_state_fade_and_setup(void) {
    extern void fade_start_channel(s32, s32, s32, s32);

    extern GState_u4 g_game_state;
    extern Ovl10State g_gameover_work;

    u32 i;

    if (g_gameover_work.f06 < 0x7FFFU) {
        g_gameover_work.f04 += g_gameover_work.f00;
        if (g_game_state.f19A3C & 0x100) {
            g_gameover_work.f00 += 0x18;
        } else {
            g_gameover_work.f00 += 2;
        }
        if (++g_gameover_work.f34 < 3U) {
            g_game_state.f19A60 |= 0xFF000000U;
        } else {
            g_gameover_work.f34 = 0;
            g_game_state.f19A60 ^= 0xFC000000U;
            sndmgr_exec_bgm_cmd(0x02000000U);
            sndmgr_exec_bgm_cmd(0x12000000U);
            sndmgr_exec_bgm_cmd(0x22000000U);
        }
        g_gameover_work.f06 += g_gameover_work.f04;
        if (g_gameover_work.f06 >= 0x7FFFU) {
            g_gameover_work.f06 = 0x7FFF;
            if (g_game_state.f19A3C & 4) {
                if (g_game_state.f19A5C & 0x20) {
                    pad_rumble_add_large(1, 0xFA, 0);
                    g_gameover_work.f04 = 1;
                    g_gameover_work.f00 = 0;
                    g_gameover_work.f06 = 0x7FFE;
                } else {
                    pad_rumble_add_ramp(0x3C, 0xFA, 0x78, 0);
                }
            }
        }
        fade_start_channel(0x100, 0, 7, 3);
        fade_set_channel_rect(0, g_gameover_work.f06, 0xFFFF, 0);
        return;
    }

    g_gameover_work.f34 = 0;
    gameover_load_banner_texture();
    g_game_state.f19A3C |= 0x100000;
    fade_set_bg_clear_mode(4, 0);
    main_request_bg_layout_reset();
    task_sleep(1);
    if ((g_game_state.f19A3C & 4) || (((g_game_state.f21962 & 0xC) >> 3) == 0)) {
        esp_kill_all();
    } else {
        esp_kill_non_persistent();
    }
    g_game_state.f19A80 |= 8;
    {
        u8 cnt = g_game_state.f1827C->f02;
        for (i = 0; i < cnt; i++) {
            g_game_state.f1A248[i].f00 |= 0x80000;
        }
    }
    if (g_game_state.f19CD0[8] == 0x23) {
        if (g_game_state.f1A248[1].f70 != &k_gte_identity_mtx) {
            g_game_state.f1A248[1].f00 &= ~0x80000;
        }
    }
    if (g_game_state.f19A3C & 0x100) {
        gameover_setup_kill_camera();
    } else {
        gameover_setup_default_camera();
    }
    task_sleep(1);
    g_gameover_work.f04 = 0;
    g_gameover_work.f02 += (g_game_state.f19A3C & 0x100) ? 1 : 2;
    g_game_state.f19A60 &= 0x03FFFFFF;
    if (!(g_gameover_work.f34 & 1)) {
        g_game_state.f19A60 |= 0x40000000U;
    } else {
        g_game_state.f19A60 |= 0x80000000U;
    }
    fade_start_channel(0x100, -0xBBC, 7, 3);
}

void gameover_setup_kill_camera(void) {
    extern GState_u5 g_game_state;
    extern CutData k_gameover_kill_cam_cuts[];
    extern Ovl10Work_u5 g_gameover_work;

    s8 idx = 0xE;
    u8 c;
    CutData *cd;
    Matrix *m;

    g_gameover_work.f04 = 0;
    g_gameover_work.f2E = 0;
    c = g_game_state.f19CD0->f08;
    if (c == 0x34 && !(g_game_state.f19CD0->f1AA & 1)) {
        c = 0x33;
    }
    if (c == 0x39) {
        c = 0x2E;
    }
    while (k_gameover_killer_em_ids[idx] != c && idx > 0) {
        idx--;
    }
    cd = &k_gameover_kill_cam_cuts[idx];
    g_gameover_work.f3C = cd;
    g_gameover_work.f28 = cd->f00;
    g_gameover_work.f30 = cd->f04;
    g_gameover_work.f2C = g_game_state.f19AE6 & 0xFFF;
    if (actor_same_facing_hemi(&g_player_actor, g_game_state.f19CD0)) {
        g_gameover_work.f2C += cd->f0C;
        g_gameover_work.f2E = cd->f0A;
    } else {
        g_gameover_work.f2C += cd->f10;
        g_gameover_work.f2E = cd->f0E;
    }
    switch (cd->f16) {
    case 0:
        if (!(g_gameover_work.f34 & 1)) {
            m = &g_game_state.f19CB4[cd->f18].mat;
        } else {
            m = &g_game_state.f19D3C->f234[cd->f18].mat;
        }
        break;
    case 1:
        m = &g_game_state.f19CD0->f234[cd->f18].mat;
        break;
    }
    {
        CamWork *cam = &g_gameover_work.cam;
        cam->f08 = m->f18 + cd->f12;
        g_gameover_work.f00 = cd->f08;
        g_gameover_work.f36 = 0;
        cam->f10 = m->f14;
        cam->f18 = m->f1C;
        cam->f14 = m->f18 - 0x12C;
    }
    gameover_reset_camera_cuts();
    gameover_cull_distant_enemies();
    gameover_setup_death_lights();
    gameover_update_orbit_camera();
}

void gameover_setup_default_camera(void) {
    extern S_800c76b0 g_game_state;
    extern s32 k_gameover_kill_cam_cuts;
    extern S_ovl10 g_gameover_work;

    Matrix *mat;
    s32 *temp_a0;
    s32 rot;

    g_gameover_work.f28 = 0xBB8;
    g_gameover_work.f4 = 0;
    g_gameover_work.f30 = 0;
    g_gameover_work.f0 = 8;
    g_gameover_work.f36 = 1;
    g_gameover_work.f2E = 0x10;
    rot = g_game_state.unk19AE6;
    mat = (Matrix *)(g_game_state.unk19CB4 + 0x38);
    g_gameover_work.f3C = &k_gameover_kill_cam_cuts;
    g_gameover_work.f2C = (u16)rot;
    temp_a0 = &g_gameover_work.f8;
    temp_a0[2] = mat->f18 - 0x3E8;
    temp_a0[4] = mat->f14;
    temp_a0[6] = mat->f1C;
    temp_a0[5] = mat->f18 - 0x12C;
    gameover_reset_camera_cuts();
    gameover_cull_distant_enemies();
    gameover_setup_death_lights();
    gameover_update_orbit_camera();
}

void gameover_cull_distant_enemies(void) {
    extern GameState g_game_state;
    extern Ovl10Data g_gameover_work;

    Work10 **p;
    Work10 *w;

    if ((g_game_state.s18000.f1A3C & 4) || (((u32)(g_game_state.s20000.f1962 & 0xC) >> 3) == 0) || g_gameover_killer_id == 0xF) {
        for (p = g_player_pos.enemies; p != g_game_state.s18000.f28C; p++) {
            w = *p;
            if (w->f00 & 1) {
                w->f00 |= 0x80000;
            }
        }
        g_game_state.s18000.f1A80 |= 0x80000;
    } else {
        for (p = g_player_pos.enemies; p != g_game_state.s18000.f28C; p++) {
            w = *p;
            if (w->f00 & 1) {
                if (w->f1AA & 0xC400) {
                    w->f00 |= 0x80000;
                } else if (!(g_gameover_work.f34 & 1)) {
                    s32 dx = g_player_pos.f00 - w->f28;
                    s32 dz = g_player_pos.f08 - w->f30;
                    if (gte_sqrt_u32(dx * dx + dz * dz) >= 0x1C21) {
                        if (w->f08 != 0x29) {
                            w->f00 |= 0x80000;
                        }
                    } else {
                        w->f00 |= 8;
                    }
                } else {
                    s32 dx = g_game_state.s18000.f1D3C->f28 - w->f28;
                    s32 dz = g_game_state.s18000.f1D3C->f30 - w->f30;
                    if (gte_sqrt_u32(dx * dx + dz * dz) >= 0x1C21) {
                        if (w->f08 != 0x29) {
                            w->f00 |= 0x80000;
                        }
                    } else {
                        w->f00 |= 8;
                    }
                }
            }
        }
        if (!(g_gameover_work.f34 & 1)) {
            *g_game_state.s18000.f1CD0 &= ~0x80000;
            *g_game_state.s18000.f1CD0 |= 8;
        } else {
            *g_game_state.s18000.f1D3C->f250 &= ~0x80000;
            *g_game_state.s18000.f1D3C->f250 |= 8;
            g_game_state.s18000.f1A80 |= 0x80000;
            g_game_state.s18000.f1D3C->f00 &= ~0x80000;
        }
    }
}

void gameover_setup_death_lights(void) {
    extern GState_u8 g_game_state;

    Ovl10Dat *d = &g_gameover_cam_origin;
    Light *p;
    Mat *m;

    p = &g_game_state.f1827C->lights[g_game_state.f215FC];
    m = &g_game_state.f19CB4->mat;
    p->f1C = d->f12 + 500;
    p->f1E = d->f16 + 3000;
    p->f20 = d->f1A + 500;
    p->f0A = 132;
    p->f0B = 132;
    p->f0C = 132;
    p->f26 = 8000;
    p->f10 = m->f16;
    p->f12 = m->f1A - 300;
    p->f14 = m->f1E;
    p->f04 = 120;
    p->f05 = 120;
    p->f06 = 120;
    p->f22 = 4000;
    p->f01 = 0;
    p->f07 = 0;
    p->f08 = 0;
    p->f09 = 0;
}

void gameover_reset_camera_cuts(void) {
    extern Global19 g_game_state;

    Table19 *p;
    s16 i;

    p = &k_gameover_default_cam_cut;
    for (i = 0; i < 4; i++) {
        p->arr[i].a = 0;
        p->arr[i].b = 0;
    }
    g_game_state.ptr = p;
}

void gameover_state_camera_pan(void) {
    extern StructE700 g_gameover_work;

    if (g_gameover_work.f35 == 0) {
        gameover_load_death_sfx(0xC68);
        g_gameover_work.f35 = 1;
    }
    gameover_update_orbit_camera();
    g_gameover_work.f4++;
    if (g_gameover_work.f4 > g_gameover_work.f3C->f14) {
        g_gameover_work.f30 = 0;
        g_gameover_work.f2E = 0;
        g_gameover_work.f0 = 0;
        g_gameover_work.f4 = 0;
        g_gameover_work.f2++;
    }
}

void gameover_state_blood_banner(void) {
    extern void main_queue_video_mode(s32);
    extern GlobalC76B0 g_game_state;
    extern State10 g_gameover_work;
    extern BigBuf *g_gameover_blood_mesh_ptr;

    Light_u1 *s0 = &g_game_state.f1827C->f2C[g_game_state.f215FC];

    if (g_game_state.f19A3C & 0x100) {
        u16 t = g_gameover_work.f4;
        if ((u32)(t - 6) < 4U) {
            s0->fA = 255;
            s0->fB = 0;
            s0->fC = 0;
            s0->f26 = 20000;
        } else if ((u16)(t - 10) < 11U) {
            s0->fA -= 12;
            s0->fB += 13;
            s0->fC += 13;
            s0->f26 -= 1200;
        }
    }
    if (g_gameover_work.f4 == 0) {
        if ((g_game_state.f19A3C & 0x100) && g_gameover_work.f35 == 0) {
            gameover_load_death_sfx(3176);
            g_gameover_work.f35 = 1;
        }
        gameover_init_blood_mesh();
    }
    g_gameover_saved_video_mode = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    gameover_render_blood_overlay();
    gameover_update_orbit_camera();
    if (++g_gameover_work.f4 == 170) {
        g_gameover_work.f0 = 10;
        g_gameover_work.f36 = 2;
        g_gameover_work.f2E = 16;
        g_gameover_work.f4 = 0;
        g_gameover_work.f2++;
    }
    g_gameover_blood_mesh_ptr->f10F56 = 1;
    s0->f4 = 60;
    s0->f5 = 60;
    s0->f6 = 60;
}

void gameover_state_fade_out(void) {
    extern s32 fade_start_channel();

    extern S_c76b0 g_game_state;
    extern S_17e700 g_gameover_work;

    GameOverFadeLight *p;
    GameOverLightBank *q;
    s32 idx;
    u32 var_a1;
    u32 off = 0x18000;
    idx = g_game_state.f215FC;
    q = (GameOverLightBank *)((S_off *)((u8 *)&g_game_state + off))->f27C;
    p = &q->lights[idx];
    gameover_render_blood_overlay();
    gameover_update_orbit_camera();
    if (++g_gameover_work.f4 == 0x6E) {
        fade_start_channel(0x200, 0x200, 7, 3);
    }
    if (g_gameover_work.f4 >= 0xA3) {
        g_gameover_work.f2 += 1;
    }
    var_a1 = p->intensity;
    p->r -= (p->r != 0);
    p->g -= (p->g != 0);
    p->b -= (p->b != 0);
    if (var_a1 >= 0x65U) {
        var_a1 -= 0x64;
    }
    p->intensity = var_a1;
    if (((u32)p << 1) & 1U) {
        u32 d0 = p->header[0], d1 = p->header[1], d2 = p->header[2];
        off = p->header[3];
        p->header[0] = d0 + d1 + d2 + off;
    }
}

void gameover_state_exit(void) {
    extern s16 g_gameover_state_idx;

    extern s32 main_queue_video_mode();
    extern S_800c76b0_u1 g_game_state;

    g_gameover_state_idx = 0;
    g_game_state.unk19A3C &= ~0x100;
    g_game_state.unk19A3C &= ~0x00100000;
    g_game_state.unk19A3C &= ~0x40000000;
    main_queue_video_mode(g_gameover_saved_video_mode);
    bgm_ctrl_stop_all_and_unload();
    task_exit();
}

void gameover_update_orbit_camera(void) {
    extern void gfx_cam_set_projection(s32);
    extern void gte_set_rot_matrix(void *);
    extern void gte_set_trans_matrix(void *);
    extern void camutil_set_lookat_matrix(s32 *, s32 *);

    extern GState_u1 g_game_state;
    extern Ovl10Work_u1 g_gameover_work;

    Ovl10Work_u1 *w = &g_gameover_work;
    CutData_u1 *cd = w->f3C;
    CamWork *cam = &w->cam;
    Matrix *m;
    s32 y;

    w->f28 -= w->f30;
    switch (cd->f16) {
    case 0:
        if (!(w->f34 & 1)) {
            m = &g_game_state.f19CB4[cd->f18].mat;
        } else {
            m = &g_game_state.f19D3C->f234[cd->f18].mat;
        }
        break;
    case 1:
        m = &g_game_state.f19CD0->f234[cd->f18].mat;
        break;
    }
    cam->f08 -= w->f00;
    w->f00 += w->f36;
    cam->f04 = m->f14 + ((w->f28 * gte_rcos(w->f2C)) >> 12);
    cam->f0C = m->f1C - ((w->f28 * gte_rsin(w->f2C)) >> 12);
    w->f2C = (w->f2C - w->f2E) & 0xFFF;
    cam->f10 += (m->f14 - cam->f10) / 30;
    cam->f18 += (m->f1C - cam->f18) / 30;
    y = cam->f14 + 0x12C;
    cam->f14 += (m->f18 - y) / 5;
    camutil_set_lookat_matrix(&cam->f04, &cam->f10);
    gfx_cam_set_projection(0xD0);
    gte_set_rot_matrix(&g_cam_view_mtx);
    gte_set_trans_matrix(&g_cam_view_mtx);
}

void gameover_init_blood_mesh(void) {
    extern u8 *g_arena_asset_work_buf;

    extern S_e8e0 *g_gameover_blood_mesh_ptr;

    g_vram_tex_page_id = 0x1F15;
    g_gameover_blood_mesh_ptr = (S_e8e0 *)(g_arena_asset_work_buf + 0x47A60);
    g_gameover_blood_mesh_ptr->f0 = 0;
    g_gameover_blood_mesh_ptr->f6 = 0;
    gameover_build_banner_grid();
    gameover_build_splatter_grids();
}

void gameover_render_blood_overlay(void) {
    extern void gfx_cam_set_projection();
    extern void gte_set_rot_matrix();
    extern void gte_set_trans_matrix();
    extern void camutil_set_lookat_matrix();

    extern S_800c76b0_u2 g_game_state;
    extern Gfx *g_gameover_gfx_cursor;
    extern u16 *g_gameover_blood_mesh_ptr;

    Gfx *g;

    g_gameover_gfx_cursor = g_gfx_bg_zbuf_scratch_addr;
    camutil_set_lookat_matrix(&k_gameover_blood_lookat_vecs[0], &k_gameover_blood_lookat_vecs[3]);
    gfx_cam_set_projection(0xD0);
    gte_set_rot_matrix(&g_cam_view_mtx);
    gte_set_trans_matrix(&g_cam_view_mtx);
    if (g_game_state.f19A3C & 0x100) {
        gameover_draw_blood_splatters();
    }
    k_gameover_blood_phase_tbl[*g_gameover_blood_mesh_ptr]();
    g = g_gameover_gfx_cursor++;
    g->hi = 0xDF000000;
    g->lo = 0;
    g = g_game_state.f18208++;
    g->hi = 0xDE000000;
    g->lo = (u32)g_gfx_bg_zbuf_scratch_addr;
}

void gameover_build_banner_grid(void) {
    extern GState_u2_2 g_game_state;
    extern Ovl10Buf *g_gameover_blood_mesh_ptr;
    extern s32 g_gameover_banner_tex_info;

    s16 j, i, k;
    u16 u, v;
    u16 w, h;
    Elem34 *p;
    s16 dx, dy;

    for (i = 0; i < 2; i++) {
        v = 0;
        p = g_gameover_blood_mesh_ptr->elems[i];
        for (j = 0; j < 17; j++) {
            u = 0;
            k = 0;
            while (k < 17) {
                if (i != 0) {
                    s16 z;
                    g_gameover_blood_mesh_ptr->sv[k][j].x = k * 30;
                    g_gameover_blood_mesh_ptr->sv[k][j].z = j * 11;
                    g_gameover_blood_mesh_ptr->sv[k][j].z += gte_rcos(k << 12) >> 9;
                    z = g_gameover_blood_mesh_ptr->sv[k][j].z;
                    dx = 240 - k * 30;
                    dy = 88 - z;
                    g_gameover_blood_mesh_ptr->sv[k][j].y = 530;
                    g_gameover_blood_mesh_ptr->dist[k][j] = gte_sqrt_u32(dx * dx + dy * dy);
                }
                if (j != 16 && k != 16) {
                    p->f16 = 0xB5;
                    p->f0A = 0;
                    p->f30 = &g_gameover_banner_tex_info;
                    p->f00 = 0x20202002;
                    if (k == 15) {
                        w = 15;
                    } else {
                        w = 16;
                    }
                    if (j == 15) {
                        h = 3;
                    } else {
                        h = 4;
                    }
                    prim_set_uv4_gt4(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += 16;
                }
                k++;
            }
            v += 4;
        }
    }
    g_gameover_blood_mesh_ptr->f02 = 0;
    g_gameover_blood_mesh_ptr->f10F56 = 0;
    g_gameover_blood_mesh_ptr->f04 = 0xF;
    g_gameover_blood_mesh_ptr->f05 = 1;
    g_gameover_blood_mesh_ptr->f10F54 = (g_game_state.f19A3C & 0x100) ? 0x34 : 0x16;
}

void gameover_build_splatter_grids(void) {
    extern Ovl10Buf_u2 *g_gameover_blood_mesh_ptr;
    extern s32 g_gameover_banner_tex_info;

    s16 i, j, k, l;
    u16 u, v;
    u16 w, h;
    Elem34 *p;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            v = 0x40;
            p = g_gameover_blood_mesh_ptr->elems[i][j];
            for (k = 0; k < 16; k++) {
                u = 0;
                for (l = 0; l < 8; l++) {
                    p->f16 = 0x95;
                    p->f30 = &g_gameover_banner_tex_info;
                    p->f0A = 0;
                    p->f00 = 2;
                    if (l == 7) {
                        w = 0x1F;
                    } else {
                        w = 0x20;
                    }
                    if (k == 15) {
                        h = 7;
                    } else {
                        h = 8;
                    }
                    prim_set_uv4_gt4(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += 0x20;
                }
                v += 8;
            }
        }
    }
}

void gameover_blood_phase_appear(void) {
    extern void gte_rot_trans_pers(SVec_u3 *);
    extern void gte_rot_trans_pers3(SVec_u3 *, SVec_u3 *, SVec_u3 *);
    extern void *prim_draw_poly_gt4_quad(void *, Elem34_u3 *);
    extern void *g_gameover_gfx_cursor;
    extern Ovl10Buf_u3 *g_gameover_blood_mesh_ptr;

    SVec_u3 v0, v1, v2, v3;
    s16 i, j;
    Elem34_u3 *p;
    s16 t, c;

    prim_reset_rdp_cache();
    g_gameover_blood_mesh_ptr->f02++;
    if (g_gameover_blood_mesh_ptr->f02 >= g_gameover_blood_mesh_ptr->f10F54) {
        for (i = 0; i < 17; i++) {
            j = 0;
            while (j < 17) {
                if (g_gameover_blood_mesh_ptr->f04 != 0) {
                    g_gameover_blood_mesh_ptr->sv[j][i].vy += g_gameover_blood_mesh_ptr->f04;
                }
                j++;
            }
        }
        if (--g_gameover_blood_mesh_ptr->f05 == 0) {
            switch (g_gameover_blood_mesh_ptr->f04) {
            case 4:
                g_gameover_blood_mesh_ptr->f05 = 3;
                break;
            case 3:
                g_gameover_blood_mesh_ptr->f05 = 5;
                break;
            case 2:
                g_gameover_blood_mesh_ptr->f05 = 8;
                break;
            default:
                g_gameover_blood_mesh_ptr->f05 = 1;
                break;
            }
            g_gameover_blood_mesh_ptr->f04 -= (g_gameover_blood_mesh_ptr->f04 != 0);
        }
        p = g_gameover_blood_mesh_ptr->elems[0];
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                v0 = (*(g_gameover_blood_mesh_ptr->sv + j))[i];
                v1 = *(SVec_u3 *)((u8 *)&(*(g_gameover_blood_mesh_ptr->sv + j))[i] + 136);
                v2 = (*(g_gameover_blood_mesh_ptr->sv + j))[i + 1];
                v3 = (*(g_gameover_blood_mesh_ptr->sv + j + 1))[i + 1];
                gte_rot_trans_pers3(&v0, &v1, &v2);
                t = g_gameover_blood_mesh_ptr->f02 - g_gameover_blood_mesh_ptr->f10F54;
                gte_read_sxy3_packed(p->f04, p->f10, p->f1C);
                gte_rot_trans_pers(&v3);
                gte_read_sxy_packed(p->f28);
                v0.vz += (t * i) >> 1;
                v1.vz += (t * i) >> 1;
                v2.vz += (t * (i + 1)) >> 1;
                v3.vz += (t * (i + 1)) >> 1;
                c = (255 - g_gameover_blood_mesh_ptr->dist[j][i]) / 28;
                c += p->f00;
                if (c >= 251) {
                    c = 250;
                }
                p->f00 = c;
                g_gameover_gfx_cursor = prim_draw_poly_gt4_quad(g_gameover_gfx_cursor, p);
                p++;
            }
        }
        if (g_gameover_blood_mesh_ptr->f02 > g_gameover_blood_mesh_ptr->f10F54 + 0x30) {
            g_gameover_blood_mesh_ptr->f02 = 0;
            g_gameover_blood_mesh_ptr->f00++;
        }
    }
}

void gameover_blood_phase_drip(void) {
    extern void gte_rot_trans_pers(SVECTOR *);
    extern void gte_rot_trans_pers3(SVECTOR *, SVECTOR *, SVECTOR *);
    extern s32 prim_draw_poly_gt4_quad(s32, Poly52 *);
    extern s32 g_gameover_gfx_cursor;
    extern WaterWork *g_gameover_blood_mesh_ptr;

    SVECTOR v0, v1, v2, v3;
    Poly52 *poly;
    s16 i, j, k;

    prim_reset_rdp_cache();
    poly = g_gameover_blood_mesh_ptr->polys;

    for (i = 0; i < 17; i++) {
        j = 0;
        while (j < 17) {
            if (i == 15 && (j & 1)) {
                g_gameover_blood_mesh_ptr->grid[j][i].vz += actor_rand_u8() & 1;
            }
            if (i == 12 && !(j & 1)) {
                if (g_gameover_blood_mesh_ptr->f02 & 1) {
                    for (k = i; k < 17; k++) {
                        g_gameover_blood_mesh_ptr->grid[j][k].vz += actor_rand_u8() & 1;
                    }
                }
            }
            j++;
        }
    }

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            v0 = (&g_gameover_blood_mesh_ptr->grid[j][i])[0];
            v1 = (&g_gameover_blood_mesh_ptr->grid[j][i])[17];
            v2 = (&g_gameover_blood_mesh_ptr->grid[j][1])[i];
            v3 = (&g_gameover_blood_mesh_ptr->grid[j][18])[i];
            gte_rot_trans_pers3(&v0, &v1, &v2);
            gte_read_sxy3_packed(poly->xy0, poly->xy1, poly->xy2);
            gte_rot_trans_pers(&v3);
            gte_read_sxy_packed(poly->xy3);
            g_gameover_gfx_cursor = prim_draw_poly_gt4_quad(g_gameover_gfx_cursor, poly++);
        }
    }

    if (++g_gameover_blood_mesh_ptr->f02 > 60) {
        g_gameover_blood_mesh_ptr->f02 = 0;
        g_gameover_blood_mesh_ptr->f00++;
    }
}

void gameover_blood_phase_ripple(void) {
    extern void gte_rot_trans_pers(SVECTOR_u5 *);
    extern void gte_rot_trans_pers3(SVECTOR_u5 *, SVECTOR_u5 *, SVECTOR_u5 *);
    extern void *prim_draw_poly_gt4_quad(void *, void *);
    extern void *g_gameover_gfx_cursor;
    extern WaterGrid *g_gameover_blood_mesh_ptr;

    SVECTOR_u5 sp10;
    SVECTOR_u5 sp18;
    SVECTOR_u5 sp20;
    SVECTOR_u5 sp28;
    s16 x, y;
    u8 *p;
    s32 c;
    u8 out_c;

    prim_reset_rdp_cache();
    for (x = 0; x < 17; x++) {
        for (y = 0; y < 17; y++) {
            s16 h;
            s32 s;
            s32 den;
            g_gameover_blood_mesh_ptr->verts[y][x].vy = 0;
            h = g_gameover_blood_mesh_ptr->heights[y][x];
            s = gte_rsin((h << 6) - (g_gameover_blood_mesh_ptr->f02 << 7)) >> 6;
            den = (h * 20) / 255 + 80;
            s = s * g_gameover_blood_mesh_ptr->f02;
            s = (s / den) + 0x29F;
            g_gameover_blood_mesh_ptr->verts[y][x].vy += s;
        }
    }
    p = (u8 *)g_gameover_blood_mesh_ptr + 8;
    for (x = 0; x < 16; x++) {
        for (y = 0; y < 16; y++) {
            s32 v;
            sp10 = (&g_gameover_blood_mesh_ptr->verts[y][x])[0];
            sp18 = (&g_gameover_blood_mesh_ptr->verts[y][x])[17];
            sp20 = (&g_gameover_blood_mesh_ptr->verts[y][1])[x];
            sp28 = (&g_gameover_blood_mesh_ptr->verts[y][18])[x];
            gte_rot_trans_pers3(&sp10, &sp18, &sp20);
            gte_read_sxy3_packed(p + 4, p + 0x10, p + 0x1C);
            gte_rot_trans_pers(&sp28);
            gte_read_sxy_packed(p + 0x28);
            c = *p;
            v = c - ((255 - g_gameover_blood_mesh_ptr->heights[y][x]) >> 5);
            if (v < 40) { out_c = 40; } else { out_c = v; }
            *p = out_c;
            g_gameover_gfx_cursor = prim_draw_poly_gt4_quad(g_gameover_gfx_cursor, p);
            p += 0x34;
        }
    }
    if (((u32)p << 1) & 1U) {
        if (p[0] & 1) {
            s32 t1 = p[0];
            s32 t2 = p[1];
            out_c = p[2];
            p[4] = (u8)((t1 ^ t2) + out_c);
        } else {
            c = p[1];
            p[5] = (u8)c;
        }
    }
    g_gameover_blood_mesh_ptr->f02++;
    if (g_gameover_blood_mesh_ptr->f02 > 200) {
        g_gameover_blood_mesh_ptr->f02 = 0;
        g_gameover_blood_mesh_ptr->f00++;
    }
}

void gameover_blood_phase_hold(void) {
    extern s32 g_gameover_blood_mesh_ptr;

    u16 temp_v0;
    void *temp_v1;

    temp_v1 = *(void **)((s32)&g_gameover_blood_mesh_ptr);
    temp_v0 = (*(u16 *)((s8 *)(temp_v1) + (2))) + 1;
    (*(u16 *)((s8 *)(temp_v1) + (2))) = temp_v0;
    if ((s16) temp_v0 >= 0xB5) {
        (*(u16 *)((s8 *)(temp_v1) + (2))) = 0U;
        (*(s16 *)(temp_v1)) = 0;
    }
}

void gameover_draw_blood_splatters(void) {
    extern void gte_rot_trans_pers(SVec_u7 *);
    extern void gte_rot_trans_pers3(SVec_u7 *, SVec_u7 *, SVec_u7 *);
    extern void *prim_draw_poly_gt4_quad(void *, Elem34_u7 *);
    extern void *g_gameover_gfx_cursor;
    extern Ovl10Buf_u7 *g_gameover_blood_mesh_ptr;

    SVec_u7 v0, v1, v2, v3;
    s16 rem;
    s16 j, i, k;
    s16 y;
    Elem34_u7 *p;

    prim_reset_rdp_cache();
    rem = 100 - g_gameover_blood_mesh_ptr->f06;
    if (rem == 100) {
        sndmgr_queue_sfx_3d(0x01000000, 0);
    }
    if (rem >= 0) {
        for (k = 0; k < 3; k++) {
            p = g_gameover_blood_mesh_ptr->elems2[k];
            for (i = 0; i < 16; i++) {
                for (j = 0; j < 16; j += 2) {
                    v0 = (*(g_gameover_blood_mesh_ptr->sv + j))[i];
                    v1 = *(SVec_u7 *)((u8 *)&(*(g_gameover_blood_mesh_ptr->sv + j))[i] + 272);
                    v2 = (*(g_gameover_blood_mesh_ptr->sv + j))[i + 1];
                    v3 = (*(g_gameover_blood_mesh_ptr->sv + j + 2))[i + 1];

                    switch (k) {
                    case 0:
                        if (g_gameover_blood_mesh_ptr->f06 < 5) {
                            p->f00 = g_gameover_blood_mesh_ptr->f06 * 40;
                            y = g_gameover_blood_mesh_ptr->f06 * g_gameover_blood_mesh_ptr->f06 * 14 + 360;
                        } else {
                            p->f00 = 200;
                            y = 600;
                        }
                        v0.vx += 90;
                        v1.vx += 90;
                        v2.vx += 90;
                        v3.vx += 90;
                        break;
                    case 1:
                        {
                            s16 t = g_gameover_blood_mesh_ptr->f06 - 4;
                            if (t >= 0) {
                                if (t < 5) {
                                    p->f00 = t * 40;
                                    y = t * t * 14 + 200;
                                } else {
                                    p->f00 = 200;
                                    y = 440;
                                }
                                v0.vx += 260;
                                v1.vx += 260;
                                v2.vx += 260;
                                v3.vx += 260;
                                v0.vz -= 112;
                                v1.vz -= 112;
                                v2.vz -= 112;
                                v3.vz -= 112;
                            }
                        }
                        break;
                    case 2:
                        {
                            s16 t = g_gameover_blood_mesh_ptr->f06 - 9;
                            if (t >= 0) {
                                if (t < 3) {
                                    p->f00 = t * 40;
                                    y = t * t * 10 + 160;
                                } else {
                                    p->f00 = 200;
                                    y = 320;
                                }
                                v0.vx -= 270;
                                v1.vx -= 270;
                                v2.vx -= 270;
                                v3.vx -= 270;
                                v0.vz -= 84;
                                v1.vz -= 84;
                                v2.vz -= 84;
                                v3.vz -= 84;
                            }
                        }
                        break;
                    }

                    if (p->f00 != 0) {
                        v0.vy = y;
                        v1.vy = y;
                        v2.vy = y;
                        v3.vy = y;
                        v0.vz *= 2;
                        v1.vz *= 2;
                        v2.vz *= 2;
                        v3.vz *= 2;
                        if (g_gameover_blood_mesh_ptr->f06 >= 21) {
                            s32 s = 0x1000 + gte_rcos((k << 16) + (j << 6)) + gte_rcos((k * 7 + j) << 8);
                            s /= 320;
                            s *= (g_gameover_blood_mesh_ptr->f06 - 20);
                            switch ((j >> 1) & 3) {
                            case 0:
                            case 3:
                                {
                                    s32 a = ((s * (i + 1)) / 40) >> 4;
                                    s32 b = ((s * (i + 2)) / 40) >> 4;
                                    v0.vz += a;
                                    v1.vz += a;
                                    v2.vz += b;
                                    v3.vz += b;
                                }
                                break;
                            case 1:
                                {
                                    s32 a = (s * (i + 1)) / 40;
                                    s32 b = (s * (i + 2)) / 40;
                                    v0.vz += a >> 4;
                                    v1.vz += a >> 3;
                                    v2.vz += b >> 4;
                                    v3.vz += b >> 3;
                                }
                                break;
                            case 2:
                                {
                                    s32 a = (s * (i + 1)) / 40;
                                    s32 b = (s * (i + 2)) / 40;
                                    v0.vz += a >> 3;
                                    v1.vz += a >> 4;
                                    v2.vz += b >> 3;
                                    v3.vz += b >> 4;
                                }
                                break;
                            }
                            if (i == 15) {
                                v2.vz += s >> 4;
                                v3.vz += s >> 4;
                            }
                        }
                        gte_rot_trans_pers3(&v0, &v1, &v2);
                        gte_read_sxy3_packed(p->f04, p->f10, p->f1C);
                        gte_rot_trans_pers(&v3);
                        if (rem < 41) {
                            p->f00 = rem * 6;
                            if (rem < 20) {
                                g_gameover_blood_mesh_ptr->f10F56 = 1;
                                p->f16 = 0xB5;
                                p->f00 = rem * 3;
                            }
                        }
                        gte_read_sxy_packed(p->f28);
                        g_gameover_gfx_cursor = prim_draw_poly_gt4_quad(g_gameover_gfx_cursor, p);
                    }
                    p++;
                }
            }
        }
        g_gameover_blood_mesh_ptr->f06++;
    }
}

void gameover_load_banner_texture(void) {
    extern s32 g_arena_asset_work_buf;

    extern S_800c76b0_u8 g_game_state;
    extern s32 g_gameover_banner_tex_info[];

    s32 temp_a0;

    if (!(g_game_state.unk19A3C & 0x100) && (g_game_state.unk19A5C & 0x10000000) && (g_game_state.unk19D3C[4] == 3)) {
        g_gameover_banner_tex_loaded = 1;
    }
    prim_load_rom_tex(g_arena_asset_work_buf + 0x3B800, g_gameover_banner_tex_info, 0x14CF, 0);
    temp_a0 = g_gameover_banner_tex_info[6] + 0x200;
    esp_swizzle_blood_clut(temp_a0, temp_a0, 0x100);
    gameover_load_death_sfx(0xC68);
}

void gameover_load_death_sfx(s32 arg0) {
    extern GState_u3 g_game_state;
    extern s32 g_arena_asset_work_buf;

    s32 id;

    switch (g_game_state.f1A88) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        se_bank_push_group(0x19D, 8, 1);
        g_snd_sfx_id_table_wpn_ptr = &k_gameover_death_sfx_claire;
        id = 0x658;
        break;
    case 14:
        se_bank_push_group(0x19E, 8, 1);
        g_snd_sfx_id_table_wpn_ptr = &k_gameover_death_sfx_ada;
        id = 0x65B;
        break;
    case 15:
        se_bank_push_group(0x19F, 8, 1);
        g_snd_sfx_id_table_wpn_ptr = &k_gameover_death_sfx_sherry;
        id = 0x65C;
        break;
    case 12:
        se_bank_push_group(0x1A0, 8, 1);
        g_snd_sfx_id_table_wpn_ptr = &k_gameover_death_sfx_hunk;
        id = 0x659;
        break;
    case 13:
        se_bank_push_group(0x1A1, 8, 1);
        g_snd_sfx_id_table_wpn_ptr = &k_gameover_death_sfx_tofu;
        id = 0x65A;
        break;
    case 0:
    default:
        se_bank_push_group(0x19C, 8, 1);
        g_snd_sfx_id_table_wpn_ptr = &k_gameover_death_sfx_leon;
        id = 0x657;
        break;
    }
    rom_archive_load_entry(id, g_arena_asset_work_buf + 0x3100, 1, &g_gameover_sfx_load_ctx);
}
