typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
} S_sub;

typedef struct {
    s32 count;
    S_sub *p4;
    S_sub *p8;
    void *pC;
} S_entry;

typedef struct {
    s16 ver;
    s16 flag;
    s32 count;
    S_entry *entries;
    void *pC;
    void **p10;
    s32 n14;
} S_hdr;

void func_800824b8(S_hdr *arg0) {
    S_entry *ent;
    S_sub *sub;
    void **pp;
    s32 i, j;

    if (arg0->flag == 0) {
        arg0->entries = (S_entry *)((u8 *)arg0 + (u32)arg0->entries);
        if (arg0->ver >= 0x12D) {
            arg0->pC = arg0->pC ? ((u8 *)arg0 + (u32)arg0->pC) : NULL;
            arg0->p10 = arg0->p10 ? (void **)((u8 *)arg0 + (u32)arg0->p10) : NULL;
            pp = arg0->p10;
            i = arg0->n14;
            if (pp != NULL) {
                while (--i != -1) {
                    *pp = (u8 *)arg0 + (u32)*pp;
                    pp++;
                }
            }
        }
        ent = arg0->entries;
        i = arg0->count;
        for (;;) {
            i--;
            if (i == -1) {
                goto done;
            }
            if (arg0->ver >= 0x140) {
                ent->pC = ent->pC ? ((u8 *)arg0 + (u32)ent->pC) : NULL;
            }
            ent->p4 = (S_sub *)((u8 *)arg0 + (u32)ent->p4);
            sub = ent->p4;
            j = ent->count;
            while (--j != -1) {
                sub->f0 = sub->f0 ? ((u8 *)arg0 + (u32)sub->f0) : NULL;
                sub->f4 = sub->f4 ? ((u8 *)arg0 + (u32)sub->f4) : NULL;
                sub->f8 = sub->f8 ? ((u8 *)arg0 + (u32)sub->f8) : NULL;
                sub++;
            }
            if (ent->p8 != NULL) {
                ent->p8 = (S_sub *)((u8 *)arg0 + (u32)ent->p8);
                sub = ent->p8;
                j = ent->count;
                while (--j != -1) {
                    sub->f0 = sub->f0 ? ((u8 *)arg0 + (u32)sub->f0) : NULL;
                    sub->f4 = sub->f4 ? ((u8 *)arg0 + (u32)sub->f4) : NULL;
                    sub->f8 = sub->f8 ? ((u8 *)arg0 + (u32)sub->f8) : NULL;
                    sub++;
                }
            }
            ent++;
        }
    }
    return;
done:
    arg0->flag = 1;
}
