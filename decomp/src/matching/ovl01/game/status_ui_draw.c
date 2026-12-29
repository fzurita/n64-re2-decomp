/* Merged Pure-C TU: ovl01/game/ovl01_mod_244 (40 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 id;
    u8 num;
    u8 size;
    u8 pad;
} BoxSlot;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0x95E6];
    BoxSlot box[64];
} Sys93DDC;
typedef struct {
    u8 pad0[0x204];
    s32 f204;
    s32 f208;
} Ot93DDC;
typedef struct {
    u8 pad0[1];
    u8 f01;
    u8 f02;
    u8 pad03[0x21];
    u8 f24;
    u8 f25;
    u8 pad26[0x2A];
    s16 f50;
    s16 f52;
} Menu93DDC;
typedef struct {
    u8 f00;
    u8 r;
    u8 g;
    u8 b;
} TileCol93DDC;
typedef struct {
    u16 x;
    u16 y;
} Pos16;
typedef struct {
    u8 pad0[7];
    s8 f07;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Tile93DDC;
typedef struct {
    u8 pad0[0xA];
    s16 f0A;
    void *f0C;
    u8 pad10[4];
} Spr93DDC;
typedef struct {
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
    u8 f13;
} GlobalBF98;
typedef struct {
    u8 pad0[0x21944];
    u8 f21944[31];
    u8 f21963[16];
} GlobalC76B0;
typedef struct {
    u8 pad0[0x20F55];
    u8 f20F55;
} GlobalC76B0_u2;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[0xE];
    u8 f11;
    u8 f12;
    u8 f13;
    u8 pad14[5];
    u8 f19;
    u8 pad1A[0x5C - 0x1A];
    s16 f5C;
} S_12bf98;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x17];
    u8 f19;
} S_8012bf98;
typedef struct {
    u8 f0, f1;
    u16 f2;
    u8 pad4[4];
} Sub_t0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0xA];
    Sub_t0 fC;
    Sub_t0 f14;
} Sub_18530;
typedef struct {
    u8 id;
    u8 qty;
    u8 f2;
    u8 pad;
} Item4;
typedef struct {
    u8 pad0[0x18530];
    Sub_18530 *f18530;
    u8 pad18534[0x1528];
    s32 f19A5C;
    u8 pad19A60[0x74F5];
    u8 f20F55;
    u8 pad20F56[0x532];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 f21818[12];
} S_800c76b0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0x13];
    u8 f17;
} S_8012bf98_u4;
typedef struct {
    u8 max_qty;
    u8 pad[7];
} ItemInfo8;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0xA];
    u16 fC;
    u16 fE;
    u16 f10;
    u8 f12;
    u8 f13;
    u16 f14;
    u16 f16;
    u16 f18;
    u8 f1A;
    u8 f1B;
} EvtPtr94;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 f6;
    u8 f7;
} EvtSub94;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} Item4_u5;
typedef struct {
    u8 pad0[0x18530];
    EvtPtr94 *f18530;
    u8 pad18534[0x1528];
    s32 f19A5C;
    u8 pad19A60[0x7E8];
    struct {
        s32 f0;
        u8 pad4[0x364];
    } f1A248[32];
    u8 pad20F48[0xD];
    u8 f20F55;
    u8 pad20F56[0x678];
    u16 f215CE;
    u8 pad215D0[0x28];
    s16 f215F8;
    u8 pad215FA[0x21E];
    Item4_u5 inv[11];
} GlobalC76B0_u5;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} GlobalFE288;
typedef struct {
    u8 pad0;
    s8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5[0x12];
    u8 f17;
} Menu94;
typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    u8 f3;
} Pos4;
typedef struct {
    u8 pad[0x368];
} Obj368;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 padC[0x1C];
} Spr40;
typedef struct {
    u16 f0;
    u16 f2;
} Entry4;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x973C];
    u8 f21944[0x1F];
    u8 f21963[0x100];
} GlobalC76B0_u6;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[0xE];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[0x15];
    u8 f29;
    u8 pad2A[0x32];
    s16 f5C;
    u16 f5E;
} MenuState;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0xA];
    u16 fC;
    u16 fE;
    u16 f10;
    u8 f12;
    u8 f13;
    u16 f14;
    u16 f16;
    u16 f18;
    u8 f1A;
    u8 f1B;
} EvtPtr95;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 f6;
    u8 f7;
} EvtSub95;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x2C4];
    EvtPtr95 *f18530;
    u8 pad18534[0x1508];
    s32 f19A3C;
    u8 pad19A40[0x808];
    struct {
        s32 f0;
        u8 pad4[0x364];
    } f1A248[32];
    u8 pad20F48[0x686];
    u16 f215CE;
    u8 pad215D0[0x28];
    s16 f215F8;
    u8 pad215FA[0x34A];
    u8 f21944[0x1F];
    u8 f21963[0x10];
} GlobalC76B0_u7;
typedef struct {
    u8 pad0;
    s8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0xD];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[0x14];
    u8 f28;
    u8 f29;
    u8 pad2A[0x32];
    s16 f5C;
} Menu95;
typedef struct {
    u16 f0;
    u16 f2;
} FileInfo4;
typedef struct {
    u8 id;
    u8 cnt;
    u8 flg;
    u8 pad;
} Slot95c34;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad[5];
} ItemInfo95c34;
typedef struct {
    s16 x;
    s16 y;
} Pos95c34;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad3[5];
    u8 f08;
    u8 pad9[7];
    u8 f10;
    u8 pad11[0x13];
    u8 f24;
    s8 f25;
    u8 pad26[0xE];
    s16 f34;
    s16 f36;
} Menu95c34;
typedef struct {
    u8 pad0[0x1488];
    u8 max_slots;
    u8 pad1489[0x38F];
    Slot95c34 slots[11];
    Slot95c34 box[64];
} Save95c34;
typedef struct {
    u8 pad00[0xA];
    s16 f0A;
    u8 pad0C[0x8];
} Spr;
typedef struct {
    u8 pad00[0x204];
    void *f204;
} GlobalDF6B0;
typedef struct {
    u8 u, v, w, h;
} Rect8;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    s32 f10;
} Sprt20;
typedef struct {
    u8 pad0[0xE];
    s8 fE;
    u8 padF[0xD];
    s8 f1C;
    s8 f1D;
    s8 f1E;
    s8 f1F;
    u8 pad20[0x8];
    s8 f28;
    s8 f29;
} S_8012bf98_u11;
typedef struct {
    u16 x;
    u16 y;
} PairU16;
typedef struct {
    u8 raw[0x14];
} Spr14;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[9];
    u8 fC;
    u8 padD[0x11];
    s8 f1E;
    s8 f1F;
    u8 pad20[8];
    u8 f28;
    u8 f29;
    u8 pad2A[0xA];
    s16 f34;
    s16 f36;
} S_bf98;
typedef struct {
    u8 pad0[0x204];
    s32 f204;
} S_df6b0;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} S964c0Quad;
typedef struct {
    u8 pad0[0xA];
    s16 f0a;
    void *f0c;
    u8 pad1[4];
} S964c0Item;
typedef struct {
    u8 pad0[0xE];
    u8 fE;
    u8 fF;
    u8 pad10[0x10];
    s8 f20;
    s8 f21;
    s8 f22;
    s8 f23;
    u8 pad24[6];
    s8 f2A;
    s8 f2B;
} S964c0Bf98;
typedef struct {
    u8 pad[0x14];
} Sprt20_u14;
typedef struct {
    u16 x;
    u16 y;
} Coord4;
typedef struct {
    u8 pad0[0xD];
    u8 f0D;
    u8 pad0E[0x14];
    s8 f22;
    s8 f23;
    u8 pad24[6];
    u8 f2A;
    u8 f2B;
    u8 pad2C[8];
    s16 f34;
    s16 f36;
} Global12BF98;
typedef struct {
    u8 pad0[0x208];
    s32 f208;
} GlobalDF6B0_u14;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Quad96794;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr96794;
typedef struct {
    u8 pad0[0x19A88];
    u8 f19A88;
} S_c76b0;
typedef struct {
    u8 pad_0[0xA];
    s16 f_0xA;
    void *f_0xC;
    u8 pad_10[4];
} Spr20;
typedef struct {
    u8 pad_0[0x18204];
    s32 ot;
    u8 pad_18208[0x1854];
    s32 flags;
} SysC76B0;
typedef struct {
    u8 pad_0[0x204];
    s32 ot;
} SysDF6B0;
typedef struct {
    u8 pad_0[0x10];
    u8 flag_10;
    u8 pad_11[0x2B];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} SysBF98;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Ent96c8c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Info96c8c;
typedef struct {
    u8 pad0[0x38];
    s16 f38;
    s16 f3A;
} S_8012bf98_u17;
typedef struct {
    u16 x;
    u16 y;
} S96d90Pair;
typedef struct {
    u8 pad[0x204];
    s32 f204;
} S96d90Df6b0;
typedef struct {
    u8 pad[0x38];
    s16 f38;
    s16 f3a;
} S96d90Bf98;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} S96e74Quad;
typedef struct {
    u8 pad0[0xA];
    s16 f0a;
    void *f0c;
    u8 pad1[4];
} S96e74Item;
typedef struct {
    u8 pad[0x4C];
    s16 f4c;
    s16 f4e;
} S96e74Bf98;
typedef struct {
    u8 pad[0x200];
    s32 unk200;
} S_800df6b0;
typedef struct {
    u8 pad[0x4C];
    s16 unk4C;
    s16 unk4E;
} S_8012bf98_u20;
typedef struct {
    u8 pad0[0xE];
    u8 fE;
    u8 padF[0x35];
    s16 f44;
    s16 f46;
} S_8012bf98_u21;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} UvRect;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr20_u21;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr97174;
typedef struct {
    u8 pad0;
    u8 f1;
    u8 pad2[0xC];
    u8 fE;
    u8 padF;
    u8 f10;
    u8 pad11[0x33];
    s16 f44;
    s16 f46;
} S_bf98_u22;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Quad4;
typedef struct {
    u8 pad0[0xA];
    s16 f0A;
    void *f0C;
    u8 pad10[4];
} Spr20_u23;
typedef struct {
    u8 pad0[0xF];
    u8 f0F;
    u8 pad10[0x48 - 0x10];
    s16 f48;
    s16 f4A;
} S_12bf98_u23;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr97578;
typedef struct {
    u8 pad0[0xF];
    u8 fF;
    u8 pad10[0x38];
    s16 f48;
    s16 f4A;
} S_bf98_u24;
typedef struct {
    u8 pad0[0x200];
    s32 f200;
} S_df6b0_u24;
typedef struct {
    u8 pad0[0x19A88];
    u8 f19A88;
} S_800c76b0_u25;
typedef struct {
    u8 pad0[0x34];
    s16 f34;
    s16 f36;
} S_8012bf98_u25;
typedef struct {
    u8 pad0[0xA];
    u16 fA;
    void *fC;
    u32 pad10;
} Spr978a4;
typedef struct {
    s16 x;
    s16 y;
} Coord978a4;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x3B7];
    u8 f21840;
} S_c76b0_u26;
typedef struct {
    u8 pad0[0x204];
    void *f204;
} S_df6b0_u26;
typedef struct {
    u8 pad0[0x1840];
    u8 f1840;
} S_e76b0;
typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x23];
    s16 f34;
    s16 f36;
} S_bf98_u26;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} S97b68Quad;
typedef struct {
    u8 pad0[0xA];
    s16 f0a;
    void *f0c;
    u8 pad1[4];
} S97b68Item;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr97c4c;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[7];
    u8 f10;
    u8 pad11[0x23];
    s16 f34;
    s16 f36;
} S_bf98_u28;
typedef struct {
    u8 f0;
    u8 pad1[3];
} Slot97c4c;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x9612];
    Slot97c4c slots[1];
} S_c76b0_u28;
typedef struct { u8 pad0[0x204]; s32 f204; } S_800df6b0_u30;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_1450;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_sprt;
typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[0xC];
} S_tile;
typedef struct {
    u8 pad0[0x3C];
    s16 f3C;
    s16 f3E;
    u8 pad40[0x20];
    s16 f60;
    u8 f62;
    u8 f63;
    s16 f64;
    s16 f66;
} S_8012bf98_u31;
typedef struct {
    u8 r, g, b, a;
    s16 x0, y0, x1, y1;
    u8 padC[4];
} Line98;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr98;
typedef struct {
    u8 pad0[0x3C];
    u16 f3C;
    u16 f3E;
    u8 pad40[0x20];
    u16 f60;
    s8 f62;
    s8 f63;
    s16 f64;
    s16 f66;
} Menu98;
typedef struct {
    u8 pad0[0x18204];
    void *f18204;
} GlobalC76B0_u32;
typedef struct {
    u8 pad0[0x204];
    void *f204;
} GlobalDF6B0_u32;
typedef struct {
    u8 r, g, b, dr, dg, db;
} Color98;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_14;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} S_uvwh;
typedef struct { u8 pad0[0x18204]; s32 f18204; u8 pad18208[0x330]; u8 f18538; } S_800c76b0_u34;
typedef struct { u8 pad0[0x4C]; s16 f4C; s16 f4E; } S_8012bf98_u34;
typedef struct { u8 pad0[0x14]; } Spr20_u34;
typedef struct { u8 pad0[3]; s8 f3; u8 pad4[6]; s16 fA; void *fC; u8 pad10[4]; } Spr20_u35;
typedef struct {
    u8 pad0[0x204];
    s32 f204;
} S_800df6b0_u36;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[0x49];
    u16 f4C;
    u16 f4E;
} S_8012bf98_u36;
typedef struct {
    u8 raw[0x28];
} S_28;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_spr;
typedef struct {
    u8 pad0[0x21944];
    u8 f21944[0x1F];
    u8 f21963[32];
} S_800c76b0_u37;
typedef struct {
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
    u8 pad13[0x49];
    s16 f5C;
    s16 f5E;
} S_8012bf98_u37;
typedef struct {
    u16 f0;
    u16 f2;
} S_pair;
typedef struct {
    u8 raw[0xAA0];
} S_AA0;
typedef struct {
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
    u8 pad13[0x1B];
    s16 f2E;
    u8 pad30[0x1E];
    u16 f4E;
    u8 pad50[0x18];
    S_AA0 arr[4];
} S_bf98_u39;
typedef struct {
    u8 pad0[0xB4];
    s32 fB4;
    u8 padB8[0x58];
} S_c110;
typedef struct {
    u8 pad0[0xA8];
    s16 fA8;
    s16 fAA;
} S_1550;
typedef struct {
    s32 f0;
    s32 f4;
} S_1498;
typedef struct {
    u8 pad0[0x21944];
    u8 f21944[32];
    u8 pad21964[7];
    u8 f2196b;
} S_c76b0_u39;

extern s32 g_stat_ui_main_tex;
extern s32 g_stat_ui_cursor_tex;
extern TileCol93DDC k_itembox_panel_tile_colors[2];
extern Pos16 k_itembox_panel_sprite_pos[25];
extern u16 g_itembox_cursor_pulse_dir;
extern s32 k_tag_file_txt;
extern u16 *k_statdraw_file_page_rom_ids[];
extern u16 *k_statdraw_ex_file_page_rom_ids[];
extern u8 g_stat_file_is_ex_mode;
extern u8 g_mode_ovl_base[];
extern s32 k_tag_status_itp;
extern u16 k_stat_item_icon_rom_ids[];
extern u16 k_stat_item_examine_tex_ids[];
extern s32 g_stat_examine_photo_tex;
extern void (*k_statdraw_pickup_viewer_handlers[])(void);
extern Obj368 g_omodel_item_slots[];
extern s32 g_item_picked_flags_a;
extern s32 g_item_picked_flags_b;
extern GlobalFE288 g_msg_work;
extern Pos4 k_statdraw_pickup_fly_targets[];
extern s16 g_statdraw_examine_photo_x;
extern s16 g_statdraw_examine_photo_y;
extern s32 g_statdraw_pickup_fly_vel_x;
extern s16 g_statdraw_pickup_fly_vel_y;
extern u8 g_statdraw_pickup_fly_step;
extern u8 k_statdraw_file_pickup_slide_steps[];
extern Pos95c34 k_statdraw_qty_digit_pos[];
extern u8 g_statdraw_qty_digit_buf[4];
extern Rect8 k_statdraw_primary_cursor_uvs[3];
extern PairU16 k_statdraw_primary_cursor_pos[];
extern S964c0Quad k_statdraw_combine_cursor_uvs[];
extern Coord4 k_statdraw_combine_cursor_pos[];
extern Quad96794 g_statdraw_player_portrait_uvs[13];
extern Quad96794 k_statdraw_partner_portrait_uvs[10];
extern Coord4 k_statdraw_player_portrait_pos[];
extern Coord4 k_statdraw_partner_portrait_pos[];
extern Info96c8c k_statdraw_msg_box_frame_uvs[];
extern S96d90Pair k_statdraw_msg_box_frame_pos[17];
extern S96e74Quad k_statdraw_preview_frame_uvs[];
extern Pos16 g_statdraw_preview_frame_pos[];
extern UvRect k_statdraw_top_bar_uvs[8];
extern PairU16 k_statdraw_top_bar_pos[];
extern Quad4 g_statdraw_action_submenu_uvs[];
extern PairU16 g_statdraw_action_submenu_pos[];
extern Rect8 g_statdraw_inv_grid_frame_uvs[7];
extern Coord978a4 g_statdraw_inv_grid_frame_pos[];
extern S97b68Quad k_statdraw_equip_box_uvs[];
extern PairU16 k_statdraw_equip_box_pos[];
extern S_1450 k_statdraw_ecg_monitor_uvs[2];
extern Color98 k_statdraw_ecg_health_colors[];
extern u8 *k_statdraw_ecg_waveform_ptrs[];
extern S_uvwh k_statdraw_examine_photo_uvs[8];
extern u8 g_stat_work_photo_state;
extern s32 g_n64_sched_audio_paused;
extern s32 g_statdraw_file_ui_tex;
extern s8 g_stat_work_file_sub_idx;
extern u16 k_statdraw_file_bg_tex_ids[];
extern S_c110 g_stat_file_item_slots[];
extern s32 g_stat_file_tag_selected_mdl;
extern s32 g_stat_file_tag_unselected_mdl;
extern S_1498 g_statdraw_file_cam_eye;
extern s32 k_statdraw_file_cam_target;
extern S_1550 g_gfx_camera_state;

extern s32 prim_draw_poly_ft4_quad(s32, u8 *, s32);
extern s32 prim_draw_tile(s32, Tile93DDC *);
extern void prim_set_ft4_uv_wh(u8 *, s32, u16, s32, s32);
extern void prim_set_rgb0_tile(Tile93DDC *, s32, s32, s32);
extern void prim_set_tile_xy_wh(u8 *, u16, u16, u16, u16);
extern void prim_set_xy4(u8 *, s32, u16, u16, u16, s32, u16, u16, u16);
extern void statcore_draw_item_name(s32, s32, s32, s32);
extern void task_exit(void);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void task_sleep(s32);
extern void n64_sched_set_audio_pause(s32);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern u32 statcore_add_collected_file(s32);
extern s32 statcore_get_health_grade(void);
extern void msg_open_dialogue(s32, s32, s32, s32);
extern s32 statcore_is_two_slot_item(s32);
extern s32 statcore_find_or_count_empty(s32);
extern void esp_kill_by_bank_id(s32, u32, void *, u32);
extern void bitflag_set(void *, u16);
extern void statcore_set_inv_slot(s32, s32, s32, s32);
extern void statmenu_insert_item_and_icon(u8, u16, s32);
extern s32 msg_printf_small(s32, u16, s32, s32, u8 *);
extern void prim_set_semi_trans_line(S_tile *, s32);
extern void prim_set_sprt_uv_wh(void *, s32, s32, s32, s32);
extern void gfx_cam_set_projection(s32);
extern void gfx_cam_flush_state(void);
extern void gfx_cam_emit_setup_dl(s32);
extern void camutil_set_lookat_matrix(S_1498 *, void *);
extern void filemdl_transform_and_submit(void *, s32, s32);
void statdraw_render_all_qty_counts(void);
Spr *statdraw_emit_qty_digits(Spr *arg0, u32 arg1, u32 arg2, u32 arg3);
void statdraw_render_portraits(void);
void statdraw_render_msg_box_frame(void);
void statdraw_init_preview_frame(s32 arg0);
void statdraw_render_preview_frame(s32 arg0);
void statdraw_render_top_bar(void);
void statdraw_render_inv_grid_frame(void);
void statdraw_render_equip_box(void);
void statdraw_render_ecg_monitor(s32 arg0);
void statdraw_init_examine_photo(s32 arg0);
void statdraw_render_examine_photo(s32 arg0);
void statdraw_init_file_page_bg(s32 arg0);
void statdraw_file_pickup_fade_noop(void);

typedef union {
    s16 s;
    struct {
        u8 hi;
        u8 lo;
    } b;
} U_8012fb70;

extern U_8012fb70 g_itembox_cursor_pulse_val;

void statdraw_render_itembox_panel(void) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, Spr93DDC *, s32, s32);
    extern s32 prim_draw_line_f2(s32, u8 *);
    extern void prim_set_rgb0_ft4(Spr93DDC *, s32, s32, s32);
    extern void prim_set_rgb0_sprt(u8 *, s32, s32, s32);
    extern void prim_set_uv0(Spr93DDC *, s32, s32);
    extern void prim_set_xy0(Spr93DDC *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern Sys93DDC g_game_state;
    extern Ot93DDC g_game_state_hi;
    extern Menu93DDC g_stat_work;

    Tile93DDC *tile = (Tile93DDC *)(g_arena_asset_work_buf + 0x3B8F0);
    u8 *line = g_arena_asset_work_buf + 0x3B910;
    u8 *poly = g_arena_asset_work_buf + 0x3B800;
    u8 *poly_start = poly;
    Spr93DDC *spr = (Spr93DDC *)(g_arena_asset_work_buf + 0x3B970);
    Menu93DDC *m = &g_stat_work;
    Sys93DDC *g = &g_game_state;
    s32 bx = m->f50;
    s32 by = m->f52;
    s32 i;
    s32 dy;
    s32 idx_off;
    s32 w;

    if (g_itembox_cursor_pulse_dir != 0) {
        g_itembox_cursor_pulse_val.s -= 2;
    } else {
        g_itembox_cursor_pulse_val.s += 2;
    }
    if (g_itembox_cursor_pulse_val.s >= 0x3F) {
        g_itembox_cursor_pulse_val.s = 0x3F;
        g_itembox_cursor_pulse_dir = 1;
    }
    if (g_itembox_cursor_pulse_val.s <= 0) {
        g_itembox_cursor_pulse_val.s = 0;
        g_itembox_cursor_pulse_dir = 0;
    }
    i = 2;
    do {
        i--;
        tile->x = bx + 6;
        tile->y = k_itembox_panel_tile_colors[i].f00 + by;
        tile->w = 0xBF;
        tile->h = 0x29;
        prim_set_rgb0_tile(tile, k_itembox_panel_tile_colors[i].r, k_itembox_panel_tile_colors[i].g, k_itembox_panel_tile_colors[i].b);
        tile++;
    } while (i != 0);
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[24].x + bx, k_itembox_panel_sprite_pos[24].y + by);
    spr->f0C = &g_stat_ui_cursor_tex;
    spr->f0A = 0xC0;
    if (m->f01 == 2) {
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
    } else {
        prim_set_rgb0_ft4(spr, 0x40, 0x40, 0x40);
    }
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[23].x + bx, k_itembox_panel_sprite_pos[23].y + by);
    spr->f0C = &g_stat_ui_main_tex;
    spr->f0A = 0;
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[22].x + bx, k_itembox_panel_sprite_pos[22].y + by);
    if ((g->f1825C & 0x4008) && m->f02 != 0) {
        prim_set_uv0(spr, 0x12, 0x64);
    } else {
        prim_set_uv0(spr, 0x12, 0x78);
    }
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[21].x + bx, k_itembox_panel_sprite_pos[21].y + by);
    if ((g->f1825C & 0x1004) && m->f02 != 0) {
        prim_set_uv0(spr, 0x12, 0x3C);
    } else {
        prim_set_uv0(spr, 0x12, 0x50);
    }
    spr++;
    i = 5;
    do {
        i--;
        prim_set_xy0(spr, k_itembox_panel_sprite_pos[20 - i].x + bx, k_itembox_panel_sprite_pos[20 - i].y + by + (((m->f24 + i) & 0x3F) * 2));
        spr++;
    } while (i != 0);
    i = 16;
    do {
        i--;
        prim_set_xy0(spr++, k_itembox_panel_sprite_pos[i].x + bx, k_itembox_panel_sprite_pos[i].y + by);
    } while (i != 0);
    if (m->f02 == 2 || m->f02 == 3) {
        if (m->f02 == 2) {
            dy = -0x14;
            idx_off = -1;
        }
        if (m->f02 == 3) {
            dy = 0x64;
            idx_off = 5;
        }
        if (g->box[(m->f24 + idx_off) & 0x3F].size != 0) {
            prim_set_ft4_uv_wh(poly, 0x28, 0, 0x50, 0x1E);
            w = 0x30;
        } else {
            prim_set_ft4_uv_wh(poly, 0x28, 0, 0x28, 0x1E);
            w = 0x18;
        }
        {
            s32 y0 = dy + 0x1B;
            s32 y1 = dy + 0x2E;
            prim_set_xy4(poly,
                (u16)(m->f50 + 0x92), (s8)m->f25 + (m->f52 + y0),
                m->f50 + w + 0x93, (s8)m->f25 + (m->f52 + y0),
                (u16)(m->f50 + 0x92), (s8)m->f25 + (m->f52 + y1),
                m->f50 + w + 0x93, (s8)m->f25 + (m->f52 + y1));
        }
    } else {
        poly_start += 0x28;
    }
    poly += 0x28;
    {
        s32 bx92;
        s32 by1D;
        i = 5;
        bx92 = (u16)(bx + 0x92);
        by1D = by + 0x1D;
        do {
                s32 y0;
            s32 y1;
            i--;
            if (g->box[(m->f24 + i) & 0x3F].size != 0) {
                prim_set_ft4_uv_wh(poly, 0x28, (i + 1) * 0x1E, 0x50, 0x1E);
                w = 0x30;
            } else {
                prim_set_ft4_uv_wh(poly, 0x28, (i + 1) * 0x1E, 0x28, 0x1E);
                w = 0x18;
            }
            y0 = i * 0x14 + 0x1B;
            y1 = i * 0x14 + 0x2E;
            prim_set_xy4(poly,
                bx92, (s8)m->f25 + (by + y0),
                bx + w + 0x93, (s8)m->f25 + (by + y0),
                bx92, (s8)m->f25 + (by + y1),
                bx + w + 0x93, (s8)m->f25 + (by + y1));
            poly += 0x28;
            if (g->box[(i + m->f24) & 0x3F].id != 0) {
                statcore_draw_item_name(bx + 7, (by1D + i * 0x14) + (s8)m->f25, 6, g->box[(i + m->f24) & 0x3F].id);
            } else {
                statcore_draw_item_name(bx + 7, (i * 0x14 + by1D) + (s8)m->f25, 6, 0x64);
            }
        } while (i != 0);
    }
    {
        s32 dy2 = (0x3F - ((m->f24 - 4) & 0x3F)) * 0x14 + 7;
        s32 y = by + dy2;
        u32 t;
        prim_set_tile_xy_wh(line, bx + 5, (s8)m->f25 + y, bx + 0xC4, (s8)m->f25 + y);
        t = (m->f24 + 2) & 0x3F;
        if (t < 5 || t == 0x3F) {
            line += 0x10;
        }
    }
    i = 2;
    do {
        i--;
        prim_set_tile_xy_wh(line, bx + 5, by + (i * 0x14 + 0x42), bx + 0xC4, by + (i * 0x14 + 0x42));
        if (m->f02 != 0) {
            prim_set_rgb0_sprt(line, (g_itembox_cursor_pulse_val.b.lo + 0x50) & 0xFF, (g_itembox_cursor_pulse_val.b.lo + 0x40) & 0xFF, g_itembox_cursor_pulse_val.b.lo & 0x1F);
        } else {
            prim_set_rgb0_sprt(line, 0x30, 0x20, 8);
        }
        line += 0x10;
    } while (i != 0);
    prim_reset_rdp_cache();
    do {
        poly -= 0x28;
        g_game_state_hi.f204 = prim_draw_poly_ft4_quad(g_game_state_hi.f204, poly, 0);
    } while (poly > poly_start);
    do {
        spr--;
        prim_reset_rdp_cache();
        g_game_state_hi.f208 = prim_draw_sprt(g_game_state_hi.f208, spr, 0, 0);
    } while ((u8 *)spr > g_arena_asset_work_buf + 0x3B970);
    do {
        line -= 0x10;
        g_game_state_hi.f204 = prim_draw_line_f2(g_game_state_hi.f204, line);
    } while (line > g_arena_asset_work_buf + 0x3B910);
    prim_reset_rdp_cache();
    do {
        tile--;
        tile->f07 = 0x60;
        g_game_state_hi.f208 = prim_draw_tile(g_game_state_hi.f208, tile);
    } while ((u8 *)tile > g_arena_asset_work_buf + 0x3B8F0);
}

void statdraw_load_file_page_text(void) {
    extern u16 rom_archive_load_entry(u16, u8 *, s32, void *);
    extern GlobalC76B0 g_game_state;
    extern GlobalBF98 g_stat_work;
    extern u8 *g_statdraw_file_line_ptrs[15];

    GlobalBF98 *bf = &g_stat_work;
    s32 i;
    u8 idx;
    u16 *entry;
    u8 *p;
    u8 *end;

    for (i = 14; i >= 0; i--) {
        g_statdraw_file_line_ptrs[i] = NULL;
    }
    if (g_stat_file_is_ex_mode == 0) {
        idx = g_game_state.f21944[bf->f11 * 8 + bf->f12];
        entry = k_statdraw_file_page_rom_ids[idx];
    } else {
        s8 x = (u8)bf->f12;
        u8 q = x / 2;
        u8 r = x % 2;
        if (r == 0) {
            idx = g_game_state.f21963[q] >> 4;
        } else {
            idx = g_game_state.f21963[q] & 0xF;
        }
        entry = k_statdraw_ex_file_page_rom_ids[idx];
    }
    end = g_mode_ovl_base + rom_archive_load_entry(entry[bf->f13], g_mode_ovl_base, 0, &k_tag_file_txt);
    p = g_mode_ovl_base;
    i = 0;
    while (p < end) {
        g_statdraw_file_line_ptrs[i++] = p;
        while (p < end && *p != 0xD) {
            p++;
        }
        if (p >= end) {
            break;
        }
        if (*p == 0xD) {
            *p = 0;
            p += 2;
        }
    }
    if (i >= 15) {
        task_exit();
    }
    *p = 0;
}

void statdraw_open_pickup_viewer(void) {
    extern void rom_archive_load_entry(u32, u8 *, s32, void *);
    extern u8 *prim_load_rom_tex(u8 *, void *, u32, s32);
    extern u8 *g_arena_asset_work_buf;
    extern GlobalC76B0_u2 g_game_state;
    extern S_12bf98 g_stat_work;
    extern u8 *g_statdraw_pickup_icon_buf;

    S_12bf98 *m = &g_stat_work;

    if (g_game_state.f20F55 < 104) {
        u8 *ptr;
        m->f00 = 1;
        m->f01 = 2;
        m->f19 = 0;
        ptr = prim_load_rom_tex(g_arena_asset_work_buf + 0x44800, &g_stat_examine_photo_tex, k_stat_item_examine_tex_ids[g_game_state.f20F55], 1);
        g_statdraw_pickup_icon_buf = ptr;
        rom_archive_load_entry(k_stat_item_icon_rom_ids[g_game_state.f20F55], ptr, 0, &k_tag_status_itp);
        if (g_game_state.f20F55 >= 14 && g_game_state.f20F55 <= 19) {
            rom_archive_load_entry(k_stat_item_icon_rom_ids[g_game_state.f20F55 + 86], g_statdraw_pickup_icon_buf + 0x4B0, 0, &k_tag_status_itp);
        }
        statdraw_init_examine_photo(1);
        statdraw_init_preview_frame(0);
        fade_start_channel(0x200, -0x1800, 7, 1);
        do {
            task_sleep(1);
            statdraw_render_msg_box_frame();
            statdraw_render_inv_grid_frame();
            statdraw_render_equip_box();
            statdraw_render_ecg_monitor(statcore_get_health_grade());
            statdraw_render_portraits();
            statdraw_render_preview_frame(0);
            statdraw_render_top_bar();
            statdraw_render_all_qty_counts();
            statdraw_render_examine_photo(1);
        } while (fade_is_channel_done(0) == 0);
    } else {
        u32 v = statcore_add_collected_file(g_game_state.f20F55 - 104);
        u8 *b;
        u8 *a;
        m->f11 = v >> 3;
        m->f12 = v & 7;
        m->f13 = 0;
        m->f19 = 1;
        if ((u8)(g_game_state.f20F55 - 129) < 16) {
            u8 one = 1 | (((u32)m << 1) & 1U);
            m->f11 = 3;
            m->f12 = v;
            g_stat_file_is_ex_mode = one;
        } else {
            g_stat_file_is_ex_mode = 0;
        }
        statdraw_load_file_page_text();
        fade_set_bg_clear_mode(2, 1);
        b = g_arena_asset_work_buf + 0x3C004;
        a = g_arena_asset_work_buf + 0x3BB64;
        if (a < b) {
            a = b;
        }
        statdraw_init_file_page_bg(a + 0xA64);
        m->f5C = 312;
        m->f00 = 1;
        m->f01 = 4;
        m->f02 = 3;
        fade_start_channel(0x200, -0x1800, 7, 1);
        do {
            task_sleep(1);
            statdraw_file_pickup_fade_noop();
        } while (fade_is_channel_done(0) == 0);
        sndmgr_queue_sfx_3d(0x04080000, 0);
    }
    n64_sched_set_audio_pause(1);
}

void statdraw_update_pickup_viewer(void) {
    extern S_8012bf98 g_stat_work;

    k_statdraw_pickup_viewer_handlers[g_stat_work.f1]();
    if (g_stat_work.f19 == 0) {
        statdraw_render_msg_box_frame();
        statdraw_render_inv_grid_frame();
        statdraw_render_equip_box();
        statdraw_render_ecg_monitor(statcore_get_health_grade());
        statdraw_render_portraits();
        statdraw_render_preview_frame(0);
        statdraw_render_top_bar();
        statdraw_render_all_qty_counts();
        statdraw_render_examine_photo(1);
    }
}

void statdraw_check_pickup_space(void) {
    extern S_800c76b0 g_game_state;
    extern S_8012bf98_u4 g_stat_work;
    extern ItemInfo8 g_stat_item_attr_tbl[];

    s32 free_cnt = statcore_find_or_count_empty(1);
    u32 i = 0;
    Sub_t0 *p = (g_game_state.f18530->f1 & 0x80) ? &g_game_state.f18530->f14 : &g_game_state.f18530->fC;
    s32 special = 0x4E;

    if (g_game_state.f19A5C >= 0) {
        special = 0x52;
    }
    if (g_game_state.f20F55 == special) {
        g_stat_work.f1 = 3;
        g_stat_work.f2 = 0x13;
        g_stat_work.f3 = 0;
        return;
    }
    if ((u32)(g_game_state.f20F55 - 20) < 12) {
        do {
            if (g_game_state.f20F55 == g_game_state.f21818[i].id) {
                if ((g_stat_item_attr_tbl[g_game_state.f21818[i].id].max_qty - p->f2) >= g_game_state.f21818[i].qty) {
                    g_stat_work.f17 = i;
                    g_stat_work.f3 = 1;
                    goto do_ok;
                }
            }
            i++;
        } while (i < g_game_state.f21488);
    }
    if (free_cnt > 0) {
        if (free_cnt == 1 && statcore_is_two_slot_item(g_game_state.f20F55) != 0) {
            msg_open_dialogue(0xAF0010, 0xE400, 4, 0);
        } else {
do_ok:
            msg_open_dialogue(0xAF0010, 0xE400, 0, 0);
            g_stat_work.f2 = 1;
        }
    } else {
        msg_open_dialogue(0xAF0010, 0xE400, 1, 0);
    }
    g_stat_work.f1 = 3;
}

void statdraw_handle_item_pickup(void) {
    extern GlobalC76B0_u5 g_game_state;
    extern Menu94 g_stat_work;
    extern s16 g_statdraw_examine_photo_w;
    extern s16 g_statdraw_examine_photo_h;
    extern s32 g_statdraw_pickup_icon_buf;

    Menu94 *m = &g_stat_work;
    switch (m->f2) {
        case 0:
            if (!(g_msg_work.fD00C & 0x80)) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                m->f1 = 0;
            }
            break;
        case 1:
            if (!(g_msg_work.fD00C & 0x80)) {
                if (!(g_msg_work.fD00C & 1)) {
                    s32 idx;
                    if (m->f3 != 0) {
                        idx = m->f17;
                    } else {
                        idx = statcore_find_or_count_empty(0);
                    }
                    if (g_game_state.f19A5C >= 0) {
                        if (g_game_state.f20F55 == 0x52) {
                            sndmgr_queue_sfx_3d(0x04060000, 0);
                            idx = 0xA;
                        }
                    } else {
                        if (g_game_state.f20F55 == 0x4E) {
                            sndmgr_queue_sfx_3d(0x04060000, 0);
                            idx = 0xA;
                        }
                    }
                    {
                        u8 f3;
                        g_statdraw_examine_photo_x = k_statdraw_pickup_fly_targets[idx].f0;
                        g_statdraw_examine_photo_y = k_statdraw_pickup_fly_targets[idx].f1;
                        g_statdraw_pickup_fly_vel_x = k_statdraw_pickup_fly_targets[idx].f2;
                        f3 = k_statdraw_pickup_fly_targets[idx].f3;
                        m->f2 = 2;
                        m->f4 = f3;
                    }
                } else {
                    m->f2 = 4;
                }
            }
            break;
        case 2:
            if (m->f4 != 0) {
                g_statdraw_examine_photo_x += m->f4 + 8;
                g_statdraw_examine_photo_y += g_statdraw_pickup_fly_vel_y;
                g_statdraw_examine_photo_w -= 6;
                if (g_statdraw_examine_photo_w < 0x2E) {
                    g_statdraw_examine_photo_w = 0x2D;
                }
                g_statdraw_examine_photo_h -= 4;
                if (g_statdraw_examine_photo_h < 0x1F) {
                    g_statdraw_examine_photo_h = 0x1E;
                }
                m->f4--;
            }
            g_statdraw_pickup_fly_step++;
            if (g_statdraw_pickup_fly_step == 0x12) {
                m->f2++;
            }
            break;
        case 3: {
            EvtPtr94 *p = g_game_state.f18530;
            EvtSub94 *s;
            u8 idx;
            u32 flg;
            p->f0 = 0;
            if (p->f1 & 0x80) {
                s = (EvtSub94 *)&p->f14;
            } else {
                s = (EvtSub94 *)&p->fC;
            }
            if (m->f3 != 0) {
                g_game_state.inv[m->f17].qty += ((u8 *)&s->f2)[1];
            } else {
                if (g_game_state.f19A5C >= 0) {
                    if (g_game_state.f20F55 == 0x52) {
                        statcore_set_inv_slot(0xA, 0x52, 1, 0);
                    } else {
                        statmenu_insert_item_and_icon(g_game_state.f20F55, s->f2, g_statdraw_pickup_icon_buf);
                    }
                } else {
                    if (g_game_state.f20F55 == 0x4E) {
                        statcore_set_inv_slot(0xA, 0x4E, 1, 0);
                    } else {
                        statmenu_insert_item_and_icon(g_game_state.f20F55, s->f2, g_statdraw_pickup_icon_buf);
                    }
                }
            }
            g_game_state.f215CE = s->f0;
            if (g_game_state.f215F8 >= 4) {
                bitflag_set(&g_item_picked_flags_b, s->f4);
            } else {
                bitflag_set(&g_item_picked_flags_a, s->f4);
            }
            idx = s->f6;
            if (idx < 0x20U) {
                g_game_state.f1A248[idx].f0 = 0;
            }
            flg = s->f7;
            if (flg & 0x80) {
                flg = (flg & 0x60) >> 5;
                if (flg == 0) {
                    flg = 1;
                }
                flg = (flg * 8) + 7;
                esp_kill_by_bank_id(5, flg & 0xFF, &g_omodel_item_slots[idx], idx);
            }
            msg_open_dialogue(0xAF0010, 0xE400, 6, 0);
            m->f2 = 0;
            break;
        }
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            m->f2++;
            break;
        case 18:
            sndmgr_queue_sfx_3d(0x04050000, 0);
            m->f1 = 0;
            break;
        case 19:
            if (g_stat_work.f3++ >= 0x33U) {
                m->f2++;
            }
            break;
        case 20:
            m->f2 = 2;
            m->f3 = 0;
            g_statdraw_examine_photo_x = k_statdraw_pickup_fly_targets[10].f0;
            g_statdraw_examine_photo_y = k_statdraw_pickup_fly_targets[10].f1;
            g_statdraw_pickup_fly_vel_x = k_statdraw_pickup_fly_targets[10].f2;
            m->f4 = k_statdraw_pickup_fly_targets[10].f3;
            sndmgr_queue_sfx_3d(0x04060000, 0);
            break;
    }
}

void statdraw_render_file_page(void) {
    extern s32 prim_draw_sprt(s32, Spr40 *, s32, s32);
    extern void prim_set_rgb0_ft4(Spr40 *, s32, s32, s32);
    extern void prim_set_uv0(Spr40 *, s32, s32);
    extern void prim_set_xy0(Spr40 *, s32, s32);
    extern void prim_set_sprt_wh(Spr40 *, s32, s32);
    extern u8 *g_arena_asset_work_buf;
    extern GlobalC76B0_u6 g_game_state;
    extern MenuState g_stat_work;
    extern Entry4 g_stat_file_meta_tbl[];
    extern Entry4 k_stat_ex_file_meta_tbl[];
    extern u8 *g_statdraw_file_line_ptrs[];

    Spr40 *s = (Spr40 *)(g_arena_asset_work_buf + 0x3F900);
    u32 i = 0;
    MenuState *m = &g_stat_work;
    u16 val;
    u16 y;
    s32 st, q, two_q;

    if (g_stat_file_is_ex_mode == 0) {
        val = g_stat_file_meta_tbl[g_game_state.f21944[m->f11 * 8 + m->f12]].f0;
    } else {
        st = (s8)(u8)m->f12;
        q = st / 2;
        two_q = q << 1;
        st = st - two_q;
        st = st & 0xFF;
        if (st == 0) {
            val = k_stat_ex_file_meta_tbl[g_game_state.f21963[(u8)q] >> 4].f0;
        } else {
            val = k_stat_ex_file_meta_tbl[g_game_state.f21963[(u8)q] & 0xF].f0;
        }
    }

    y = m->f5E;
    for (; i < 15; i++, y += 0x11) {
        u8 *ptr = g_statdraw_file_line_ptrs[i];
        if (ptr != NULL && *ptr != 0) {
            msg_printf_small(m->f5C, y, 0, 0x4000, ptr);
        }
    }

    s++;
    prim_set_xy0(s, 0x64, 0x3C);
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, s, 0, 0);

    s++;
    if (m->f13 == val) {
        prim_set_sprt_wh(s, 0x2A, 0xE);
        prim_set_uv0(s, 0x38, 0xC);
        prim_set_xy0(s, 0x118, 0x6E);
        s->fA = 0;
        if (m->f2 == 1 || m->f2 == 0xE) {
            prim_set_rgb0_ft4(s, 0x80, 0x80, 0x80);
        } else {
            prim_set_rgb0_ft4(s, 0x30, 0x30, 0x30);
        }
    } else {
        prim_set_sprt_wh(s, 0xC, 0xD);
        prim_set_uv0(s, 0x2A, 0xC);
        prim_set_xy0(s, m->f29 * 3 + 0x11A, 0x6E);
        s->fA = 0x40;
        prim_set_rgb0_ft4(s, 0x80, 0x80, 0x80);
    }

    if (m->f2 < 2 || (m->f2 >= 0xD && m->f2 <= 0xE)) {
        g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, s, 0, 0);
    }

    s++;
    prim_set_rgb0_ft4(s, 0x80, 0x80, 0x80);
    prim_set_xy0(s, (u16)(0xC - m->f29 * 3), 0x6E);

    if (m->f2 == 0 && m->f13 != 0) {
        g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, s, 0, 0);
    }
    if (m->f2 == 0xD && m->f13 != 0) {
        g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, s, 0, 0);
    }

    if (((u32)s << 1) & 1U) { two_q = g_stat_file_is_ex_mode; g_stat_file_is_ex_mode = two_q; }
    if (((u32)m << 1) & 1U) { s32 b0 = g_stat_file_is_ex_mode; st = (s32)m + 3; g_stat_file_is_ex_mode = b0 + st; }
}

void statdraw_handle_file_pickup(void) {
    extern GlobalC76B0_u7 g_game_state;
    extern Menu95 g_stat_work;
    extern FileInfo4 g_stat_file_meta_tbl[];
    extern FileInfo4 k_stat_ex_file_meta_tbl[];

    GlobalC76B0_u7 *g = &g_game_state;
    Menu95 *m = &g_stat_work;

    switch (m->f2) {
        case 0: {
            u32 max_page;
            if (g_stat_file_is_ex_mode == 0) {
                max_page = g_stat_file_meta_tbl[g_game_state.f21944[m->f11 * 8 + m->f12]].f0;
            } else {
                s8 x = m->f12;
                u8 half = x / 2;
                u8 rem = x % 2;
                if (rem == 0) {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.f21963[half] >> 4].f0;
                } else {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.f21963[half] & 0xF].f0;
                }
            }
            if (m->f29 != 0) {
                if (m->f28 < 0xAU) {
                    m->f29 = 0;
                }
                m->f28 -= 2;
            } else {
                if (m->f28 >= 0x51U) {
                    m->f29 = 1;
                }
                m->f28 += 2;
            }
            if (g->f18268 & 0x2000) {
                m->f2 = 6;
                msg_open_dialogue(0xAF0010, 0xE400, 0xA, 0);
                sndmgr_queue_sfx_3d(0x04050000, 0);
            } else if (g_game_state.f19A3C < 0 && (g->f1825C & 0xA000)) {
                if (g->f1825C & 0x2000) {
                    if (m->f13 < max_page) {
                        m->f13++;
                        m->f2 = 2;
                        goto sfx_408;
                    }
                    m->f2 = 1;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                if ((g->f1825C & 0x8000) && m->f13 != 0) {
                    m->f13--;
                    m->f2 = 4;
sfx_408:
                    sndmgr_queue_sfx_3d(0x04080000, 0);
                }
            }
            statdraw_render_file_page();
            break;
        }
        case 1:
            if (g_game_state.f19A3C < 0) {
                if (g->f1825C & 0x8000) {
                    m->f2 = 0;
                    m->f29 = 0;
                    m->f28 = 2;
                }
            }
            if (g->f18268 & 0x3000) {
                m->f2 = 6;
                msg_open_dialogue(0xAF0010, 0xE400, 0xA, 0);
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
            statdraw_render_file_page();
            break;
        case 2:
        case 3:
            if (m->f3++ >= 0xBU) {
                if (m->f2 == 2) {
                    statdraw_load_file_page_text();
                    m->f5C = 0x138;
                    m->f2 = 3;
                } else {
                    m->f2 = 0;
                }
                m->f3 = 0;
                m->f29 = 0;
                m->f28 = 2;
            } else {
                if (m->f2 == 2) {
                    m->f5C -= k_statdraw_file_pickup_slide_steps[m->f3];
                } else {
                    m->f5C -= k_statdraw_file_pickup_slide_steps[0xB - m->f3];
                }
            }
            statdraw_render_file_page();
            break;
        case 4:
        case 5:
            if (m->f3++ >= 0xBU) {
                if (m->f2 == 4) {
                    statdraw_load_file_page_text();
                    m->f5C = -0x106;
                    m->f2 = 5;
                } else {
                    m->f2 = 0;
                }
                m->f3 = 0;
                m->f29 = 0;
                m->f28 = 2;
            } else {
                if (m->f2 == 4) {
                    m->f5C += k_statdraw_file_pickup_slide_steps[m->f3];
                } else {
                    m->f5C += k_statdraw_file_pickup_slide_steps[0xB - m->f3];
                }
            }
            statdraw_render_file_page();
            break;
        case 6:
            if (!(g_msg_work.fD00C & 0x80)) {
                EvtPtr95 *p = g_game_state.f18530;
                EvtSub95 *s;
                u8 idx, flg;
                p->f0 = 0;
                if (p->f1 & 0x80) {
                    s = (EvtSub95 *)&p->f14;
                } else {
                    s = (EvtSub95 *)&p->fC;
                }
                g->f215CE = s->f0;
                if (g_game_state.f215F8 >= 4) {
                    bitflag_set(&g_item_picked_flags_b, s->f4);
                } else {
                    bitflag_set(&g_item_picked_flags_a, s->f4);
                }
                idx = s->f6;
                if (idx < 0x20U) {
                    g->f1A248[idx].f0 = 0;
                }
                flg = s->f7;
                if (flg & 0x80) {
                    esp_kill_by_bank_id(5, ((u32)(flg & 0x60) >> 2) | 7, &g_omodel_item_slots[idx], idx);
                }
                sndmgr_queue_sfx_3d(0x04050000, 0);
                m->f1 = 0;
            }
            g_stat_file_is_ex_mode = 0;
            break;
    }
}

void statdraw_init_qty_digit_sprites(void) {
    extern void prim_set_rgb0_ft4();
    extern void prim_set_sprt_wh();
    extern s32 prim_set_semi_trans_ft4();
    extern s32 g_arena_asset_work_buf;

    s32 var_s1;
    u32 temp_v1;
    u32 var_s0;

    temp_v1 = g_arena_asset_work_buf + 0x3C004;
    var_s0 = g_arena_asset_work_buf + 0x3BB64;
    if (var_s0 < temp_v1) {
        var_s0 = temp_v1;
    }
    var_s1 = 0x50;
    do {
        var_s1 -= 1;
        prim_set_semi_trans_ft4((void *) var_s0, 0);
        prim_set_rgb0_ft4((void *) var_s0, 0x80, 0x80, 0x80);
        prim_set_sprt_wh((void *) var_s0, 8, 9);
        (*(s32 **)((s8 *)(var_s0) + (0xC))) = &g_stat_ui_cursor_tex;
        var_s0 += 0x14;
    } while (var_s1 != 0);
}

void statdraw_render_all_qty_counts(void) {
    extern u32 g_arena_asset_work_buf;
    extern Save95c34 g_game_state_save_hi;
    extern Menu95c34 g_stat_work;
    extern ItemInfo95c34 g_stat_item_attr_tbl[];

    u32 a1;
    u32 v1;
    u32 i;
    s32 s4;
    Slot95c34 *s0;
    ItemInfo95c34 *t0;
    Menu95c34 *menu;
    u32 info;
    s32 a3;
    s32 s7;
    u8 mode;

    v1 = g_arena_asset_work_buf + 0x3C004;
    a1 = g_arena_asset_work_buf + 0x3BB64;
    if (a1 < v1) {
        a1 = v1;
    }
    menu = &g_stat_work;
    info = (u32)g_stat_item_attr_tbl;
    i = 13;
    s4 = 0;
    for (; i != 0; ) {
        i--;
        s0 = &g_game_state_save_hi.slots[i];
        t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->f2 & 0x80) {
            a3 = 10;
        }
        if (s0->flg == 2) {
            a1 += 0x50;
        } else if (i >= g_game_state_save_hi.max_slots) {
            a1 += 0x50;
        } else {
            a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[i].x + menu->f34) << 16) + k_statdraw_qty_digit_pos[i].y + menu->f36, (a3 << 16) | t0->f2);
        }
    }

    s0 = &g_game_state_save_hi.slots[menu->f08];
    if (menu->f08 != 0x80) {
        t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->f2 & 0x80) {
            a3 = 10;
        }
        if (s0->flg == 0) {
            s4 = 0x14;
        }
        if (menu->f10 == 1) {
            s4 += 0x36;
        }
        a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[11].x + menu->f34 + s4) << 16) + (k_statdraw_qty_digit_pos[11].y + menu->f36), (a3 << 16) | t0->f2);
    } else {
        a1 += 0x50;
    }

    if (menu->f10 == 1) {
        mode = menu->f02;
        if (mode == 3) {
            s7 = 0x52;
            s0 = &g_game_state_save_hi.box[(menu->f24 + 5) & 0x3F];
        }
        if (mode == 2) {
            s7 = -0x26;
            s0 = &g_game_state_save_hi.box[(menu->f24 - 1) & 0x3F];
        }
        t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->f2 & 0x80) {
            a3 = 10;
        }
        if (mode == 2 || mode == 3) {
            a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[i + 12].x + menu->f34) << 16) + (menu->f36 + menu->f25 + s7), (a3 << 16) | t0->f2);
        }
        for (i = 5; i != 0; ) {
            i--;
            s0 = &g_game_state_save_hi.box[(menu->f24 + i) & 0x3F];
            t0 = (ItemInfo95c34 *)((s0->id << 3) + info);
            a3 = 0;
            if (t0->f2 & 0x80) {
                a3 = 10;
            }
            a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[i + 13].x + menu->f34) << 16) + k_statdraw_qty_digit_pos[i + 13].y + menu->f36 + menu->f25, (a3 << 16) | t0->f2);
        }
    }
}

Spr *statdraw_emit_qty_digits(Spr *arg0, u32 arg1, u32 arg2, u32 arg3) {
    extern void *prim_draw_sprt(void *, Spr *, s32, s32);
    extern void prim_set_uv0(Spr *, u16, u16);
    extern void prim_set_xy0(Spr *, u16, u16);
    extern GlobalDF6B0 g_game_state_hi;

    s32 xoff;
    s32 i;

    xoff = 0;
    if ((arg3 & 0x7F) == 4) {
        return arg0 + 4;
    }
    if (arg1 == 0xFF ||
        (g_statdraw_qty_digit_buf[0] = arg3 >> 16,
         g_statdraw_qty_digit_buf[3] = arg1 / 100,
         g_statdraw_qty_digit_buf[2] = (arg1 % 100) / 10,
         g_statdraw_qty_digit_buf[1] = (arg1 % 100) % 10,
         (arg3 & 0x10) != 0)) {
        i = 2;
        do {
            i--;
            prim_set_xy0(arg0, (arg2 >> 16) + xoff, arg2);
            prim_set_uv0(arg0, 96 - i * 8, 26);
            arg0->f0A = ((arg3 & 0xF) + 2) << 5;
            g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, arg0, 0, 0);
            xoff += 7;
            arg0++;
        } while (i != 0);
        arg0 += 2;
    } else {
        i = 4;
        do {
            i--;
            if ((g_statdraw_qty_digit_buf[3] != 0 || (i != 3 && (g_statdraw_qty_digit_buf[2] != 0 || i != 2))) &&
                (g_statdraw_qty_digit_buf[0] != 0 || i != 0)) {
                prim_set_xy0(arg0, (arg2 >> 16) + xoff, arg2);
                prim_set_uv0(arg0, g_statdraw_qty_digit_buf[i] * 8, 26);
                xoff += 7;
                arg0->f0A = ((arg3 & 0xF) + 2) << 5;
                g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, arg0, 0, 0);
            }
            { s32 da = i ^ xoff; s32 db = da ^ (s32)arg2; da ^= db; db ^= da; }
            arg0++;
        } while (i != 0);
    }
    return arg0;
}

void statdraw_init_primary_cursor(void) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, s32, s32);
    extern void prim_set_sprt_wh(void *, s32, s32);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern S_8012bf98_u11 g_stat_work;

    u8 *b = g_arena_asset_work_buf + 0x3C004;
    u8 *a = g_arena_asset_work_buf + 0x3BB64;
    S_8012bf98_u11 *g;
    Sprt20 *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (Sprt20 *)(a + 0xA00);
    g = &g_stat_work;
    i = 3;
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, k_statdraw_primary_cursor_uvs[i].u, k_statdraw_primary_cursor_uvs[i].v);
        prim_set_sprt_wh(p, k_statdraw_primary_cursor_uvs[i].w, k_statdraw_primary_cursor_uvs[i].h);
        p->fC = &g_stat_ui_cursor_tex;
        p->fA = 0x20;
        p++;
    } while (i != 0);
    g->fE = 0;
    g->f29 = 0;
    g->f28 = 0x32;
    g->f1D = 0;
    g->f1C = 0;
    g->f1F = 0;
    g->f1E = 0;
}

void statdraw_render_primary_cursor(s32 arg0) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, Spr14 *, s32, s32);
    extern void prim_set_rgb0_ft4(Spr14 *, s32, s32, s32);
    extern void prim_set_xy0(Spr14 *, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern S_df6b0 g_game_state_hi;
    extern S_bf98 g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    Spr14 *spr;
    S_bf98 *bf;
    s32 i;
    s32 x, y;
    u32 c, b;

    if (base < alt) {
        base = alt;
    }
    spr = (Spr14 *)(base + 0xA00);
    i = 3;
    bf = &g_stat_work;
    arg0 *= 3;
    x = bf->f34 + bf->f1E;
    y = bf->f36 + bf->f1F;
    if (bf->f2 != 0) {
        bf->f28 = 0x3C;
    } else if (bf->f29 != 0) {
        if (bf->f28 < 50) {
            bf->f29 = 0;
        }
        bf->f28 -= 3;
    } else {
        if (bf->f28 >= 121) {
            bf->f29 = 1;
        }
        bf->f28 += 3;
    }
    c = bf->fC;
    b = c & 1;
    if (c == 10) {
        x += 40;
        y -= 38;
    } else {
        x += b * 40;
        y += (c >> 1) * 30;
    }
    do {
        PairU16 *p;
        i--;
        p = &k_statdraw_primary_cursor_pos[i + arg0];
        prim_set_xy0(spr, (u16)(p->x + x), (u16)(p->y + y));
        prim_set_rgb0_ft4(spr, bf->f28, bf->f28, bf->f28);
        prim_reset_rdp_cache();
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, spr, 0, 0);
        spr++;
    } while (i != 0);
}

void statdraw_init_combine_cursor(void) {
    extern void prim_set_rgb0_ft4(S964c0Item *, s32, s32, s32);
    extern void prim_set_uv0(S964c0Item *, u32, u32);
    extern void prim_set_sprt_wh(S964c0Item *, u32, u32);
    extern void prim_set_semi_trans_ft4(S964c0Item *, s32);
    extern u32 g_arena_asset_work_buf;
    extern S964c0Bf98 g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    S964c0Item *item;
    S964c0Bf98 *bf;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (S964c0Item *)(base + 0xA3C);
    bf = &g_stat_work;
    count = 2;
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, 0x80, 0x80, 0x80);
        prim_set_uv0(item, k_statdraw_combine_cursor_uvs[count].a, k_statdraw_combine_cursor_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_combine_cursor_uvs[count].c, k_statdraw_combine_cursor_uvs[count].d);
        item->f0c = &g_stat_ui_cursor_tex;
        item->f0a = 0x20;
        item++;
    } while (count != 0);
    bf->f2B = 0;
    bf->f2A = 0x50;
    bf->f21 = 0;
    bf->f20 = 0;
    bf->f23 = 0;
    bf->f22 = 0;
    bf->fF = bf->fE;
}

void statdraw_render_combine_cursor(s32 arg0) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_xy0(void *, s32, s32);
    extern u32 g_arena_asset_work_buf;
    extern GlobalDF6B0_u14 g_game_state_hi;
    extern Global12BF98 g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    Global12BF98 *bf;
    Sprt20_u14 *p;
    s32 i;
    s32 y, x;
    u32 d;
    u32 lo;

    if (base < alt) {
        base = alt;
    }
    p = (Sprt20_u14 *)(base + 0xA3C);
    i = 2;
    bf = &g_stat_work;
    arg0 *= 3;
    x = bf->f34 + bf->f22;
    y = bf->f36 + bf->f23;
    if (bf->f2B != 0) {
        if (bf->f2A < 70) {
            bf->f2B = 0;
        }
        bf->f2A -= 3;
    } else {
        if (bf->f2A >= 125) {
            bf->f2B = 1;
        }
        bf->f2A += 3;
    }
    d = bf->f0D;
    lo = d & 1;
    if (d == 10) {
        x += 40;
        y -= 38;
    } else {
        x += lo * 40;
        y += (d >> 1) * 30;
    }
    if (((u32)p << 1) & 1U) {
        bf->f34 = 1;
        bf->f36 = 2;
        bf->f22 = 3;
        bf->f23 = 4;
    }
    do {
        Coord4 *c;
        i--;
        c = &k_statdraw_combine_cursor_pos[i + arg0];
        prim_set_xy0(p, (c->x + x) & 0xFFFF, (c->y + y) & 0xFFFF);
        prim_set_rgb0_ft4(p, bf->f2A, bf->f2A, bf->f2A);
        prim_reset_rdp_cache();
        g_game_state_hi.f208 = prim_draw_sprt(g_game_state_hi.f208, p, 0, 0);
        p++;
    } while (i != 0);
}

void statdraw_init_portrait_sprites(void) {
    extern void prim_set_rgb0_ft4(Spr96794 *, s32, s32, s32);
    extern void prim_set_uv0(Spr96794 *, u32, u32);
    extern void prim_set_sprt_wh(Spr96794 *, u32, u32);
    extern void prim_set_semi_trans_ft4(Spr96794 *, s32);
    extern u32 g_arena_asset_work_buf;
    extern S_c76b0 g_game_state;

    Spr96794 *spr = (Spr96794 *)(g_arena_asset_work_buf + 0x3BA28);
    s32 i = 13;
    u8 v = g_game_state.f19A88;

    if (v == 13) {
        g_statdraw_player_portrait_uvs[0].a = 42;
        g_statdraw_player_portrait_uvs[2].a = 0;
        g_statdraw_player_portrait_uvs[1].a = 0;
        g_statdraw_player_portrait_uvs[2].b = 180;
        g_statdraw_player_portrait_uvs[1].b = 180;
        g_statdraw_player_portrait_uvs[0].b = 180;
    } else {
        if (v >= 14) {
            g_statdraw_player_portrait_uvs[2].a = 44;
            g_statdraw_player_portrait_uvs[1].a = 44;
            g_statdraw_player_portrait_uvs[0].a = 44;
        } else if (v == 12) {
            g_statdraw_player_portrait_uvs[2].a = 88;
            g_statdraw_player_portrait_uvs[1].a = 88;
            g_statdraw_player_portrait_uvs[0].a = 88;
        } else {
            g_statdraw_player_portrait_uvs[2].a = 0;
            g_statdraw_player_portrait_uvs[1].a = 0;
            g_statdraw_player_portrait_uvs[0].a = 0;
        }
        g_statdraw_player_portrait_uvs[0].b = 200;
        g_statdraw_player_portrait_uvs[1].b = 214;
        g_statdraw_player_portrait_uvs[2].b = 235;
    }
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        prim_set_uv0(spr, g_statdraw_player_portrait_uvs[i].a, g_statdraw_player_portrait_uvs[i].b);
        prim_set_sprt_wh(spr, g_statdraw_player_portrait_uvs[i].c, g_statdraw_player_portrait_uvs[i].d);
        spr->fC = &g_stat_ui_main_tex;
        spr->fA = 0;
        spr++;
    } while (i != 0);

    spr = (Spr96794 *)(g_arena_asset_work_buf + 0x3BB2C);
    i = 10;
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        prim_set_uv0(spr, k_statdraw_partner_portrait_uvs[i].a, k_statdraw_partner_portrait_uvs[i].b);
        prim_set_sprt_wh(spr, k_statdraw_partner_portrait_uvs[i].c, k_statdraw_partner_portrait_uvs[i].d);
        spr->fC = &g_stat_ui_main_tex;
        spr->fA = 0;
        spr++;
    } while (i != 0);
}

void statdraw_render_portraits(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern SysC76B0 g_game_state;
    extern SysDF6B0 g_game_state_hi;
    extern SysBF98 g_stat_work;

    s32 sp10;
    s32 sp14;
    s32 x0, y0;
    Spr20 *p0;
    Spr20 *p1;
    u32 c0;
    u32 c1;

    p0 = (Spr20 *)(g_arena_asset_work_buf + 0x3BA28);
    p1 = (Spr20 *)(g_arena_asset_work_buf + 0x3BB2C);
    c0 = 13;
    c1 = 10;
    x0 = g_stat_work.x0 - 0x33;
    sp10 = g_stat_work.x1 + x0;
    y0 = g_stat_work.y0 - 0xD;
    sp14 = g_stat_work.y1 + y0 + 6;

    do {
        c0--;
        prim_set_xy0(p0, k_statdraw_player_portrait_pos[c0].x + x0, k_statdraw_player_portrait_pos[c0].y + y0);
        g_game_state_hi.ot = prim_draw_sprt(g_game_state_hi.ot, p0, 0, 0);
        p0++;
    } while (c0 >= 4);

    if (g_stat_work.flag_10 == 0 && (g_game_state.flags & 0x10000000)) {
        do {
            c1--;
            prim_set_xy0(p1, k_statdraw_partner_portrait_pos[c1].x + sp10, k_statdraw_partner_portrait_pos[c1].y + sp14);
            g_game_state.ot = prim_draw_sprt(g_game_state.ot, p1, 0, 0);
            p1++;
        } while (c1 >= 3);
    }

    do {
        c0--;
        prim_set_xy0(p0, k_statdraw_player_portrait_pos[c0].x + x0, k_statdraw_player_portrait_pos[c0].y + y0);
        p0->f_0xC = &g_stat_ui_main_tex;
        p0->f_0xA = 0x400;
        g_game_state_hi.ot = prim_draw_sprt(g_game_state_hi.ot, p0, 0, 0);
        p0++;
    } while (c0 != 0);

    if (g_stat_work.flag_10 == 0 && (g_game_state.flags & 0x10000000)) {
        do {
            c1--;
            prim_set_xy0(p1, k_statdraw_partner_portrait_pos[c1].x + sp10, k_statdraw_partner_portrait_pos[c1].y + sp14);
            p1->f_0xC = &g_stat_ui_main_tex;
            p1->f_0xA = 0x400;
            g_game_state.ot = prim_draw_sprt(g_game_state.ot, p1, 0, 0);
            p1++;
        } while (c1 != 0);
    }
}

void statdraw_init_msg_box_frame(void) {
    extern void prim_set_rgb0_ft4(Ent96c8c *, s32, s32, s32);
    extern void prim_set_uv0(Ent96c8c *, u8, u8);
    extern void prim_set_sprt_wh(Ent96c8c *, u8, u8);
    extern void prim_set_semi_trans_ft4(Ent96c8c *, s32);
    extern u32 g_arena_asset_work_buf;
    extern S_8012bf98_u17 g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    Ent96c8c *p;
    s32 i;
    S_8012bf98_u17 *g;

    if (base < alt) {
        base = alt;
    }
    p = (Ent96c8c *)(base + 0x758);
    g = &g_stat_work;
    i = 17;
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, k_statdraw_msg_box_frame_uvs[i].f0, k_statdraw_msg_box_frame_uvs[i].f1);
        prim_set_sprt_wh(p, k_statdraw_msg_box_frame_uvs[i].f2, k_statdraw_msg_box_frame_uvs[i].f3);
        p->fC = &g_stat_ui_main_tex;
        p->fA = 0;
        p++;
    } while (i != 0);
    g->f38 = 7;
    g->f3A = 0xAA;
}

void statdraw_render_msg_box_frame(void) {
    extern s32 prim_draw_sprt(s32, u32, s32, s32);
    extern void prim_set_xy0(u32, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern S96d90Df6b0 g_game_state_hi;
    extern S96d90Bf98 g_stat_work;

    u32 b;
    u32 a;
    u32 base;
    s32 i;
    s16 ox, oy;

    a = g_arena_asset_work_buf + 0x3C004;
    b = g_arena_asset_work_buf + 0x3BB64;
    if (b < a) {
        b = a;
    }
    base = b + 0x758;
    i = 17;
    ox = g_stat_work.f38;
    oy = g_stat_work.f3a;
    do {
        i--;
        prim_set_xy0(base, (k_statdraw_msg_box_frame_pos[i].x + ox) & 0xFFFF, (k_statdraw_msg_box_frame_pos[i].y + oy) & 0xFFFF);
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, base, 0, 0);
        base += 0x14;
    } while (i != 0);
}

void statdraw_init_preview_frame(s32 arg0) {
    extern void prim_set_rgb0_ft4(S96e74Item *, s32, s32, s32);
    extern void prim_set_uv0(S96e74Item *, u32, u32);
    extern void prim_set_sprt_wh(S96e74Item *, u32, u32);
    extern void prim_set_semi_trans_ft4(S96e74Item *, s32);
    extern u32 g_arena_asset_work_buf;
    extern S96e74Bf98 g_stat_work;

    S96e74Item *item = (S96e74Item *)(g_arena_asset_work_buf + 0x3BBF4);
    S96e74Bf98 *bf = &g_stat_work;
    s32 count = 6;

    if (arg0 != 0) {
        count = 17;
    }
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, 0x80, 0x80, 0x80);
        prim_set_uv0(item, k_statdraw_preview_frame_uvs[count].a, k_statdraw_preview_frame_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_preview_frame_uvs[count].c, k_statdraw_preview_frame_uvs[count].d);
        item->f0c = &g_stat_ui_main_tex;
        item->f0a = 0;
        item++;
    } while (count != 0);
    bf->f4c = 7;
    bf->f4e = 0x4E;
}

void statdraw_render_preview_frame(s32 arg0) {
    extern s32 prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, s32, s32, s32);
    extern void prim_set_xy0(s32, u32, u32);
    extern s32 g_arena_asset_work_buf;
    extern S_800df6b0 g_game_state_hi;
    extern S_8012bf98_u20 g_stat_work;

    s32 temp_s5;
    s32 temp_s4;
    Pos16 *var_s0;
    s32 var_s1;
    s32 var_s2;
    S_800df6b0 *p;
    Pos16 *base;

    prim_reset_rdp_cache();
    var_s1 = g_arena_asset_work_buf + 0x3BBF4;
    temp_s5 = g_stat_work.unk4C;
    temp_s4 = g_stat_work.unk4E;
    var_s2 = 6;
    if (arg0 != 0) {
        var_s2 = 0x11;
        g_statdraw_preview_frame_pos[3].y = 0x91;
        g_statdraw_preview_frame_pos[2].y = 0x91;
    } else {
        g_statdraw_preview_frame_pos[3].y = 0x55;
        g_statdraw_preview_frame_pos[2].y = 0x55;
    }
    p = &g_game_state_hi;
    base = g_statdraw_preview_frame_pos;
    var_s0 = &base[var_s2];
    do {
        var_s0 -= 1;
        var_s2 -= 1;
        prim_set_xy0(var_s1, (var_s0->x + temp_s5) & 0xFFFF, (var_s0->y + temp_s4) & 0xFFFF);
        p->unk200 = prim_draw_sprt(p->unk200, var_s1, 0, 0);
        var_s1 += 0x14;
    } while (var_s2 != 0);
}

void statdraw_init_top_bar_sprites(void) {
    extern void prim_set_rgb0_ft4(Spr20_u21 *, s32, s32, s32);
    extern void prim_set_uv0(Spr20_u21 *, u8, u8);
    extern void prim_set_sprt_wh(Spr20_u21 *, u8, u8);
    extern void prim_set_semi_trans_ft4(Spr20_u21 *, s32);
    extern u32 g_arena_asset_work_buf;
    extern S_8012bf98_u21 g_stat_work;

    u32 base = g_arena_asset_work_buf;
    u32 a = base + 0x3C004;
    u32 b = base + 0x3BB64;
    Spr20_u21 *spr;
    S_8012bf98_u21 *g;
    s32 i;

    if (b < a) {
        b = a;
    }
    spr = (Spr20_u21 *)(b + 0x8AC);
    g = &g_stat_work;
    i = 8;
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        prim_set_uv0(spr, k_statdraw_top_bar_uvs[i].u, k_statdraw_top_bar_uvs[i].v);
        prim_set_sprt_wh(spr, k_statdraw_top_bar_uvs[i].w, k_statdraw_top_bar_uvs[i].h);
        spr->fC = &g_stat_ui_main_tex;
        spr->fA = 0;
        spr++;
    } while (i != 0);
    g->f44 = 0x3B;
    g->f46 = 0x10;
    g->fE = 2;
}

void statdraw_render_top_bar(void) {
    extern s32 prim_draw_sprt(s32, Spr97174 *, s32, s32);
    extern void prim_set_rgb0_ft4(Spr97174 *, s32, s32, s32);
    extern void prim_set_xy0(Spr97174 *, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern S_df6b0 g_game_state_hi;
    extern S_bf98_u22 g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    Spr97174 *spr;
    u32 i;
    s32 x, y;

    if (base < alt) {
        base = alt;
    }
    spr = (Spr97174 *)(base + 0x8AC);
    i = 8;
    x = g_stat_work.f44;
    y = g_stat_work.f46;
    do {
        i--;
        prim_set_xy0(spr++, (u16)(k_statdraw_top_bar_pos[i].x + x), (u16)(k_statdraw_top_bar_pos[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (g_stat_work.f10 == 0 && g_stat_work.fE == i) {
            if (g_stat_work.f1 >= 3) {
                prim_set_rgb0_ft4(spr, 0x80, 0x40, 0x40);
            } else {
                prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
            }
        } else {
            prim_set_rgb0_ft4(spr, 0x28, 0x28, 0x28);
        }
        prim_set_xy0(spr, (u16)(k_statdraw_top_bar_pos[i].x + x), (u16)(k_statdraw_top_bar_pos[i].y + y));
        spr->fC = &g_stat_ui_cursor_tex;
        spr->fA = 0xC0;
        spr++;
    } while (i != 0);
    do {
        u32 a, b;
        spr--;
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, spr, 0, 0);
        a = g_arena_asset_work_buf + 0x3C004;
        b = g_arena_asset_work_buf + 0x3BB64;
        if (b < a) {
            b = a;
        }
        if ((u32)spr <= b + 0x8AC) {
            break;
        }
    } while (1);
}

void statdraw_init_action_submenu(s32 arg0, s32 arg1) {
    extern void prim_set_rgb0_ft4(Spr20_u23 *, s32, s32, s32);
    extern void prim_set_uv0(Spr20_u23 *, s32, s32);
    extern void prim_set_sprt_wh(Spr20_u23 *, s32, s32);
    extern void prim_set_semi_trans_ft4(Spr20_u23 *, s32);
    extern u32 g_arena_asset_work_buf;
    extern S_12bf98_u23 g_stat_work;

    u32 base2 = g_arena_asset_work_buf + 0x3C004;
    u32 base1 = g_arena_asset_work_buf + 0x3BB64;
    Spr20_u23 *sp;
    u32 i;
    S_12bf98_u23 *g;
    s16 clut;

    if (base1 < base2) {
        base1 = base2;
    }
    sp = (Spr20_u23 *)(base1 + 0x94C);
    clut = 0;
    i = 8;
    g = &g_stat_work;
    if (arg1 != 0) {
        i = 9;
    }

    if (arg0 & 1) {
        g_statdraw_action_submenu_uvs[3].a = 0;
    } else {
        g_statdraw_action_submenu_uvs[3].a = 0x30;
    }
    if (arg0 & 2) {
        g_statdraw_action_submenu_uvs[0].a = 0x68;
        g_statdraw_action_submenu_uvs[0].b = 0x13;
    } else {
        g_statdraw_action_submenu_uvs[0].a = 0xC0;
        g_statdraw_action_submenu_uvs[0].b = 0x38;
    }

    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, g_statdraw_action_submenu_uvs[i].a, g_statdraw_action_submenu_uvs[i].b);
        prim_set_sprt_wh(sp, g_statdraw_action_submenu_uvs[i].c, g_statdraw_action_submenu_uvs[i].d);
        sp->f0C = &g_stat_ui_main_tex;
        sp->f0A = clut;
        sp++;
    } while (i >= 5);

    clut = 0;
    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        if (i == g->f0F) {
            prim_set_rgb0_ft4(sp, 0x40, 0x40, 0x80);
        } else {
            prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        }
        prim_set_uv0(sp, g_statdraw_action_submenu_uvs[i].a, g_statdraw_action_submenu_uvs[i].b);
        prim_set_sprt_wh(sp, g_statdraw_action_submenu_uvs[i].c, g_statdraw_action_submenu_uvs[i].d);
        sp->f0C = &g_stat_ui_cursor_tex;
        sp->f0A = clut;
        sp++;
    } while (i != 0);

    g->f48 = 0xA2;
    g->f4A = 0x46;
    g->f0F = 3;
}

void statdraw_render_action_submenu(s32 arg0) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, Spr97578 *, s32, s32);
    extern void prim_set_rgb0_ft4(Spr97578 *, s32, s32, s32);
    extern void prim_set_xy0(Spr97578 *, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern S_df6b0_u24 g_game_state_hi;
    extern S_bf98_u24 g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    Spr97578 *spr;
    s32 x, y;
    u32 sel;
    u32 i;

    if (base < alt) {
        base = alt;
    }
    x = g_stat_work.f48;
    y = g_stat_work.f4A;
    sel = g_stat_work.fF;
    spr = (Spr97578 *)(base + 0x94C);
    prim_reset_rdp_cache();
    if (arg0 != 0) {
        g_statdraw_action_submenu_pos[0].y = 0x4D;
        i = 9;
    } else {
        g_statdraw_action_submenu_pos[0].y = 0x38;
        i = 8;
    }
    do {
        i--;
        prim_set_xy0(spr++, (u16)(g_statdraw_action_submenu_pos[i].x + x), (u16)(g_statdraw_action_submenu_pos[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (i == sel) {
            prim_set_rgb0_ft4(spr, 0x40, 0x40, 0x80);
        } else {
            prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        }
        prim_set_xy0(spr, (u16)(g_statdraw_action_submenu_pos[i].x + x), (u16)(g_statdraw_action_submenu_pos[i].y + y));
        spr->fC = &g_stat_ui_cursor_tex;
        spr->fA = 0;
        spr++;
    } while (i != 0);
    do {
        u32 a, b;
        spr--;
        g_game_state_hi.f200 = prim_draw_sprt(g_game_state_hi.f200, spr, 0, 0);
        a = g_arena_asset_work_buf + 0x3C004;
        b = g_arena_asset_work_buf + 0x3BB64;
        if (b < a) {
            b = a;
        }
        if ((u32)spr <= b + 0x94C) {
            break;
        }
    } while (1);
}

void statdraw_init_inv_grid_frame(void) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, s32, s32);
    extern void prim_set_sprt_wh(void *, s32, s32);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern S_800c76b0_u25 g_game_state;
    extern S_8012bf98_u25 g_stat_work;

    u8 *b = g_arena_asset_work_buf + 0x3C004;
    u8 *a = g_arena_asset_work_buf + 0x3BB64;
    S_8012bf98_u25 *g;
    Sprt20 *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (Sprt20 *)(a + 0x6CC);
    i = 7;
    g = &g_stat_work;
    if (g_game_state.f19A88 >= 14) {
        g_statdraw_inv_grid_frame_uvs[0].v = 60;
    } else {
        g_statdraw_inv_grid_frame_uvs[0].v = 30;
    }
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, g_statdraw_inv_grid_frame_uvs[i].u, g_statdraw_inv_grid_frame_uvs[i].v);
        prim_set_sprt_wh(p, g_statdraw_inv_grid_frame_uvs[i].w, g_statdraw_inv_grid_frame_uvs[i].h);
        p->fC = &g_stat_ui_main_tex;
        p->fA = 0;
        p++;
    } while (i != 0);
    g->f34 = 0xDC;
    g->f36 = 0x46;
}

void statdraw_render_inv_grid_frame(void) {
    extern void prim_reset_rdp_cache(void);
    extern void *prim_draw_sprt(void *, Spr978a4 *, s32, s32);
    extern void prim_set_uv0(Spr978a4 *, s32, s32);
    extern void prim_set_xy0(Spr978a4 *, u16, u16);
    extern void prim_set_sprt_wh(Spr978a4 *, s32, u16);
    extern u32 g_arena_asset_work_buf;
    extern S_c76b0_u26 g_game_state;
    extern S_df6b0_u26 g_game_state_hi;
    extern S_e76b0 g_game_state_save_hi;
    extern S_bf98_u26 g_stat_work;

    u32 p1 = g_arena_asset_work_buf + 0x3C004;
    u32 p0 = g_arena_asset_work_buf + 0x3BB64;
    Spr978a4 *spr;
    u32 i;
    s32 bx;
    s32 by;
    u32 mode;

    if (p0 < p1) {
        p0 = p1;
    }
    spr = (Spr978a4 *)(p0 + 1740);
    i = 7;
    bx = g_stat_work.f34;
    by = g_stat_work.f36;
    mode = g_game_state.f21488;
    g_statdraw_inv_grid_frame_pos[4].y = (mode - 6) * 15 + 93;
    do {
        i--;
        prim_set_sprt_wh(spr, 5, (mode >> 1) * 30);
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        prim_reset_rdp_cache();
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, spr, 0, 0);
        spr++;
    } while (i >= 6);

    do {
        i--;
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        if (g_stat_work.f10 != 1 || i != 2) {
            g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, spr, 0, 0);
        }
        spr++;
    } while (i >= 3);

    do {
        i--;
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        if (i != 0) {
            prim_set_sprt_wh(spr, 80, (mode >> 1) * 30);
        } else {
            if (g_game_state_save_hi.f1840 == 78) {
                prim_set_uv0(spr, 80, 90);
            }
            if (g_game_state_save_hi.f1840 == 82) {
                prim_set_uv0(spr, 80, 120);
            }
        }
        spr->fC = &g_stat_ui_main_tex;
        spr->fA = 512;
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, spr, 0, 0);
        spr++;
    } while (i != 0);
}

void statdraw_init_equip_box_sprites(void) {
    extern void prim_set_rgb0_ft4(S97b68Item *, s32, s32, s32);
    extern void prim_set_uv0(S97b68Item *, u32, u32);
    extern void prim_set_sprt_wh(S97b68Item *, u32, u32);
    extern void prim_set_semi_trans_ft4(S97b68Item *, s32);
    extern u32 g_arena_asset_work_buf;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    S97b68Item *item;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (S97b68Item *)(base + 0x640);
    count = 7;
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, 0x80, 0x80, 0x80);
        prim_set_uv0(item, k_statdraw_equip_box_uvs[count].a, k_statdraw_equip_box_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_equip_box_uvs[count].c, k_statdraw_equip_box_uvs[count].d);
        item->f0c = &g_stat_ui_main_tex;
        item->f0a = 0;
        item++;
    } while (count != 0);
}

void statdraw_render_equip_box(void) {
    extern s32 prim_draw_sprt(s32, Spr97c4c *, s32, s32);
    extern void prim_set_uv0(Spr97c4c *, u32, u32);
    extern void prim_set_xy0(Spr97c4c *, u32, u32);
    extern void prim_set_sprt_wh(Spr97c4c *, s32, s32);
    extern u32 g_arena_asset_work_buf;
    extern S_c76b0_u28 g_game_state;
    extern S_df6b0 g_game_state_hi;
    extern S_bf98_u28 g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    Spr97c4c *spr;
    Spr97c4c *p;
    u32 cnt;
    u16 cnt2;
    S_bf98_u28 *bf;
    u32 item;
    s32 x, y;
    u32 slot_type;

    if (base < alt) {
        base = alt;
    }
    spr = (Spr97c4c *)(base + 0x640);
    cnt = 7;
    bf = &g_stat_work;
    item = bf->f8;
    x = bf->f34 - 52;
    y = bf->f36 - 41;
    slot_type = g_game_state.slots[item].f0;
    if (bf->f10 == 1) {
        cnt = 6;
        x = bf->f34;
        spr = (Spr97c4c *)(base + 0x654);
    }
    cnt2 = cnt;
    do {
        cnt--;
        prim_set_xy0(spr++, (u16)(k_statdraw_equip_box_pos[cnt].x + x), (u16)(k_statdraw_equip_box_pos[cnt].y + y));
    } while (cnt >= 3U);
    p = spr;
    do {
        cnt2--;
        p--;
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, p, 0, 0);
    } while (cnt2 >= 3U);
    prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[1].x + x), (u16)(k_statdraw_equip_box_pos[1].y + y));
    spr->fC = &g_stat_ui_main_tex;
    spr->fA = 0x200;
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, spr, 0, 0);
    spr++;
    if (slot_type != 0) {
        prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[0].x + x), (u16)(k_statdraw_equip_box_pos[0].y + y));
        prim_set_sprt_wh(spr, 80, 30);
        if (slot_type == 2) {
            item--;
        }
    } else {
        prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[0].x + x + 20), (u16)(k_statdraw_equip_box_pos[0].y + y));
        prim_set_sprt_wh(spr, 40, 30);
    }
    prim_set_uv0(spr, (item & 1) * 40, (u16)((item >> 1) * 30));
    spr->fC = &g_stat_ui_main_tex;
    spr->fA = 0x200;
    if (bf->f8 != 0x80) {
        g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, spr, 0, 0);
    }
}

void statdraw_init_bg_tile_grid(void) {
    extern void prim_set_rgb0_ft4();
    extern void prim_set_uv0();
    extern void prim_set_sprt_wh();
    extern s32 prim_set_semi_trans_ft4();
    extern s32 g_arena_asset_work_buf;

    s32 var_s0;
    s32 var_s2;
    void *var_s1;

    var_s0 = g_arena_asset_work_buf + 0x3BD48;
    var_s2 = 0x23;
    var_s1 = var_s0 + 0xA;
    do {
        var_s2 -= 1;
        prim_set_semi_trans_ft4(var_s0, 0);
        prim_set_rgb0_ft4(var_s0, 0x80, 0x80, 0x80);
        prim_set_uv0(var_s0, 0x50, 0x96);
        prim_set_sprt_wh(var_s0, 0x30, 0x30);
        (*(s32 **)((s8 *)(var_s1) + (2))) = &g_stat_ui_main_tex;
        (*(s16 *)(var_s1)) = 0x200;
        var_s1 += 0x14;
        var_s0 += 0x14;
    } while (var_s2 != 0);
}

void statdraw_render_bg_tile_grid(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern S_800df6b0_u30 g_game_state_hi;

    u8 *p = g_arena_asset_work_buf + 0x3BD48;
    S_800df6b0_u30 *s = &g_game_state_hi;
    s32 i = 5;
    s32 y = 0xF0;
    do {
        s32 j;
        s32 x;
        y -= 0x30;
        i--;
        j = 7;
        x = 0x150;
        do {
            x -= 0x30;
            j--;
            prim_set_xy0(p, x, y);
            s->f204 = prim_draw_sprt(s->f204, p, 0, 0);
            p += 0x14;
        } while (j != 0);
    } while (i != 0);
}

void statdraw_init_ecg_monitor(void) {
    extern void prim_set_rgb0_ft4(S_sprt *, s32, s32, s32);
    extern void prim_set_rgb0_sprt(S_tile *, s32, s32, s32);
    extern void prim_set_uv0(S_sprt *, u8, u8);
    extern void prim_set_sprt_wh(S_sprt *, u8, u8);
    extern void prim_set_semi_trans_ft4(S_sprt *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern S_8012bf98_u31 g_stat_work;

    S_sprt *sp = (S_sprt *)(g_arena_asset_work_buf + 0x3B800);
    S_8012bf98_u31 *p = &g_stat_work;
    S_tile *tl = (S_tile *)(g_arena_asset_work_buf + 0x3B828);
    s32 i;

    i = 2;
    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, k_statdraw_ecg_monitor_uvs[i].f0, k_statdraw_ecg_monitor_uvs[i].f1);
        prim_set_sprt_wh(sp, k_statdraw_ecg_monitor_uvs[i].f2, k_statdraw_ecg_monitor_uvs[i].f3);
        sp->fC = &g_stat_ui_main_tex;
        sp->fA = 0;
        sp++;
    } while (i != 0);
    i = 32;
    do {
        prim_set_semi_trans_line(tl, 1);
        prim_set_rgb0_sprt(tl, 0x80, 0x80, 0x80);
        tl->f3 = 4;
        i--;
        tl++;
    } while (i != 0);
    p->f64 = 10;
    p->f66 = 70;
    p->f3C = 58;
    p->f60 = 0;
    p->f63 = 0;
    p->f62 = 0;
    p->f3E = 29;
}

void statdraw_render_ecg_monitor(s32 arg0) {
    extern void *prim_draw_sprt(void *, void *, s32, s32);
    extern void *prim_draw_line_f2(void *, void *);
    extern void prim_set_uv0(void *, u16, u16);
    extern void prim_set_xy0(void *, u16, u16);
    extern u32 g_arena_asset_work_buf;
    extern GlobalC76B0_u32 g_game_state;
    extern GlobalDF6B0_u32 g_game_state_hi;
    extern Menu98 g_stat_work;

    u32 base;
    Spr98 *spr;
    Line98 *line;
    Menu98 *m = &g_stat_work;
    u8 *tbl = k_statdraw_ecg_waveform_ptrs[arg0];
    s32 i = 0x20;
    base = g_arena_asset_work_buf;
    spr = (Spr98 *)(base + 0x3B800);
    line = (Line98 *)(base + 0x3B828);

    m->f60 = (m->f60 + 1) & 0x7F;

    switch (m->f62) {
        case 0: {
            Color98 *base = k_statdraw_ecg_health_colors;
            Color98 *col = base + arg0;
            do {
                u32 x;
                i--;
                x = (s16)m->f60 - i;
                if (x < 0x50U) {
                    s16 sx, sy;
                    line->r = col->r - col->dr * i;
                    line->g = col->g - col->dg * i;
                    line->b = col->b - col->db * i;
                    sx = m->f3C + 0xC + x;
                    line->x0 = sx;
                    line->x1 = sx;
                    sy = tbl[x * 2] + (m->f3E + 2);
                    line->y0 = sy;
                    line->y1 = sy + tbl[x * 2 + 1];
                    line++;
                }
            } while (i != 0);
            break;
        }
        case 1:
            if (m->f63 == 0) {
                m->f64 += 3;
                do {
                    s32 x;
                    i--;
                    x = m->f64 - i;
                    if ((u32)(x - 0xB) < 0x52U) {
                        s16 sx;
                        s32 g = 0xFF - i * 8;
                        line->r = 0x10;
                        line->g = g;
                        line->b = 0x10;
                        sx = m->f3C + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->f3E + 4;
                        line->y1 = m->f3E + 0x23;
                        line++;
                    }
                } while (i != 0);
                if (m->f64 >= 0x81) {
                    m->f63 = 1;
                }
            } else {
                m->f64 = 0xA;
                m->f62 = 0;
                m->f63 = 0;
                m->f60 = 0;
            }
            break;
        case 2:
            if (m->f63 != 0) {
                m->f66 = 0x46;
                m->f62 = 0;
                m->f63 = 0;
                m->f60 = 0;
            } else {
                m->f66 -= 3;
                do {
                    s32 y;
                    i--;
                    y = m->f66 - i;
                    if ((u32)(y - 3) < 0x21U) {
                        s16 sy;
                        line->g = 0x10;
                        line->r = 0x10;
                        line->b = i * 8;
                        line->x0 = m->f3C + 0xB;
                        line->x1 = m->f3C + 0x5C;
                        sy = m->f3E + y;
                        line->y1 = sy;
                        line->y0 = sy;
                        line++;
                    }
                } while (i != 0);
                if (m->f66 < -0x14) {
                    m->f63 = 1;
                }
            }
            break;
        case 3:
            if (m->f63 != 0) {
                m->f64 = 0xA;
                m->f62 = 0;
                m->f63 = 0;
                m->f60 = 0;
            } else {
                m->f64 += 3;
                do {
                    s32 x;
                    i--;
                    x = m->f64 - i;
                    if ((u32)(x - 0xB) < 0x52U) {
                        s16 sx;
                        s32 c = 0xFF - i * 8;
                        line->r = c;
                        line->g = c;
                        line->b = 0x10;
                        sx = m->f3C + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->f3E + 4;
                        line->y1 = m->f3E + 0x23;
                        line++;
                    }
                } while (i != 0);
                if (m->f64 >= 0x81) {
                    m->f63 = 1;
                }
            }
            break;
    }

    prim_set_uv0(spr, arg0 * 0x2E, 0x23);
    prim_set_xy0(spr, m->f3C + 0x2F, m->f3E + 0x19);
    spr->fC = &g_stat_ui_cursor_tex;
    spr->fA = 0x20;
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, spr, 0, 0);
    spr++;
    prim_set_xy0(spr, m->f3C + 2, m->f3E);
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, spr, 0, 0);
    do {
        spr--;
        g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, spr, 0, 0);
    } while ((u32)(g_arena_asset_work_buf + 0x3B814) < (u32)spr);
    while ((u32)(g_arena_asset_work_buf + 0x3B828) < (u32)line) {
        line--;
        g_game_state_hi.f204 = prim_draw_line_f2(g_game_state_hi.f204, line);
    }
}

void statdraw_init_examine_photo(s32 arg0) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, u16, u16);
    extern void prim_set_sprt_wh(void *, u16, u16);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern u16 g_statdraw_examine_photo_w;
    extern u16 g_statdraw_examine_photo_h;

    S_14 *p1;
    S_14 *p2;
    s32 i;
    s32 j;

    p1 = (S_14 *)(g_arena_asset_work_buf + 0x3FB00);
    p2 = (S_14 *)(g_arena_asset_work_buf + 0x3F800);
    i = 2;
    j = 2;
    do {
        j--;
        prim_set_semi_trans_ft4(p1, 0);
        prim_set_rgb0_ft4(p1, 0x80, 0x80, 0x80);
        prim_set_uv0(p1, 0, 0);
        prim_set_sprt_wh(p1, 0x70, 0x48);
        p1->fA = 0;
        p1->fC = &g_stat_examine_photo_tex;
        p1++;
    } while (j != 0);
    if (arg0 != 0) {
        do {
            prim_set_semi_trans_ft4(p2, 1);
            prim_set_sprt_uv_wh(p2, 0, 0, 0x70, 0x48);
            prim_set_rgb0_ft4(p2, 0x80, 0x80, 0x80);
            p2->fA = 0;
            p2->fC = &g_stat_examine_photo_tex;
            p2++;
        } while (--i != 0);
        i = 8;
        do {
            i--;
            j = 2;
            do {
                prim_set_semi_trans_ft4(p1, 0);
                prim_set_rgb0_ft4(p1, 0x80, 0x80, 0x80);
                prim_set_uv0(p1, k_statdraw_examine_photo_uvs[i].u, k_statdraw_examine_photo_uvs[i].v);
                prim_set_sprt_wh(p1, k_statdraw_examine_photo_uvs[i].w, k_statdraw_examine_photo_uvs[i].h);
                p1->fC = &g_stat_ui_main_tex;
                p1->fA = 0;
                p1++;
            } while (--j != 0);
        } while (i != 0);
        g_statdraw_examine_photo_x = 0x10;
        g_statdraw_examine_photo_y = 0xA;
        g_statdraw_examine_photo_w = 0x70;
        g_statdraw_examine_photo_h = 0x48;
        g_statdraw_pickup_fly_step = 0;
    }
}

void statdraw_render_examine_photo(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Spr20_u34 *, s32, s32);
    extern void prim_set_xy0(Spr20_u34 *, u16, u16);
    extern void prim_set_sprt_wh(Spr20_u34 *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern S_800c76b0_u34 g_game_state;
    extern S_8012bf98_u34 g_stat_work;
    extern u16 g_statdraw_examine_photo_w;
    extern u16 g_statdraw_examine_photo_h;

    Spr20_u34 *spr0 = (Spr20_u34 *)(g_arena_asset_work_buf + 0x3FB00);
    Spr20_u34 *spr1 = (Spr20_u34 *)(g_arena_asset_work_buf + 0x3F800);
    s32 x1 = g_stat_work.f4C + g_statdraw_examine_photo_x;
    s32 y1 = g_stat_work.f4E + g_statdraw_examine_photo_y;
    u16 y0 = g_stat_work.f4E;
    u16 x0;
    if (g_game_state.f18538 != 0) spr0++;
    x0 = g_stat_work.f4C;
    if (arg0 != 0) {
        prim_set_xy0(spr0, x0 + 0x10, y0 + 0xA);
    } else {
        prim_set_xy0(spr0, x0 + 0x32, y0 + 0xA);
    }
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, spr0, 0, 0);
    if (arg0 != 0) {
        if (g_game_state.f18538 != 0) spr1++;
        prim_set_xy0(spr1, x1, y1);
        prim_set_sprt_wh(spr1, g_statdraw_examine_photo_w, g_statdraw_examine_photo_h);
        if (g_stat_work_photo_state == 2) g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, spr1, 0x70, 0x48);
    }
}

void statdraw_init_file_arrows(s32 arg0) {
    extern void prim_set_rgb0_ft4(Spr20_u35 *, s32, s32, s32);
    extern void prim_set_uv0(Spr20_u35 *, u16, s32);
    extern void prim_set_sprt_wh(Spr20_u35 *, s32, s32);
    extern void prim_load_rom_tex(s32, void *, s32, s32);
    extern u8 *g_arena_asset_work_buf;

    Spr20_u35 *p; s32 i, j;
    if (g_n64_sched_audio_paused != 0) n64_sched_set_audio_pause(0);
    p = (Spr20_u35 *)(g_arena_asset_work_buf + 0x3F800);
    i = 2;
    prim_load_rom_tex((arg0 + 7) & ~7, &g_statdraw_file_ui_tex, 0x15C2, 0);
    do {
        i--;
        j = 2;
        do {
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            prim_set_uv0(p, (i + 6) * 8, 0);
            prim_set_sprt_wh(p, 8, 8);
            p->fA = 0; p->f3 = 0; p->fC = &g_statdraw_file_ui_tex;
            p++; j--;
        } while (j != 0);
    } while (i != 0);
}

void statdraw_render_file_arrows(void) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_uv0(void *, u16, u16);
    extern void prim_set_xy0(void *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern S_800df6b0_u36 g_game_state_hi;
    extern S_8012bf98_u36 g_stat_work;

    S_28 *p;
    s32 i;

    prim_reset_rdp_cache();
    p = (S_28 *)(g_arena_asset_work_buf + 0x3F800);
    i = 2;
    do {
        u16 x;
        i--;
        if (g_stat_work.f2 == i + 4) {
            prim_set_uv0(p, i * 16 + 16, 8);
        } else {
            prim_set_uv0(p, i * 16 + 24, 8);
        }
        x = g_stat_work.f4C + (i * 186 + 19);
        prim_set_xy0(p, x - 10, g_stat_work.f4E + 54);
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, p, 0, 0);
        p++;
    } while (i != 0);
}

void statdraw_init_file_page_bg(s32 arg0) {
    extern void prim_set_rgb0_ft4(S_spr *, s32, s32, s32);
    extern void prim_set_uv0(S_spr *, u16, u16);
    extern void prim_set_sprt_wh(S_spr *, u16, u16);
    extern void prim_load_rom_tex(s32, void *, u16, s32);
    extern void prim_set_semi_trans_ft4(S_spr *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern S_800c76b0_u37 g_game_state;
    extern S_8012bf98_u37 g_stat_work;
    extern S_pair g_stat_file_meta_tbl[];
    extern S_pair k_stat_ex_file_meta_tbl[];

    S_spr *sp;
    u32 idx;
    u16 h;
    s32 i, j;

    n64_sched_set_audio_pause(0);
    arg0 = (arg0 + 7) & ~7;
    sp = (S_spr *)(g_arena_asset_work_buf + 0x3F900);
    i = 2;
    if (g_stat_file_is_ex_mode == 0) {
        idx = g_game_state.f21944[g_stat_work.f11 * 8 + g_stat_work.f12];
        h = g_stat_file_meta_tbl[idx].f2;
    } else {
        s8 v = g_stat_work_file_sub_idx;
        s32 vv = v;
        s32 half = vv / 2;
        s32 twice = half << 1;
        vv = vv - twice;
        vv = vv & 0xFF;
        if (((u32)sp << 1) & 1U) {
            sp->fA = twice;
        }
        if (vv == 0) {
            idx = g_game_state.f21963[(u8)half] >> 4;
        } else {
            idx = g_game_state.f21963[(u8)half] & 0xF;
        }
        if (((u32)sp << 1) & 1U) {
            sp->fA = vv;
        }
        h = k_stat_ex_file_meta_tbl[idx].f2;
        if (idx >= 11 && idx < 14) {
            idx = 1;
        }
    }
    prim_load_rom_tex(arg0, &g_statdraw_file_ui_tex, k_statdraw_file_bg_tex_ids[idx], 1);
    idx = 0x100 - h;
    do {
        prim_set_semi_trans_ft4(sp, 1);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, 0, 0);
        prim_set_sprt_wh(sp, 0x100, idx);
        sp->fA = 0;
        sp->fC = &g_statdraw_file_ui_tex;
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        prim_set_semi_trans_ft4(sp, 1);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, 0, 0x100 - h);
        prim_set_sprt_wh(sp, 0x80, h);
        sp->fA = 0;
        sp->fC = &g_statdraw_file_ui_tex;
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        i--;
        j = 2;
        do {
            prim_set_semi_trans_ft4(sp, 1);
            prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
            prim_set_uv0(sp, i * 0xE + 0x1C, 0xC);
            prim_set_sprt_wh(sp, 0xC, 0xD);
            sp->fC = &g_stat_ui_cursor_tex;
            sp->fA = 0x40;
            sp++;
        do { j--; } while (0); } while (j != 0);
    } while (i != 0);
    g_stat_work.f5C = 0x19;
    g_stat_work.f5E = 0x1E;
}

void statdraw_file_pickup_fade_noop(void) {

}

void statdraw_render_file_carousel_3d(void) {
    extern S_c76b0_u39 g_game_state;
    extern S_bf98_u39 g_stat_work;

    s32 i = 4;
    u32 j;

    g_gfx_camera_state.fA8 = 0x1C8;
    g_gfx_camera_state.fAA = (g_stat_work.f4E + 0x46) * 4;
    gfx_cam_set_projection(0xCF);
    camutil_set_lookat_matrix(&g_statdraw_file_cam_eye, &k_statdraw_file_cam_target);
    g_statdraw_file_cam_eye.f4 = 0x21C - g_stat_work.f2E;

    do {
        i--;
        gfx_cam_emit_setup_dl((((u32)&g_stat_work.f2E << 1) & 1U));
        filemdl_transform_and_submit(&g_stat_work.arr[i], 0, i);
        j = 16; if (i != 3) { j = 8; }
        do {
            S_c110 *item;
            j--;
            item = &g_stat_file_item_slots[i * 10 + j];
            if (i == g_stat_work.f11 && (s32)j == g_stat_work.f12) {
                item->fB4 = g_stat_file_tag_selected_mdl;
            } else {
                item->fB4 = g_stat_file_tag_unselected_mdl;
            }
            if (i != 3) {
                if (g_game_state.f21944[i * 8 + j] != 0xFF) {
                    filemdl_transform_and_submit(item, 1, j);
                }
            } else {
                if (g_game_state.f2196b != 0xFF && j < g_game_state.f2196b) {
                    filemdl_transform_and_submit(item, 2, j);
                }
            }
        } while (j != 0);
        gfx_cam_flush_state();
    } while (i != 0);
}
