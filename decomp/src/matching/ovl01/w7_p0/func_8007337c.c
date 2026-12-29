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
typedef struct { u8 f0, f1, f2, f3; u8 pad4[0x14]; s32 f18; } Entry_bc34;
typedef struct { Entry_bc34 entries[30]; u8 pad348[2]; u8 count; } Table_bc34;
typedef struct { u8 pad0[0x1C]; u8 *f1C; u8 pad20[0x134]; s32 f154; } Obj_7337c;
extern Table_bc34 D_8010bc34;
extern s32 D_80115280;
s32 func_8007337c(Obj_7337c *arg0) {
    u32 i;
    u32 cnt = D_8010bc34.count;
    Entry_bc34 *p;
    for (i = 0; i < cnt; i++) {
        p = &D_8010bc34.entries[i];
        if (p->f18 == arg0->f154) {
            goto found;
        }
    }
    goto done;
found:
    {
        u8 *src = arg0->f1C;
        p->f0 = (p->f0 & 0xC0) | src[1];
        p->f1 = src[2];
        p->f2 = src[3];
        p->f3 = src[4];
    }
done:
    D_80115280 = 1;
    arg0->f1C += 5;
    return 1;
}