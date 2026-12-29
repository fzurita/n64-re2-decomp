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
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    s8 n[3];
    u8 padF;
} Vtx4a5bc;

typedef struct {
    Vtx4a5bc *src;
    u8 pad4[8];
    s16 vtx_idx;
    s16 count;
} Entry4a5bc;

typedef struct {
    s32 cnt;
    u32 pad4;
    Entry4a5bc *entries;
} Hdr4a5bc;

typedef struct {
    u8 pad0[0x48];
    Vtx4a5bc *f48;
} ObjA4a5bc;

typedef struct {
    u8 pad0[0xC8];
    Hdr4a5bc *fC8;
    u8 padCC[0x6C];
    u16 f138;
} ObjB4a5bc;

extern s16 D_800f9e40[2][30];

void func_8004a5bc(ObjA4a5bc *arg0, ObjB4a5bc *arg1) {
    Hdr4a5bc *hdr = arg1->fC8;
    Vtx4a5bc *dst_base = arg0->f48;
    Entry4a5bc *entry = hdr->entries;
    s32 scale;
    s32 cnt;
    s32 delta[3];

    if (dst_base == NULL || entry == NULL) {
        if (entry != NULL) {
            hdr->entries = NULL;
        }
        return;
    }
    {
        u16 idx = arg1->f138;
        s32 col = idx & 0x7FFF;
        s32 row = idx >> 15;
        scale = D_800f9e40[row][col];
    }
    cnt = hdr->cnt;
    for (;;) {
        Vtx4a5bc *src;
        Vtx4a5bc *dst;
        s32 n;
        if (--cnt == -1) {
            break;
        }
        src = entry->src;
        n = entry->count;
        dst = &dst_base[entry->vtx_idx];
        for (;;) {
            if (n == 0) {
                goto inner_done;
            }
            n -= 3;
            delta[0] = (src->n[0] * scale) >> 6;
            delta[1] = (src->n[1] * scale) >> 6;
            delta[2] = (src->n[2] * scale) >> 6;

            *(u32 *)&dst->ob[2] = *(u32 *)&src->ob[2];
            dst->ob[0] = src->ob[0] + delta[0];
            dst->ob[1] = src->ob[1] + delta[1];
            dst->ob[2] = src->ob[2] + delta[2];
            dst->flag = src->flag;
            dst++;
            src++;

            *(u32 *)&dst->ob[2] = *(u32 *)&src->ob[2];
            dst->ob[0] = src->ob[0] + delta[0];
            dst->ob[1] = src->ob[1] + delta[1];
            dst->ob[2] = src->ob[2] + delta[2];
            dst->flag = src->flag;
            dst++;
            src++;

            *(u32 *)&dst->ob[2] = *(u32 *)&src->ob[2];
            dst->ob[0] = src->ob[0] + delta[0];
            dst->ob[1] = src->ob[1] + delta[1];
            dst->ob[2] = src->ob[2] + delta[2];
            dst->flag = src->flag;
            dst++;
            src++;
        }
        inner_done:
        entry++;
    }
}
