typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} ItemSlot;

typedef struct {
    u8 pad00[0x1825E];
    u16 f1825E;
    u8 pad18260[4];
    u32 f18264;
    u8 pad18268[0x1C];
    u8 *f18284;
    u8 pad18288[0x17B8];
    u8 f19A40;
    u8 pad19A41[0x1B];
    u32 f19A5C;
    u8 pad19A60[0x74F9];
    u8 f20F59;
    u8 f20F5A;
    u8 pad20F5B[0x6A1];
    s16 f215FC;
    u8 pad215FE[0x21A];
    ItemSlot f21818[12];
} GlobalC76B0;

typedef struct {
    u8 pad00[0x2D9];
    u8 f2D9;
} WorkD940;

typedef struct {
    u8 pad00[0xD00C];
    u8 fD00C;
    u8 padD00D[2];
    u8 fD00F;
} MsgWork;

extern u8 D_800b8c30[];
extern u8 D_800b8c64[];
extern u8 D_800b8c88[];
extern u8 D_800b8cac[];
extern u8 D_800b8cdc[];
extern u8 D_800b8ce0[];
extern u8 D_800b8d0c[];
extern u8 D_800b8d30[];
extern GlobalC76B0 D_800c76b0;
extern u32 D_800e8ce0;
extern u32 D_800e8ec0;
extern MsgWork D_800fe288;
extern WorkD940 *D_8010d940;
extern u8 D_8010d960[];
extern u16 D_8010da00[];
extern u32 D_8010da14;
extern u32 D_8010da18;
extern u8 D_8010da1c;
extern u8 D_80139be0;
extern u8 *D_80139be4;
extern u8 *D_80139be8;

void main_set_room_camera_cut(s32);
void msg_open_dialogue(s32, s32, s32, u32);
void task_sleep(s32);
s32 pc_term_read_input_line(s32, s32);
s32 pc_term_update_window_anim(void);
void pc_term_print_stream(s32, u8 *, u32 *);
void pc_term_clear_screen_buf(void);
void pc_term_build_glyph_entries(s32);
void pc_term_render_sprites(s32);
void pc_term_open_session(s32, s32);
void pc_term_close_session(s32);
void sndmgr_queue_sfx_3d(s32, s32);
void bitflag_set(u32 *, s32);
s32 bitflag_test(u32 *, s32);
s32 statcore_find_item_slot(s32);
void statcore_compact_inventory(void);

