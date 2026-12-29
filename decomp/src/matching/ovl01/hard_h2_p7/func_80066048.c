typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[0xA];
} Vtx10;

typedef struct {
    Vtx10 *vtx;
    u8 pad[0xC];
} Item10;

typedef struct {
    s32 count;
    Item10 *items;
    s32 f08;
    u32 *f0C;
} SubC8;

typedef struct {
    u8 pad[0xC8];
    SubC8 *fC8;
} Obj66048;

typedef struct {
    u16 cnt;
    u16 unk;
} GrpHdr;

void func_80066048(Obj66048 *arg0, s16 *arg1, s32 arg2, s32 arg3) {
    Vtx10 *ptrs[10];
    SubC8 *sub;
    u32 *hdr;
    u16 *p;
    GrpHdr *gp;
    Item10 *it;
    s32 i;
    Vtx10 *dst;

    sub = arg0->fC8;
    hdr = sub->f0C;
    if (hdr == 0) {
        return;
    }

    p = (u16 *)hdr;
    gp = (GrpHdr *)hdr;
    it = sub->items;
    for (i = 0; i < sub->count; i++) {
        ptrs[i] = it->vtx;
        it++;
    }
    for (; i < 10; i++) {
        ptrs[i] = 0;
    }

    i = *(u32 *)gp;
    gp++;
    {
        s32 off = (i * 4) + 4;
        p = (u16 *)((u8 *)p + off);
    }
    do {
        s32 ax = (*arg1++) * arg3;
        s32 ay = (*arg1++) * arg3;
        s32 az = (*arg1++) * arg3;
        u16 n = gp->cnt;
        gp++;

        if (n != 0) {
            u16 a = *p++;
            u16 b = *p++;
            dst = &ptrs[a][b];
            dst->x = (dst->x * arg2 + ax) >> 12;
            dst->y = (dst->y * arg2 + ay) >> 12;
            dst->z = (dst->z * arg2 + az) >> 12;
            n--;
        }
        while (1) {
            u16 a;
            u16 b;
            Vtx10 *d2;
            if (n == 0) {
                break;
            }
            a = *p++;
            b = *p++;
            d2 = &ptrs[a][b];
            d2->x = dst->x;
            d2->y = dst->y;
            d2->z = dst->z;
            n--;
        }
    } while (--i != 0);
}
