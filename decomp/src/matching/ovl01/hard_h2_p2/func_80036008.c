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
    s16 x, y, z, pad;
} Vec16_36008;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u8 pad06[6];
    s8 f0C;
    s8 f0D;
    s8 f0E;
    s8 f0F;
} VtxSrc36008;

typedef struct {
    VtxSrc36008 *verts;
    s32 f04;
    s32 f08;
    s32 f0C;
} Part36008;

typedef struct {
    u32 count;
    Part36008 *parts;
    s32 f08;
    s32 *morph;
} Model36008;

typedef struct {
    u8 pad0[0xC8];
    Model36008 *model;
} Obj36008;

typedef struct {
    u16 f00;
    u16 count;
    Vec16_36008 *f04;
    Vec16_36008 *f08;
    Vec16_36008 *f0C;
    Vec16_36008 *f10;
    Vec16_36008 f14;
    Vec16_36008 *f1C;
    Vec16_36008 *f20;
    Vec16_36008 *f24;
    s32 f28;
    Vec16_36008 f2C;
    u16 *f34;
} Dst36008;

typedef struct {
    s16 f00;
    s16 f02;
} Pair16_36008;

Vec16_36008 *func_80036008(s32 arg0, Obj36008 *arg1, Dst36008 *arg2, Vec16_36008 *arg3) {
    VtxSrc36008 *sp[8];
    u32 cnt;
    Model36008 *mdl;
    Part36008 *p;
    u32 i;
    s32 *p1;
    s32 *p2;
    Vec16_36008 *dst;
    Vec16_36008 *off;
    u16 *idxp;

    cnt = arg2->count;
    arg2->f04 = arg3;
    arg3 += cnt;
    arg2->f08 = arg3;
    arg3 += cnt;
    arg2->f1C = arg3;
    arg3 += cnt;
    arg2->f20 = arg3;
    arg3 += cnt;
    mdl = arg1->model;
    if (mdl->morph != NULL) {
        p1 = mdl->morph;
        p2 = p1;
        p = mdl->parts;
        for (i = 0; i < mdl->count; i++) {
            sp[i] = p->verts;
            p++;
        }
        for (; i < 8; i++) {
            sp[i] = NULL;
        }
        i = *p2++;
        dst = arg3;
        off = &arg2->f14;
        idxp = arg2->f34;
        arg2->f0C = arg3;
        p1 = (s32 *)((u8 *)p1 + ((i * 4) + 4));
        i = cnt;
        arg3 += i;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = v->f00 + off->x;
            dst->y = v->f02 + off->y;
            dst->z = v->f04 + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        off = &arg2->f2C;
        arg2->f24 = arg3;
        arg3 += i;
        idxp = arg2->f34;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = v->f00 + off->x;
            dst->y = v->f02 + off->y;
            dst->z = v->f04 + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        arg2->f10 = arg3;
        arg3 += i;
        idxp = arg2->f34;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = off->x + (v->f0C * 256);
            dst->y = off->y + (v->f0D * 256);
            dst->z = off->z + (v->f0E * 256);
            dst++;
        } while (--i != 0);
    }
    return arg3;
}
