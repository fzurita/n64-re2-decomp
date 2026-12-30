/* game/sys/se_bank_stack.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define SEBANK_VOL_SHIFT         7
#define SEBANK_MAX_SLOTS         15
#define SEBANK_MAX_ENTRIES       4
#define SEBANK_ALIGN_MASK        0xF
#define SEBANK_GROUP_STACK_MAX   10
#define SEBANK_HIGH_PRI_LIMIT    4
#define SEBANK_LISTENER_MAX_VOL  0x7F

typedef struct {
    u16 bank_id;
    u16 entry_ids[4];
    u16 rom_ids[4];
} SeBankSampleDesc;
typedef struct {
    u8 pad0[0x14];
    u32 ptrs[4];
    u8 pad24[4];
    s8 used;
    SeBankSampleDesc info;
} SeBankSampleSlot;
typedef struct {
    u16 group_id;
    u16 priority_id;
} SeBankGroupEntry;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SeListenerVec3f;

extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern u16 g_snd_master_vol_lr;
extern u8 g_snd_se_master_vol_shadow;
extern s32 k_tag_song;
extern SeBankSampleSlot g_bgmseq_slots[15];
extern s32 g_snd_musyx_proj_ptr;
extern s32 g_snd_musyx_samp_rom_addr;
extern s32 g_snd_musyx_sdir_ptr;
extern s32 g_snd_musyx_pool_ptr;
extern SeBankGroupEntry g_sebank_group_stack[];
extern u16 g_sebank_group_stack_top;
extern SeListenerVec3f g_snd_listener_pos;
extern SeListenerVec3f g_snd_listener_dir;
extern SeListenerVec3f g_snd_listener_heading;
extern s32 k_snd_listener_up_vec;
extern s32 g_sebank_3d_listener;

extern void sndMasterVolume(s32, s32, s32, s32);
extern u32 rom_archive_load_entry(u32, void *, s32, void *);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void task_sleep(s32);
extern u8 sndPushGroup(void *, u16, void *, void *, void *);
extern u8 sndPopGroup(void);
extern s32 gte_sqrt_u32(s32);
extern u8 sndUpdateListener(void *, void *, void *, void *, void *, s32);

void se_bank_apply_master_volume(u16 save_shadow) {
    if (save_shadow != 0) {
        g_snd_se_master_vol_shadow = g_snd_se_master_vol;
    }
    sndMasterVolume(((s32)(g_snd_se_master_vol * g_snd_master_vol_lr) >> SEBANK_VOL_SHIFT) & BYTE_MASK, 0, 0, 1);
    sndMasterVolume(((s32)(g_snd_bgm_master_vol * g_snd_master_vol_lr) >> SEBANK_VOL_SHIFT) & BYTE_MASK, 0, 1, 0);
}

s32 se_bank_load_sample_slot(SeBankSampleDesc desc, void *dst_ptr) {
    s32 j = 0;
    s32 i = 0;
    u32 dst_addr = RE2_PTR_ADDR(dst_ptr);
    u32 cur = dst_addr;

    while (g_bgmseq_slots[i].used != 0) {
        if (i >= SEBANK_MAX_SLOTS) {
            break;
        }
        i++;
    }
    if (i == SEBANK_MAX_SLOTS) {
        while (1) {
        }
    }
    g_bgmseq_slots[i].used = 1;
    g_bgmseq_slots[i].info = desc;
    for (; j < SEBANK_MAX_ENTRIES; j++) {
        if (dst_addr & SEBANK_ALIGN_MASK) {
            dst_addr = (dst_addr + SEBANK_ALIGN_MASK) & ~SEBANK_ALIGN_MASK;
        }
        if (desc.entry_ids[j] != INVALID_IDX_U16) {
            cur += rom_archive_load_entry(desc.rom_ids[j], RE2_PTR(void, dst_addr), 0, &k_tag_song);
            g_bgmseq_slots[i].ptrs[j] = dst_addr;
            dst_addr = cur;
        } else {
            g_bgmseq_slots[i].ptrs[j] = 0;
        }
    }
    return i;
}

u16 se_bank_push_group(u16 group_id, u16 priority_id, u16 yield_flag) {
    SeBankGroupEntry stack[10];
    s32 saved = 0;

    if (priority_id < SEBANK_HIGH_PRI_LIMIT) {
        u16 count = 0;
        while (g_sebank_group_stack_top != 0) {
            u16 id;
            if (g_sebank_group_stack[g_sebank_group_stack_top - 1].priority_id < SEBANK_HIGH_PRI_LIMIT) {
                break;
            }
            g_sebank_group_stack_top--;
            stack[count].group_id = g_sebank_group_stack[g_sebank_group_stack_top].group_id;
            id = g_sebank_group_stack[g_sebank_group_stack_top].priority_id;
            stack[count].priority_id = id;
            if (id < SEBANK_HIGH_PRI_LIMIT && saved == 0) {
                if (yield_flag != 0) {
                    task_sleep(1);
                }
                saved = os_disable_interrupts();
            }
            count++;
            sndPopGroup();
        }
        g_sebank_group_stack[g_sebank_group_stack_top].group_id = group_id;
        g_sebank_group_stack[g_sebank_group_stack_top].priority_id = priority_id;
        g_sebank_group_stack_top++;
        sndPushGroup(RE2_PTR(void, g_snd_musyx_proj_ptr), group_id, RE2_PTR(void, g_snd_musyx_samp_rom_addr), RE2_PTR(void, g_snd_musyx_sdir_ptr), RE2_PTR(void, g_snd_musyx_pool_ptr));
        while (count != 0) {
            SeBankGroupEntry *src;
            SeBankGroupEntry *dst;
            u16 id;
            count--;
            {
                u16 tmp;
                src = &stack[count];
                tmp = src->group_id;
                dst = &g_sebank_group_stack[g_sebank_group_stack_top];
                dst->group_id = tmp;
                group_id = tmp;
            }
            id = src->priority_id;
            g_sebank_group_stack_top++;
            dst->priority_id = id;
            if (id >= SEBANK_HIGH_PRI_LIMIT) {
                if (saved != 0) {
                    os_enable_interrupts(saved);
                    saved = 0;
                    if (yield_flag != 0) {
                        task_sleep(1);
                    }
                }
            }
            sndPushGroup(RE2_PTR(void, g_snd_musyx_proj_ptr), group_id, RE2_PTR(void, g_snd_musyx_samp_rom_addr), RE2_PTR(void, g_snd_musyx_sdir_ptr), RE2_PTR(void, g_snd_musyx_pool_ptr));
        }
        if (saved != 0) {
            os_enable_interrupts(saved);
            if (yield_flag != 0) {
                task_sleep(1);
            }
        }
    } else if (g_sebank_group_stack_top < SEBANK_GROUP_STACK_MAX) {
        g_sebank_group_stack[g_sebank_group_stack_top].group_id = group_id;
        g_sebank_group_stack[g_sebank_group_stack_top].priority_id = priority_id;
        g_sebank_group_stack_top++;
        sndPushGroup(RE2_PTR(void, g_snd_musyx_proj_ptr), group_id, RE2_PTR(void, g_snd_musyx_samp_rom_addr), RE2_PTR(void, g_snd_musyx_sdir_ptr), RE2_PTR(void, g_snd_musyx_pool_ptr));
        return g_sebank_group_stack_top;
    } else {
        return 0;
    }
}

void se_bank_pop_all_groups(void) {
    if (g_sebank_group_stack_top != 0) {
        do {
            g_sebank_group_stack_top -= 1;
            sndPopGroup();
        } while (g_sebank_group_stack_top != 0);
    }
}

u16 se_bank_remove_group(u16 priority_id, u16 yield_flag) {
    SeBankGroupEntry stack[10];
    s32 saved = 0;
    u16 count = 0;

    if (g_sebank_group_stack_top != 0) {
        while (g_sebank_group_stack_top != 0) {
            u16 id;
            if (g_sebank_group_stack[g_sebank_group_stack_top - 1].priority_id == priority_id) {
                break;
            }
            g_sebank_group_stack_top--;
            stack[count].group_id = g_sebank_group_stack[g_sebank_group_stack_top].group_id;
            id = g_sebank_group_stack[g_sebank_group_stack_top].priority_id;
            stack[count].priority_id = id;
            if (id < 4 && saved == 0) {
                if (yield_flag != 0) {
                    task_sleep(1);
                }
                saved = os_disable_interrupts();
            }
            count++;
            sndPopGroup();
        }
        if (g_sebank_group_stack_top != 0) {
            if (g_sebank_group_stack[g_sebank_group_stack_top - 1].priority_id == priority_id) {
                sndPopGroup();
                g_sebank_group_stack_top--;
            }
        }
        if (g_sebank_group_stack_top == INVALID_IDX_U16) {
            g_sebank_group_stack_top = 0;
        }
        while (count != 0) {
            SeBankGroupEntry *src;
            SeBankGroupEntry *dst;
            u16 val;
            u16 id;
            count--;
            dst = &g_sebank_group_stack[g_sebank_group_stack_top];
            src = &stack[count];
            val = dst->group_id = src->group_id;
            id = src->priority_id;
            g_sebank_group_stack_top++;
            dst->priority_id = id;
            if (id >= 4) {
                if (saved != 0) {
                    os_enable_interrupts(saved);
                    saved = 0;
                    if (yield_flag != 0) {
                        task_sleep(1);
                    }
                }
            }
            sndPushGroup(RE2_PTR(void, g_snd_musyx_proj_ptr), val, RE2_PTR(void, g_snd_musyx_samp_rom_addr), RE2_PTR(void, g_snd_musyx_sdir_ptr), RE2_PTR(void, g_snd_musyx_pool_ptr));
        }
        if (saved != 0) {
            os_enable_interrupts(saved);
            if (yield_flag != 0) {
                task_sleep(1);
            }
        }
        return g_sebank_group_stack_top;
    }
    return 0;
}

void se_bank_update_3d_listener(s32 *pos_vec, s32 *dir_vec) {
    f32 inv_len;
    s32 dx;
    s32 dy;
    s32 dz;

    g_snd_listener_pos.x = (f32) pos_vec[0];
    g_snd_listener_pos.y = (f32) pos_vec[1];
    g_snd_listener_pos.z = (f32) pos_vec[2];
    g_snd_listener_dir.x = (f32) dir_vec[0];
    g_snd_listener_dir.y = (f32) dir_vec[1];
    g_snd_listener_dir.z = (f32) dir_vec[2];
    dx = dir_vec[0] - pos_vec[0];
    dy = dir_vec[1] - pos_vec[1];
    dz = dir_vec[2] - pos_vec[2];
    inv_len = (f32)(1.0 / (f64)(f32)gte_sqrt_u32((dx * dx) + (dy * dy) + (dz * dz)));
    g_snd_listener_heading.x = inv_len * (f32)dx;
    g_snd_listener_heading.y = inv_len * (f32)dy;
    g_snd_listener_heading.z = inv_len * (f32)dz;
    sndUpdateListener(&g_sebank_3d_listener, &g_snd_listener_pos, &g_snd_listener_dir, &g_snd_listener_heading, &k_snd_listener_up_vec, SEBANK_LISTENER_MAX_VOL);
}
