/* Merged Pure-C TU: ovl01/game/ovl01_mod_198 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVEC;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC;
typedef struct {
    union {
        u32 w;
        struct {
            u16 x;
            u16 z;
        } s;
    } off;
    u16 p[8];
} AotBox;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0A;
    u16 f0C;
    u16 f0E;
    u16 f10;
    u16 f12;
} AotEntry;
typedef struct {
    u8 pad00[0xB];
    s8 f0B;
    u8 pad0C[0x1C];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
} Obj736B0;
typedef struct {
    u8 pad00[0x2A];
    u16 f2A;
    u8 pad2C[6];
    u16 f32;
    u8 pad34[0x334];
} Elem368;
typedef struct {
    u8 pad0[0x18288];
    Obj736B0 *f18288;
    u8 pad1828C[0x224];
    AotEntry *f184B0[32];
    u8 pad18530[0x1808];
    Elem368 *f19D38[64];
    u8 pad19E38[0x410];
    Elem368 f1A248[32];
    u8 pad20F48[0xC];
    u8 f20F54;
    u8 pad20F55[0x673];
    s16 f215C8;
    s16 f215CA;
} GlobalC76B0;
typedef struct {
    u8 pad[0x215C8];
    u16 unk215C8;
    u16 unk215CA;
} S_800c76b0;
typedef struct {
    u8 pad0[0xF];
    u8 fF;
    u8 f10;
} S_arg0;
typedef struct {
    u32 f0;
    u8 pad4[0x2B4];
    u16 f2B8;
} S_pl;
typedef struct {
    u8 pad0[0x184A8];
    S_arg0 *f184A8;
    u8 pad184AC[0x15B0];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x29C];
    s32 f19D00;
    u8 pad19D04[0x38];
    S_pl *f19D3C;
    u8 pad19D40[0x722D];
    s8 f20F6D;
    u8 pad20F6E[0x306];
    void *f21274;
    u8 pad21278[0x598];
    u32 f21810;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[0xD00F];
    u8 fD00F;
} S_800fe288;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot4;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x659C];
    u8 f20000[0xF6D];
    u8 f20F6D;
    u8 pad20F6E[0x306];
    s32 f21274;
    u8 pad21278[0x5A0];
    Slot4 f21818[4];
} S_800c76b0_u3;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} S_800fe288_u3;
typedef struct {
    u8 pad0[0x18530];
    s32 f18530;
    u8 pad1[0x19A3C - 0x18534];
    s32 f19a3c;
    u8 pad2[0x19A5C - 0x19A40];
    s32 f19a5c;
    s32 f19a60;
    u8 pad3[0x19A85 - 0x19A64];
    s8 f19a85;
    s8 f19a86;
    u8 pad4[0x20F55 - 0x19A87];
    u8 f20f55;
} S73e38C76b0;
typedef struct {
    u8 pad[0xD00F];
    u8 fd00f;
} S73e38Fe288;
typedef struct {
    u8 f00;
    u8 pad[0x43];
    s32 f44;
} S73e38131780;
typedef struct {
    u8 f00;
    u8 f01;
    s16 f02;
    u8 pad[3];
    u8 f07;
} S73e38Arg;
typedef struct {
    u8 pad[0x19A60];
    s32 f19a60;
} S73f64;
typedef struct {
    u8 pad[0x18288];
    void *ptr;
} Unk74024;
typedef struct {
    s32 f00;
    u8 pad[0x24];
    s32 pos[3];
} Ent7404c;
typedef struct {
    u8 pad[0x18288];
    Ent7404c *f18288;
} G800c76b0;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad1[0x750A];
    u8 f20F6E;
    u8 pad2[0x309];
    void *f21278;
    u8 pad3[0x20F];
    u8 f2148B;
} S_800c76b0_u11;
typedef struct {
    u8 pad[0xD];
    u8 fD;
} S_801152cc;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
    u8 pad1[0x20];
    s32 f_19a60;
    u8 pad2[0x750A];
    u8 f_20f6e;
    u8 pad3[0x309];
    s32 f_21278;
} S_800c76b0_u12;
typedef struct {
    u8 pad0[0xD00C];
    u8 f_d00c;
} S_800fe288_u12;
typedef struct {
    u8 pad0[0x20F5F];
    u8 f20F5F;
    u8 pad1[0xE];
    s8 f20F6E;
    u8 pad2[0x21278 - 0x20F6F];
    void *f21278;
} Unk74230;
typedef struct {
    u8 pad[0xD];
    u8 fD;
    u8 fE;
    u8 fF;
} Sub74230;
typedef struct {
    u8 pad0[0x68];
    s16 f68;
    u8 pad6A[0x368 - 0x6A];
} Ent368;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1A248 - 0x19A64];
    Ent368 f1A248[32];
    u8 pad20F48[0x20F5F - 0x20F48];
    u8 f20F5F;
    u8 pad20F60[0x20F6E - 0x20F60];
    u8 f20F6E;
    u8 pad20F6F[0x21278 - 0x20F6F];
    u32 f21278;
} GlobalC76B0_u14;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x22];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[0xE];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} Sub_18288;
typedef struct {
    u8 pad0[0x18288];
    Sub_18288 *f18288;
} S_800c76b0_u15;
typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} Sub_1152cc;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} Arg_74464;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19A5C;
    s32 f19A60;
} S_800c76b0_u16;
typedef struct {
    u8 f0;
    u8 pad[0x43];
    s32 f44;
} S_80131780;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} S_arg0_u17;
typedef struct {
    u8 pad0[0x10];
    u16 f10;
    u8 f12;
} S_184B0;
typedef struct {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
} S_18294;
typedef struct {
    u32 f0;
    u8 pad4[0x364];
} S_en;
typedef struct {
    u8 pad0[0x18294];
    S_18294 *f18294;
    u8 pad18298[0x218];
    S_184B0 *f184B0[32];
    s32 f18530;
    u8 pad18534[0x1528];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x28B];
    u8 f19CEF;
    u8 pad19CF0[0x558];
    S_en f1A248[1];
    u8 pad1A5B0[0x69BD];
    s8 f20F6D;
    u8 pad20F6E[0x306];
    void *f21274;
    u8 pad21278[0x380];
    s16 f215F8;
    u8 pad215FA[0x9E];
    u32 f21698[8];
    u32 f216B8[8];
    u8 pad216D8[0x138];
    u32 f21810;
    u8 pad21814[0x2C];
    u8 f21840;
} S_800c76b0_u17;
typedef struct {
    u32 f0;
} S_801317c4;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot74860;
typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[2];
    u8 f6;
} Cmd74860;
typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u16 fE;
} Script74860;
typedef struct {
    u32 f0;
    u8 pad4[0x364];
} Ent74860;
typedef struct {
    u8 pad0[0x184B0];
    u8 *f184B0[32];
    u8 *f18530;
    u8 pad18534[0x1528];
    u32 f19A5C;
    u8 pad19A60[0x7E8];
    Ent74860 f1A248[16];
    u8 pad1D8C8[0x368D];
    u8 f20F55;
    u8 pad20F56[0x17];
    u8 f20F6D;
    u8 pad20F6E[0x306];
    u32 f21274;
    u8 pad21278[0x388];
    s16 f21600;
    u8 pad21602[0x20E];
    u8 f21810[8];
    Slot74860 slots[10];
    u8 f21840;
} S_c76b0;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
    u8 padD00D[2];
    u8 fD00F;
} S_fe288;
typedef struct {
    u8 f0;
} S_12bfa8;
typedef struct {
    u8 f0;
} S_131780;
typedef struct {
    u8 pad[0x19A40];
    u8 f19a40;
} S74bac;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S74bacArg;
typedef struct {
    u32 f0;
    u8 pad4[0x1A4];
    s16 f1A8;
    u8 pad1AA[0x1BE];
} S_obj;
typedef struct {
    u8 pad0[2];
    u8 f2;
} S_rdt;
typedef struct {
    u8 pad0[0x1827C];
    S_rdt *f1827C;
    u8 pad18280[0xC];
    S_obj **f1828C;
    u8 pad18290[0x17CC];
    u32 f19A5C;
    u8 pad19A60[0x1C8];
    s16 f19C28;
    u8 pad19C2A[0x48];
    s16 f19C72;
    u8 pad19C74[0xC8];
    S_obj *f19D3C;
} S_800c76b0_u20;
typedef struct {
    u8 pad0[0x2C0];
    S_obj *f2C0[1];
} S_800e1130;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s32 pad;
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} Quad16;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
} Entry_74d64;
typedef struct {
    u8 pad0[0x184B0];
    Entry_74d64 *f184B0[64];
    u8 pad185B0[0x89A4];
    u8 f20F54;
} S_800c76b0_u21;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[9];
    u8 f9;
    s16 fA;
} Entry12;
typedef struct {
    u8 pad0[0x34];
    void *f34;
} RoomObj;
typedef struct {
    u8 pad0[0x1827C];
    RoomObj *f1827C;
} S_800c76b0_u22;

extern s32 (*k_aot_handler_table[])(void *);
extern s32 g_aot_saved_hit_idx_a;
extern s32 g_aot_saved_hit_idx_b;
extern u16 g_aot_saved_hit_idx_a_lo;
extern u16 g_aot_saved_hit_idx_b_lo;
extern s32 g_aot_discard_key_slot;
extern s32 k_scd_flag_bank_ptrs;
extern u8 g_stat_work_itembox_id;
extern s16 g_aot_itembox_lid_vel;
extern s16 g_aot_itembox_lid_accel;
extern Ent368 *g_aot_itembox_omodel_ptr;
extern s32 g_aot_lockpick_item_slot;
extern Cmd74860 *g_aot_lockpick_reward_cmd;
extern u8 *g_aot_lockpick_saved_scd_ptr;
extern S_800e1130 g_player_actor;
extern S_obj g_omodel_array[];

extern void camutil_rotate_vec_y(s16, SVEC *, SVEC *);
extern s32 statcore_find_item_slot(s32);
extern void statcore_compact_inventory(void);
extern s32 scd_spawn_event_thread();
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
void aot_door_key_discard_task(void);
void aot_typewriter_save_task(void);
void aot_item_box_open_task(void);
void aot_lockpick_cabinet_task(void);

s32 aot_check_actor_triggers(Obj736B0 *arg0, s32 arg1, s32 arg2) {
    extern s32 geom2d_point_in_quad(void *, void *);
    extern s32 geom2d_point_in_rect(void *, void *);
    extern GlobalC76B0 g_game_state;
    extern AotEntry *g_aot_cur_entry_ptr;

    SVEC sv;
    VEC v;
    AotBox box;
    u32 count;
    u32 total;
    s32 idx;
    AotEntry *aot;

    sv.x = 0x26C;
    sv.z = 0;
    camutil_rotate_vec_y(arg0->f66, &sv, &sv);
    count = 0;
    v.x = sv.x + arg0->f28;
    v.z = sv.z + arg0->f30;
    g_game_state.f18288 = arg0;
    total = g_game_state.f20F54;

    if (total != 0) {
        idx = 0;
        do {
            g_aot_cur_entry_ptr = aot = g_game_state.f184B0[idx++];
            if (aot != NULL) {
                g_aot_saved_hit_idx_a = g_game_state.f215C8;
                g_aot_saved_hit_idx_b = g_game_state.f215CA;
                count++;
                if ((aot->f01 & arg1) && (aot->f01 & 0x10) == arg2 && ((aot->f02 & 0x80) || arg0->f1A2 == aot->f02)) {
                    if (aot->f03 & 0x80) {
                        if (aot->f03 & 0x40) {
                            box.off.s.x = g_game_state.f19D38[aot->f03 & 0x3F]->f2A;
                            box.off.s.z = g_game_state.f19D38[aot->f03 & 0x3F]->f32;
                        } else {
                            box.off.s.x = g_game_state.f1A248[aot->f03 & 0x3F].f2A;
                            box.off.s.z = g_game_state.f1A248[aot->f03 & 0x3F].f32;
                        }
                    } else {
                        box.off.w = 0;
                    }

                    if (aot->f01 & 0x80) {
                        box.p[0] = box.off.s.x + aot->f04;
                        box.p[1] = box.off.s.z + aot->f06;
                        box.p[2] = box.off.s.x + aot->f08;
                        box.p[3] = box.off.s.z + aot->f0A;
                        box.p[4] = box.off.s.x + aot->f0C;
                        box.p[5] = box.off.s.z + aot->f0E;
                        box.p[6] = box.off.s.x + aot->f10;
                        box.p[7] = box.off.s.z + aot->f12;
                    } else {
                        box.p[0] = box.off.s.x + aot->f04;
                        box.p[1] = box.off.s.z + aot->f06;
                        box.p[2] = aot->f08;
                        box.p[3] = aot->f0A;
                    }

                    if (aot->f01 & 0x40) {
                        s32 res;
                        if (aot->f01 & 0x80) {
                            res = geom2d_point_in_quad(&arg0->f28, &box);
                        } else {
                            res = geom2d_point_in_rect(&arg0->f28, box.p);
                        }
                        if (res != 0) {
                            g_game_state.f215CA = idx - 1;
                            goto hit;
                        }
                    }
                    if (aot->f01 & 0x20) {
                        s32 res;
                        if (aot->f01 & 0x80) {
                            res = geom2d_point_in_quad(&v, &box);
                        } else {
                            res = geom2d_point_in_rect(&v, box.p);
                        }
                        if (res != 0) {
                            g_game_state.f215C8 = idx - 1;
hit:
                            if (arg2 != 0) {
                                if (aot->f00 != 0) {
                                    arg0->f0B = idx - 1;
                                    if (aot->f01 & 0x80) {
                                        return k_aot_handler_table[aot->f00]((u8 *)aot + 0x14);
                                    } else {
                                        return k_aot_handler_table[aot->f00]((u8 *)aot + 0xC);
                                    }
                                }
                            } else {
                                arg0->f0B = idx - 1;
                                if (aot->f01 & 0x80) {
                                    k_aot_handler_table[aot->f00]((u8 *)aot + 0x14);
                                } else {
                                    k_aot_handler_table[aot->f00]((u8 *)aot + 0xC);
                                }
                            }
                        }
                    }
                }
            }
        } while (count < total);
    }

    if (((u32)arg0 << 1) & 1U) { count += 1; g_aot_saved_hit_idx_a = count; g_aot_saved_hit_idx_b = count; }

    return 0;
}

s32 aot_restore_last_hit(void) {
    extern S_800c76b0 g_game_state;

    g_game_state.unk215C8 = g_aot_saved_hit_idx_a_lo;
    g_game_state.unk215CA = g_aot_saved_hit_idx_b_lo;
    return 0;
}

s32 aot_exec_door(void *arg0) {
    extern void msg_open_dialogue(s32, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void bitflag_set(void *, s32);
    extern s32 bitflag_test(void *, s32);
    extern S_800c76b0_u2 g_game_state;
    extern S_800fe288 g_msg_work;
    extern u8 g_gameloop_ctrl;

    S_800c76b0_u2 *g = &g_game_state;
    S_arg0 *p;
    s32 key;
    s32 slot;

    p = (S_arg0 *)arg0;
    if (g->f19D00 != 0) {
        return 0;
    }
    if ((g->f19A5C & 0x90000000) == 0x90000000 && (g->f19D3C->f0 & 1) && (g->f19D3C->f2B8 & 0x2000)) {
        msg_open_dialogue(0, 0x100, 8, 0xFF000000);
        return 0;
    }
    if ((p->fF & 0x80) && bitflag_test(&g->f21810, p->fF & 0x3F) == 0) {
        key = p->f10;
        if (key == 0xFE) {
            msg_open_dialogue(0, 0x100, 0xA, 0xFF000000);
            sndmgr_queue_sfx_3d(0x02260000, 0);
            goto set_flag;
        }
        if (key == 0xFF) {
            sndmgr_queue_sfx_3d(0x02160000, 0);
            msg_open_dialogue(0, 0x100, 0xB, 0xFF000000);
            return 0;
        }
        slot = statcore_find_item_slot(key);
        if (slot >= 0) {
            g_msg_work.fD00F = key;
            msg_open_dialogue(0, 0x100, 5, 0xFF000000);
            sndmgr_queue_sfx_3d(0x02250000, 0);
            g->f21274 = &aot_door_key_discard_task;
            g->f20F6D = slot + 1;
        set_flag:
            bitflag_set(&g->f21810, p->fF & 0x3F);
            return 0;
        }
        sndmgr_queue_sfx_3d(0x02160000, 0);
        msg_open_dialogue(0, 0x100, key - 0x4C, 0xFF000000);
        return 0;
    }
    g_gameloop_ctrl = 1;
    g_game_state.f184A8 = (S_arg0 *)arg0;
    g_game_state.f19A60 |= 0xFF000000;
    return 0;
}

void aot_door_key_discard_task(void) {
    extern void msg_open_dialogue(s32, s32, s32, s32);
    extern S_800c76b0_u3 g_game_state;
    extern S_800fe288_u3 g_msg_work;

    S_800c76b0_u3 *p = &g_game_state;
    s32 mode = p->f20F6D;

    if (mode == 0) {
        u8 st = g_msg_work.fD00C;
        if (!(st & 0x80)) {
            if (!(st & 1)) {
                p->f21818[g_aot_discard_key_slot].f0 = 0;
                p->f21818[g_aot_discard_key_slot].f2 = 0;
                statcore_compact_inventory();
            } else {
                p->f21818[g_aot_discard_key_slot].f1 = 1;
            }
            p->f21274 = 0;
        }
    } else {
        g_aot_discard_key_slot = mode - 1;
        if (!(g_msg_work.fD00C & 0x80)) {
            if (--p->f21818[g_aot_discard_key_slot].f1 == 0) {
                msg_open_dialogue(0, 0x100, 9, 0xFF000000);
                p->f19A60 |= 0xFF000000;
            } else {
                p->f21274 = 0;
            }
            p->f20F6D = 0;
        }
    }
}

s32 aot_exec_item_pickup(S73e38Arg *arg0) {
    extern S73e38C76b0 g_game_state;
    extern S73e38Fe288 g_msg_work;
    extern s32 g_aot_cur_entry_ptr;
    extern u8 g_stat_work_screen_mode;
    extern S73e38131780 g_gameloop_ctrl;

    u8 val = arg0->f01;
    s32 t;

    g_msg_work.fd00f = val;
    t = g_aot_cur_entry_ptr;
    g_game_state.f20f55 = val;
    g_game_state.f18530 = t;
    if ((g_game_state.f19a3c & 0x40) && val == 0x1E) {
        arg0->f02 = 2;
    }
    if (arg0->f07 & 1) {
        g_game_state.f19a85 = 6;
        g_game_state.f19a86 = 0;
        return 1;
    } else {
        g_stat_work_screen_mode = 2;
        g_gameloop_ctrl.f00 = 1;
        g_gameloop_ctrl.f44 = g_game_state.f19a60;
        g_game_state.f19a5c |= 0x8000;
        return 0;
    }
}

s32 aot_exec_noop(void) {
    return 0;
}

s32 aot_exec_message(void *arg0) {
    extern s32 msg_open_dialogue();

    msg_open_dialogue(0, ((*(u16 *)((s8 *)(arg0) + (2))) + 0x300) & 0xFFFF, (*(u16 *)(arg0)), (*(u16 *)((s8 *)(arg0) + (4))) << 0x10);
    return 0;
}

s32 aot_exec_event_script(void *arg0) {
    extern S73f64 g_game_state;

    if (!(g_game_state.f19a60 & 0x02000000)) {
        scd_spawn_event_thread((*(u16 *)(arg0)), (*(u8 *)((s8 *)(arg0) + (3))));
    }
    return 0;
}

s32 aot_exec_flag_chg(void *arg0) {
    s32 *temp_a2;
    u16 temp_a1;

    temp_a1 = (*(u16 *)((s8 *)(arg0) + (2)));
    temp_a2 = (&k_scd_flag_bank_ptrs)[(*(u16 *)(arg0))] + ((temp_a1 >> 3) & 0x1C);
    if ((*(u16 *)((s8 *)(arg0) + (4))) != 0) {
        *temp_a2 |= 0x80000000U >> (temp_a1 & 0x1F);
    } else {
        *temp_a2 &= ~(0x80000000U >> (temp_a1 & 0x1F));
    }
    return 0;
}

s32 aot_exec_water_level(u16 *arg0) {
    extern Unk74024 g_game_state;

    (*(u16 *)((s8 *)g_game_state.ptr + 0x1A8)) = *arg0;
    return 0;
}

s32 aot_exec_move_actor(Vec16 *arg0) {
    extern G800c76b0 g_game_state;

    s32 *pos = g_game_state.f18288->pos;
    pos[0] += arg0->x;
    pos[1] += arg0->y;
    pos[2] += arg0->z;
    g_game_state.f18288->f00 |= 0x20000;
    return 0;
}

s32 aot_exec_typewriter(void) {
    extern S_800c76b0_u11 g_game_state;
    extern S_801152cc *g_aot_cur_entry_ptr;
    extern u32 g_gameloop_saved_status_flags;

    g_game_state.f21278 = &aot_typewriter_save_task;
    g_game_state.f20F6E = 0;
    g_game_state.f2148B = g_aot_cur_entry_ptr->fD;
    g_gameloop_saved_status_flags = g_game_state.f19A60;
    g_game_state.f19A60 |= 0xFF000000;
    return 0;
}

void aot_typewriter_save_task(void) {
    extern void msg_open_dialogue(s32, s32, s32, s32);
    extern S_800c76b0_u12 g_game_state;
    extern S_800fe288_u12 g_msg_work;
    extern u8 g_gameloop_ctrl;
    extern s32 g_gameloop_saved_status_flags;

    S_800c76b0_u12 *g = &g_game_state;

    switch (g->f_20f6e) {
    case 0:
        if (statcore_find_item_slot(0x1E) >= 0) {
            msg_open_dialogue(0, 0x100, 1, -0x01000000);
            g->f_20f6e = 1;
        } else {
            g->f_19a60 = g_gameloop_saved_status_flags;
            msg_open_dialogue(0, 0x100, 0, -0x01000000);
            g->f_21278 = 0;
            g->f_20f6e = 0;
        }
        break;
    case 1:
        if (!(g_msg_work.f_d00c & 0x80)) {
            if (!(g_msg_work.f_d00c & 1)) {
                g_gameloop_ctrl = 1;
                g->f_19a3c |= 0x40000;
            } else {
                g->f_19a60 = g_gameloop_saved_status_flags;
            }
            g->f_21278 = 0;
            g->f_20f6e = 0;
        }
        break;
    }
}

s32 aot_exec_item_box(void) {
    extern Unk74230 g_game_state;
    extern Sub74230 *g_aot_cur_entry_ptr;

    g_game_state.f20F5F = g_aot_cur_entry_ptr->fD;
    g_stat_work_itembox_id = g_aot_cur_entry_ptr->fF;
    g_game_state.f21278 = &aot_item_box_open_task;
    g_game_state.f20F6E = 0;
    return 0;
}

void aot_item_box_open_task(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GlobalC76B0_u14 g_game_state;
    extern u8 g_stat_work_screen_mode;
    extern u8 g_gameloop_ctrl;
    extern u32 g_gameloop_saved_status_flags;

    GlobalC76B0_u14 *g = &g_game_state;

    switch (g->f20F6E) {
    case 0:
        g_aot_itembox_lid_vel = 1;
        g_aot_itembox_lid_accel = 3;
        g_gameloop_saved_status_flags = g->f19A60;
        g->f19A60 |= 0x7F000000;
        sndmgr_queue_sfx_3d(0x02150000, 0);
        g->f20F6E = 1;
        g_aot_itembox_omodel_ptr = &g->f1A248[g->f20F5F];
    case 1:
        g_aot_itembox_omodel_ptr->f68 -= g_aot_itembox_lid_vel;
        g_aot_itembox_lid_vel += g_aot_itembox_lid_accel;
        if (g_aot_itembox_omodel_ptr->f68 < -399) {
            g->f20F6E = 2;
            g_aot_itembox_lid_accel *= -1;
        }
        break;
    case 2:
        g_aot_itembox_omodel_ptr->f68 -= g_aot_itembox_lid_vel;
        g_aot_itembox_lid_vel += g_aot_itembox_lid_accel;
        if (g_aot_itembox_lid_vel <= 0) {
            g_stat_work_screen_mode = 1;
            g_gameloop_ctrl = 1;
            g_aot_itembox_lid_vel = 0;
            g->f20F6E = 3;
            g->f19A5C |= 0x8000;
        } else {
            break;
        }
    case 3:
        g_aot_itembox_lid_vel++;
        if (g_aot_itembox_lid_vel >= 7) {
            g_aot_itembox_omodel_ptr->f68 = 0;
            g->f20F6E = 0;
            g->f21278 = 0;
        }
        break;
    }
}

s32 aot_exec_damage_zone(Arg_74464 *arg0) {
    extern S_800c76b0_u15 g_game_state;
    extern Sub_1152cc *g_aot_cur_entry_ptr;

    if (!(g_game_state.f18288->f26F & 0x80)) {
        if (g_game_state.f18288->f1F0 & 2) {
            g_game_state.f18288->f1F0 &= ~2;
        } else {
            g_game_state.f18288->f26F |= 0x80;
            g_game_state.f18288->f1F2 -= arg0->f2;
            if (g_game_state.f18288->f1F2 < 0) {
                if (g_game_state.f18288->f4 != 3) {
                    g_game_state.f18288->f4 = 3;
                    g_game_state.f18288->f5 = 0;
                    g_game_state.f18288->f6 = 0;
                    g_game_state.f18288->f7 = 0;
                }
            } else {
                s32 ang;
                g_game_state.f18288->f4 = 2;
                g_game_state.f18288->f5 = arg0->f1;
                g_game_state.f18288->f6 = 0;
                g_game_state.f18288->f7 = 0;
                ang = actor_atan2_xz(
                    (s16)(g_aot_cur_entry_ptr->f4 + (g_aot_cur_entry_ptr->f8 >> 1)),
                    (s16)(g_aot_cur_entry_ptr->f6 + (g_aot_cur_entry_ptr->fA >> 1)),
                    g_game_state.f18288->f2A,
                    g_game_state.f18288->f32
                );
                ang -= g_game_state.f18288->f66;
                g_game_state.f18288->f1E0 = 0xC8;
                actor_apply_local_vel_xz(g_game_state.f18288, ang);
                pad_rumble_add_small(4, 0);
                pad_rumble_add_large(0xA, 0x96, 0);
            }
        }
    }
    return 1;
}

s32 aot_exec_status_screen(void) {
    extern S_800c76b0_u16 g_game_state;
    extern u8 g_stat_work_screen_mode;
    extern S_80131780 g_gameloop_ctrl;

    g_stat_work_screen_mode = 0;
    g_gameloop_ctrl.f0 = 1;
    g_gameloop_ctrl.f44 = g_game_state.f19A60;
    g_game_state.f19A5C |= 0x8000;
    return 0;
}

s32 aot_exec_lockpick_cabinet(S_arg0_u17 *arg0) {
    extern void msg_open_dialogue(s32, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern s32 bitflag_test(void *, u16);
    extern void camutil_switch_camera_cut(u16);
    extern S_800c76b0_u17 g_game_state;
    extern s32 g_aot_cur_entry_ptr;
    extern S_801317c4 g_gameloop_saved_status_flags;

    S_800c76b0_u17 *g = &g_game_state;

    if (g->f21274 == NULL && g->f19CEF == 0 && !(g->f19A5C & 0x8040)) {
        if (((u32)arg0 << 1) & 1U) { s32 t0 = arg0->f0; s32 t1 = arg0->f2; g_aot_cur_entry_ptr = t0 + t1; }
        if (bitflag_test((g->f215F8 >= 4) ? g->f216B8 : g->f21698, g->f184B0[arg0->f2]->f10) == 0) {
            if (bitflag_test(&g->f21810, arg0->f0) == 0) {
                if (statcore_find_item_slot(0x1F) >= 0 || g->f21840 == 0x30) {
                    g->f18530 = g_aot_cur_entry_ptr;
                    g->f20F6D = 1;
                    g->f21274 = &aot_lockpick_cabinet_task;
                } else {
                    msg_open_dialogue(0, 0x100, 2, 0xFF000000);
                }
            } else {
                g->f18530 = g_aot_cur_entry_ptr;
                sndmgr_queue_sfx_3d(0x02280000, 0);
                g->f1A248[g->f184B0[arg0->f2]->f12].f0 |= 0x11;
                camutil_switch_camera_cut(arg0->f4);
                g_gameloop_saved_status_flags.f0 = g_game_state.f19A60;
                g_game_state.f19A60 |= 0xFF000000;
                g_game_state.f19A5C |= 0x40;
                g->f18294->f4 = -0x7FBC;
                g->f18294->f8 = -0x7FBC;
                g->f18294->fC = -0x7F58;
                g->f18294->f10 = -0x7F58;
                g->f18294->f6 = -0x7FBC;
                g->f18294->fA = -0x7F58;
                g->f18294->fE = -0x7F58;
                g->f18294->f12 = -0x7FBC;
                g->f20F6D = 0x23;
                g->f21274 = &aot_lockpick_cabinet_task;
            }
        } else {
            msg_open_dialogue(0, 0x100, 4, 0xFF000000);
        }
    }
    return 0;
}

void aot_lockpick_cabinet_task(void) {
    extern void msg_open_dialogue(s32, s32, s32, u32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern void bitflag_set(void *, u32);
    extern void camutil_switch_camera_cut(s32);
    extern S_c76b0 g_game_state;
    extern S_fe288 g_msg_work;
    extern S_12bfa8 g_stat_work_screen_mode;
    extern S_131780 g_gameloop_ctrl;

    S_c76b0 *g = &g_game_state;
    u8 *cmd = g->f18530 + 12;

    switch (g->f20F6D) {
        case 0:
            break;
        case 1:
            if (g->f21840 == 48) {
                g_msg_work.fD00F = 48;
            } else {
                g_aot_lockpick_item_slot = statcore_find_item_slot(31);
                g_msg_work.fD00F = 31;
            }
            msg_open_dialogue(0, 0x100, 3, 0xFF000000);
            g->f20F6D = 2;
            break;
        case 2:
            if (g_msg_work.fD00C & 0x80) {
                break;
            }
            if (!(g_msg_work.fD00C & 1)) {
                bitflag_set(g->f21810, *(u16 *)cmd);
                sndmgr_queue_sfx_3d(0x02270000, 0);
                if (g->f21840 == 48) {
                    g_msg_work.fD00F = 48;
                } else {
                    g_msg_work.fD00F = 31;
                    g->slots[g_aot_lockpick_item_slot].f1--;
                    if (g->slots[g_aot_lockpick_item_slot].f1 == 0) {
                        g->slots[g_aot_lockpick_item_slot].f2 = 0;
                        g->slots[g_aot_lockpick_item_slot].f0 = 0;
                    }
                    statcore_compact_inventory();
                }
                msg_open_dialogue(0, 0x100, 5, 0xFF000000);
            }
            g->f21274 = 0;
            g->f20F6D = 0;
            break;
        case 4:
            if (g_game_state.f19A5C & 0x8000) {
                break;
            }
            camutil_switch_camera_cut(g->f21600);
            g_game_state.f19A5C &= ~0x100;
            g->f1A248[g_aot_lockpick_reward_cmd->f6].f0 &= ~0x11;
            g->f21274 = 0;
            g->f20F6D = 0;
            break;
        case 5:
            g_aot_lockpick_saved_scd_ptr = g->f18530;
            g_aot_lockpick_reward_cmd = (Cmd74860 *)(g->f184B0[((u16 *)cmd)[1]] + 12);
            g->f18530 = g->f184B0[((u16 *)cmd)[1]];
            g_stat_work_screen_mode.f0 = 2;
            g_game_state.f19A5C = (g_game_state.f19A5C & ~0x40) | 0x8000;
            g_gameloop_ctrl.f0 = 1;
            g_game_state.f19A5C |= 0x100;
            g->f20F55 = g_msg_work.fD00F = ((u8 *)g_aot_lockpick_reward_cmd)[1];
            g->f20F6D--;
            break;
        default:
            g->f20F6D--;
            break;
    }
}

s32 aot_exec_computer_terminal(S74bacArg *arg0) {
    extern S74bac g_game_state;
    extern u8 g_gameloop_ctrl;

    u8 b3 = arg0->f3;
    u8 b1 = arg0->f1;
    g_gameloop_ctrl = 7;
    g_game_state.f19a40 = b1 + (b3 << 4);
    return 0;
}

void aot_update_all_actors(void) {
    extern S_800c76b0_u20 g_game_state;

    S_obj **pp;
    S_obj *p;
    S_obj *end;

    if (g_game_state.f19C72 >= 0) {
        g_game_state.f19C28 = 0;
        if (g_game_state.f19A5C & 0x200000) {
            aot_check_actor_triggers(&g_player_actor, 1, 0x10);
        }
        aot_check_actor_triggers(&g_player_actor, 1, 0);
        for (pp = g_player_actor.f2C0; pp != g_game_state.f1828C; pp++) {
            p = *pp;
            if (p->f0 & 1) {
                p->f1A8 = 0;
                aot_check_actor_triggers(p, 2, 0);
            }
        }
        p = g_omodel_array;
        end = &p[g_game_state.f1827C->f2];
        while (p < end) {
            if (p->f0 & 1) {
                p->f1A8 = 0;
                aot_check_actor_triggers(p, 4, 0);
            }
            p++;
        }
        if (g_game_state.f19D3C->f0 & 1) {
            g_game_state.f19D3C->f1A8 = 0;
            aot_check_actor_triggers(g_game_state.f19D3C, 8, 0);
        }
    }
}

s16 aot_get_water_height_at(s32 arg0, s32 arg1) {
    extern s32 geom2d_point_in_quad(Vec32 *, Quad16 *);
    extern s32 geom2d_point_in_rect(Vec32 *, s16 *);
    extern S_800c76b0_u21 g_game_state;

    Vec32 pt;
    Quad16 q;
    u32 count = g_game_state.f20F54;
    u32 found = 0;
    s32 idx = 0;

    pt.x = arg0;
    pt.y = 0;
    pt.z = arg1;

    while (found < count) {
        Entry_74d64 *e = g_game_state.f184B0[idx++];
        if (e != NULL) {
            found++;
            if (e->f0 == 7) {
                if (e->f1 & 0x80) {
                    q.x0 = e->f4;
                    q.z0 = e->f6;
                    q.x1 = e->f8;
                    q.z1 = e->fA;
                    q.x2 = e->fC;
                    q.z2 = e->fE;
                    q.x3 = e->f10;
                    q.z3 = e->f12;
                    if (geom2d_point_in_quad(&pt, &q) != 0) {
                        return e->f14;
                    }
                } else {
                    if (geom2d_point_in_rect(&pt, &e->f4) != 0) {
                        return e->fC;
                    }
                }
            }
        }
    }
    return 0;
}

u8 flr_get_footstep_type_at(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 geom2d_point_in_rect(VECTOR *, void *);
    extern S_800c76b0_u22 g_game_state;

    VECTOR v;
    u8 *p = g_game_state.f1827C->f34;
    s32 cnt = *(s16 *)p;

    p += 2;
    p += cnt * 12;
    v.vx = arg0;
    v.vz = arg1;
    while (--cnt != -1) {
        s32 val;
        p -= 12;
        val = ((Entry12 *)p)->fA;
        if (!(val & 0x80) && arg2 == (val & 0x7F)) {
            if (geom2d_point_in_rect(&v, p) != 0) {
                return ((Entry12 *)p)->f9;
            }
        }
    }
    return 29;
}
