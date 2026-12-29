/* Merged Pure-C TU: ovl01/game/ovl01_mod_045 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1[0x62];
} S37380;
typedef struct {
    u8 pad0[0x18];
    s16 f18;
    u8 pad1[0x7C - 0x1A];
} S37428Ent;
typedef struct {
    u8 pad0[0x50];
    s32 *f50;
    u8 pad1[4];
    s32 f58;
    s32 f5c;
} S37428Sub;
typedef struct {
    u8 pad0[0x1827C];
    S37428Sub *f1827c;
    u8 pad1[4];
    s32 f18284;
} S37428Glob;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_elem;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} Sys37780;
typedef struct {
    s32 m[8];
} Mat37780;
typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
    s32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} Data37780;
typedef struct {
    u16 f18;
    s8 f1A;
    s8 f1B;
    s32 f1C;
    s16 f20;
    s16 f22;
    s32 f24;
    s32 f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 lo;
            s16 hi;
        } h;
    } f30;
    s32 f34;
    s16 f38;
    u16 f3A;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    Mat37780 mat;
    Mat37780 *f6C;
    void *f70;
    void *f74;
    Data37780 *f78;
} Sub37780;
typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
    s32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    Sub37780 sub;
} Slot37780;
typedef struct {
    s16 f00;
    s16 f02;
    u16 f04;
    s16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
} Hdr37780;
typedef struct {
    u32 f00;
    s16 f04;
    s16 f06;
    u32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} EffHead;
typedef struct {
    s32 w[8];
} Mat32;
typedef struct {
    s32 f0;
    u16 f4;
} Arg4_6;
typedef struct {
    u16 f18;
    s8 f1A;
    s8 f1B;
    u32 f1C;
    s16 f20;
    u16 f22;
    s32 f24;
    u32 f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    s32 f34;
    s16 f38;
    u16 f3A;
    s32 f3C;
    s32 f40;
    s32 f44;
    union {
        s32 w;
        u16 hi;
    } f48;
    Mat32 f4C;
    Mat32 *f6C;
    void *f70;
    void *f74;
    EffHead *f78;
} EffBody;
typedef struct {
    EffHead head;
    EffBody body;
} Eff7C;
typedef struct {
    s32 m[8];
} Mat380F0;
typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
    s32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} Data380F0;
typedef struct {
    u16 f18;
    s8 f1A;
    s8 f1B;
    s32 f1C;
    s16 f20;
    s16 f22;
    s32 f24;
    s32 f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 lo;
            s16 hi;
        } h;
    } f30;
    s32 f34;
    s16 f38;
    u16 f3A;
    s32 f3C;
    s32 f40;
    s32 f44;
    union {
        s32 w;
        u16 h;
    } f48;
    Mat380F0 mat;
    Mat380F0 *f6C;
    void *f70;
    void *f74;
    Data380F0 *f78;
} Sub380F0;
typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
    s32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    Sub380F0 sub;
} Slot380F0;
typedef struct {
    s16 f00;
    s16 f02;
    u16 f04;
    s16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
} Hdr380F0;
typedef struct {
    s32 f00;
    u16 f04;
} Arg4_380F0;
typedef struct {
    u16 f18;
    s8 f1A;
    s8 f1B;
    u32 f1C;
    s16 f20;
    u16 f22;
    s32 f24;
    u32 f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    s32 f34;
    s16 f38;
    u16 f3A;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    Mat32 f4C;
    Mat32 *f6C;
    void *f70;
    void *f74;
    EffHead *f78;
} EffBody_u4;
typedef struct {
    EffHead head;
    EffBody_u4 body;
} Eff7C_u4;
typedef struct {
    u16 f18;
    s8 f1A;
    s8 f1B;
    u32 f1C;
    s16 f20;
    u16 f22;
    s32 f24;
    u32 f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    s32 f34;
    s16 f38;
    u16 f3A;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    Mat32 f4C;
    Mat32 *f6C;
    void *f70;
    void *f74;
    EffHead *f78;
} EffBody_u5;
typedef struct {
    EffHead head;
    EffBody_u5 body;
} Eff7C_u5;
typedef struct {
    s8 f0;
    s8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[0x4D];
    s32 f6C;
    u8 pad70[0xC];
} Ent38e98;
typedef struct { u8 f0; u8 f1; u8 pad2[0x16]; s16 f18; u8 pad1A[3]; u8 f1D; u8 pad1E[0x5E]; } Elem;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad0[0x18 - 2];
    s16 f18;
    u8 pad1[2];
    u8 f1c;
    u8 pad2[1];
    u8 f1e;
    u8 pad3[0x7C - 0x1F];
} S38f7c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[0x62];
} Unk38ff0;
typedef struct {
    s8 f00;
    u8 pad0[0x1C - 1];
    u8 f1c;
    u8 pad1[1];
    u8 f1e;
    u8 pad2[0x6C - 0x1F];
    s32 f6c;
    u8 pad3[0x7C - 0x70];
} S39020;
typedef struct {
    s8 f0;
    u8 pad[0x7B];
} Unk390b8;
typedef struct {
    u8 pad0[4];
    s16 f04;
    u8 pad1[5];
    s8 f0b;
    u8 pad2[0x1C - 0xC];
    u8 f1c;
    u8 pad3[1];
    u8 f1e;
    u8 pad4[0x6C - 0x1F];
    s32 f6c;
    u8 pad5[0x7C - 0x70];
} S390e0;
typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[10];
    s16 f12;
    u8 pad14[8];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[0x4D];
    s32 f6C;
    u8 pad70[0xC];
} Obj7C;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0x16];
    u16 f18;
    u8 f1A;
    u8 pad1B;
    u8 f1C;
    u8 pad1D[0x5F];
} Obj7C_u14;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
} G800c76b0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[5];
} Entry8;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[6];
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB;
    u16 fC;
    u16 fE;
    u16 f10;
    u8 pad12[6];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f18;
    u8 pad1A[2];
    u32 f1C;
    u8 f20;
    u8 f21;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2A[0x46];
    Entry8 *f70;
} S_800ebb94;
typedef struct {
    s16 m[3][3];
    s16 pad;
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
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    SVECTOR f24;
    SVECTOR f2C;
    SVEC3 f34;
    SVEC3 f3C;
    u8 pad44[0x8];
    MATRIX f4C;
    MATRIX *f6C;
} S_800ebb94_u16;

extern s32 g_arena_asset_work_buf;
extern s32 k_esp_common_bank_ids;
extern s32 k_tag_eff;
extern u16 k_esp_bank_rom_ids[];
extern u8 g_esp_slot_body_pool[];
extern void (*k_esp_cmd_dispatch_table[])(void);
extern MATRIX k_gte_identity_mtx;
extern s32 g_esp_blood_clut_modes[];

extern u32 rom_archive_load_entry(u16, u32, s32, void *);
extern void esp_emit_dynamic_light(s32, s32, s32);
extern void gte_rot_matrix_y(s16, MATRIX *);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, VECTOR *);
u32 esp_load_banks(u8 *arg0, u32 arg1, s32 arg2);
void esp_normalize_sprite_y_offsets(s32 arg0, s32 arg1);
void esp_step_active_slot(s32 arg0);
void esp_update_world_pos(void);

s32 esp_system_init(void) {
    extern u8 g_esp_loaded_bank_ids[16];
    extern s32 g_esp_bank_hdr_ptrs[64];
    extern s32 g_esp_bank_data_ptrs[64];
    extern S37380 g_esp_slot_pool[96];

    s32 i;

    for (i = 96; i != 0; ) {
        i--;
        g_esp_slot_pool[i].f18 = 0;
    }
    for (i = 16; i != 0; ) {
        i--;
        g_esp_loaded_bank_ids[i] = 0xFF;
    }
    for (i = 64; i != 0; ) {
        i--;
        g_esp_bank_hdr_ptrs[i] = -1;
        g_esp_bank_data_ptrs[i] = -1;
    }
    esp_load_banks(&k_esp_common_bank_ids, g_arena_asset_work_buf, 0);
    return 0;
}

s32 esp_room_init(void) {
    extern S37428Glob g_game_state;

    extern u8 g_esp_loaded_bank_ids[16];
    extern s32 g_esp_bank_hdr_ptrs[];
    extern s32 g_esp_bank_data_ptrs[];
    extern S37428Ent g_esp_slot_pool[96];

    u32 i = 96;
    S37428Ent *e = g_esp_slot_pool;
    s32 *p;

    e += 96;
    do {
        e--;
        i--;
        e->f18 = 0;
    } while (i != 0);

    i = 8;
    do {
        u8 *q = &g_esp_loaded_bank_ids[i];
        u8 v = *q;
        i++;
        if (v == 0xFF) {
            i = 16;
        } else {
            g_esp_bank_hdr_ptrs[v] = -1;
            g_esp_bank_data_ptrs[v] = -1;
            *q = 0xFF;
        }
    } while (i < 16);

    p = g_game_state.f1827c->f50;
    if (p == NULL) {
        return 0;
    }
    if (*p != -1) {
        g_game_state.f18284 = esp_load_banks(p, g_game_state.f18284, 8);
    }
    esp_normalize_sprite_y_offsets(g_game_state.f1827c->f5c, g_game_state.f1827c->f58);
    return 0;
}

u32 esp_load_banks(u8 *arg0, u32 arg1, s32 arg2) {
    extern u32 camutil_bswap32(u32);

    extern u8 g_esp_loaded_bank_ids[];
    extern u32 g_esp_bank_hdr_ptrs[];
    extern u32 g_esp_bank_data_ptrs[];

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
            off += arg2;
            dst = g_esp_loaded_bank_ids + off;
            id = *dst = arg0[i];
        }
        if (id == 0xFF) {
            return arg1;
        }
        i++;
        arg1 = (arg1 + 7) & ~7;
        ptr = arg1;
        g_esp_bank_data_ptrs[id] = arg1;
        sz = rom_archive_load_entry(k_esp_bank_rom_ids[id], arg1, 1, &k_tag_eff);
        arg1 += sz;
        g_esp_bank_hdr_ptrs[id] = ptr;
        hdr = camutil_bswap32(*(u32 *)ptr);
        hi = hdr >> 16;
        g_esp_bank_data_ptrs[id] = ptr + ((((hdr & 0xFFFF) * 2) + hi + 2) * 4);
    } while (i < 8);
    return (arg1 + 7) & ~7;
}

void esp_normalize_sprite_y_offsets(s32 arg0, s32 arg1) {
    extern u8 g_esp_loaded_bank_ids[16];

    extern s16 camutil_bswap16(s32);
    extern u32 camutil_bswap32(u32);
    extern u8 *g_esp_bank_hdr_ptrs[];

    u32 i;

    for (i = 0; i < 16; i++) {
        u8 *ptr;
        u32 min_val;
        S_elem *e;
        u8 *q;
        u32 cnt;

        if (i >= 8 && g_esp_loaded_bank_ids[i] == 0xFF) {
            break;
        }
        ptr = g_esp_bank_hdr_ptrs[g_esp_loaded_bank_ids[i]];
        min_val = 0x7FFFFFFF;
        e = (S_elem *)(ptr + (camutil_bswap16(*(s16 *)ptr) * 8 + 8));
        cnt = camutil_bswap32(*(u32 *)ptr) >> 16;
        do {
            cnt--;
            if (e->f1 < min_val) {
                min_val = e->f1;
            }
            e++;
        } while (cnt != 0);
        e = (S_elem *)(ptr + (camutil_bswap16(*(s16 *)ptr) * 8 + 8));
        cnt = camutil_bswap32(*(u32 *)ptr) >> 16;
        q = &e->f1;
        do {
            cnt--;
            *q -= min_val;
            q += 4;
        } while (cnt != 0);
    }
}

s32 esp_spawn_basic(u32 arg0, s16 arg1, Mat37780 *arg2, s32 *arg3) {
    extern s16 camutil_bswap16(s16);
    extern s32 camutil_bswap32(s32);
    extern Sys37780 g_game_state;
    extern Hdr37780 *g_esp_bank_hdr_ptrs[];
    extern s16 *g_esp_bank_data_ptrs[];
    extern Slot37780 g_esp_slot_pool[96];

    u32 bank;
    u32 id;
    s16 *seq;
    Hdr37780 *hdr;
    s32 cnt;
    s32 sp10;
    s32 idx;
    s32 first_idx;
    Slot37780 *p;
    Slot37780 *q;

    bank = arg0 >> 24;
    if (!(g_game_state.f21962 & 0xC)) {
        if ((bank == 0) || (bank == 8) || (bank == 9) || (bank == 31) || (bank == 38)) {
            return;
        }
    }
    seq = g_esp_bank_data_ptrs[bank];
    idx = 96;
    id = (u8)(arg0 >> 16);
    seq = (s16 *)((u8 *)seq + (camutil_bswap16(seq[id & 7]) << 2));
    cnt = camutil_bswap16(*seq);
    seq += 2;
    hdr = g_esp_bank_hdr_ptrs[bank];
    sp10 = (camutil_bswap16(hdr->f00) << 2) + 4;
    q = &g_esp_slot_pool[idx];
    do {
        q--;
        idx--;
        if (q->sub.f18 == 0) {
            p = q;
            goto found1;
        }
    } while (idx != 0);
    return -1;

found1:
    p->sub.f18 = 0xA003;
    p->sub.f1A = 0;
    p->sub.f1B = 0;
    p->sub.f1C = camutil_bswap32((id << 16) | bank);
    p->sub.f20 = camutil_bswap16(hdr->f0A);
    p->sub.f22 = arg1;
    p->sub.f24 = 0;
    first_idx = idx;
    p->sub.f28 = camutil_bswap32(camutil_bswap16(hdr->f06) << 16);
    if (arg3 != NULL) {
        p->sub.f2C = arg3[0];
        p->sub.f30.w = arg3[1];
    } else {
        p->sub.f2C = 0;
        p->sub.f30.w = 0;
    }
    {
        u16 f04 = hdr->f04;
        p->sub.f34 = 0;
        p->sub.f38 = 0;
        p->sub.f3A = arg0;
        p->sub.f40 = 0x100;
        p->sub.f3C = 0;
        p->sub.f44 = 0;
        p->sub.f48 = 0;
        p->sub.f30.h.hi = f04 + ((id >> 3) << 6);
    }
    p->sub.mat = *arg2;
    p->sub.f6C = arg2;
    p->sub.f70 = (u8 *)hdr + 8;
    p->sub.f74 = (u8 *)hdr + (sp10 * 2);
    p->sub.f78 = (Data37780 *)(seq + 2);
    p->f00 = p->sub.f78->f00;
    cnt--;
    p->f04 = camutil_bswap16(p->sub.f78->f04);
    p->f06 = camutil_bswap16(p->sub.f78->f06);
    p->f08 = p->sub.f78->f08;
    p->f0C = camutil_bswap16(p->sub.f78->f0C);
    p->f0E = camutil_bswap16(p->sub.f78->f0E);
    p->f10 = camutil_bswap16(p->sub.f78->f10);
    p->f12 = camutil_bswap16(p->sub.f78->f12);
    p->f14 = camutil_bswap16(p->sub.f78->f14);
    p->f16 = camutil_bswap16(p->sub.f78->f16);
    if (cnt != 0) {
        Slot37780 *base_slot = g_esp_slot_pool;
        s16 *cur;
        s32 k;
        if (((u32)p << 1) & 1U) { g_esp_slot_body_pool[0] = 0; goto err2; }
        do {
            if (idx == 0) {
                goto err2;
            }
            q = (Slot37780 *)((u32)(idx * sizeof(Slot37780)) + (u32)base_slot);
            do {
                q--;
                idx--;
                if (q->sub.f18 == 0) {
                    p = q;
                    goto found2;
                }
            } while (idx != 0);
        err2:
            return -2;

        found2:
            p->sub.f18 = 0xA003;
            p->sub.f1B = 0;
            p->sub = *(Sub37780 *)(g_esp_slot_body_pool + first_idx * sizeof(Slot37780));
            p->sub.f1A = first_idx;
            cur = seq;
            k = cnt;
            do {
                k--;
                cur = (s16 *)((u8 *)cur + ((camutil_bswap16(*cur) * 0x18) + 4));
            } while (k != 0);
            cur += 2;
            p->sub.f78 = (Data37780 *)cur;
            p->f00 = ((Data37780 *)cur)->f00;
            cnt--;
            p->f04 = camutil_bswap16(p->sub.f78->f04);
            p->f06 = camutil_bswap16(p->sub.f78->f06);
            p->f08 = p->sub.f78->f08;
            p->f0C = camutil_bswap16(p->sub.f78->f0C);
            p->f0E = camutil_bswap16(p->sub.f78->f0E);
            p->f10 = camutil_bswap16(p->sub.f78->f10);
            p->f12 = camutil_bswap16(p->sub.f78->f12);
            p->f14 = camutil_bswap16(p->sub.f78->f14);
            p->f16 = camutil_bswap16(p->sub.f78->f16);
        } while (cnt != 0);
    }
    return first_idx;
}

s32 esp_spawn_with_rot(u32 arg0, u16 arg1, Mat32 *arg2, s32 *arg3, Arg4_6 *arg4) {
    extern s16 camutil_bswap16(s32);
    extern u32 camutil_bswap32(u32);
    extern u8 *g_esp_bank_hdr_ptrs[];
    extern u8 *g_esp_bank_data_ptrs[];
    extern Eff7C g_esp_slot_pool[96];

    u32 bank = arg0 >> 24;
    u8 *p_ca8 = g_esp_bank_data_ptrs[bank];
    u32 id = (arg0 & 0x00FF0000) >> 16;
    u8 *p_ba8;
    s32 cnt;
    s32 hdr_off;
    s32 idx;
    s32 first_idx;
    Eff7C *e;

    p_ca8 += camutil_bswap16(*(s16 *)(p_ca8 + (id & 7) * 2)) * 4;
    cnt = camutil_bswap16(*(s16 *)p_ca8);
    idx = 96;
    p_ca8 += 4;
    p_ba8 = g_esp_bank_hdr_ptrs[bank];
    hdr_off = camutil_bswap16(*(s16 *)p_ba8) * 4 + 4;

    while (idx != 0) {
        idx--;
        if (g_esp_slot_pool[idx].body.f18 == 0) {
            goto found1;
        }
    }
    return -1;
found1:
    e = &g_esp_slot_pool[idx];
    e->body.f18 = 0xA003;
    e->body.f1A = 0;
    e->body.f1B = 0;
    e->body.f1C = camutil_bswap32((id << 16) | bank);
    first_idx = idx;
    e->body.f20 = camutil_bswap16(p_ba8[0xA]);
    e->body.f22 = arg1;
    e->body.f24 = 0;
    e->body.f28 = camutil_bswap32((u32)camutil_bswap16(*(s16 *)(p_ba8 + 6)) << 16);
    if (arg3 != NULL) {
        e->body.f2C = arg3[0];
        e->body.f30.w = arg3[1];
    } else {
        e->body.f2C = 0;
        e->body.f30.w = 0;
    }
    e->body.f30.h.lo = *(u16 *)(p_ba8 + 4) + ((id >> 3) << 6);
    e->body.f40 = 0x100;
    e->body.f34 = 0;
    e->body.f38 = 0;
    e->body.f3A = arg0;
    e->body.f3C = 0;
    e->body.f44 = 0;
    e->body.f48.w = 0;
    e->body.f4C = *arg2;
    e->body.f6C = arg2;
    e->body.f70 = p_ba8 + 8;
    e->body.f74 = p_ba8 + hdr_off * 2;
    e->body.f78 = (EffHead *)(p_ca8 + 4);
    e->head.f00 = *(u32 *)(p_ca8 + 4);
    cnt--;
    e->head.f04 = camutil_bswap16(e->body.f78->f04);
    e->head.f06 = camutil_bswap16(e->body.f78->f06);
    e->head.f08 = e->body.f78->f08;
    e->head.f0C = camutil_bswap16(e->body.f78->f0C);
    e->head.f0E = camutil_bswap16(e->body.f78->f0E);
    e->head.f10 = camutil_bswap16(e->body.f78->f10);
    e->head.f12 = camutil_bswap16(e->body.f78->f12);
    e->head.f14 = camutil_bswap16(e->body.f78->f14);
    e->head.f16 = camutil_bswap16(e->body.f78->f16);
    e->body.f44 = arg4->f0;
    e->body.f48.hi = arg4->f4;

    while (cnt != 0) {
        u8 *cur;
        s32 step;
        while (idx != 0) {
            idx--;
            if (g_esp_slot_pool[idx].body.f18 == 0) {
                goto found2;
            }
        }
        return -2;
found2:
        e = &g_esp_slot_pool[idx];
        e->body.f18 = 0xA003;
        e->body.f1B = 0;
        e->body = *(EffBody *)(g_esp_slot_body_pool + first_idx * sizeof(Eff7C));
        e->body.f1A = first_idx;
        cur = p_ca8;
        step = cnt;
        do {
            step--;
            cur += camutil_bswap16(*(s16 *)cur) * 0x18 + 4;
        } while (step != 0);
        cur += 4;
        e->body.f78 = (EffHead *)cur;
        e->head.f00 = *(u32 *)cur;
        cnt--;
        e->head.f04 = camutil_bswap16(e->body.f78->f04);
        e->head.f06 = camutil_bswap16(e->body.f78->f06);
        e->head.f08 = e->body.f78->f08;
        e->head.f0C = camutil_bswap16(e->body.f78->f0C);
        e->head.f0E = camutil_bswap16(e->body.f78->f0E);
        e->head.f10 = camutil_bswap16(e->body.f78->f10);
        e->head.f12 = camutil_bswap16(e->body.f78->f12);
        e->head.f14 = camutil_bswap16(e->body.f78->f14);
        e->head.f16 = camutil_bswap16(e->body.f78->f16);
        e->body.f44 = arg4->f0;
        e->body.f48.hi = arg4->f4;
    }
    return first_idx;
}

s32 esp_spawn_ext_with_rot(u32 arg0, u32 arg1, Mat380F0 *arg2, s32 *arg3, Arg4_380F0 *arg4) {
    extern s16 camutil_bswap16(s16);
    extern s32 camutil_bswap32(s32);
    extern Hdr380F0 *g_esp_bank_hdr_ptrs[];
    extern s16 *g_esp_bank_data_ptrs[];
    extern Slot380F0 g_esp_slot_pool[96];

    u32 bank;
    u32 id;
    s16 *seq;
    Hdr380F0 *hdr;
    s32 cnt;
    s32 sp10;
    s32 idx;
    s32 first_idx;
    Slot380F0 *p;
    Slot380F0 *q;

    bank = arg0 >> 24;
    seq = g_esp_bank_data_ptrs[bank];
    id = (arg0 >> 16) & 0xFF;
    seq = (s16 *)((u8 *)seq + (camutil_bswap16(seq[(id | (((u32)id << 1) & 1U)) & 7]) << 2));
    idx = 96;
    cnt = camutil_bswap16(*seq);
    seq += 2;
    hdr = g_esp_bank_hdr_ptrs[bank];
    sp10 = (camutil_bswap16(hdr->f00) << 2) + 4;
    q = &g_esp_slot_pool[idx];
    do {
        q--;
        idx--;
        if (q->sub.f18 == 0) {
            p = q;
            goto found1;
        }
    } while (idx != 0);
    return -1;

found1:
    p->sub.f1A = 0;
    p->sub.f1B = 0;
    p->sub.f18 = 0xA003;
    p->sub.f1C = camutil_bswap32(bank + ((arg1 << 8) & 0xFFFF) + (id << 16));
    first_idx = idx;
    p->sub.f20 = camutil_bswap16(hdr->f0A);
    p->sub.f22 = arg1 >> 16;
    p->sub.f24 = 0;
    p->sub.f28 = camutil_bswap32(camutil_bswap16(hdr->f06) << 16);
    if (arg3 != NULL) {
        p->sub.f2C = arg3[0];
        p->sub.f30.w = arg3[1];
    } else {
        p->sub.f2C = 0;
        p->sub.f30.w = 0;
    }
    {
        u16 f04 = hdr->f04;
        p->sub.f40 = 0x100;
        p->sub.f34 = 0;
        p->sub.f38 = 0;
        p->sub.f3A = arg0;
        p->sub.f3C = 0;
        p->sub.f44 = 0;
        p->sub.f48.w = 0;
        p->sub.f30.h.hi = f04 + ((id >> 3) << 6);
    }
    p->sub.mat = *arg2;
    p->sub.f6C = arg2;
    p->sub.f70 = (u8 *)hdr + 8;
    p->sub.f74 = (u8 *)hdr + (sp10 * 2);
    p->sub.f78 = (Data380F0 *)(seq + 2);
    p->f00 = p->sub.f78->f00;
    cnt--;
    p->f04 = camutil_bswap16(p->sub.f78->f04);
    p->f06 = camutil_bswap16(p->sub.f78->f06);
    p->f08 = p->sub.f78->f08;
    p->f0C = camutil_bswap16(p->sub.f78->f0C);
    p->f0E = camutil_bswap16(p->sub.f78->f0E);
    p->f10 = camutil_bswap16(p->sub.f78->f10);
    p->f12 = camutil_bswap16(p->sub.f78->f12);
    p->f14 = camutil_bswap16(p->sub.f78->f14);
    p->f16 = camutil_bswap16(p->sub.f78->f16);
    if (((u32)p << 1) & 1U) {
        p->f00 = (s32)arg0;
    }
    p->sub.f44 = arg4->f00;
    p->sub.f48.h = arg4->f04;
    if (cnt != 0) {
        Slot380F0 *base_slot = g_esp_slot_pool;
    outer_loop:
        {
            s16 *cur;
            s32 k;
            if (idx == 0) {
                goto err2;
            }
            q = (Slot380F0 *)((u32)(idx * sizeof(Slot380F0)) + (u32)base_slot);
            do {
                q--;
                idx--;
                if (q->sub.f18 == 0) {
                    p = q;
                    goto found2;
                }
            } while (idx != 0);
        err2:
            return -2;

        found2:
            p->sub.f18 = 0xA003;
            p->sub.f1B = 0;
            p->sub = *(Sub380F0 *)(g_esp_slot_body_pool + first_idx * sizeof(Slot380F0));
            p->sub.f1A = first_idx;
            cur = seq;
            k = cnt;
            do {
                k--;
                cur = (s16 *)((u8 *)cur + ((camutil_bswap16(*cur) * 0x18) + 4));
            } while (k != 0);
            cur += 2;
            p->sub.f78 = (Data380F0 *)cur;
            p->f00 = ((Data380F0 *)cur)->f00;
            cnt--;
            p->f04 = camutil_bswap16(p->sub.f78->f04);
            p->f06 = camutil_bswap16(p->sub.f78->f06);
            p->f08 = p->sub.f78->f08;
            p->f0C = camutil_bswap16(p->sub.f78->f0C);
            p->f0E = camutil_bswap16(p->sub.f78->f0E);
            p->f10 = camutil_bswap16(p->sub.f78->f10);
            p->f12 = camutil_bswap16(p->sub.f78->f12);
            p->f14 = camutil_bswap16(p->sub.f78->f14);
            p->f16 = camutil_bswap16(p->sub.f78->f16);
            p->sub.f44 = arg4->f00;
            p->sub.f48.h = arg4->f04;
        }
        if (cnt != 0) {
            goto outer_loop;
        }
    }
    if (((u32)p << 1) & 1U) {
        s32 s0_grab = (s32)first_idx + cnt;
        s32 r = camutil_bswap16(s0_grab + cnt);
        p->f00 = r + s0_grab;
    }
    return first_idx;
}

s32 esp_spawn_ext(u32 arg0, u32 arg1, Mat32 *arg2, s32 *arg3) {
    extern s16 camutil_bswap16(s32);
    extern u32 camutil_bswap32(u32);
    extern u8 *g_esp_bank_hdr_ptrs[];
    extern u8 *g_esp_bank_data_ptrs[];
    extern Eff7C_u4 g_esp_slot_pool[96];

    u32 bank = arg0 >> 24;
    u8 *p_ca8 = g_esp_bank_data_ptrs[bank];
    u32 id = (arg0 & 0x00FF0000) >> 16;
    u8 *p_ba8;
    s32 cnt;
    s32 hdr_off;
    s32 idx;
    s32 first_idx;
    Eff7C_u4 *e;

    p_ca8 += camutil_bswap16(*(s16 *)(p_ca8 + (id & 7) * 2)) * 4;
    cnt = camutil_bswap16(*(s16 *)p_ca8);
    idx = 96;
    p_ca8 += 4;
    p_ba8 = g_esp_bank_hdr_ptrs[bank];
    hdr_off = camutil_bswap16(*(s16 *)p_ba8) * 4 + 4;

    while (idx != 0) {
        idx--;
        if (g_esp_slot_pool[idx].body.f18 == 0) {
            goto found1;
        }
    }
    return -1;
found1:
    e = &g_esp_slot_pool[idx];
    e->body.f1A = 0;
    e->body.f1B = 0;
    e->body.f18 = 0xA003;
    e->body.f1C = camutil_bswap32(bank + ((arg1 << 8) & 0xFFFF) + (id << 16));
    first_idx = idx;
    e->body.f20 = camutil_bswap16(p_ba8[0xA]);
    e->body.f22 = arg1 >> 16;
    e->body.f24 = 0;
    e->body.f28 = camutil_bswap32((u32)camutil_bswap16(*(s16 *)(p_ba8 + 6)) << 16);
    if (arg3 != NULL) {
        e->body.f2C = arg3[0];
        e->body.f30.w = arg3[1];
    } else {
        e->body.f2C = 0;
        e->body.f30.w = 0;
    }
    e->body.f30.h.lo = *(u16 *)(p_ba8 + 4) + ((id >> 3) << 6);
    e->body.f40 = 0x100;
    e->body.f34 = 0;
    e->body.f38 = 0;
    e->body.f3A = arg0;
    e->body.f3C = 0;
    e->body.f44 = 0;
    e->body.f48 = 0;
    e->body.f4C = *arg2;
    e->body.f6C = arg2;
    e->body.f70 = p_ba8 + 8;
    e->body.f74 = p_ba8 + hdr_off * 2;
    e->body.f78 = (EffHead *)(p_ca8 + 4);
    e->head.f00 = *(u32 *)(p_ca8 + 4);
    cnt--;
    e->head.f04 = camutil_bswap16(e->body.f78->f04);
    e->head.f06 = camutil_bswap16(e->body.f78->f06);
    e->head.f08 = e->body.f78->f08;
    e->head.f0C = camutil_bswap16(e->body.f78->f0C);
    e->head.f0E = camutil_bswap16(e->body.f78->f0E);
    e->head.f10 = camutil_bswap16(e->body.f78->f10);
    e->head.f12 = camutil_bswap16(e->body.f78->f12);
    e->head.f14 = camutil_bswap16(e->body.f78->f14);
    e->head.f16 = camutil_bswap16(e->body.f78->f16);

    while (cnt != 0) {
        u8 *cur;
        s32 step;
        while (idx != 0) {
            idx--;
            if (g_esp_slot_pool[idx].body.f18 == 0) {
                goto found2;
            }
        }
        return -2;
found2:
        e = &g_esp_slot_pool[idx];
        e->body.f18 = 0xA003;
        e->body.f1B = 0;
        e->body = *(EffBody_u4 *)((u8 *)&g_esp_slot_pool[0].body + first_idx * sizeof(Eff7C_u4));
        e->body.f1A = first_idx;
        cur = p_ca8;
        step = cnt;
        do {
            step--;
            cur += *(u16 *)cur * 0x18 + 4;
        } while (step != 0);
        cur += 4;
        e->body.f78 = (EffHead *)cur;
        e->head.f00 = *(u32 *)cur;
        cnt--;
        e->head.f04 = camutil_bswap16(e->body.f78->f04);
        e->head.f06 = camutil_bswap16(e->body.f78->f06);
        e->head.f08 = e->body.f78->f08;
        e->head.f0C = camutil_bswap16(e->body.f78->f0C);
        e->head.f0E = camutil_bswap16(e->body.f78->f0E);
        e->head.f10 = camutil_bswap16(e->body.f78->f10);
        e->head.f12 = camutil_bswap16(e->body.f78->f12);
        e->head.f14 = camutil_bswap16(e->body.f78->f14);
        e->head.f16 = camutil_bswap16(e->body.f78->f16);
    }
    return first_idx;
}

s32 esp_spawn_deferred(u32 arg0, u16 arg1, Mat32 *arg2, s32 *arg3) {
    extern s16 camutil_bswap16(s32);
    extern u32 camutil_bswap32(u32);
    extern u8 *g_esp_bank_hdr_ptrs[];
    extern u8 *g_esp_bank_data_ptrs[];
    extern Eff7C_u5 g_esp_slot_pool[96];

    u32 bank = arg0 >> 24;
    u8 *p_ca8 = g_esp_bank_data_ptrs[bank];
    u32 id = (arg0 & 0x00FF0000) >> 16;
    u8 *p_ba8;
    s32 cnt;
    s32 hdr_off;
    s32 idx;
    s32 first_idx;
    Eff7C_u5 *e;

    p_ca8 += camutil_bswap16(*(s16 *)(p_ca8 + (id & 7) * 2)) * 4;
    cnt = camutil_bswap16(*(s16 *)p_ca8);
    idx = 96;
    p_ca8 += 4;
    p_ba8 = g_esp_bank_hdr_ptrs[bank];
    hdr_off = camutil_bswap16(*(s16 *)p_ba8) * 4 + 4;

    while (idx != 0) {
        idx--;
        if (g_esp_slot_pool[idx].body.f18 == 0) {
            goto found1;
        }
    }
    return -1;
found1:
    e = &g_esp_slot_pool[idx];
    e->body.f18 = 0x4000;
    e->body.f1A = 0;
    e->body.f1B = 0;
    e->body.f1C = camutil_bswap32((id << 16) | bank);
    first_idx = idx;
    e->body.f20 = camutil_bswap16(p_ba8[0xA]);
    e->body.f22 = arg1;
    e->body.f24 = 0;
    e->body.f28 = camutil_bswap32((u32)camutil_bswap16(*(s16 *)(p_ba8 + 6)) << 16);
    if (arg3 != NULL) {
        e->body.f2C = arg3[0];
        e->body.f30.w = arg3[1];
    } else {
        e->body.f2C = 0;
        e->body.f30.w = 0;
    }
    e->body.f30.h.lo = *(u16 *)(p_ba8 + 4) + ((id >> 3) << 6);
    e->body.f40 = 0x100;
    e->body.f34 = 0;
    e->body.f38 = 0;
    e->body.f3A = arg0;
    e->body.f3C = 0;
    e->body.f44 = 0;
    e->body.f48 = 0;
    e->body.f4C = *arg2;
    e->body.f6C = arg2;
    e->body.f70 = p_ba8 + 8;
    e->body.f74 = p_ba8 + hdr_off * 2;
    e->body.f78 = (EffHead *)(p_ca8 + 4);
    e->head.f00 = *(u32 *)(p_ca8 + 4);
    cnt--;
    e->head.f04 = camutil_bswap16(e->body.f78->f04);
    e->head.f06 = camutil_bswap16(e->body.f78->f06);
    e->head.f08 = e->body.f78->f08;
    e->head.f0C = camutil_bswap16(e->body.f78->f0C);
    e->head.f0E = camutil_bswap16(e->body.f78->f0E);
    e->head.f10 = camutil_bswap16(e->body.f78->f10);
    e->head.f12 = camutil_bswap16(e->body.f78->f12);
    e->head.f14 = camutil_bswap16(e->body.f78->f14);
    e->head.f16 = camutil_bswap16(e->body.f78->f16);

    while (cnt != 0) {
        u8 *cur;
        s32 step;
        while (idx != 0) {
            idx--;
            if (g_esp_slot_pool[idx].body.f18 == 0) {
                goto found2;
            }
        }
        return -2;
found2:
        e = &g_esp_slot_pool[idx];
        e->body.f18 = 0x4000;
        e->body.f1B = 0;
        e->body = *(EffBody_u5 *)(g_esp_slot_body_pool + first_idx * sizeof(Eff7C_u5));
        e->body.f1A = first_idx;
        cur = p_ca8;
        step = cnt;
        do {
            step--;
            cur += camutil_bswap16(*(s16 *)cur) * 0x18 + 4;
        } while (step != 0);
        cur += 4;
        e->body.f78 = (EffHead *)cur;
        e->head.f00 = *(u32 *)cur;
        cnt--;
        e->head.f04 = camutil_bswap16(e->body.f78->f04);
        e->head.f06 = camutil_bswap16(e->body.f78->f06);
        e->head.f08 = e->body.f78->f08;
        e->head.f0C = camutil_bswap16(e->body.f78->f0C);
        e->head.f0E = camutil_bswap16(e->body.f78->f0E);
        e->head.f10 = camutil_bswap16(e->body.f78->f10);
        e->head.f12 = camutil_bswap16(e->body.f78->f12);
        e->head.f14 = camutil_bswap16(e->body.f78->f14);
        e->head.f16 = camutil_bswap16(e->body.f78->f16);
    }
    return first_idx;
}

s32 esp_kill_by_bank_id(u8 arg0, u8 arg1, s32 arg2) {
    extern Ent38e98 g_esp_slot_pool[];

    u32 i;

    if (arg2 != 0) {
        for (i = 0; i < 96; i++) {
            if (g_esp_slot_pool[i].f1C == arg0 && g_esp_slot_pool[i].f1E == arg1 && g_esp_slot_pool[i].f6C == arg2) {
                g_esp_slot_pool[i].f1 = 0;
                g_esp_slot_pool[i].f0 = 0;
                g_esp_slot_pool[i].f18 = 0;
            }
        }
    } else {
        for (i = 0; i < 96; i++) {
            if (g_esp_slot_pool[i].f1C == arg0 && g_esp_slot_pool[i].f1E == arg1) {
                g_esp_slot_pool[i].f1 = 0;
                g_esp_slot_pool[i].f0 = 0;
                g_esp_slot_pool[i].f18 = 0;
            }
        }
    }
    return 0;
}

s32 esp_kill_by_tag(s32 arg0) {
    extern Elem g_esp_work_pool_end;

    Elem *end = &g_esp_work_pool_end;
    Elem *p = end - 96;
    do {
        p++;
        if (p->f1D == arg0) {
            p->f1 = 0;
            p->f0 = 0;
            p->f18 = 0;
        }
    } while (p != end);
    return 0;
}

void esp_kill_non_persistent(void) {
    extern S38f7c g_esp_work_pool_end;

    S38f7c *end = &g_esp_work_pool_end;
    S38f7c *p = end - 96;

    do {
        s32 clear;
        p++;
        clear = 1;
        if (p->f1c == 0) {
            clear = 0;
        } else if (p->f1c == 5) {
            if (p->f1e == 2) {
                clear = 0;
            }
            if (p->f1e == 3) {
                clear = 0;
            }
        }
        if (clear) {
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
    } while (p != end);
}

void esp_kill_all(void) {
    extern Unk38ff0 g_esp_work_pool_end[];

    Unk38ff0 *p;
    Unk38ff0 *end = g_esp_work_pool_end;

    p = end - 96;
    do {
        p++;
        p->f1 = 0;
        p->f0 = 0;
        p->f18 = 0;
    } while (p != end);
}

s32 esp_set_cmd_by_bank_id(u8 arg0, u8 arg1, s8 arg2, s32 arg3) {
    extern S39020 g_esp_slot_pool[96];

    u32 i = 0;

    if (arg3 != 0) {
        do {
            if (g_esp_slot_pool[i].f1c == arg0 && g_esp_slot_pool[i].f1e == arg1 && g_esp_slot_pool[i].f6c == arg3) {
                g_esp_slot_pool[i].f00 = arg2;
            }
            i++;
        } while (i < 96);
    } else {
        do {
            if (g_esp_slot_pool[i].f1c == arg0 && g_esp_slot_pool[i].f1e == arg1) {
                g_esp_slot_pool[i].f00 = arg2;
            }
            i++;
        } while (i < 96);
    }
    return 0;
}

s32 esp_set_slot_cmd(u16 arg0, s8 arg1) {
    extern Unk390b8 g_esp_slot_pool[];

    g_esp_slot_pool[arg0].f0 = arg1;
    return 0;
}

s32 esp_set_scale_param_by_bank(u8 arg0, u8 arg1, s16 arg2, s8 arg3, s32 arg4) {
    extern S390e0 g_esp_slot_pool[96];

    u32 i = 0;

    if (arg4 != 0) {
        do {
            if (g_esp_slot_pool[i].f1c == arg0 && g_esp_slot_pool[i].f1e == arg1 && g_esp_slot_pool[i].f6c == arg4) {
                g_esp_slot_pool[i].f04 = arg2;
                g_esp_slot_pool[i].f0b = arg3;
            }
            i++;
        } while (i < 96);
    } else {
        do {
            if (g_esp_slot_pool[i].f1c == arg0 && g_esp_slot_pool[i].f1e == arg1) {
                g_esp_slot_pool[i].f04 = arg2;
                g_esp_slot_pool[i].f0b = arg3;
            }
            i++;
        } while (i < 96);
    }
    return 0;
}

s32 esp_set_size_param_by_bank(u8 arg0, u8 arg1, s16 arg2, s16 arg3, s32 arg4) {
    extern Obj7C g_esp_slot_pool[0x60];

    u32 i;

    if (arg4 != 0) {
        for (i = 0; i < 0x60U; i++) {
            if (g_esp_slot_pool[i].f1C == arg0 && g_esp_slot_pool[i].f1E == arg1 && g_esp_slot_pool[i].f6C == arg4) {
                g_esp_slot_pool[i].f6 = arg2;
                g_esp_slot_pool[i].f12 = arg3;
            }
        }
    } else {
        for (i = 0; i < 0x60U; i++) {
            if (g_esp_slot_pool[i].f1C == arg0 && g_esp_slot_pool[i].f1E == arg1) {
                g_esp_slot_pool[i].f6 = arg2;
                g_esp_slot_pool[i].f12 = arg3;
            }
        }
    }
    return 0;
}

void esp_update_all(void) {
    extern G800c76b0 g_game_state;
    extern Obj7C_u14 *g_esp_cur_slot;
    extern Obj7C_u14 g_esp_slot_pool[96];

    Obj7C_u14 *start = g_esp_slot_pool;
    Obj7C_u14 *end = start + 96;

    if (g_game_state.f19A60 & 0x10000000) {
        g_esp_cur_slot = start;
        do {
            u8 t = g_esp_cur_slot->f1C;
            if (t == 0x1A || t == 0x1C || t == 0x28 || t == 0x15 || t == 0x16) {
                Obj7C_u14 *p = g_esp_cur_slot;
                if (p->f18 & 0x8000) {
                    if (p->f1A != 0 && g_esp_slot_pool[p->f1A].f18 == 0) {
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f18 = 0;
                    }
                    k_esp_cmd_dispatch_table[g_esp_cur_slot->f00]();
                }
            }
        } while (++g_esp_cur_slot < end);
        g_esp_cur_slot = start;
        do {
            u8 t = g_esp_cur_slot->f1C;
            if (t == 0x1A || t == 0x1C || t == 0x28 || t == 0x15 || t == 0x16) {
                Obj7C_u14 *p = g_esp_cur_slot;
                if (p->f18 & 0x4000) {
                    p->f18 = 0xA003;
                    k_esp_cmd_dispatch_table[p->f00]();
                }
                if (g_esp_cur_slot->f18 & 0x8000) {
                    esp_step_active_slot(0);
                }
            }
        } while (++g_esp_cur_slot < end);
    } else {
        g_esp_cur_slot = start;
        do {
            Obj7C_u14 *p = g_esp_cur_slot;
            if (p->f18 & 0x8000) {
                if (p->f1A != 0 && g_esp_slot_pool[p->f1A].f18 == 0) {
                    p->f01 = 0;
                    p->f00 = 0;
                    p->f18 = 0;
                }
                k_esp_cmd_dispatch_table[g_esp_cur_slot->f00]();
            }
        } while (++g_esp_cur_slot < end);
        g_esp_cur_slot = start;
        do {
            Obj7C_u14 *p = g_esp_cur_slot;
            if (p->f18 & 0x4000) {
                p->f18 = 0xA003;
                k_esp_cmd_dispatch_table[p->f00]();
            }
            if (g_esp_cur_slot->f18 & 0x8000) {
                esp_step_active_slot(0);
            }
        } while (++g_esp_cur_slot < end);
    }
}

void esp_step_active_slot(s32 arg0) {
    extern S_800ebb94 *g_esp_cur_slot;

    S_800ebb94 *e;
    Entry8 *p;

    if (arg0 != 0) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f0]();
    }
    if ((g_esp_cur_slot->f1C & 0xFF00FF00) == 0x04001D00) {
        esp_emit_dynamic_light(255, 255, 200);
    }
    esp_update_world_pos();
    k_esp_cmd_dispatch_table[g_esp_cur_slot->f1]();
    if (g_esp_cur_slot->f18.h & 2) {
        g_esp_cur_slot->f24 += g_esp_cur_slot->fC;
        g_esp_cur_slot->f26 += g_esp_cur_slot->fE;
        g_esp_cur_slot->f28 += g_esp_cur_slot->f10;
        g_esp_cur_slot->fC += (s8)g_esp_cur_slot->f8;
        g_esp_cur_slot->fE += (s8)g_esp_cur_slot->f9;
        g_esp_cur_slot->f10 += (s8)g_esp_cur_slot->fA;
    }
    if (g_esp_cur_slot->f18.h & 1) {
        if (g_esp_cur_slot->f20 == 0) {
            g_esp_cur_slot->f21 += g_esp_cur_slot->f18.b.lo & 1;
            e = g_esp_cur_slot;
            p = &e->f70[e->f21];
            if (p->f2 == 0) {
                if (p->f0 == 0) {
                    e->f1 = 0;
                    e->f0 = 0;
                    e->f18.h = 0;
                }
            } else if (p->f2 == 0xFF) {
                e->f21 = p->f0;
                p = g_esp_cur_slot->f70;
                p += g_esp_cur_slot->f21;
            }
            g_esp_cur_slot->f20 = p->f2;
        }
        g_esp_cur_slot->f20--;
    }
}

void esp_update_world_pos(void) {
    extern S_800ebb94_u16 *g_esp_cur_slot;

    MATRIX mtx;
    SVECTOR sv;
    VECTOR v;

    if (g_esp_cur_slot->f18 & 0x800) {
        g_esp_cur_slot->f4C = *g_esp_cur_slot->f6C;
    }
    mtx = k_gte_identity_mtx;
    g_esp_cur_slot->f3C.u.xy = g_esp_cur_slot->f34.u.xy;
    g_esp_cur_slot->f3C.vz = g_esp_cur_slot->f34.vz;
    if (g_esp_cur_slot->f18 & 0x400) {
        gte_apply_matrix_asm(&mtx, &g_esp_cur_slot->f24, &v);
        sv.vx = v.vx + g_esp_cur_slot->f2C.vx;
        sv.vy = v.vy + g_esp_cur_slot->f2C.vy;
        sv.vz = v.vz + g_esp_cur_slot->f2C.vz;
        gte_apply_matrix_asm(&g_esp_cur_slot->f4C, &sv, &v);
        g_esp_cur_slot->f34.u.s.vx = g_esp_cur_slot->f4C.t[0] + v.vx;
        g_esp_cur_slot->f34.u.s.vy = g_esp_cur_slot->f4C.t[1] + v.vy;
        g_esp_cur_slot->f34.vz = g_esp_cur_slot->f4C.t[2] + v.vz;
    } else {
        gte_rot_matrix_y(g_esp_cur_slot->f22, &mtx);
        gte_apply_matrix_asm(&mtx, &g_esp_cur_slot->f24, &v);
        g_esp_cur_slot->f34.u.s.vx = v.vx;
        g_esp_cur_slot->f34.u.s.vy = v.vy;
        g_esp_cur_slot->f34.vz = v.vz;
        gte_apply_matrix_asm(&g_esp_cur_slot->f4C, &g_esp_cur_slot->f2C, &v);
        g_esp_cur_slot->f34.u.s.vx += g_esp_cur_slot->f4C.t[0] + v.vx;
        g_esp_cur_slot->f34.u.s.vy += g_esp_cur_slot->f4C.t[1] + v.vy;
        g_esp_cur_slot->f34.vz += g_esp_cur_slot->f4C.t[2] + v.vz;
    }
}

void esp_swizzle_blood_clut(u16 *arg0, u16 *arg1, s32 arg2) {
    extern s32 g_game_state;

    u16 v;

    if (g_game_state == g_esp_blood_clut_modes[0]) {
        while (arg2 != 0) {
            arg1--;
            arg0--;
            v = *arg1;
            arg2--;
            *arg0 = (v >> 10) | ((v << 10) & ~0x7FF) | (v & 0x7C1);
        }
    } else if (g_game_state == g_esp_blood_clut_modes[1]) {
        while (arg2 != 0) {
            arg1--;
            arg0--;
            v = *arg1;
            arg2--;
            *arg0 = (v >> 5) | ((v << 5) & 0x7C0) | (v & 0x3F);
        }
    } else {
        while (arg2 != 0) {
            arg1--;
            arg0--;
            arg2--;
            *arg0 = *arg1;
        }
    }
}

void esp_copy_palette_with_blood_mode(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    s32 temp_v0;
    u16 *var_a0;
    u16 *var_a1;
    u32 var_a2;

    var_a2 = arg2 >> 1;
    temp_v0 = var_a2 * 2;
    var_a0 = arg0 + temp_v0;
    var_a1 = arg1 + temp_v0;
    if ((arg4 == 0) || (arg4 == 8) || (arg4 == 9) || (arg4 == 0x1F) || (arg4 == 0x26)) {
        esp_swizzle_blood_clut(var_a0, var_a1, var_a2);
        return;
    }
    if (var_a2 != 0) {
        do {
            var_a1 -= 1;
            var_a0 -= 1;
            var_a2 -= 1;
            *var_a0 = *var_a1;
        } while (var_a2 != 0);
    }
}
