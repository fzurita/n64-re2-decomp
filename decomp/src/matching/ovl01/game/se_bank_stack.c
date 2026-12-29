/* Merged Pure-C TU: ovl01/game/ovl01_mod_152 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 f0;
    u16 a[4];
    u16 b[4];
} Arg75140;
typedef struct {
    u8 pad0[0x14];
    u32 ptrs[4];
    u8 pad24[4];
    s8 used;
    u8 pad29;
    Arg75140 info;
} Slot75140;
typedef struct {
    u16 f0;
    u16 f2;
} Pair4;

extern u8 D_80119e73;
extern u8 D_80119e74;
extern u16 D_80119e7c;
extern u8 D_8011a28f;
extern s32 D_800b99f0;
extern Slot75140 D_8011a37c[15];
extern s32 D_8011a700;
extern s32 D_8011a704;
extern s32 D_8011a708;
extern s32 D_8011a70c;
extern Pair4 D_8013a140[];
extern u16 D_8013a168;
extern f32 D_80119d88;
extern f32 D_80119d94;
extern f32 D_80119da0;
extern s32 D_80119dac;
extern s32 D_8013a170;

extern void func_800b2098(s32, s32, s32, s32);
extern u32 rom_archive_load_entry(u32, u32, s32, void *);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void task_sleep(s32);
extern void func_800a86a0(s32, u16, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern f32 func_800aa6b8(void *, void *, void *, void *, void *, s32);

void se_bank_apply_master_volume(u16 arg0) {
    if (arg0 != 0) {
        D_8011a28f = D_80119e73;
    }
    func_800b2098(((s32)(D_80119e73 * D_80119e7c) >> 7) & 0xFF, 0, 0, 1);
    func_800b2098(((s32)(D_80119e74 * D_80119e7c) >> 7) & 0xFF, 0, 1, 0);
}

s32 se_bank_load_sample_slot(Arg75140 arg0, u32 arg1) {
    s32 j = 0;
    s32 i = 0;
    u32 cur = arg1;

    while (D_8011a37c[i].used != 0) {
        if (i >= 15) {
            break;
        }
        i++;
    }
    if (i == 15) {
        while (1) {
        }
    }
    D_8011a37c[i].used = 1;
    D_8011a37c[i].info = arg0;
    for (; j < 4; j++) {
        if (arg1 & 0xF) {
            arg1 = (arg1 + 15) & ~0xF;
        }
        if (arg0.a[j] != 0xFFFF) {
            cur += rom_archive_load_entry(arg0.b[j], arg1, 0, &D_800b99f0);
            D_8011a37c[i].ptrs[j] = arg1;
            arg1 = cur;
        } else {
            D_8011a37c[i].ptrs[j] = 0;
        }
    }
    return i;
}

u16 se_bank_push_group(u16 arg0, u16 arg1, u16 arg2) {
    extern void func_800a8a04(void);

    Pair4 stack[10];
    s32 saved = 0;

    if (arg1 < 4) {
        u16 count = 0;
        while (D_8013a168 != 0) {
            u16 id;
            if (D_8013a140[D_8013a168 - 1].f2 < 4) {
                break;
            }
            D_8013a168--;
            stack[count].f0 = D_8013a140[D_8013a168].f0;
            id = D_8013a140[D_8013a168].f2;
            stack[count].f2 = id;
            if (id < 4 && saved == 0) {
                if (arg2 != 0) {
                    task_sleep(1);
                }
                saved = os_disable_interrupts();
            }
            count++;
            func_800a8a04();
        }
        D_8013a140[D_8013a168].f0 = arg0;
        D_8013a140[D_8013a168].f2 = arg1;
        D_8013a168++;
        func_800a86a0(D_8011a700, arg0, D_8011a704, D_8011a708, D_8011a70c);
        while (count != 0) {
            Pair4 *src;
            Pair4 *dst;
            u16 id;
            count--;
            {
                u16 tmp;
                src = &stack[count];
                tmp = src->f0;
                dst = &D_8013a140[D_8013a168];
                dst->f0 = tmp;
                arg0 = tmp;
            }
            id = src->f2;
            D_8013a168++;
            dst->f2 = id;
            if (id >= 4) {
                if (saved != 0) {
                    os_enable_interrupts(saved);
                    saved = 0;
                    if (arg2 != 0) {
                        task_sleep(1);
                    }
                }
            }
            func_800a86a0(D_8011a700, arg0, D_8011a704, D_8011a708, D_8011a70c);
        }
        if (saved != 0) {
            os_enable_interrupts(saved);
            if (arg2 != 0) {
                task_sleep(1);
            }
        }
    } else if (D_8013a168 < 10) {
        D_8013a140[D_8013a168].f0 = arg0;
        D_8013a140[D_8013a168].f2 = arg1;
        D_8013a168++;
        func_800a86a0(D_8011a700, arg0, D_8011a704, D_8011a708, D_8011a70c);
        return D_8013a168;
    } else {
        return 0;
    }
}

void se_bank_pop_all_groups(void) {
    extern s32 func_800a8a04();

    if (D_8013a168 != 0) {
        do {
            D_8013a168 -= 1;
            func_800a8a04();
        } while (D_8013a168 != 0);
    }
}

u16 se_bank_remove_group(u16 arg0, u16 arg1) {
    extern void func_800a8a04(void);

    Pair4 stack[10];
    s32 saved = 0;
    u16 count = 0;

    if (D_8013a168 != 0) {
        while (D_8013a168 != 0) {
            u16 id;
            if (D_8013a140[D_8013a168 - 1].f2 == arg0) {
                break;
            }
            D_8013a168--;
            stack[count].f0 = D_8013a140[D_8013a168].f0;
            id = D_8013a140[D_8013a168].f2;
            stack[count].f2 = id;
            if (id < 4 && saved == 0) {
                if (arg1 != 0) {
                    task_sleep(1);
                }
                saved = os_disable_interrupts();
            }
            count++;
            func_800a8a04();
        }
        if (D_8013a168 != 0) {
            if (D_8013a140[D_8013a168 - 1].f2 == arg0) {
                func_800a8a04();
                D_8013a168--;
            }
        }
        if (D_8013a168 == 0xFFFF) {
            D_8013a168 = 0;
        }
        while (count != 0) {
            Pair4 *src;
            Pair4 *dst;
            u16 val;
            u16 id;
            count--;
            dst = &D_8013a140[D_8013a168];
            src = &stack[count];
            val = dst->f0 = src->f0;
            id = src->f2;
            D_8013a168++;
            dst->f2 = id;
            if (id >= 4) {
                if (saved != 0) {
                    os_enable_interrupts(saved);
                    saved = 0;
                    if (arg1 != 0) {
                        task_sleep(1);
                    }
                }
            }
            func_800a86a0(D_8011a700, val, D_8011a704, D_8011a708, D_8011a70c);
        }
        if (saved != 0) {
            os_enable_interrupts(saved);
            if (arg1 != 0) {
                task_sleep(1);
            }
        }
        return D_8013a168;
    }
    return 0;
}

f32 se_bank_update_3d_listener(s32 *arg0, s32 *arg1) {
    f32 temp_f2;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;

    (*(f32 *)(&D_80119d88)) = (f32) arg0[0];
    (*(f32 *)((s8 *)(&D_80119d88) + 4)) = (f32) arg0[1];
    (*(f32 *)((s8 *)(&D_80119d88) + 8)) = (f32) arg0[2];
    (*(f32 *)(&D_80119d94)) = (f32) arg1[0];
    (*(f32 *)((s8 *)(&D_80119d94) + 4)) = (f32) arg1[1];
    (*(f32 *)((s8 *)(&D_80119d94) + 8)) = (f32) arg1[2];
    temp_s0 = arg1[0] - arg0[0];
    temp_s1 = arg1[1] - arg0[1];
    temp_s2 = arg1[2] - arg0[2];
    temp_f2 = (f32)(1.0 / (f64)(f32)gte_sqrt_u32((temp_s0 * temp_s0) + (temp_s1 * temp_s1) + (temp_s2 * temp_s2)));
    (*(f32 *)(&D_80119da0)) = temp_f2 * (f32)temp_s0;
    (*(f32 *)((s8 *)(&D_80119da0) + 4)) = temp_f2 * (f32)temp_s1;
    (*(f32 *)((s8 *)(&D_80119da0) + 8)) = temp_f2 * (f32)temp_s2;
    return func_800aa6b8(&D_8013a170, &D_80119d88, &D_80119d94, &D_80119da0, &D_80119dac, 0x7F);
}
