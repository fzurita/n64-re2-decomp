/* Merged Pure-C TU: ovl01/game/ovl01_mod_155 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1825E];
    u16 f1825E;
    u8 pad18260[4];
    s32 f18264;
    u8 pad18268[0x1C];
    u8 *f18284;
    u8 pad18288[0x17B8];
    u8 f19A40;
    u8 pad19A41[0x1B];
    s32 f19A5C;
    u8 pad19A60[0x74F9];
    u8 f20F59;
    s8 f20F5A;
} Sys5497C;
typedef struct {
    u8 pad0[0x2D9];
    u8 f2D9;
    u8 pad2DA[0xA];
    u8 f2E4;
} Work5497C;
typedef struct {
    u8 pad0[0xE];
    u8 fE;
} S_800e9174;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[0x2D1];
    u8 f2D5;
    u8 pad2D6[2];
    u8 f2D8;
    u8 pad2D9;
    u8 f2DA;
    u8 f2DB;
    u8 f2DC;
    u8 f2DD;
    u8 pad2DE[0x22];
    u8 f300[0x16C][0x10];
} S_10d940;
typedef struct {
    u8 pad0[0x20F5B];
    u8 f20F5B;
    u8 pad20F5C[0x6A1];
    u8 f215FD;
} S_800c76b0;
typedef struct {
    u16 d[8];
} Entry16;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad1[0x20F58 - 0x18288];
    u8 f20f58;
    u8 f20f59;
    u8 pad2[1];
    u8 f20f5b;
} S550ecG;
typedef struct {
    u8 pad[0xE];
    u8 fe;
} S550ecE;
typedef struct {
    u8 pad[0x2DD];
    u8 f2dd;
} S550ecObj;

extern s32 D_800b8d70;
extern s32 D_800b8d8c;
extern s32 D_800b8dc4;
extern s32 D_800b8df0;
extern s32 D_800b8e18;
extern s32 D_800b8e30;
extern s32 D_800b8e38;
extern s32 D_800b8e6c;
extern s32 D_800b8e88;
extern s32 D_800b8eb0;
extern s32 D_800b8ecc;
extern s32 D_800e8ce0;
extern s32 D_8010da20;
extern s32 D_8010da24;
extern u8 D_8010da28;
extern u8 D_80139bee;
extern u8 D_80139bef;
extern u8 *D_800c52dc;
extern Entry16 D_8010c280[0x16C];
extern s32 D_8010d944;
extern s32 D_8010bfa8;

extern s32 pc_term_read_input_line(s32, s32);
extern s32 pc_term_update_window_anim(void);
extern void pc_term_print_stream(s32, void *, s32 *);
extern void pc_term_clear_screen_buf(void);
extern void pc_term_build_glyph_entries(s32);
extern void pc_term_render_sprites(s32);
extern s32 re2_strcmp(void *, void *);
extern void bitflag_set(void *, s32);
extern void main_set_room_camera_cut(s32);
extern void prim_load_rom_tex(void *, void *, s32, s32);
extern void task_sleep(s32);
extern s32 pc_term_step_border_anim(s32, s32, s32, s32);
extern void pc_term_unpack_sprite_entry(void *, void *);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern void task_exit(void);
extern void task_resume(s32);
void pc_term_open_session(s32 arg0, s32 arg1);
void pc_term_close_session(s32 arg0);

void pc_rodem_registry_task(void) {
    extern Sys5497C D_800c76b0;
    extern Work5497C *D_8010d940;

    Work5497C *w;
    s32 state;

    w = D_8010d940;
    if (pc_term_update_window_anim() == 0) {
        switch (D_8010da28) {
        case 0:
            if (D_8010da24 != 0 && (D_800c76b0.f18264 & 0x1000)) {
                D_8010da20 = 1;
            }
            break;
        case 1:
            if (D_8010da24 != 0) {
                if (D_800c76b0.f1825E & 0xF0) {
                    D_8010da20 = 1;
                }
                if (D_800c76b0.f1825E & 0xF) {
                    D_8010da20 = 1;
                }
            }
            break;
        }
        if (D_8010da20 != 0) {
            D_80139bef = 0;
            D_80139bee = 0;
        }
        state = D_800c76b0.f20F59;
        switch (state) {
        case 0:
            D_8010d940 = (Work5497C *)D_800c76b0.f18284;
            w = D_8010d940;
            D_800c76b0.f18284 = (u8 *)w + 0x5320;
            if (D_800c76b0.f19A5C & 0x200) {
                pc_term_open_session(D_800c76b0.f19A40 >> 4, 0);
                pc_term_print_stream(0, &D_800b8d70, &D_8010da24);
            } else {
                pc_term_open_session(D_800c76b0.f19A40 >> 4, 1);
            }
            D_8010da24 = 0;
            D_8010da20 = 0;
            if (D_800c76b0.f19A5C & 0x200) {
                D_800c76b0.f20F59 = 8;
                break;
            }
            D_800c76b0.f20F59 = 1;
            /* fallthrough */
        case 1:
            pc_term_print_stream(1, &D_800b8d8c, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 2;
            }
            break;
        case 2:
            D_80139bef = 0xC;
            pc_term_print_stream(1, &D_800b8dc4, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 3;
            }
            break;
        case 3:
            D_80139bef = 2;
            pc_term_print_stream(1, &D_800b8df0, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 4;
            }
            break;
        case 4:
            D_80139bef = 3;
            pc_term_print_stream(1, &D_800b8e18, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 5;
                D_800c76b0.f20F5A = 1;
            }
            break;
        case 5:
            if (pc_term_read_input_line(8, 0) != 0) {
                D_800c76b0.f20F5A = 2;
                if (re2_strcmp(&w->f2E4, &D_800b8e30) == 0) {
                    D_800c76b0.f20F59 = 7;
                    pc_term_clear_screen_buf();
                } else {
                    D_800c76b0.f20F59 = 6;
                }
            }
            break;
        case 6:
            D_80139bef = 4;
            pc_term_print_stream(1, &D_800b8e38, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 4;
            }
            break;
        case 7:
            D_80139bef = 6;
            pc_term_print_stream(1, &D_800b8e6c, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f19A5C |= 0x200;
                bitflag_set(&D_800e8ce0, 0x5B);
                D_800c76b0.f20F59 = 0xC;
            }
            break;
        case 8:
            D_80139bef = 8;
            pc_term_print_stream(1, &D_800b8e88, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 9;
            }
            break;
        case 9:
            D_80139bef = 9;
            pc_term_print_stream(1, &D_800b8eb0, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 0xA;
            }
            break;
        case 10:
            D_80139bee = 0xA;
            D_80139bef = 0xB;
            pc_term_print_stream(1, &D_800b8ecc, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f19A5C &= ~0x200;
                pc_term_close_session(1);
                return;
            }
            break;
        case 11:
            pc_term_close_session(1);
            return;
        case 12:
            pc_term_close_session(0);
            return;
        }
        if (w->f2D9 == 1) {
            w->f2D9 = 0;
            D_800c76b0.f20F59 = 0xB;
        }
    }
    if ((D_8010da20 & D_8010da24) || (state != D_800c76b0.f20F59)) {
        D_80139bef = 0;
        D_8010da24 = 0;
        D_8010da20 = 0;
        D_80139bee = 0;
    }
    pc_term_build_glyph_entries(1);
    pc_term_render_sprites(0x16C);
}

