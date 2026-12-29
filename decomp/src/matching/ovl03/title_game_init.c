#include "common.h"

typedef struct {
    s32 w[11];
} Chunk44;

typedef struct {
    u8 pad0[0x18280];
    s32 f18280;
    s32 f18284;
    u8 pad18288[0x2AC];
    s32 f18534;
    u8 pad18538[0x1504];
    s32 f19A3C;
    u8 pad19A40[0xA];
    u8 f19A4A;
    u8 pad19A4B[0x11];
    s32 f19A5C;
    u8 pad19A60[0x20];
    s32 f19A80;
    u8 pad19A84[4];
    u8 f19A88;
    u8 pad19A89[0x1F];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    s16 f19AB4;
    u8 pad19AB6[2];
    s16 f19AB8;
    u8 pad19ABA[0x2C];
    u16 f19AE6;
    u8 pad19AE8[0x13A];
    s8 f19C22;
    u8 pad19C23[0x11];
    s16 f19C34;
    s16 f19C36;
    u8 pad19C38[0x3A];
    u16 f19C72;
    u8 pad19C74[0x6A];
    s16 f19CDE;
    u8 pad19CE0[0x54];
    s16 f19D34;
    s8 f19D36;
    u8 pad19D37;
    void *f19D38;
    u8 pad19D3C[0x774C];
    s8 f21488;
    u8 pad21489;
    u8 f2148A;
    u8 pad2148B[3];
    u8 f2148E;
    u8 pad2148F[9];
    u8 f21498;
    u8 f21499;
    u16 f2149A;
    u8 pad2149C[6];
    s16 f214A2;
    s16 f214A4;
    s16 f214A6;
    u8 pad214A8[0x150];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
    s16 f215FE;
    u8 pad21600[0x35C];
    u16 f2195C;
    u8 pad2195E;
    s8 f2195F;
    s16 f21960;
} GameState;

typedef struct {
    u8 f00;
    u8 pad01[0x47];
    u8 f48;
    u8 f49;
    u8 f4A;
    u8 f4B;
    u8 f4C;
    u8 f4D;
    u8 f4E;
    u8 pad4F;
    Chunk44 f50;
    u8 pad7C[2];
    s16 f7E;
    s16 f80;
    s16 f82;
    u16 f84;
    u8 pad86[0x708];
    u8 f78E;
} SaveBuf;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} Struct8012BF98;

typedef struct {
    u8 pad0[0xE];
    s8 f0E;
    s8 f0F;
} Struct800E9174;

extern void fade_set_bg_clear_mode(s32, s32);
extern void em_mgr_init_overlay_tables(void);
extern void shadow_system_init(void);
extern void esp_system_init(void);
extern void mode_ovl_load_and_spawn(s32, s32);
extern void task_sleep(s32);
extern void pl_init_model_and_state(void *);
extern void rdt_room_load_all(void);
extern void rdt_room_reset_heap(void);
extern s32 n64_sched_wait_retrace(s32);
extern void scd_init_all_threads(void);
extern void bgm_ctrl_reset_bgm_slots(void);
extern void bgm_ctrl_load_player_se_bank(s32, s32);
extern void npcai_register_all_handlers(void);
extern void camutil_check_camera_zones(s32);
extern void camutil_switch_camera_cut(s32);
extern void statcore_init_player_inventory(void);
extern void statcore_init_session_flags(void);
extern void title_load_default_save(void);

typedef struct {
    u8 v;
} ByteWrap;

extern GameState D_800c76b0;
extern Chunk44 D_800e8ec8;
extern Struct800E9174 D_800e9174;
extern u8 D_800e923e;
extern u8 D_800e923f;
extern ByteWrap D_800e9243;
extern Struct8012BF98 D_8012bf98;
extern SaveBuf D_80131780;
extern u8 ovl03_D_80160c18;

