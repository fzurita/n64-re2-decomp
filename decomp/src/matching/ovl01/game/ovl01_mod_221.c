/* Merged Pure-C TU: ovl01/game/ovl01_mod_228 (6 TUs, profile=gcc281_o2_asn64) */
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

extern void *D_800c7638;
extern s32 D_8012bac0;
extern S885c0Glob D_8012bcb0;
extern s32 D_8012bd30;
extern s32 D_8013a350;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void *func_8008af80(s32);
extern void func_800b1fc0(void *);
extern s32 func_8000bd80(void *, s32, s32, s32, s32, s32, void *);

s32 func_80088370(s32 arg0) {
    return (arg0 & 0x0FFFFFFF) | 0xB0000000;
}

void *func_80088388(u32 size, u16 tag) {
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

void func_80088498(S88498Block *arg0) {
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

void func_80088548(s32 arg0, s32 arg1) {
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

void func_8008857c(void) {
    void **p = &D_800c7638;
    void *t = func_8008af80(0x50000);
    *p = t;
    func_80088548(t, 0x50000);
    func_800b1fc0(&D_8012bac0);
}

s32 func_800885c0(void) {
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
