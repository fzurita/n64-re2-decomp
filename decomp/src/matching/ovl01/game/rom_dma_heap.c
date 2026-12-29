/* Merged Pure-C TU: ovl01/game/ovl01_mod_101 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct MemBlock {
    u16 flags;
    u16 tag;
    u32 size;
} MemBlock;
typedef struct S88498Block {
    u16 flags;
    u16 pad;
    s32 size;
} S88498Block;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
} S885c0Ent;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    S885c0Ent *f08;
} S885c0Glob;
typedef struct {
    u8 f0;
    u8 pad1[0xB];
    void *fC;
} S_8012bcb0;
typedef struct {
    u8 f0;
    u8 pad1;
    s16 f2;
    s16 f4;
    u16 pad6;
    s32 f8;
    s32 fc;
} Unk88724;

extern void *D_800c7638;
extern s32 D_8012bac0;
extern s32 D_8012bd30;
extern s32 D_8013a350;
extern s32 D_8012bcf8;
extern s32 D_8012bd10;
extern s32 D_8012bd48;
extern s32 D_8012baf0;
extern s32 D_8012baf4;
extern s32 D_8012baf8;
extern s32 D_8012bafc;
extern s32 D_800c4ea0;
extern s32 D_8012bb00;
extern s32 D_8012bcc0;
extern s32 D_8012bcd8;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void *arena_alloc_top_down(s32);
extern void func_800b1fc0(void *);
extern s32 func_8000bd80(void *, s32, s32, s32, s32, s32, void *);
extern void func_80006d30(void *, void *, s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_80007320(s32, s32);
extern void func_8000efa0(s32, s32);
extern void func_80011390(void);
extern s32 func_80006d60();
extern s32 func_8000be60();
extern s32 func_8000db90();

s32 romdma_to_cart_kseg1(s32 arg0) {
    return (arg0 & 0x0FFFFFFF) | 0xB0000000;
}

void *romheap_alloc_tagged(u32 size, u16 tag) {
    extern MemBlock *D_8012bae0;

    void *ret = NULL;
    s32 mask;
    MemBlock *cur;
    MemBlock *best;

    if (size != 0) {
        mask = os_disable_interrupts();
        size = (size + 0xF) & ~0xFU;
        cur = D_8012bae0;
        best = (MemBlock *)ret;
        while (!(cur->flags & 8)) {
            if ((cur->flags & 1) && (cur->size >= size)) {
                best = cur;
            }
            cur = (MemBlock *)((u8 *)cur + cur->size + 0x10);
        }
        if (best != NULL) {
            ret = (u8 *)best + 0x10;
            best->flags = 2;
            best->tag = tag;
            if (size != best->size && (best->size - size) >= 0x20) {
                cur = (MemBlock *)((u8 *)ret + size);
                cur->flags = 1;
                cur->size = best->size - size - 0x10;
                best->size = size;
            }
        } else {
            os_enable_interrupts(mask);
            RE2_BREAK(1, 7);
        }
        os_enable_interrupts(mask);
    }
    return ret;
}

void romheap_free_block(S88498Block *arg0) {
    extern S88498Block *D_8012bae0;

    S88498Block *cur;
    S88498Block *prev;
    S88498Block *next;

    cur = D_8012bae0;
    prev = NULL;
    while (!(cur->flags & 8)) {
        next = (S88498Block *)((u8 *)cur + cur->size + 0x10);
        if ((cur->flags & 2) && (arg0 == cur)) {
            cur->flags = 1;
            if (next->flags & 1) {
                cur->size += next->size + 0x10;
            }
            if ((prev != NULL) && (prev->flags & 1)) {
                prev->size += cur->size + 0x10;
            }
            break;
        }
        prev = cur;
        cur = next;
    }
}

void romheap_init_region(s32 arg0, s32 arg1) {
    extern s32 D_8012bae0;

    void *temp_a0;

    D_8012bae0 = arg0;
    (*(s16 *)(arg0)) = 1;
    (*(s16 *)((s8 *)(arg0) + (2))) = 0;
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (arg1 - 0x20);
    temp_a0 = arg0 + arg1;
    (*(s16 *)((s8 *)(temp_a0) + (-0x10))) = 8;
    (*(s16 *)((s8 *)(temp_a0) + (-0xE))) = 0;
    (*(s32 *)((s8 *)(temp_a0) + (-0xC))) = 0;
}

void romheap_init_audio_pool(void) {
    void **p = &D_800c7638;
    void *t = arena_alloc_top_down(0x50000);
    *p = t;
    romheap_init_region(t, 0x50000);
    func_800b1fc0(&D_8012bac0);
}

u8 romdma_submit_next_batch_entry(void) {
    extern S885c0Glob D_8012bcb0;

    S885c0Glob *g = &D_8012bcb0;
    u16 idx;
    S885c0Ent *e;

    if (g->f04 < g->f02) {
        idx = ++g->f04;
        e = (S885c0Ent *)(idx * sizeof(S885c0Ent) + (u32)g->f08) - 1;
        func_8000bd80(&D_8013a350, 0, 0, e->f04, e->f08, ((S885c0Ent *)(g->f04 * sizeof(S885c0Ent) + (u32)g->f08) - 1)->f00, &D_8012bd30);
        return 1;
    }
    return 0;
}

void romdma_thread_main(void) {
    extern void func_8000c9e0(void *, s32, s32);
    extern S_8012bcb0 D_8012bcb0;

    func_80006d30(&D_8012bcf8, &D_8012bd10, 8);
    func_80006d30(&D_8012bd30, &D_8012bd48, 0xA);
    D_8012bcb0.f0 = 0;
    while (1) {
        func_8000c9e0(&D_8012bd30, 0, 1);
        if (D_8012bcb0.f0 != 0) {
            if (!romdma_submit_next_batch_entry()) {
                D_8012bcb0.f0 = 0;
                func_8000cb60(D_8012bcb0.fC, 0, 1);
            }
        } else {
            func_8000cb60(&D_8012bcf8, 0, 1);
        }
    }
}

s32 romdma_start_batch_async(s32 arg0, s32 arg1, s32 arg2) {
    extern Unk88724 D_8012bcb0;

    if (arg1 != 0) {
        D_8012bcb0.f8 = arg0;
        D_8012bcb0.f2 = arg1;
        D_8012bcb0.fc = arg2;
        D_8012bcb0.f4 = 0;
        D_8012bcb0.f0 = 1;
        romdma_submit_next_batch_entry();
    }
    return 1;
}

void romdma_read_sync(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_8000c9e0(void *, s32, s32);

    s32 sp20[6];
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s1;
    u32 var_s0;

    temp_v0 = os_disable_interrupts();
    temp_a1 = D_8012baf8 + 1;
    D_8012baf8 = temp_a1;
    if (D_8012bafc < temp_a1) {
        D_8012bafc = temp_a1;
    }
    os_enable_interrupts(temp_v0);
    func_8000efa0(arg0, arg2);
    var_s1 = 0;
    if (D_8012baf0 != 0) {
        do {
            var_s0 = arg2 - var_s1;
            if ((u32) D_8012baf4 < var_s0) {
                var_s0 = (u32) D_8012baf4;
            }
            func_8000bd80(sp20, 0, 0, arg1 + var_s1, arg0 + var_s1, (s32) var_s0, &D_8012bd30);
            func_8000c9e0(&D_8012bcf8, 0, 1);
            var_s1 += var_s0;
        } while (var_s1 != arg2);
    } else {
        func_8000bd80(sp20, 0, 0, arg1, arg0, arg2, &D_8012bd30);
        func_8000c9e0(&D_8012bcf8, 0, 1);
    }
    func_80007320(arg0, arg2);
    func_80011390();
    temp_a0 = os_disable_interrupts();
    D_8012baf8 -= 1;
    os_enable_interrupts(temp_a0);
}

void romdma_read_sync_swapped_args(s32 arg0, s32 arg1, s32 arg2) {
    romdma_read_sync(arg1, arg0, arg2);
}

void romdma_start_manager_thread(void) {
    func_8000be60(0x96, &D_8012bcc0, &D_8012bcd8, 8);
    func_80006d60(&D_8012bb00, 9, &romdma_thread_main, 0, &D_800c4ea0, 0x3C);
    func_8000db90(&D_8012bb00);
}