void pc_rpd_door_lock_task(void) {
    WorkD940 *work = D_8010d940;
    u32 state;
    s32 i;

    if (pc_term_update_window_anim() == 0) {
        switch (D_8010da1c) {
        case 0:
            if (D_8010da18 != 0 && (D_800c76b0.f18264 & 0x1000)) {
                D_8010da14 = 1;
            }
            break;
        case 1:
            if (D_8010da18 != 0) {
                if (D_800c76b0.f1825E & 0xF0) {
                    D_8010da14 = 1;
                }
                if (D_800c76b0.f1825E & 0xF) {
                    D_8010da14 = 1;
                }
            }
            break;
        }
        if (D_8010da14 != 0) {
            D_80139be8 = 0;
            D_80139be4 = 0;
        }
        state = D_800c76b0.f20F59;
        switch (state) {
        case 0:
            D_8010d940 = (WorkD940 *)D_800c76b0.f18284;
            D_800c76b0.f18284 += 0x5320;
            work = D_8010d940;
            pc_term_open_session(D_800c76b0.f19A40 >> 4, 1);
            D_80139be0 = statcore_find_item_slot(0x35);
            if ((s8)D_80139be0 < 0) {
                D_80139be0 = statcore_find_item_slot(0x35);
            }
            D_8010da18 = 0;
            D_8010da14 = 0;
            D_800c76b0.f20F59 = 1;

        case 1:
            D_80139be8 = &D_8010d960[D_8010da00[0]];
            pc_term_print_stream(1, D_800b8c30, &D_8010da18);
            if (D_8010da18 & D_8010da14) {
                D_800c76b0.f20F59 = 2;
            }
            break;

        case 2:
            if (bitflag_test(&D_800e8ce0, 0x46) != 0) {
                D_80139be4 = &D_8010d960[D_8010da00[1]];
                D_80139be8 = &D_8010d960[D_8010da00[2]];
                pc_term_print_stream(1, D_800b8c64, &D_8010da18);
                if (D_8010da18 & D_8010da14) {
                    D_800c76b0.f20F59 = 0xB;
                }
            } else {
                D_80139be4 = &D_8010d960[D_8010da00[3]];
                D_80139be8 = &D_8010d960[D_8010da00[4]];
                pc_term_print_stream(1, D_800b8c88, &D_8010da18);
                if (D_8010da18 & D_8010da14) {
                    D_800c76b0.f20F59 = 3;
                }
            }
            break;

        case 3:
            D_80139be4 = &D_8010d960[D_8010da00[5]];
            D_80139be8 = &D_8010d960[D_8010da00[6]];
            pc_term_print_stream(1, D_800b8cac, &D_8010da18);
            if (D_8010da18 & D_8010da14) {
                if (bitflag_test(&D_800e8ce0, 0x46) != 0) {
                    D_800c76b0.f20F59 = 0xB;
                } else {
                    D_800c76b0.f20F59 = 4;
                }
            }
            break;

        case 4:
            if (statcore_find_item_slot(0x35) >= 0) {
                D_800fe288.fD00F = 0x35;
                msg_open_dialogue(0, 0x100, 7, 0xFF000000);
            } else {
                D_800c76b0.f20F59 = 0xB;
            }
            D_800c76b0.f20F59 = 5;
            break;

        case 5:
            if (!(D_800fe288.fD00C & 0x80)) {
                if (statcore_find_item_slot(0x35) >= 0) {
                    if (!(D_800fe288.fD00C & 1)) {
                        s32 idx;
                        bitflag_set(&D_800e8ce0, 0x46);
                        idx = statcore_find_item_slot(0x35);
                        D_800c76b0.f21818[idx].id = 0;
                        D_800c76b0.f21818[idx].qty = 0;
                        D_800c76b0.f21818[idx].flag = 0;
                        statcore_compact_inventory();
                        D_800c76b0.f20F59 = 6;
                    } else {
                        pc_term_print_stream(0, D_800b8cdc, &D_8010da18);
                        pc_term_clear_screen_buf();
                        D_800c76b0.f20F59 = 0xB;
                    }
                } else {
                    D_800c76b0.f20F59 = 0xB;
                    pc_term_print_stream(0, D_800b8cdc, &D_8010da18);
                }
            }
            break;

        case 6:
            D_80139be8 = &D_8010d960[D_8010da00[7]];
            pc_term_print_stream(1, D_800b8ce0, &D_8010da18);
            if (D_8010da18 != 0) {
                D_800c76b0.f20F59 = 7;
            }
            break;

        case 7:
            {
                s32 saved = D_800c76b0.f215FC;
                if (!(D_800c76b0.f19A5C & 0x40000000) || bitflag_test(&D_800e8ec0, 0x11) == 0) {
                    main_set_room_camera_cut(9);
                    for (i = 0; i < 60; i++) {
                        task_sleep(1);
                    }
                    sndmgr_queue_sfx_3d(0x02120000, 0);
                    for (i = 0; i < 60; i++) {
                        task_sleep(1);
                    }
                }
                main_set_room_camera_cut(2);
                for (i = 0; i < 60; i++) {
                    task_sleep(1);
                }
                sndmgr_queue_sfx_3d(0x02120000, 0);
                for (i = 0; i < 60; i++) {
                    task_sleep(1);
                }
                if (D_800c76b0.f19A5C & 0x40000000) {
                    main_set_room_camera_cut(0xC);
                    for (i = 0; i < 60; i++) {
                        task_sleep(1);
                    }
                    sndmgr_queue_sfx_3d(0x02120000, 0);
                    for (i = 0; i < 60; i++) {
                        task_sleep(1);
                    }
                }
                main_set_room_camera_cut(saved);
                D_800c76b0.f20F59 = 8;
            }
            break;

        case 8:
            D_80139be8 = &D_8010d960[D_8010da00[8]];
            pc_term_print_stream(1, D_800b8d0c, &D_8010da18);
            if (D_8010da18 & D_8010da14) {
                D_800c76b0.f20F59 = 0xB;
            }
            break;

        case 9:
            D_80139be8 = &D_8010d960[D_8010da00[9]];
            pc_term_print_stream(1, D_800b8d30, &D_8010da18);
            D_8010da1c = 1;
            if (D_8010da18 & D_8010da14) {
                pc_term_clear_screen_buf();
                D_800c76b0.f20F59 = 0xB;
                D_8010da1c = 0;
            }
            break;

        case 10:
            if (pc_term_read_input_line(0, 2) != 0) {
                pc_term_clear_screen_buf();
                D_800c76b0.f20F5A = 2;
                D_800c76b0.f20F59 = 0xB;
            }
            break;

        case 11:
            pc_term_close_session(1);
            return;
        }

        if (work->f2D9 == 1) {
            work->f2D9 = 0;
            D_800c76b0.f20F59 = 0xB;
        }
    }

    if ((D_8010da14 & D_8010da18) || state != D_800c76b0.f20F59) {
        D_80139be8 = 0;
        D_8010da18 = 0;
        D_8010da14 = 0;
        D_80139be4 = 0;
    }
    pc_term_build_glyph_entries(1);
    pc_term_render_sprites(0x16C);
}
