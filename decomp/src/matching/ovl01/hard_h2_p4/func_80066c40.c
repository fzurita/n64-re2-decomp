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
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 f08;
    u16 f0A;
    u32 f0C;
} ColBox;

typedef struct {
    s16 f00;
    s16 f02;
    u32 count;
} ColHdr;

typedef struct {
    u8 pad0[0x20];
    ColBox *boxes;
} RoomData;

typedef struct {
    u8 pad0[0x1827C];
    RoomData *room;
} GlobalC76B0;

typedef struct {
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0xF8];
    u16 rx;
    u16 rz;
    u8 pad130[0xC];
    s16 ox;
    s16 oz;
    u8 pad140[0x62];
    u8 floor;
} Obj66c40;

extern u32 func_800667b0(s32, s32, s32, s32);
extern void func_80066ec8(Obj66c40 *, s32, ColBox *);
extern GlobalC76B0 D_800c76b0;
extern s16 D_80139e40[];

s32 func_80066c40(Obj66c40 *arg0, s32 arg1, u32 arg2) {
    s32 px;
    s32 pz;
    ColBox *p;
    ColBox *end;
    u32 mask;
    u32 fbit;
    s32 w2;
    s32 h2;

    if (arg0->flags & 8) {
        return 0;
    }
    px = arg0->x + arg0->ox;
    pz = arg0->z + arg0->oz;
    p = D_800c76b0.room->boxes;
    end = p + ((ColHdr *)p)->count;
    mask = func_800667b0(px, pz, ((ColHdr *)p)->f00, ((ColHdr *)p)->f02);
    {
        u8 fl = arg0->floor;
        D_80139e40[0] = 0;
        w2 = arg0->rx;
        h2 = arg0->rz;
        px += w2;
        pz += h2;
        w2 <<= 1;
        h2 <<= 1;
        fbit = 1 << fl;
    }
    goto loop_cond;
loop_body:
    if ((p->f0A & mask) &&
        (u32)(px - p->x) < (u32)(p->w + w2) &&
        (u32)(pz - p->z) < (u32)(p->h + h2)) {
        u16 f08 = p->f08;
        if ((f08 & 0x4000) && !(f08 & arg2) && (p->f0C & fbit)) {
            if ((f08 & 0xF) != 10) {
                if (arg2 != 0) {
                    s32 hz = h2 >> 1;
                    func_80066ec8(arg0, hz, p);
                    px = (arg0->x + arg0->ox) + (w2 >> 1);
                    pz = (arg0->z + arg0->oz) + hz;
                }
                D_80139e40[0] |= 1;
            } else {
                D_80139e40[0] |= 4;
            }
        }
    }
loop_cond:
    if (++p != end) {
        goto loop_body;
    }
    if (((u32)arg0 << 1) & 1U) {
        mask = (u32)arg0->y;
        arg0->x = (s32)((u32)end + (u32)(end + 1) + (u32)(end + 2) + fbit + (fbit ^ 1) + mask);
    }
    return D_80139e40[0];
}
