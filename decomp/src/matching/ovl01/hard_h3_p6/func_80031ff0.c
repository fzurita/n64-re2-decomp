typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 w[8];
} Blk32;

typedef struct {
    u8 b[8];
} Blk8U;

typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    u8 f_0x8;
    u8 f_0x9;
    u8 pad_0[2];
    s8 f_0xC;
    u8 pad_0D[7];
    u16 mat[3][3];
    u8 pad_26[2];
    s32 f_0x28;
    s32 f_0x2C;
    s32 f_0x30;
    u16 f_0x34;
    u16 f_0x36;
    u16 f_0x38;
    u8 pad_2[0x2A];
    s16 f_0x64;
    s16 f_0x66;
    s16 f_0x68;
    u8 pad_3[2];
    s32 f_0x6C;
    s32 f_0x70;
    u8 pad_4[0x50];
    s32 f_0xC4;
    u8 pad_5[4];
    s32 f_0xCC;
    u8 pad_6[0x50];
    Blk32 blk120;
    Blk32 blk140;
    Blk32 blk160;
    u8 pad_7[0x20];
    u8 f_0x1A0;
    u8 f_0x1A1;
    u8 f_0x1A2;
    u8 pad_8;
    s32 f_0x1A4;
    u8 pad_9[2];
    u16 f_0x1AA;
    u8 pad_A[0xC];
    Blk32 blk1B8;
    Blk8U blk1D8;
    u8 pad_B[6];
    s8 f_0x1E6;
    u8 pad_C[5];
    s8 f_0x1EC;
    u8 pad_D[3];
    s16 f_0x1F0;
    u8 pad_E[2];
    s16 f_0x1F4;
    s16 f_0x1F6;
    u8 pad_F[0x1A];
    u16 f_0x212;
    u8 pad_10[4];
    s32 f_0x218;
    s32 f_0x21C;
    s32 f_0x220;
    s32 f_0x224;
    s32 f_0x228;
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_11[0x24];
    s32 f_0x258;
    u8 pad_12[2];
    u16 f_0x25E;
    u8 pad_13[8];
    s16 f_0x268;
    u8 f_0x26A;
    u8 f_0x26B;
    s16 f_0x26C;
    u8 pad_14;
    s8 f_0x26F;
    s16 f_0x270;
    s16 f_0x272;
    s16 f_0x274;
    s16 f_0x276;
    s16 f_0x278;
    s16 f_0x27A;
    u8 pad_15[4];
    s32 f_0x280;
    s32 f_0x284;
    u8 pad_16[0x18];
    s32 f_0x2A0;
    s32 f_0x2A4;
} Obj31;

typedef struct {
    u8 pad0[0x18284];
    Obj31 *f_18284;
    u8 pad1[4];
    Obj31 **f_1828C;
    u8 pad2[0x19A76 - 0x18290];
    u8 f_19A76;
    u8 pad3[0x19D38 - 0x19A77];
    Obj31 *tbl[34];
} S_800c76b0;

extern void func_800661e4(Obj31 *, s32);
extern Obj31 *func_80082674(Obj31 *, Obj31 *, void *);
extern s32 func_80088eec(Obj31 *, Obj31 *);
extern Obj31 *func_80088f1c(Obj31 *, s32, s32, s32);
extern void func_80089230(Obj31 *, Obj31 **);
extern S_800c76b0 D_800c76b0;
extern u16 D_800e9048[3][3];