void pc_term_open_session(s32 arg0, s32 arg1) {
    extern S_800c76b0 D_800c76b0;
    extern S_800e9174 D_800e9174;
    extern S_10d940 *D_8010d940;

    S_10d940 *p;
    u32 i;

    D_800e9174.fE = 0;
    p = D_8010d940;
    prim_load_rom_tex(D_800c52dc + 0x3B800, &D_8010d944, 0x14D4, 1);
    D_800e9174.fE = 0;
    pc_term_clear_screen_buf();
    for (i = 0; i < 0x16C; i++) {
        pc_term_unpack_sprite_entry(p->f300[i], &D_8010c280[i]);
    }
    p->f2DA = 0x40;
    p->f2DB = 4;
    p->f3 = 0;
    p->f2 = 0;
    p->f2D5 = 0;
    p->f2D8 = 0;
    p->f2DC = 0;
    p->f2DD = D_800c76b0.f215FD;
    main_set_room_camera_cut(arg0);
    task_sleep(1);
    if (arg1 != 0) {
        sndmgr_queue_sfx_3d(0x02060000, 0);
        D_800c76b0.f20F5B = 0;
        while (pc_term_step_border_anim(0xC, 0xA, 0xFC, 0x8B) != 0) {
            pc_term_render_sprites(0x16C);
            task_sleep(1);
        }
    }
}

void pc_term_close_session(s32 arg0) {
    extern S550ecG D_800c76b0;
    extern S550ecE D_800e9174;
    extern S550ecObj *D_8010d940;

    S550ecObj *p = D_8010d940;

    if (arg0 != 0) {
        sndmgr_queue_sfx_3d(0x02070000, 0);
        D_800c76b0.f20f5b = 1;
        while (pc_term_step_border_anim(0xC, 0xA, 0xFC, 0x8B) != 0) {
            task_sleep(1);
        }
    }
    D_800c76b0.f20f58 = 0;
    D_800c76b0.f20f59 = 0;
    D_800c76b0.f18284 -= 0x5320;
    main_set_room_camera_cut(p->f2dd);
    D_800e9174.fe = 2;
    D_8010bfa8 <<= 1;
    task_resume(0);
    D_800e9174.fe = 2;
    task_exit();
}
