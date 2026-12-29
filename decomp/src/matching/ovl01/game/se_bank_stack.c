/* Merged Pure-C TU: ovl01/game/ovl01_mod_152 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    u8 pad29;
    SeBankSampleDesc info;
} SeBankSampleSlot;
typedef struct {
    u16 group_id;
    u16 priority_id;
} SeBankGroupEntry;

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
extern f32 g_snd_listener_pos;
extern f32 g_snd_listener_dir;
extern f32 g_snd_listener_heading;
extern s32 k_snd_listener_up_vec;
extern s32 g_sebank_3d_listener;

extern void sndMasterVolume(s32, s32, s32, s32);
extern u32 rom_archive_load_entry(u32, u32, s32, void *);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void task_sleep(s32);
extern void sndPushGroup(s32, u16, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern f32 sndUpdateListener(void *, void *, void *, void *, void *, s32);

void se_bank_apply_master_volume(u16 arg0) {
    if (arg0 != 0) {
        g_snd_se_master_vol_shadow = g_snd_se_master_vol;
    }
    sndMasterVolume(((s32)(g_snd_se_master_vol * g_snd_master_vol_lr) >> 7) & 0xFF, 0, 0, 1);
    sndMasterVolume(((s32)(g_snd_bgm_master_vol * g_snd_master_vol_lr) >> 7) & 0xFF, 0, 1, 0);
}

s32 se_bank_load_sample_slot(SeBankSampleDesc arg0, u32 arg1) {
    s32 j = 0;
    s32 i = 0;
    u32 cur = arg1;

    while (g_bgmseq_slots[i].used != 0) {
        if (i >= 15) {
            break;
        }
        i++;
    }
    if (i == 15) {
        while (1) {
        }
    }
    g_bgmseq_slots[i].used = 1;
    g_bgmseq_slots[i].info = arg0;
    for (; j < 4; j++) {
        if (arg1 & 0xF) {
            arg1 = (arg1 + 15) & ~0xF;
        }
        if (arg0.entry_ids[j] != 0xFFFF) {
            cur += rom_archive_load_entry(arg0.rom_ids[j], arg1, 0, &k_tag_song);
            g_bgmseq_slots[i].ptrs[j] = arg1;
            arg1 = cur;
        } else {
            g_bgmseq_slots[i].ptrs[j] = 0;
        }
    }
    return i;
}

u16 se_bank_push_group(u16 arg0, u16 arg1, u16 arg2) {
    extern void sndPopGroup(void);

    SeBankGroupEntry stack[10];
    s32 saved = 0;

    if (arg1 < 4) {
        u16 count = 0;
        while (g_sebank_group_stack_top != 0) {
            u16 id;
            if (g_sebank_group_stack[g_sebank_group_stack_top - 1].priority_id < 4) {
                break;
            }
            g_sebank_group_stack_top--;
            stack[count].group_id = g_sebank_group_stack[g_sebank_group_stack_top].group_id;
            id = g_sebank_group_stack[g_sebank_group_stack_top].priority_id;
            stack[count].priority_id = id;
            if (id < 4 && saved == 0) {
                if (arg2 != 0) {
                    task_sleep(1);
                }
                saved = os_disable_interrupts();
            }
            count++;
            sndPopGroup();
        }
        g_sebank_group_stack[g_sebank_group_stack_top].group_id = arg0;
        g_sebank_group_stack[g_sebank_group_stack_top].priority_id = arg1;
        g_sebank_group_stack_top++;
        sndPushGroup(g_snd_musyx_proj_ptr, arg0, g_snd_musyx_samp_rom_addr, g_snd_musyx_sdir_ptr, g_snd_musyx_pool_ptr);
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
                arg0 = tmp;
            }
            id = src->priority_id;
            g_sebank_group_stack_top++;
            dst->priority_id = id;
            if (id >= 4) {
                if (saved != 0) {
                    os_enable_interrupts(saved);
                    saved = 0;
                    if (arg2 != 0) {
                        task_sleep(1);
                    }
                }
            }
            sndPushGroup(g_snd_musyx_proj_ptr, arg0, g_snd_musyx_samp_rom_addr, g_snd_musyx_sdir_ptr, g_snd_musyx_pool_ptr);
        }
        if (saved != 0) {
            os_enable_interrupts(saved);
            if (arg2 != 0) {
                task_sleep(1);
            }
        }
    } else if (g_sebank_group_stack_top < 10) {
        g_sebank_group_stack[g_sebank_group_stack_top].group_id = arg0;
        g_sebank_group_stack[g_sebank_group_stack_top].priority_id = arg1;
        g_sebank_group_stack_top++;
        sndPushGroup(g_snd_musyx_proj_ptr, arg0, g_snd_musyx_samp_rom_addr, g_snd_musyx_sdir_ptr, g_snd_musyx_pool_ptr);
        return g_sebank_group_stack_top;
    } else {
        return 0;
    }
}

void se_bank_pop_all_groups(void) {
    extern s32 sndPopGroup();

    if (g_sebank_group_stack_top != 0) {
        do {
            g_sebank_group_stack_top -= 1;
            sndPopGroup();
        } while (g_sebank_group_stack_top != 0);
    }
}

u16 se_bank_remove_group(u16 arg0, u16 arg1) {
    extern void sndPopGroup(void);

    SeBankGroupEntry stack[10];
    s32 saved = 0;
    u16 count = 0;

    if (g_sebank_group_stack_top != 0) {
        while (g_sebank_group_stack_top != 0) {
            u16 id;
            if (g_sebank_group_stack[g_sebank_group_stack_top - 1].priority_id == arg0) {
                break;
            }
            g_sebank_group_stack_top--;
            stack[count].group_id = g_sebank_group_stack[g_sebank_group_stack_top].group_id;
            id = g_sebank_group_stack[g_sebank_group_stack_top].priority_id;
            stack[count].priority_id = id;
            if (id < 4 && saved == 0) {
                if (arg1 != 0) {
                    task_sleep(1);
                }
                saved = os_disable_interrupts();
            }
            count++;
            sndPopGroup();
        }
        if (g_sebank_group_stack_top != 0) {
            if (g_sebank_group_stack[g_sebank_group_stack_top - 1].priority_id == arg0) {
                sndPopGroup();
                g_sebank_group_stack_top--;
            }
        }
        if (g_sebank_group_stack_top == 0xFFFF) {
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
                    if (arg1 != 0) {
                        task_sleep(1);
                    }
                }
            }
            sndPushGroup(g_snd_musyx_proj_ptr, val, g_snd_musyx_samp_rom_addr, g_snd_musyx_sdir_ptr, g_snd_musyx_pool_ptr);
        }
        if (saved != 0) {
            os_enable_interrupts(saved);
            if (arg1 != 0) {
                task_sleep(1);
            }
        }
        return g_sebank_group_stack_top;
    }
    return 0;
}

f32 se_bank_update_3d_listener(s32 *arg0, s32 *arg1) {
    f32 temp_f2;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;

    (*(f32 *)(&g_snd_listener_pos)) = (f32) arg0[0];
    (*(f32 *)((s8 *)(&g_snd_listener_pos) + 4)) = (f32) arg0[1];
    (*(f32 *)((s8 *)(&g_snd_listener_pos) + 8)) = (f32) arg0[2];
    (*(f32 *)(&g_snd_listener_dir)) = (f32) arg1[0];
    (*(f32 *)((s8 *)(&g_snd_listener_dir) + 4)) = (f32) arg1[1];
    (*(f32 *)((s8 *)(&g_snd_listener_dir) + 8)) = (f32) arg1[2];
    temp_s0 = arg1[0] - arg0[0];
    temp_s1 = arg1[1] - arg0[1];
    temp_s2 = arg1[2] - arg0[2];
    temp_f2 = (f32)(1.0 / (f64)(f32)gte_sqrt_u32((temp_s0 * temp_s0) + (temp_s1 * temp_s1) + (temp_s2 * temp_s2)));
    (*(f32 *)(&g_snd_listener_heading)) = temp_f2 * (f32)temp_s0;
    (*(f32 *)((s8 *)(&g_snd_listener_heading) + 4)) = temp_f2 * (f32)temp_s1;
    (*(f32 *)((s8 *)(&g_snd_listener_heading) + 8)) = temp_f2 * (f32)temp_s2;
    return sndUpdateListener(&g_sebank_3d_listener, &g_snd_listener_pos, &g_snd_listener_dir, &g_snd_listener_heading, &k_snd_listener_up_vec, 0x7F);
}