Obj31 *func_80031ff0(u8 arg0) {
    S_800c76b0 *g = &D_800c76b0;
    Obj31 *found = NULL;
    Obj31 **p = g->tbl;
    Obj31 *obj;
    Obj31 *cand;
    Obj31 *tmp;
    s32 flags;
    s32 cnt;
    s32 i, j;
    u16 (*drow)[3];
    u16 (*srow)[3];

    do {
        obj = *p;
        if (obj->f_0x8 == arg0) {
            found = obj;
            if (!(obj->f_0x0 & 1)) {
                goto reuse;
            }
        }
        p++;
    } while (p != g->f_1828C);

    if (found == NULL) {
        return NULL;
    }

    p = &g->tbl[2];
    cand = *p;
    cnt = 0x20;
    flags = cand->f_0x0 & 1;
    obj = NULL;
    goto chk_slot;
next_slot:
    cnt--;
    p++;
    if (cnt == 0) {
        goto done_slot;
    }
    cand = *p;
    flags = cand->f_0x0 & 1;
chk_slot:
    if (flags != 0) {
        goto next_slot;
    }
    obj = cand;
done_slot:
    if (obj != NULL) {
        goto alloc_new;
    }
    return NULL;

reuse:
    obj->f_0x4 = 0;
    func_80089230(obj, p);
    obj->f_0x0 |= 1;
    g->f_19A76++;
    return obj;

alloc_new:
    if (p >= g->f_1828C) {
        g->f_1828C = p + 1;
    }
    tmp = g->f_18284;
    *p = tmp;
    g->f_19A76++;
    obj = tmp;
    obj->f_0x258 = found->f_0x258;
    obj->f_0x218 = found->f_0x218;
    obj->f_0x1A4 = found->f_0x1A4;
    obj->f_0x220 = found->f_0x220;
    obj->f_0x21C = found->f_0x21C;
    obj->f_0x228 = found->f_0x228;
    obj->f_0x224 = found->f_0x224;
    obj->f_0x230 = found->f_0x230;
    obj->f_0x22C = found->f_0x22C;
    obj->f_0xC4 = found->f_0xC4;
    obj->f_0x6C = 0x808080;
    obj->f_0x26B = found->f_0x26B;
    obj->f_0x1A1 = found->f_0x1A1;
    obj->f_0x1A0 = found->f_0x1A0;
    obj->f_0xCC = obj->f_0xC4 + 0x1C;
    obj->f_0x8 = found->f_0x8;
    obj->f_0x1AA = found->f_0x1AA;
    obj->f_0x1A2 = found->f_0x1A2;
    obj->f_0x25E = found->f_0x25E;
    obj->f_0x2A0 = found->f_0x2A0;
    obj->f_0x2A4 = found->f_0x2A4;
    obj->f_0x9 = found->f_0x9;
    obj->blk120 = found->blk120;
    obj->blk140 = found->blk140;
    obj->blk160 = found->blk160;
    obj->blk1B8 = found->blk1B8;
    obj->blk1D8 = found->blk1D8;
    obj->f_0x70 = found->f_0x70;
    obj->f_0x34 = found->f_0x34;
    obj->f_0x36 = found->f_0x36;
    obj->f_0x38 = found->f_0x38;
    obj->f_0x212 = found->f_0x212;
    obj->f_0x26A = found->f_0x26A;
    obj->f_0x284 = found->f_0x284;
    tmp = func_80082674(found, obj, (u8 *)obj + 0x300);
    obj->f_0x28 = found->f_0x28;
    obj->f_0x2C = found->f_0x2C;
    obj->f_0x30 = found->f_0x30;
    obj->f_0x64 = 0;
    obj->f_0x66 = 0;
    obj->f_0x68 = 0;
    drow = obj->mat;
    for (i = 2, srow = D_800e9048; i != -1; i--) {
        u16 *dp = *drow;
        u16 *sp;
        for (j = 2, sp = *srow; j != -1; j--) {
            *dp++ = *sp++;
        }
        drow++;
        srow++;
    }
    obj->f_0x0 = 1;
    obj->f_0xC = cnt;
    obj->f_0x4 = 0;
    obj->f_0x26C = 0;
    obj->f_0x26F = 0;
    obj->f_0x1F0 = 0;
    obj->f_0x1E6 = 0;
    obj->f_0x268 = 0;
    obj->f_0x278 = 0;
    obj->f_0x27A = 0x1000;
    obj->f_0x270 = 0;
    obj->f_0x272 = 0;
    obj->f_0x274 = 0;
    obj->f_0x276 = 0;
    obj->f_0x1F4 = 0;
    obj->f_0x1F6 = 0;
    obj->f_0x1EC = g->f_19A76 & 7;
    obj->f_0x2A0 = 0;
    obj->f_0x2A4 = 0;
    obj->f_0x280 = 0;
    tmp = func_80088f1c(obj, func_80088eec(obj, tmp), obj->f_0x1A4, 0);
    func_800661e4(obj, obj->f_0x258);
    g->f_18284 = tmp;
    return obj;
}
