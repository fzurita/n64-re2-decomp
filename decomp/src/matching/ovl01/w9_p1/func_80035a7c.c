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
    u32 flags;
    u8 pad4[0x228];
    void *f22C;
    void *f230;
} EntObj;

typedef struct {
    u8 pad0[0x60];
    u8 *f60;
} RoomObj;

typedef struct {
    u8 pad0[0x1827C];
    RoomObj *f1827C;
    u8 pad18280[0x17DC];
    u32 f19A5C;
    u8 pad19A60[0x24C];
    void *f19CAC;
    void *f19CB0;
    u8 pad19CB4[0x84];
    EntObj *f19D38[32];
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

typedef struct {
    s32 a;
    s32 b;
} Pair8;

void func_80035a7c(void) {
    u8 *base = D_800c76b0.f1827C->f60;

    if (base != NULL) {
        Pair8 *tbl = (Pair8 *)(base + *(s32 *)base);
        u8 cnt = base[7];
        u8 idx = 0;
        do {
            u32 *entry = (u32 *)(base + tbl->a);
            u32 mask = *entry;

            if (D_800c76b0.f19A5C & 0x02000000) {
                if (mask & 0x80000000U) {
                    D_800c76b0.f19CAC = entry + 1;
                    D_800c76b0.f19CB0 = base + tbl->b;
                }
            } else {
                if (mask & 1) {
                    D_800c76b0.f19CAC = entry + 1;
                    D_800c76b0.f19CB0 = base + tbl->b;
                }
            }
            mask >>= 1;
            while (mask != 0) {
                if (mask & 1) {
                    if (D_800c76b0.f19D38[idx + 1]->flags & 1) {
                        D_800c76b0.f19D38[idx + 1]->f22C = entry + 1;
                        D_800c76b0.f19D38[idx + 1]->f230 = base + tbl->b;
                    }
                }
                mask >>= 1;
                idx++;
            }
            tbl++;
            idx = 0;
        } while (--cnt != 0);
    }
}
