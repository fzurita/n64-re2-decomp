/* game/esp/esp_mgr.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define ESP_SLOT_COUNT               96
#define ESP_SLOT_COUNT_U             0x60U
#define ESP_LOADED_BANK_MAX          16
#define ESP_COMMON_BANK_MAX          8
#define ESP_BANK_TABLE_SIZE          64
#define ESP_GORE_ENABLE_MASK         0xC
#define ESP_FLAG_ACTIVE_INIT         0xA003
#define ESP_FLAG_DEFERRED_INIT       0x4000
#define ESP_FLAG_ACTIVE_BIT          0x8000
#define ESP_FLAG_FOLLOW_SRC_MTX      0x800
#define ESP_FLAG_LOCAL_SPACE         0x400
#define ESP_SCALE_DEFAULT            0x100
#define ESP_SEQ_CMD_STRIDE           0x18
#define ESP_SPAWN_ID_MASK            0x00FF0000
#define ESP_STOP_FLG_FILTER          0x10000000
#define ESP_BANK_PERSIST_15          0x15
#define ESP_BANK_PERSIST_16          0x16
#define ESP_BANK_PERSIST_1A          0x1A
#define ESP_BANK_PERSIST_1C          0x1C
#define ESP_BANK_PERSIST_28          0x28
#define ESP_BANK_BLOOD_1F            0x1F
#define ESP_BANK_BLOOD_26            0x26
#define ESP_BANK_ID_FLASH_MASK       0xFF00FF00
#define ESP_BANK_ID_FLASH_MATCH      0x04001D00
#define ESP_DYN_LIGHT_R              255
#define ESP_DYN_LIGHT_G              255
#define ESP_DYN_LIGHT_B              200
#define ESP_CLUT_GREEN_KEEP_MASK     0x7C1
#define ESP_CLUT_GREEN_HI_CLEAR      0x7FF
#define ESP_CLUT_BLUE_MID_MASK       0x7C0

typedef struct {
    u8 pad0[0x18];
    s16 flags;
    u8 pad1[0x62];
} EspInitSlot;
typedef struct {
    u8 pad0[0x18];
    s16 flags;
    u8 pad1[0x7C - 0x1A];
} EspRoomInitSlot;
typedef struct {
    u8 pad0[0x50];
    F5_PTR_CELL(s32) esp_bank_ids;
    u8 pad1[4];
    s32 esp_eff_ptr;
    s32 esp_tim_ptr;
} EspRdtHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(EspRdtHeader) rdt_hdr;
    u8 pad1[4];
    s32 arena_cur_ptr;
} EspRoomGameState;
typedef struct {
    u8 u_ofs;
    u8 v_ofs;
    u8 width;
    u8 height;
} EspSpriteDef;
typedef struct {
    u8 pad0[0x21962];
    u8 gore_flags;
} EspSpawnGameState;
typedef struct {
    s32 m[8];
} EspBasicMtx;
typedef struct {
    s32 cmd_state_word;
    s16 scale_param;
    s16 size_param_a;
    s32 accel_word;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 size_param_b;
    s16 rot_vel_x;
    s16 rot_vel_y;
} EspBasicSeqHead;
typedef struct {
    u16 flags;
    s8 parent_idx;
    s8 child_state;
    s32 bank_id_word;
    s16 frame_cfg;
    s16 rot_y;
    s32 local_pos_xy;
    s32 local_pos_z_word;
    s32 offset_xy;
    union {
        s32 w;
        struct {
            s16 lo;
            s16 hi;
        } h;
    } offset_z_clut;
    s32 world_pos_xy;
    s16 world_pos_z;
    u16 spawn_param;
    s32 prev_pos_xy;
    s32 scale_xy;
    s32 rot_xy;
    s32 rot_z;
    EspBasicMtx mat;
    F5_PTR_CELL(EspBasicMtx) src_mtx;
    F5_PTR_CELL(void) anim_frames;
    F5_PTR_CELL(void) sprite_defs;
    F5_PTR_CELL(EspBasicSeqHead) seq_cmd_ptr;
} EspBasicBody;
typedef struct {
    s32 cmd_state_word;
    s16 scale_param;
    s16 size_param_a;
    s32 accel_word;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 size_param_b;
    s16 rot_vel_x;
    s16 rot_vel_y;
    EspBasicBody sub;
} EspBasicSlot;
typedef struct {
    u8 sprite_idx;
    u8 frame_flags;
    u8 duration;
    u8 pad3[5];
} EspAnimFrame;
typedef struct {
    s16 frame_cnt;
    s16 sprite_cnt;
    u16 clut_base;
    s16 depth_bias;
    EspAnimFrame anim_frames[1];
} EspBasicBankHdr;
typedef struct {
    s16 cmd_cnt;
    u32 cmd_state_word;
} EspSeqChunk;
typedef struct {
    u32 cmd_state_word;
    s16 scale_param;
    s16 size_param_a;
    u32 accel_word;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 size_param_b;
    s16 rot_vel_x;
    s16 rot_vel_y;
} EspSeqHead;
typedef struct {
    s32 w[8];
} EspMtxWords;
typedef struct {
    s32 rot_xy;
    u16 rot_z;
} EspRotArg;
typedef struct {
    u16 flags;
    s8 parent_idx;
    s8 child_state;
    u32 bank_id_word;
    s16 frame_cfg;
    u16 rot_y;
    s32 local_pos_xy;
    u32 local_pos_z_word;
    s32 offset_xy;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } offset_z_clut;
    s32 world_pos_xy;
    s16 world_pos_z;
    u16 spawn_param;
    s32 prev_pos_xy;
    s32 scale_xy;
    s32 rot_xy;
    union {
        s32 w;
        u16 hi;
    } rot_z;
    EspMtxWords world_mtx;
    F5_PTR_CELL(EspMtxWords) src_mtx;
    F5_PTR_CELL(void) anim_frames;
    F5_PTR_CELL(void) sprite_defs;
    F5_PTR_CELL(EspSeqHead) seq_cmd_ptr;
} EspRotBody;
typedef struct {
    EspSeqHead head;
    EspRotBody body;
} EspRotSlot;
typedef struct {
    s32 m[8];
} EspExtRotMtx;
typedef struct {
    s32 cmd_state_word;
    s16 scale_param;
    s16 size_param_a;
    s32 accel_word;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 size_param_b;
    s16 rot_vel_x;
    s16 rot_vel_y;
} EspExtRotSeqHead;
typedef struct {
    u16 flags;
    s8 parent_idx;
    s8 child_state;
    s32 bank_id_word;
    s16 frame_cfg;
    s16 rot_y;
    s32 local_pos_xy;
    s32 local_pos_z_word;
    s32 offset_xy;
    union {
        s32 w;
        struct {
            s16 lo;
            s16 hi;
        } h;
    } offset_z_clut;
    s32 world_pos_xy;
    s16 world_pos_z;
    u16 spawn_param;
    s32 prev_pos_xy;
    s32 scale_xy;
    s32 rot_xy;
    union {
        s32 w;
        u16 h;
    } rot_z;
    EspExtRotMtx mat;
    F5_PTR_CELL(EspExtRotMtx) src_mtx;
    F5_PTR_CELL(void) anim_frames;
    F5_PTR_CELL(void) sprite_defs;
    F5_PTR_CELL(EspExtRotSeqHead) seq_cmd_ptr;
} EspExtRotBody;
typedef struct {
    s32 cmd_state_word;
    s16 scale_param;
    s16 size_param_a;
    s32 accel_word;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 size_param_b;
    s16 rot_vel_x;
    s16 rot_vel_y;
    EspExtRotBody sub;
} EspExtRotSlot;
typedef struct {
    s16 frame_cnt;
    s16 sprite_cnt;
    u16 clut_base;
    s16 depth_bias;
    EspAnimFrame anim_frames[1];
} EspExtRotBankHdr;
typedef struct {
    s32 rot_xy;
    u16 rot_z;
} EspExtRotArg;
typedef struct {
    u16 flags;
    s8 parent_idx;
    s8 child_state;
    u32 bank_id_word;
    s16 frame_cfg;
    u16 rot_y;
    s32 local_pos_xy;
    u32 local_pos_z_word;
    s32 offset_xy;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } offset_z_clut;
    s32 world_pos_xy;
    s16 world_pos_z;
    u16 spawn_param;
    s32 prev_pos_xy;
    s32 scale_xy;
    s32 rot_xy;
    s32 rot_z;
    EspMtxWords world_mtx;
    F5_PTR_CELL(EspMtxWords) src_mtx;
    F5_PTR_CELL(void) anim_frames;
    F5_PTR_CELL(void) sprite_defs;
    F5_PTR_CELL(EspSeqHead) seq_cmd_ptr;
} EspExtBody;
typedef struct {
    EspSeqHead head;
    EspExtBody body;
} EspExtSlot;
typedef struct {
    u16 flags;
    s8 parent_idx;
    s8 child_state;
    u32 bank_id_word;
    s16 frame_cfg;
    u16 rot_y;
    s32 local_pos_xy;
    u32 local_pos_z_word;
    s32 offset_xy;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } offset_z_clut;
    s32 world_pos_xy;
    s16 world_pos_z;
    u16 spawn_param;
    s32 prev_pos_xy;
    s32 scale_xy;
    s32 rot_xy;
    s32 rot_z;
    EspMtxWords world_mtx;
    F5_PTR_CELL(EspMtxWords) src_mtx;
    F5_PTR_CELL(void) anim_frames;
    F5_PTR_CELL(void) sprite_defs;
    F5_PTR_CELL(EspSeqHead) seq_cmd_ptr;
} EspDeferredBody;
typedef struct {
    EspSeqHead head;
    EspDeferredBody body;
} EspDeferredSlot;
typedef struct {
    s8 cmd_id;
    s8 sub_cmd_id;
    u8 pad2[0x16];
    s16 flags;
    u8 pad1A[2];
    u8 bank_id;
    u8 pad1D;
    u8 seq_id;
    u8 pad1F[0x4D];
    F5_PTR_CELL(void) src_mtx;
    u8 pad70[0xC];
} EspKillBankSlot;
typedef struct { u8 cmd_id; u8 sub_cmd_id; u8 pad2[0x16]; s16 flags; u8 pad1A[3]; u8 tag_id; u8 pad1E[0x5E]; } EspKillTagSlot;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 pad0[0x18 - 2];
    s16 flags;
    u8 pad1[2];
    u8 bank_id;
    u8 pad2[1];
    u8 seq_id;
    u8 pad3[0x7C - 0x1F];
} EspKillNonPersistSlot;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 pad2[0x16];
    s16 flags;
    u8 pad1A[0x62];
} EspKillAllSlot;
typedef struct {
    s8 cmd_id;
    u8 pad0[0x1C - 1];
    u8 bank_id;
    u8 pad1[1];
    u8 seq_id;
    u8 pad2[0x6C - 0x1F];
    s32 src_mtx_addr;
    u8 pad3[0x7C - 0x70];
} EspSetCmdSlot;
typedef struct {
    s8 cmd_id;
    u8 pad[0x7B];
} EspSlotCmdByte;
typedef struct {
    u8 pad0[4];
    s16 scale_param;
    u8 pad1[5];
    s8 scale_flags;
    u8 pad2[0x1C - 0xC];
    u8 bank_id;
    u8 pad3[1];
    u8 seq_id;
    u8 pad4[0x6C - 0x1F];
    s32 src_mtx_addr;
    u8 pad5[0x7C - 0x70];
} EspSetScaleSlot;
typedef struct {
    u8 pad0[6];
    s16 size_param_a;
    u8 pad8[10];
    s16 size_param_b;
    u8 pad14[8];
    u8 bank_id;
    u8 pad1D;
    u8 seq_id;
    u8 pad1F[0x4D];
    s32 src_mtx_addr;
    u8 pad70[0xC];
} EspSetSizeSlot;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 pad02[0x16];
    u16 flags;
    u8 parent_idx;
    u8 pad1B;
    u8 bank_id;
    u8 pad1D[0x5F];
} EspUpdateSlot;
typedef struct {
    u8 pad0[0x19A60];
    u32 stop_flg;
} EspUpdateGameState;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 pad2[6];
    u8 accel_x;
    u8 accel_y;
    u8 accel_z;
    u8 padB;
    u16 vel_x;
    u16 vel_y;
    u16 vel_z;
    u8 pad12[6];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } flags;
    u8 pad1A[2];
    u32 bank_id_word;
    u8 frame_timer;
    u8 frame_idx;
    u8 pad22[2];
    u16 local_pos_x;
    u16 local_pos_y;
    u16 local_pos_z;
    u8 pad2A[0x46];
    F5_PTR_CELL(EspAnimFrame) anim_frames;
} EspStepSlot;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    union {
        s32 xy;
        struct {
            s16 vx;
            s16 vy;
        } s;
    } u;
    s16 vz;
} SVEC3;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x18];
    u16 flags;
    u8 pad1A[8];
    s16 rot_y;
    SVECTOR local_pos;
    SVECTOR offset_pos;
    SVEC3 world_pos;
    SVEC3 prev_world_pos;
    u8 pad44[0x8];
    MATRIX world_mtx;
    F5_PTR_CELL(MATRIX) src_mtx;
} EspWorldPosSlot;

typedef void (*EspCmdDispatchFn)(void);

extern s32 g_arena_asset_work_buf;
extern s32 k_esp_common_bank_ids;
extern s32 k_tag_eff;
extern u16 k_esp_bank_rom_ids[];
extern u8 g_esp_slot_body_pool[];
extern F5_FPTR_CELL(EspCmdDispatchFn) k_esp_cmd_dispatch_table[];
extern MATRIX k_gte_identity_mtx;
extern s32 g_esp_blood_clut_modes[];

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void esp_emit_dynamic_light(s32, s32, s32);
extern void gte_rot_matrix_y(s16, MATRIX *);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, VECTOR *);
extern u8 g_game_state[];
extern u8 g_esp_loaded_bank_ids[16];
extern F5_PTR_CELL(void) g_esp_bank_hdr_ptrs[64];
extern F5_PTR_CELL(void) g_esp_bank_data_ptrs[64];
extern u8 g_esp_slot_pool[];
extern u8 g_esp_work_pool_end[];
extern F5_PTR_CELL(EspUpdateSlot) g_esp_cur_slot;
extern s16 camutil_bswap16(s16);
extern u32 camutil_bswap32(u32);
u32 esp_load_banks(u8 *bank_ids, u32 arena_ptr, s32 slot_base);
void esp_normalize_sprite_y_offsets(s32 tim_ptr, s32 eff_ptr);
void esp_step_active_slot(s32 run_cmd);
void esp_update_world_pos(void);

s32 esp_system_init(void) {

    s32 i;

    for (i = ESP_SLOT_COUNT; i != 0; ) {
        i--;
        ((EspInitSlot *)g_esp_slot_pool)[i].flags = 0;
    }
    for (i = ESP_LOADED_BANK_MAX; i != 0; ) {
        i--;
        g_esp_loaded_bank_ids[i] = INVALID_IDX_U8;
    }
    for (i = ESP_BANK_TABLE_SIZE; i != 0; ) {
        i--;
        F5_PTR_SET(g_esp_bank_hdr_ptrs[i], void, F5_PTR(void, -1));
        F5_PTR_SET(g_esp_bank_data_ptrs[i], void, F5_PTR(void, -1));
    }
    esp_load_banks((u8 *)&k_esp_common_bank_ids, g_arena_asset_work_buf, 0);
    return 0;
}

s32 esp_room_init(void) {


    u32 i = ESP_SLOT_COUNT;
    EspRoomInitSlot *e = (EspRoomInitSlot *)g_esp_slot_pool;
    s32 *p;

    e += ESP_SLOT_COUNT;
    do {
        e--;
        i--;
        e->flags = 0;
    } while (i != 0);

    i = ESP_COMMON_BANK_MAX;
    do {
        u8 *q = &g_esp_loaded_bank_ids[i];
        u8 v = *q;
        i++;
        if (v == INVALID_IDX_U8) {
            i = ESP_LOADED_BANK_MAX;
        } else {
            F5_PTR_SET(g_esp_bank_hdr_ptrs[v], void, F5_PTR(void, -1));
            F5_PTR_SET(g_esp_bank_data_ptrs[v], void, F5_PTR(void, -1));
            *q = INVALID_IDX_U8;
        }
    } while (i < ESP_LOADED_BANK_MAX);

    p = F5_PTR_GET(F5_PTR_GET(((EspRoomGameState *)g_game_state)->rdt_hdr, EspRdtHeader)->esp_bank_ids, s32);
    if (p == NULL) {
        return 0;
    }
    if (*p != -1) {
        ((EspRoomGameState *)g_game_state)->arena_cur_ptr = esp_load_banks((u8 *)p, ((EspRoomGameState *)g_game_state)->arena_cur_ptr, ESP_COMMON_BANK_MAX);
    }
    esp_normalize_sprite_y_offsets(F5_PTR_GET(((EspRoomGameState *)g_game_state)->rdt_hdr, EspRdtHeader)->esp_tim_ptr, F5_PTR_GET(((EspRoomGameState *)g_game_state)->rdt_hdr, EspRdtHeader)->esp_eff_ptr);
    return 0;
}

u32 esp_load_banks(u8 *bank_ids, u32 arena_ptr, s32 slot_base) {


    u32 i = 0;

    do {
        u8 id;
        u32 ptr;
        u32 sz;
        u32 hdr;
        u32 hi;

        {
            s32 off = i;
            u8 *dst;
            off += slot_base;
            dst = g_esp_loaded_bank_ids + off;
            id = *dst = bank_ids[i];
        }
        if (id == INVALID_IDX_U8) {
            return arena_ptr;
        }
        i++;
        arena_ptr = (arena_ptr + 7) & ~7;
        ptr = arena_ptr;
        F5_PTR_SET(g_esp_bank_data_ptrs[id], void, F5_PTR(void, arena_ptr));
        sz = rom_archive_load_entry(k_esp_bank_rom_ids[id], F5_PTR(void, arena_ptr), 1, &k_tag_eff);
        arena_ptr += sz;
        F5_PTR_SET(g_esp_bank_hdr_ptrs[id], void, F5_PTR(void, ptr));
        hdr = camutil_bswap32(*F5_PTR(u32, ptr));
        hi = hdr >> 16;
        F5_PTR_SET(g_esp_bank_data_ptrs[id], void, F5_PTR(void, ptr + ((((hdr & HALFWORD_MASK) * 2) + hi + 2) * 4)));
    } while (i < ESP_COMMON_BANK_MAX);
    return (arena_ptr + 7) & ~7;
}

void esp_normalize_sprite_y_offsets(s32 tim_ptr, s32 eff_ptr) {


    u32 i;

    for (i = 0; i < ESP_LOADED_BANK_MAX; i++) {
        u8 *ptr;
        u32 min_val;
        EspSpriteDef *e;
        u8 *q;
        u32 cnt;

        if (i >= ESP_COMMON_BANK_MAX && g_esp_loaded_bank_ids[i] == INVALID_IDX_U8) {
            break;
        }
        ptr = F5_PTR_GET(g_esp_bank_hdr_ptrs[g_esp_loaded_bank_ids[i]], u8);
        min_val = S32_MAX_VAL;
        e = (EspSpriteDef *)(ptr + (camutil_bswap16(*(s16 *)ptr) * 8 + 8));
        cnt = camutil_bswap32(*(u32 *)ptr) >> 16;
        do {
            cnt--;
            if (e->v_ofs < min_val) {
                min_val = e->v_ofs;
            }
            e++;
        } while (cnt != 0);
        e = (EspSpriteDef *)(ptr + (camutil_bswap16(*(s16 *)ptr) * 8 + 8));
        cnt = camutil_bswap32(*(u32 *)ptr) >> 16;
        q = &e->v_ofs;
        do {
            cnt--;
            *q -= min_val;
            q += 4;
        } while (cnt != 0);
    }
}

s32 esp_spawn_basic(u32 spawn_desc, s16 rot_y, EspBasicMtx *src_mtx, s32 *offset_vec) {

    u32 bank;
    u32 id;
    s16 *seq;
    EspBasicBankHdr *hdr;
    s32 cnt;
    s32 sprite_ofs;
    s32 idx;
    s32 first_idx;
    EspBasicSlot *p;
    EspBasicSlot *q;

    bank = spawn_desc >> 24;
    if (!(((EspSpawnGameState *)g_game_state)->gore_flags & ESP_GORE_ENABLE_MASK)) {
        if ((bank == 0) || (bank == 8) || (bank == 9) || (bank == ESP_BANK_BLOOD_1F) || (bank == ESP_BANK_BLOOD_26)) {
#if defined(__mips__) || defined(_MIPS_SZPTR)
            return;
#else
            return 0;
#endif
        }
    }
    seq = F5_PTR_GET(g_esp_bank_data_ptrs[bank], s16);
    idx = ESP_SLOT_COUNT;
    id = (u8)(spawn_desc >> 16);
    seq = (s16 *)((u8 *)seq + (camutil_bswap16(seq[id & 7]) << 2));
    cnt = camutil_bswap16(*seq);
    seq += 2;
    hdr = F5_PTR_GET(g_esp_bank_hdr_ptrs[bank], EspBasicBankHdr);
    sprite_ofs = (camutil_bswap16(hdr->frame_cnt) << 2) + 4;
    q = &((EspBasicSlot *)g_esp_slot_pool)[idx];
    do {
        q--;
        idx--;
        if (q->sub.flags == 0) {
            p = q;
            goto found1;
        }
    } while (idx != 0);
    return -1;

found1:
    p->sub.flags = ESP_FLAG_ACTIVE_INIT;
    p->sub.parent_idx = 0;
    p->sub.child_state = 0;
    p->sub.bank_id_word = camutil_bswap32((id << 16) | bank);
    p->sub.frame_cfg = camutil_bswap16(hdr->anim_frames[0].duration);
    p->sub.rot_y = rot_y;
    p->sub.local_pos_xy = 0;
    first_idx = idx;
    p->sub.local_pos_z_word = camutil_bswap32(camutil_bswap16(hdr->depth_bias) << 16);
    if (offset_vec != NULL) {
        p->sub.offset_xy = offset_vec[0];
        p->sub.offset_z_clut.w = offset_vec[1];
    } else {
        p->sub.offset_xy = 0;
        p->sub.offset_z_clut.w = 0;
    }
    {
        u16 clut_base = hdr->clut_base;
        p->sub.world_pos_xy = 0;
        p->sub.world_pos_z = 0;
        p->sub.spawn_param = spawn_desc;
        p->sub.scale_xy = ESP_SCALE_DEFAULT;
        p->sub.prev_pos_xy = 0;
        p->sub.rot_xy = 0;
        p->sub.rot_z = 0;
        p->sub.offset_z_clut.h.hi = clut_base + ((id >> 3) << 6);
    }
    p->sub.mat = *src_mtx;
    F5_PTR_SET(p->sub.src_mtx, EspBasicMtx, src_mtx);
    F5_PTR_SET(p->sub.anim_frames, void, hdr->anim_frames);
    F5_PTR_SET(p->sub.sprite_defs, void, (u8 *)hdr + (sprite_ofs * 2));
    F5_PTR_SET(p->sub.seq_cmd_ptr, EspBasicSeqHead, (EspBasicSeqHead *)(seq + 2));
    p->cmd_state_word = F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->cmd_state_word;
    cnt--;
    p->scale_param = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->scale_param);
    p->size_param_a = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->size_param_a);
    p->accel_word = F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->accel_word;
    p->vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->vel_x);
    p->vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->vel_y);
    p->vel_z = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->vel_z);
    p->size_param_b = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->size_param_b);
    p->rot_vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->rot_vel_x);
    p->rot_vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->rot_vel_y);
    if (cnt != 0) {
        EspBasicSlot *base_slot = (EspBasicSlot *)g_esp_slot_pool;
        s16 *cur;
        s32 k;
        if ((F5_PTR_ADDR(p) << 1) & 1U) { g_esp_slot_body_pool[0] = 0; goto err2; }
        do {
            if (idx == 0) {
                goto err2;
            }
            q = F5_PTR(EspBasicSlot, (u32)(idx * sizeof(EspBasicSlot)) + F5_PTR_ADDR(base_slot));
            do {
                q--;
                idx--;
                if (q->sub.flags == 0) {
                    p = q;
                    goto found2;
                }
            } while (idx != 0);
        err2:
            return -2;

        found2:
            p->sub.flags = ESP_FLAG_ACTIVE_INIT;
            p->sub.child_state = 0;
            p->sub = *(EspBasicBody *)(g_esp_slot_body_pool + first_idx * sizeof(EspBasicSlot));
            p->sub.parent_idx = first_idx;
            cur = seq;
            k = cnt;
            do {
                k--;
                cur = (s16 *)((EspBasicSeqHead *)(cur + 2) + camutil_bswap16(*cur));
            } while (k != 0);
            cur += 2;
            F5_PTR_SET(p->sub.seq_cmd_ptr, EspBasicSeqHead, (EspBasicSeqHead *)cur);
            p->cmd_state_word = ((EspBasicSeqHead *)cur)->cmd_state_word;
            cnt--;
            p->scale_param = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->scale_param);
            p->size_param_a = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->size_param_a);
            p->accel_word = F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->accel_word;
            p->vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->vel_x);
            p->vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->vel_y);
            p->vel_z = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->vel_z);
            p->size_param_b = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->size_param_b);
            p->rot_vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->rot_vel_x);
            p->rot_vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspBasicSeqHead)->rot_vel_y);
        } while (cnt != 0);
    }
    return first_idx;
}

s32 esp_spawn_with_rot(u32 spawn_desc, u16 rot_y, EspMtxWords *src_mtx, s32 *offset_vec, EspRotArg *rot_arg) {

    u32 bank = spawn_desc >> 24;
    u8 *p_ca8 = F5_PTR_GET(g_esp_bank_data_ptrs[bank], u8);
    u32 id = (spawn_desc & ESP_SPAWN_ID_MASK) >> 16;
    EspBasicBankHdr *p_ba8;
    s32 cnt;
    s32 hdr_off;
    s32 idx;
    s32 first_idx;
    EspRotSlot *e;

    p_ca8 += camutil_bswap16(*(s16 *)(p_ca8 + (id & 7) * 2)) * 4;
    cnt = camutil_bswap16(*(s16 *)p_ca8);
    idx = ESP_SLOT_COUNT;
    p_ca8 += 4;
    p_ba8 = F5_PTR_GET(g_esp_bank_hdr_ptrs[bank], EspBasicBankHdr);
    hdr_off = camutil_bswap16(p_ba8->frame_cnt) * 4 + 4;

    while (idx != 0) {
        idx--;
        if (((EspRotSlot *)g_esp_slot_pool)[idx].body.flags == 0) {
            goto found1;
        }
    }
    return -1;
found1:
    e = &((EspRotSlot *)g_esp_slot_pool)[idx];
    e->body.flags = ESP_FLAG_ACTIVE_INIT;
    e->body.parent_idx = 0;
    e->body.child_state = 0;
    e->body.bank_id_word = camutil_bswap32((id << 16) | bank);
    first_idx = idx;
    e->body.frame_cfg = camutil_bswap16(p_ba8->anim_frames[0].duration);
    e->body.rot_y = rot_y;
    e->body.local_pos_xy = 0;
    e->body.local_pos_z_word = camutil_bswap32((u32)camutil_bswap16(p_ba8->depth_bias) << 16);
    if (offset_vec != NULL) {
        e->body.offset_xy = offset_vec[0];
        e->body.offset_z_clut.w = offset_vec[1];
    } else {
        e->body.offset_xy = 0;
        e->body.offset_z_clut.w = 0;
    }
    e->body.offset_z_clut.h.lo = p_ba8->clut_base + ((id >> 3) << 6);
    e->body.scale_xy = ESP_SCALE_DEFAULT;
    e->body.world_pos_xy = 0;
    e->body.world_pos_z = 0;
    e->body.spawn_param = spawn_desc;
    e->body.prev_pos_xy = 0;
    e->body.rot_xy = 0;
    e->body.rot_z.w = 0;
    e->body.world_mtx = *src_mtx;
    F5_PTR_SET(e->body.src_mtx, EspMtxWords, src_mtx);
    F5_PTR_SET(e->body.anim_frames, void, p_ba8->anim_frames);
    F5_PTR_SET(e->body.sprite_defs, void, (u8 *)p_ba8 + hdr_off * 2);
    F5_PTR_SET(e->body.seq_cmd_ptr, EspSeqHead, (EspSeqHead *)&((EspSeqChunk *)p_ca8)->cmd_state_word);
    e->head.cmd_state_word = ((EspSeqChunk *)p_ca8)->cmd_state_word;
    cnt--;
    e->head.scale_param = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->scale_param);
    e->head.size_param_a = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_a);
    e->head.accel_word = F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->accel_word;
    e->head.vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_x);
    e->head.vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_y);
    e->head.vel_z = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_z);
    e->head.size_param_b = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_b);
    e->head.rot_vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_x);
    e->head.rot_vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_y);
    e->body.rot_xy = rot_arg->rot_xy;
    e->body.rot_z.hi = rot_arg->rot_z;

    while (cnt != 0) {
        u8 *cur;
        s32 step;
        while (idx != 0) {
            idx--;
            if (((EspRotSlot *)g_esp_slot_pool)[idx].body.flags == 0) {
                goto found2;
            }
        }
        return -2;
found2:
        e = &((EspRotSlot *)g_esp_slot_pool)[idx];
        e->body.flags = ESP_FLAG_ACTIVE_INIT;
        e->body.child_state = 0;
        e->body = *(EspRotBody *)(g_esp_slot_body_pool + first_idx * sizeof(EspRotSlot));
        e->body.parent_idx = first_idx;
        cur = p_ca8;
        step = cnt;
        do {
            step--;
            cur += camutil_bswap16(*(s16 *)cur) * ESP_SEQ_CMD_STRIDE + 4;
        } while (step != 0);
        cur += 4;
        F5_PTR_SET(e->body.seq_cmd_ptr, EspSeqHead, (EspSeqHead *)cur);
        e->head.cmd_state_word = *(u32 *)cur;
        cnt--;
        e->head.scale_param = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->scale_param);
        e->head.size_param_a = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_a);
        e->head.accel_word = F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->accel_word;
        e->head.vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_x);
        e->head.vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_y);
        e->head.vel_z = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_z);
        e->head.size_param_b = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_b);
        e->head.rot_vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_x);
        e->head.rot_vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_y);
        e->body.rot_xy = rot_arg->rot_xy;
        e->body.rot_z.hi = rot_arg->rot_z;
    }
    return first_idx;
}

s32 esp_spawn_ext_with_rot(u32 spawn_desc, u32 rot_tag, EspExtRotMtx *src_mtx, s32 *offset_vec, EspExtRotArg *rot_arg) {

    u32 bank;
    u32 id;
    s16 *seq;
    EspExtRotBankHdr *hdr;
    s32 cnt;
    s32 sprite_ofs;
    s32 idx;
    s32 first_idx;
    EspExtRotSlot *p;
    EspExtRotSlot *q;

    bank = spawn_desc >> 24;
    seq = F5_PTR_GET(g_esp_bank_data_ptrs[bank], s16);
    id = (spawn_desc >> 16) & BYTE_MASK;
    seq = (s16 *)((u8 *)seq + (camutil_bswap16(seq[(id | (((u32)id << 1) & 1U)) & 7]) << 2));
    idx = ESP_SLOT_COUNT;
    cnt = camutil_bswap16(*seq);
    seq += 2;
    hdr = F5_PTR_GET(g_esp_bank_hdr_ptrs[bank], EspExtRotBankHdr);
    sprite_ofs = (camutil_bswap16(hdr->frame_cnt) << 2) + 4;
    q = &((EspExtRotSlot *)g_esp_slot_pool)[idx];
    do {
        q--;
        idx--;
        if (q->sub.flags == 0) {
            p = q;
            goto found1;
        }
    } while (idx != 0);
    return -1;

found1:
    p->sub.parent_idx = 0;
    p->sub.child_state = 0;
    p->sub.flags = ESP_FLAG_ACTIVE_INIT;
    p->sub.bank_id_word = camutil_bswap32(bank + ((rot_tag << 8) & HALFWORD_MASK) + (id << 16));
    first_idx = idx;
    p->sub.frame_cfg = camutil_bswap16(hdr->anim_frames[0].duration);
    p->sub.rot_y = rot_tag >> 16;
    p->sub.local_pos_xy = 0;
    p->sub.local_pos_z_word = camutil_bswap32(camutil_bswap16(hdr->depth_bias) << 16);
    if (offset_vec != NULL) {
        p->sub.offset_xy = offset_vec[0];
        p->sub.offset_z_clut.w = offset_vec[1];
    } else {
        p->sub.offset_xy = 0;
        p->sub.offset_z_clut.w = 0;
    }
    {
        u16 clut_base = hdr->clut_base;
        p->sub.scale_xy = ESP_SCALE_DEFAULT;
        p->sub.world_pos_xy = 0;
        p->sub.world_pos_z = 0;
        p->sub.spawn_param = spawn_desc;
        p->sub.prev_pos_xy = 0;
        p->sub.rot_xy = 0;
        p->sub.rot_z.w = 0;
        p->sub.offset_z_clut.h.hi = clut_base + ((id >> 3) << 6);
    }
    p->sub.mat = *src_mtx;
    F5_PTR_SET(p->sub.src_mtx, EspExtRotMtx, src_mtx);
    F5_PTR_SET(p->sub.anim_frames, void, hdr->anim_frames);
    F5_PTR_SET(p->sub.sprite_defs, void, (u8 *)hdr + (sprite_ofs * 2));
    F5_PTR_SET(p->sub.seq_cmd_ptr, EspExtRotSeqHead, (EspExtRotSeqHead *)(seq + 2));
    p->cmd_state_word = F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->cmd_state_word;
    cnt--;
    p->scale_param = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->scale_param);
    p->size_param_a = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->size_param_a);
    p->accel_word = F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->accel_word;
    p->vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->vel_x);
    p->vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->vel_y);
    p->vel_z = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->vel_z);
    p->size_param_b = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->size_param_b);
    p->rot_vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->rot_vel_x);
    p->rot_vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->rot_vel_y);
    if ((F5_PTR_ADDR(p) << 1) & 1U) {
        p->cmd_state_word = (s32)spawn_desc;
    }
    p->sub.rot_xy = rot_arg->rot_xy;
    p->sub.rot_z.h = rot_arg->rot_z;
    if (cnt != 0) {
        EspExtRotSlot *base_slot = (EspExtRotSlot *)g_esp_slot_pool;
    outer_loop:
        {
            s16 *cur;
            s32 k;
            if (idx == 0) {
                goto err2;
            }
            q = F5_PTR(EspExtRotSlot, (u32)(idx * sizeof(EspExtRotSlot)) + F5_PTR_ADDR(base_slot));
            do {
                q--;
                idx--;
                if (q->sub.flags == 0) {
                    p = q;
                    goto found2;
                }
            } while (idx != 0);
        err2:
            return -2;

        found2:
            p->sub.flags = ESP_FLAG_ACTIVE_INIT;
            p->sub.child_state = 0;
            p->sub = *(EspExtRotBody *)(g_esp_slot_body_pool + first_idx * sizeof(EspExtRotSlot));
            p->sub.parent_idx = first_idx;
            cur = seq;
            k = cnt;
            do {
                k--;
                cur = (s16 *)((EspExtRotSeqHead *)(cur + 2) + camutil_bswap16(*cur));
            } while (k != 0);
            cur += 2;
            F5_PTR_SET(p->sub.seq_cmd_ptr, EspExtRotSeqHead, (EspExtRotSeqHead *)cur);
            p->cmd_state_word = ((EspExtRotSeqHead *)cur)->cmd_state_word;
            cnt--;
            p->scale_param = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->scale_param);
            p->size_param_a = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->size_param_a);
            p->accel_word = F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->accel_word;
            p->vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->vel_x);
            p->vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->vel_y);
            p->vel_z = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->vel_z);
            p->size_param_b = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->size_param_b);
            p->rot_vel_x = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->rot_vel_x);
            p->rot_vel_y = camutil_bswap16(F5_PTR_GET(p->sub.seq_cmd_ptr, EspExtRotSeqHead)->rot_vel_y);
            p->sub.rot_xy = rot_arg->rot_xy;
            p->sub.rot_z.h = rot_arg->rot_z;
        }
        if (cnt != 0) {
            goto outer_loop;
        }
    }
    if ((F5_PTR_ADDR(p) << 1) & 1U) {
        s32 s0_grab = (s32)first_idx + cnt;
        s32 r = camutil_bswap16(s0_grab + cnt);
        p->cmd_state_word = r + s0_grab;
    }
    return first_idx;
}

s32 esp_spawn_ext(u32 spawn_desc, u32 rot_tag, EspMtxWords *src_mtx, s32 *offset_vec) {

    u32 bank = spawn_desc >> 24;
    u8 *p_ca8 = F5_PTR_GET(g_esp_bank_data_ptrs[bank], u8);
    u32 id = (spawn_desc & ESP_SPAWN_ID_MASK) >> 16;
    EspBasicBankHdr *p_ba8;
    s32 cnt;
    s32 hdr_off;
    s32 idx;
    s32 first_idx;
    EspExtSlot *e;

    p_ca8 += camutil_bswap16(*(s16 *)(p_ca8 + (id & 7) * 2)) * 4;
    cnt = camutil_bswap16(*(s16 *)p_ca8);
    idx = ESP_SLOT_COUNT;
    p_ca8 += 4;
    p_ba8 = F5_PTR_GET(g_esp_bank_hdr_ptrs[bank], EspBasicBankHdr);
    hdr_off = camutil_bswap16(p_ba8->frame_cnt) * 4 + 4;

    while (idx != 0) {
        idx--;
        if (((EspExtSlot *)g_esp_slot_pool)[idx].body.flags == 0) {
            goto found1;
        }
    }
    return -1;
found1:
    e = &((EspExtSlot *)g_esp_slot_pool)[idx];
    e->body.parent_idx = 0;
    e->body.child_state = 0;
    e->body.flags = ESP_FLAG_ACTIVE_INIT;
    e->body.bank_id_word = camutil_bswap32(bank + ((rot_tag << 8) & HALFWORD_MASK) + (id << 16));
    first_idx = idx;
    e->body.frame_cfg = camutil_bswap16(p_ba8->anim_frames[0].duration);
    e->body.rot_y = rot_tag >> 16;
    e->body.local_pos_xy = 0;
    e->body.local_pos_z_word = camutil_bswap32((u32)camutil_bswap16(p_ba8->depth_bias) << 16);
    if (offset_vec != NULL) {
        e->body.offset_xy = offset_vec[0];
        e->body.offset_z_clut.w = offset_vec[1];
    } else {
        e->body.offset_xy = 0;
        e->body.offset_z_clut.w = 0;
    }
    e->body.offset_z_clut.h.lo = p_ba8->clut_base + ((id >> 3) << 6);
    e->body.scale_xy = ESP_SCALE_DEFAULT;
    e->body.world_pos_xy = 0;
    e->body.world_pos_z = 0;
    e->body.spawn_param = spawn_desc;
    e->body.prev_pos_xy = 0;
    e->body.rot_xy = 0;
    e->body.rot_z = 0;
    e->body.world_mtx = *src_mtx;
    F5_PTR_SET(e->body.src_mtx, EspMtxWords, src_mtx);
    F5_PTR_SET(e->body.anim_frames, void, p_ba8->anim_frames);
    F5_PTR_SET(e->body.sprite_defs, void, (u8 *)p_ba8 + hdr_off * 2);
    F5_PTR_SET(e->body.seq_cmd_ptr, EspSeqHead, (EspSeqHead *)&((EspSeqChunk *)p_ca8)->cmd_state_word);
    e->head.cmd_state_word = ((EspSeqChunk *)p_ca8)->cmd_state_word;
    cnt--;
    e->head.scale_param = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->scale_param);
    e->head.size_param_a = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_a);
    e->head.accel_word = F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->accel_word;
    e->head.vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_x);
    e->head.vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_y);
    e->head.vel_z = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_z);
    e->head.size_param_b = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_b);
    e->head.rot_vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_x);
    e->head.rot_vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_y);

    while (cnt != 0) {
        u8 *cur;
        s32 step;
        while (idx != 0) {
            idx--;
            if (((EspExtSlot *)g_esp_slot_pool)[idx].body.flags == 0) {
                goto found2;
            }
        }
        return -2;
found2:
        e = &((EspExtSlot *)g_esp_slot_pool)[idx];
        e->body.flags = ESP_FLAG_ACTIVE_INIT;
        e->body.child_state = 0;
        e->body = *(EspExtBody *)((u8 *)&((EspExtSlot *)g_esp_slot_pool)[0].body + first_idx * sizeof(EspExtSlot));
        e->body.parent_idx = first_idx;
        cur = p_ca8;
        step = cnt;
        do {
            step--;
            cur += *(u16 *)cur * ESP_SEQ_CMD_STRIDE + 4;
        } while (step != 0);
        cur += 4;
        F5_PTR_SET(e->body.seq_cmd_ptr, EspSeqHead, (EspSeqHead *)cur);
        e->head.cmd_state_word = *(u32 *)cur;
        cnt--;
        e->head.scale_param = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->scale_param);
        e->head.size_param_a = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_a);
        e->head.accel_word = F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->accel_word;
        e->head.vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_x);
        e->head.vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_y);
        e->head.vel_z = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_z);
        e->head.size_param_b = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_b);
        e->head.rot_vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_x);
        e->head.rot_vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_y);
    }
    return first_idx;
}

s32 esp_spawn_deferred(u32 spawn_desc, u16 rot_y, EspMtxWords *src_mtx, s32 *offset_vec) {

    u32 bank = spawn_desc >> 24;
    u8 *p_ca8 = F5_PTR_GET(g_esp_bank_data_ptrs[bank], u8);
    u32 id = (spawn_desc & ESP_SPAWN_ID_MASK) >> 16;
    EspBasicBankHdr *p_ba8;
    s32 cnt;
    s32 hdr_off;
    s32 idx;
    s32 first_idx;
    EspDeferredSlot *e;

    p_ca8 += camutil_bswap16(*(s16 *)(p_ca8 + (id & 7) * 2)) * 4;
    cnt = camutil_bswap16(*(s16 *)p_ca8);
    idx = ESP_SLOT_COUNT;
    p_ca8 += 4;
    p_ba8 = F5_PTR_GET(g_esp_bank_hdr_ptrs[bank], EspBasicBankHdr);
    hdr_off = camutil_bswap16(p_ba8->frame_cnt) * 4 + 4;

    while (idx != 0) {
        idx--;
        if (((EspDeferredSlot *)g_esp_slot_pool)[idx].body.flags == 0) {
            goto found1;
        }
    }
    return -1;
found1:
    e = &((EspDeferredSlot *)g_esp_slot_pool)[idx];
    e->body.flags = ESP_FLAG_DEFERRED_INIT;
    e->body.parent_idx = 0;
    e->body.child_state = 0;
    e->body.bank_id_word = camutil_bswap32((id << 16) | bank);
    first_idx = idx;
    e->body.frame_cfg = camutil_bswap16(p_ba8->anim_frames[0].duration);
    e->body.rot_y = rot_y;
    e->body.local_pos_xy = 0;
    e->body.local_pos_z_word = camutil_bswap32((u32)camutil_bswap16(p_ba8->depth_bias) << 16);
    if (offset_vec != NULL) {
        e->body.offset_xy = offset_vec[0];
        e->body.offset_z_clut.w = offset_vec[1];
    } else {
        e->body.offset_xy = 0;
        e->body.offset_z_clut.w = 0;
    }
    e->body.offset_z_clut.h.lo = p_ba8->clut_base + ((id >> 3) << 6);
    e->body.scale_xy = ESP_SCALE_DEFAULT;
    e->body.world_pos_xy = 0;
    e->body.world_pos_z = 0;
    e->body.spawn_param = spawn_desc;
    e->body.prev_pos_xy = 0;
    e->body.rot_xy = 0;
    e->body.rot_z = 0;
    e->body.world_mtx = *src_mtx;
    F5_PTR_SET(e->body.src_mtx, EspMtxWords, src_mtx);
    F5_PTR_SET(e->body.anim_frames, void, p_ba8->anim_frames);
    F5_PTR_SET(e->body.sprite_defs, void, (u8 *)p_ba8 + hdr_off * 2);
    F5_PTR_SET(e->body.seq_cmd_ptr, EspSeqHead, (EspSeqHead *)&((EspSeqChunk *)p_ca8)->cmd_state_word);
    e->head.cmd_state_word = ((EspSeqChunk *)p_ca8)->cmd_state_word;
    cnt--;
    e->head.scale_param = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->scale_param);
    e->head.size_param_a = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_a);
    e->head.accel_word = F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->accel_word;
    e->head.vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_x);
    e->head.vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_y);
    e->head.vel_z = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_z);
    e->head.size_param_b = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_b);
    e->head.rot_vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_x);
    e->head.rot_vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_y);

    while (cnt != 0) {
        u8 *cur;
        s32 step;
        while (idx != 0) {
            idx--;
            if (((EspDeferredSlot *)g_esp_slot_pool)[idx].body.flags == 0) {
                goto found2;
            }
        }
        return -2;
found2:
        e = &((EspDeferredSlot *)g_esp_slot_pool)[idx];
        e->body.flags = ESP_FLAG_DEFERRED_INIT;
        e->body.child_state = 0;
        e->body = *(EspDeferredBody *)(g_esp_slot_body_pool + first_idx * sizeof(EspDeferredSlot));
        e->body.parent_idx = first_idx;
        cur = p_ca8;
        step = cnt;
        do {
            step--;
            cur += camutil_bswap16(*(s16 *)cur) * ESP_SEQ_CMD_STRIDE + 4;
        } while (step != 0);
        cur += 4;
        F5_PTR_SET(e->body.seq_cmd_ptr, EspSeqHead, (EspSeqHead *)cur);
        e->head.cmd_state_word = *(u32 *)cur;
        cnt--;
        e->head.scale_param = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->scale_param);
        e->head.size_param_a = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_a);
        e->head.accel_word = F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->accel_word;
        e->head.vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_x);
        e->head.vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_y);
        e->head.vel_z = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->vel_z);
        e->head.size_param_b = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->size_param_b);
        e->head.rot_vel_x = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_x);
        e->head.rot_vel_y = camutil_bswap16(F5_PTR_GET(e->body.seq_cmd_ptr, EspSeqHead)->rot_vel_y);
    }
    return first_idx;
}

s32 esp_kill_by_bank_id(u8 bank_id, u8 seq_id, void *src_mtx) {

    u32 i;

    if (src_mtx != NULL) {
        for (i = 0; i < ESP_SLOT_COUNT; i++) {
            if (((EspKillBankSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspKillBankSlot *)g_esp_slot_pool)[i].seq_id == seq_id && F5_PTR_GET(((EspKillBankSlot *)g_esp_slot_pool)[i].src_mtx, void) == src_mtx) {
                ((EspKillBankSlot *)g_esp_slot_pool)[i].sub_cmd_id = 0;
                ((EspKillBankSlot *)g_esp_slot_pool)[i].cmd_id = 0;
                ((EspKillBankSlot *)g_esp_slot_pool)[i].flags = 0;
            }
        }
    } else {
        for (i = 0; i < ESP_SLOT_COUNT; i++) {
            if (((EspKillBankSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspKillBankSlot *)g_esp_slot_pool)[i].seq_id == seq_id) {
                ((EspKillBankSlot *)g_esp_slot_pool)[i].sub_cmd_id = 0;
                ((EspKillBankSlot *)g_esp_slot_pool)[i].cmd_id = 0;
                ((EspKillBankSlot *)g_esp_slot_pool)[i].flags = 0;
            }
        }
    }
    return 0;
}

s32 esp_kill_by_tag(s32 tag_id) {

    EspKillTagSlot *end = (EspKillTagSlot *)g_esp_work_pool_end;
    EspKillTagSlot *p = end - ESP_SLOT_COUNT;
    do {
        p++;
        if (p->tag_id == tag_id) {
            p->sub_cmd_id = 0;
            p->cmd_id = 0;
            p->flags = 0;
        }
    } while (p != end);
    return 0;
}

void esp_kill_non_persistent(void) {

    EspKillNonPersistSlot *end = (EspKillNonPersistSlot *)g_esp_work_pool_end;
    EspKillNonPersistSlot *p = end - ESP_SLOT_COUNT;

    do {
        s32 clear;
        p++;
        clear = 1;
        if (p->bank_id == 0) {
            clear = 0;
        } else if (p->bank_id == 5) {
            if (p->seq_id == 2) {
                clear = 0;
            }
            if (p->seq_id == 3) {
                clear = 0;
            }
        }
        if (clear) {
            p->sub_cmd_id = 0;
            p->cmd_id = 0;
            p->flags = 0;
        }
    } while (p != end);
}

void esp_kill_all(void) {

    EspKillAllSlot *p;
    EspKillAllSlot *end = (EspKillAllSlot *)g_esp_work_pool_end;

    p = end - ESP_SLOT_COUNT;
    do {
        p++;
        p->sub_cmd_id = 0;
        p->cmd_id = 0;
        p->flags = 0;
    } while (p != end);
}

s32 esp_set_cmd_by_bank_id(u8 bank_id, u8 seq_id, s8 cmd_id, s32 src_mtx_addr) {

    u32 i = 0;

    if (src_mtx_addr != 0) {
        do {
            if (((EspSetCmdSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspSetCmdSlot *)g_esp_slot_pool)[i].seq_id == seq_id && ((EspSetCmdSlot *)g_esp_slot_pool)[i].src_mtx_addr == src_mtx_addr) {
                ((EspSetCmdSlot *)g_esp_slot_pool)[i].cmd_id = cmd_id;
            }
            i++;
        } while (i < ESP_SLOT_COUNT);
    } else {
        do {
            if (((EspSetCmdSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspSetCmdSlot *)g_esp_slot_pool)[i].seq_id == seq_id) {
                ((EspSetCmdSlot *)g_esp_slot_pool)[i].cmd_id = cmd_id;
            }
            i++;
        } while (i < ESP_SLOT_COUNT);
    }
    return 0;
}

s32 esp_set_slot_cmd(u16 slot_idx, s8 cmd_id) {
    EspSlotCmdByte *slots = (EspSlotCmdByte *)g_esp_slot_pool;

    slots[slot_idx].cmd_id = cmd_id;
    return 0;
}

s32 esp_set_scale_param_by_bank(u8 bank_id, u8 seq_id, s16 scale_param, s8 scale_flags, s32 src_mtx_addr) {

    u32 i = 0;

    if (src_mtx_addr != 0) {
        do {
            if (((EspSetScaleSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspSetScaleSlot *)g_esp_slot_pool)[i].seq_id == seq_id && ((EspSetScaleSlot *)g_esp_slot_pool)[i].src_mtx_addr == src_mtx_addr) {
                ((EspSetScaleSlot *)g_esp_slot_pool)[i].scale_param = scale_param;
                ((EspSetScaleSlot *)g_esp_slot_pool)[i].scale_flags = scale_flags;
            }
            i++;
        } while (i < ESP_SLOT_COUNT);
    } else {
        do {
            if (((EspSetScaleSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspSetScaleSlot *)g_esp_slot_pool)[i].seq_id == seq_id) {
                ((EspSetScaleSlot *)g_esp_slot_pool)[i].scale_param = scale_param;
                ((EspSetScaleSlot *)g_esp_slot_pool)[i].scale_flags = scale_flags;
            }
            i++;
        } while (i < ESP_SLOT_COUNT);
    }
    return 0;
}

s32 esp_set_size_param_by_bank(u8 bank_id, u8 seq_id, s16 size_param_a, s16 size_param_b, s32 src_mtx_addr) {

    u32 i;

    if (src_mtx_addr != 0) {
        for (i = 0; i < ESP_SLOT_COUNT_U; i++) {
            if (((EspSetSizeSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspSetSizeSlot *)g_esp_slot_pool)[i].seq_id == seq_id && ((EspSetSizeSlot *)g_esp_slot_pool)[i].src_mtx_addr == src_mtx_addr) {
                ((EspSetSizeSlot *)g_esp_slot_pool)[i].size_param_a = size_param_a;
                ((EspSetSizeSlot *)g_esp_slot_pool)[i].size_param_b = size_param_b;
            }
        }
    } else {
        for (i = 0; i < ESP_SLOT_COUNT_U; i++) {
            if (((EspSetSizeSlot *)g_esp_slot_pool)[i].bank_id == bank_id && ((EspSetSizeSlot *)g_esp_slot_pool)[i].seq_id == seq_id) {
                ((EspSetSizeSlot *)g_esp_slot_pool)[i].size_param_a = size_param_a;
                ((EspSetSizeSlot *)g_esp_slot_pool)[i].size_param_b = size_param_b;
            }
        }
    }
    return 0;
}

void esp_update_all(void) {

    EspUpdateSlot *start = (EspUpdateSlot *)g_esp_slot_pool;
    EspUpdateSlot *end = start + ESP_SLOT_COUNT;

    if (((EspUpdateGameState *)g_game_state)->stop_flg & ESP_STOP_FLG_FILTER) {
        F5_PTR_SET(g_esp_cur_slot, EspUpdateSlot, start);
        do {
            u8 t = F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot)->bank_id;
            if (t == ESP_BANK_PERSIST_1A || t == ESP_BANK_PERSIST_1C || t == ESP_BANK_PERSIST_28 || t == ESP_BANK_PERSIST_15 || t == ESP_BANK_PERSIST_16) {
                EspUpdateSlot *p = F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot);
                if (p->flags & ESP_FLAG_ACTIVE_BIT) {
                    if (p->parent_idx != 0 && ((EspUpdateSlot *)g_esp_slot_pool)[p->parent_idx].flags == 0) {
                        p->sub_cmd_id = 0;
                        p->cmd_id = 0;
                        p->flags = 0;
                    }
                    F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot)->cmd_id], EspCmdDispatchFn)();
                }
            }
        } while (F5_PTR_ADD(g_esp_cur_slot, EspUpdateSlot, 1) < end);
        F5_PTR_SET(g_esp_cur_slot, EspUpdateSlot, start);
        do {
            u8 t = F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot)->bank_id;
            if (t == ESP_BANK_PERSIST_1A || t == ESP_BANK_PERSIST_1C || t == ESP_BANK_PERSIST_28 || t == ESP_BANK_PERSIST_15 || t == ESP_BANK_PERSIST_16) {
                EspUpdateSlot *p = F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot);
                if (p->flags & ESP_FLAG_DEFERRED_INIT) {
                    p->flags = ESP_FLAG_ACTIVE_INIT;
                    F5_FPTR_GET(k_esp_cmd_dispatch_table[p->cmd_id], EspCmdDispatchFn)();
                }
                if (F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot)->flags & ESP_FLAG_ACTIVE_BIT) {
                    esp_step_active_slot(0);
                }
            }
        } while (F5_PTR_ADD(g_esp_cur_slot, EspUpdateSlot, 1) < end);
    } else {
        F5_PTR_SET(g_esp_cur_slot, EspUpdateSlot, start);
        do {
            EspUpdateSlot *p = F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot);
            if (p->flags & ESP_FLAG_ACTIVE_BIT) {
                if (p->parent_idx != 0 && ((EspUpdateSlot *)g_esp_slot_pool)[p->parent_idx].flags == 0) {
                    p->sub_cmd_id = 0;
                    p->cmd_id = 0;
                    p->flags = 0;
                }
                F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot)->cmd_id], EspCmdDispatchFn)();
            }
        } while (F5_PTR_ADD(g_esp_cur_slot, EspUpdateSlot, 1) < end);
        F5_PTR_SET(g_esp_cur_slot, EspUpdateSlot, start);
        do {
            EspUpdateSlot *p = F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot);
            if (p->flags & ESP_FLAG_DEFERRED_INIT) {
                p->flags = ESP_FLAG_ACTIVE_INIT;
                F5_FPTR_GET(k_esp_cmd_dispatch_table[p->cmd_id], EspCmdDispatchFn)();
            }
            if (F5_PTR_GET(g_esp_cur_slot, EspUpdateSlot)->flags & ESP_FLAG_ACTIVE_BIT) {
                esp_step_active_slot(0);
            }
        } while (F5_PTR_ADD(g_esp_cur_slot, EspUpdateSlot, 1) < end);
    }
}

void esp_step_active_slot(s32 run_cmd) {

    EspStepSlot *e;
    EspAnimFrame *p;

    if (run_cmd != 0) {
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->cmd_id], EspCmdDispatchFn)();
    }
    if ((F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->bank_id_word & ESP_BANK_ID_FLASH_MASK) == ESP_BANK_ID_FLASH_MATCH) {
        esp_emit_dynamic_light(ESP_DYN_LIGHT_R, ESP_DYN_LIGHT_G, ESP_DYN_LIGHT_B);
    }
    esp_update_world_pos();
    F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->sub_cmd_id], EspCmdDispatchFn)();
    if (F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->flags.h & 2) {
        F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->local_pos_x += F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->vel_x;
        F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->local_pos_y += F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->vel_y;
        F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->local_pos_z += F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->vel_z;
        F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->vel_x += (s8)F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->accel_x;
        F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->vel_y += (s8)F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->accel_y;
        F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->vel_z += (s8)F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->accel_z;
    }
    if (F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->flags.h & 1) {
        if (F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->frame_timer == 0) {
            F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->frame_idx += F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->flags.b.lo & 1;
            e = F5_PTR_GET(g_esp_cur_slot, EspStepSlot);
            p = &F5_PTR_GET(e->anim_frames, EspAnimFrame)[e->frame_idx];
            if (p->duration == 0) {
                if (p->sprite_idx == 0) {
                    e->sub_cmd_id = 0;
                    e->cmd_id = 0;
                    e->flags.h = 0;
                }
            } else if (p->duration == INVALID_IDX_U8) {
                e->frame_idx = p->sprite_idx;
                p = F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->anim_frames, EspAnimFrame);
                p += F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->frame_idx;
            }
            F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->frame_timer = p->duration;
        }
        F5_PTR_GET(g_esp_cur_slot, EspStepSlot)->frame_timer--;
    }
}

void esp_update_world_pos(void) {

    MATRIX mtx;
    SVECTOR sv;
    VECTOR v;

    if (F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->flags & ESP_FLAG_FOLLOW_SRC_MTX) {
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx = *F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->src_mtx, MATRIX);
    }
    mtx = k_gte_identity_mtx;
    F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->prev_world_pos.u.xy = F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.u.xy;
    F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->prev_world_pos.vz = F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.vz;
    if (F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->flags & ESP_FLAG_LOCAL_SPACE) {
        gte_apply_matrix_asm(&mtx, &F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->local_pos, &v);
        sv.vx = v.vx + F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->offset_pos.vx;
        sv.vy = v.vy + F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->offset_pos.vy;
        sv.vz = v.vz + F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->offset_pos.vz;
        gte_apply_matrix_asm(&F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx, &sv, &v);
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.u.s.vx = F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx.t[0] + v.vx;
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.u.s.vy = F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx.t[1] + v.vy;
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.vz = F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx.t[2] + v.vz;
    } else {
        gte_rot_matrix_y(F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->rot_y, &mtx);
        gte_apply_matrix_asm(&mtx, &F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->local_pos, &v);
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.u.s.vx = v.vx;
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.u.s.vy = v.vy;
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.vz = v.vz;
        gte_apply_matrix_asm(&F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx, &F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->offset_pos, &v);
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.u.s.vx += F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx.t[0] + v.vx;
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.u.s.vy += F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx.t[1] + v.vy;
        F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_pos.vz += F5_PTR_GET(g_esp_cur_slot, EspWorldPosSlot)->world_mtx.t[2] + v.vz;
    }
}

void esp_swizzle_blood_clut(u16 *dst_end, u16 *src_end, s32 count) {

    u16 v;

    if (*(s32 *)g_game_state == g_esp_blood_clut_modes[0]) {
        while (count != 0) {
            src_end--;
            dst_end--;
            v = *src_end;
            count--;
            *dst_end = (v >> 10) | ((v << 10) & ~ESP_CLUT_GREEN_HI_CLEAR) | (v & ESP_CLUT_GREEN_KEEP_MASK);
        }
    } else if (*(s32 *)g_game_state == g_esp_blood_clut_modes[1]) {
        while (count != 0) {
            src_end--;
            dst_end--;
            v = *src_end;
            count--;
            *dst_end = (v >> 5) | ((v << 5) & ESP_CLUT_BLUE_MID_MASK) | (v & BIT_MASK_6);
        }
    } else {
        while (count != 0) {
            src_end--;
            dst_end--;
            count--;
            *dst_end = *src_end;
        }
    }
}

void esp_copy_palette_with_blood_mode(void *dst_addr, void *src_addr, u32 byte_len, s32 unused_param, s32 bank_id) {
    s32 byte_ofs;
    u16 *dst_end;
    u16 *src_end;
    u32 word_cnt;

    word_cnt = byte_len >> 1;
    byte_ofs = word_cnt * 2;
    dst_end = (u16 *)((u8 *)dst_addr + byte_ofs);
    src_end = (u16 *)((u8 *)src_addr + byte_ofs);
    if ((bank_id == 0) || (bank_id == 8) || (bank_id == 9) || (bank_id == ESP_BANK_BLOOD_1F) || (bank_id == ESP_BANK_BLOOD_26)) {
        esp_swizzle_blood_clut(dst_end, src_end, word_cnt);
        return;
    }
    if (word_cnt != 0) {
        do {
            src_end -= 1;
            dst_end -= 1;
            word_cnt -= 1;
            *dst_end = *src_end;
        } while (word_cnt != 0);
    }
}