void title_init_game_session(void) {
    GameState *pG = &D_800c76b0;

    D_80131780.f00 = 3;
    D_800e923f = 0;
    fade_set_bg_clear_mode(2, 1);

    if (pG->f19A5C < 0) {
        pG->f19A4A = 2;
    } else {
        pG->f19A4A = 0;
    }
    if (D_800c76b0.f19A5C & 0x40000000) {
        D_800c76b0.f19A4A++;
    }
    if (D_800c76b0.f19A3C & 8) {
        D_800c76b0.f19A5C |= 0x02000000;
        D_800c76b0.f19A4A = 4;
    }
    if (!(D_800c76b0.f19A3C & 0x2008)) {
        mode_ovl_load_and_spawn(1, 5);
        task_sleep(1);
    }

    D_800c76b0.f19A5C |= 0x40;
    if (D_800c76b0.f19A3C & 0x20000) {
        if (D_800c76b0.f19A3C & 0x20) {
            D_800c76b0.f19A5C |= 0x04000000;
        }
        title_load_default_save();
        if (D_800c76b0.f19A3C & 8) {
            pG->f215F8 = 2;
            pG->f215FA = 4;
            pG->f19C34 = -0x1CFF;
            pG->f19AB4 = -0x1CFF;
            pG->f19AA8 = -0x1CFF;
            pG->f19C36 = -0x5FAC;
            pG->f19AB8 = -0x5FAC;
            pG->f19AB0 = -0x5FAC;
            pG->f19AE6 = 0x800;
            pG->f19CDE = 0;
            pG->f19AAC = 0;
            pG->f19C22 = 0;
            pG->f215FC = 3;
            if (D_800c76b0.f19A3C & 1) {
                pG->f19A88 = 13;
                pG->f19C72 = 400;
            } else {
                pG->f19A88 = 12;
                pG->f19C72 = 200;
            }
        } else {
            if (!(D_800c76b0.f19A5C & 0x40000000)) {
                pG->f215F8 = 0;
                pG->f215FA = 0;
                pG->f19C34 = 0x4972;
                pG->f19AB4 = 0x4972;
                pG->f19AA8 = 0x4972;
                pG->f19C36 = -0xC5C;
                pG->f19AB8 = -0xC5C;
                pG->f19AB0 = -0xC5C;
                pG->f19CDE = 0;
                pG->f19AAC = 0;
                pG->f19AE6 = 0x800;
                pG->f19C22 = 0;
                pG->f215FC = 0;
                pG->f21960 = 200;
                pG->f2195F = 0;
            } else {
                pG->f215FA = 4;
                pG->f215F8 = 0;
                pG->f19C34 = -0x4600;
                pG->f19AB4 = -0x4600;
                pG->f19AA8 = -0x4600;
                pG->f19C34 = -0x54DA;
                pG->f19AB8 = -0x54DA;
                pG->f19AB0 = -0x54DA;
                pG->f19CDE = 0;
                pG->f19AAC = 0;
                pG->f19AE6 = 0x190;
                pG->f19C22 = 0;
                pG->f215FC = 0;
                pG->f21960 = 200;
                pG->f2195F = 0;
            }
            pG->f19A88 = 0;
            if (D_800c76b0.f19A5C < 0) {
                pG->f19A88 = 1;
            }
            D_800c76b0.f2149A = 200;
            pG->f19C72 = 200;
        }
        pG->f19D34 = 0;
        pG->f19D36 = 0;
        ovl03_D_80160c18 = 0;
        D_800c76b0.f2148E = D_800e923e;
        statcore_init_player_inventory();
    } else {
        if (D_800c76b0.f19A3C & 0x2000) {
            D_800c76b0.f19A3C &= ~0x20;
            D_800c76b0.f19A5C &= ~0x04000000;
            pG->f215F8 = D_80131780.f48;
            pG->f215FA = D_80131780.f49;
            pG->f215FC = D_80131780.f4A;
            D_8012bf98.f0A = pG->f21498 = D_80131780.f4B;
            D_8012bf98.f08 = pG->f21499 = D_80131780.f4C;
            pG->f19A88 = D_80131780.f4E;
            pG->f19AA8 = D_80131780.f7E;
            pG->f19AAC = D_80131780.f80;
            pG->f19AB0 = D_80131780.f82;
            pG->f19AE6 = D_80131780.f84;
            pG->f19C22 = D_80131780.f80 / -1800;
            pG->f21488 = 8;
            D_800e8ec8 = D_80131780.f50;
            D_80131780.f78E = D_800c76b0.f2148E;
            D_800c76b0.f2149A = 200;
            D_800c76b0.f2148E = D_80131780.f4D;
            pG->f19C72 = 200;
            D_800e9243.v = 0;
        } else {
            pG->f19A88 = pG->f2148A;
            pG->f19AA8 = pG->f214A2;
            pG->f19AAC = pG->f214A4;
            pG->f19AB0 = pG->f214A6;
            pG->f19AE6 = pG->f2195C;
            pG->f19C22 = pG->f214A4 / -1800;
            pG->f19C72 = pG->f2149A;
        }
        D_800c76b0.f215FE = 0xFF;
    }

    statcore_init_session_flags();
    switch (D_800c76b0.f19A4A) {
    case 0:
    case 1:
        bgm_ctrl_load_player_se_bank(0, 0);
        break;
    case 2:
    case 3:
        bgm_ctrl_load_player_se_bank(1, 0);
        break;
    case 4:
        if (D_800c76b0.f19A3C & 1) {
            bgm_ctrl_load_player_se_bank(13, 0);
        } else {
            bgm_ctrl_load_player_se_bank(12, 0);
        }
        break;
    }
    bgm_ctrl_reset_bgm_slots();
    esp_system_init();
    em_mgr_init_overlay_tables();
    rdt_room_reset_heap();
    pG->f19D38 = &pG->f19A80;
    pG->f19A80 = 1;
    pG->f18284 = pG->f18280;
    pl_init_model_and_state(&pG->f19A80);
    npcai_register_all_handlers();
    shadow_system_init();
    scd_init_all_threads();
    rdt_room_load_all();
    D_800c76b0.f19A3C |= 0x40000000;
    pG->f18534 = n64_sched_wait_retrace(-1);
    D_800e9174.f0E = 2;
    fade_set_bg_clear_mode(0, 0);
    D_800e9174.f0F = 1;
    camutil_switch_camera_cut(pG->f215FC);
    camutil_check_camera_zones(1);
}
