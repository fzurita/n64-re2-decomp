/* Merged Pure-C TU: ovl01/game/ovl01_mod_185 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 type;
    u16 mask;
    u32 flags;
} Coll667D4;
typedef struct {
    u8 pad0[0x20];
    Coll667D4 *coll;
} Room667D4;
typedef struct {
    u32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[0xD0];
    u16 f200;
    u16 f202;
    u16 f204;
} Actor667D4;
typedef struct {
    u8 pad0[0x1827C];
    Room667D4 *room;
    u8 pad18280[0x8];
    Actor667D4 *actor;
    u8 pad1828C[0x172C];
    Coll667D4 *hit_list[64];
} Sys667D4;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos667D4;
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

extern s32 (*D_801126c0[])(Actor667D4 *, s32, Coll667D4 *);
extern Coll667D4 *D_80112718[1];
extern s16 D_80139e30[1];
extern Coll667D4 **D_80139e34;
extern s32 D_80139e38;
extern s32 D_80139e3c;
extern s16 D_80139e40[];

extern s32 func_800408c0(s16);
extern s32 func_80040968(s16);
extern s32 func_80040a58(s32, s32);
extern s32 func_80067578(s32 *, s32, Coll667D4 *);
extern s32 func_800679f0(s32 *, s32, Coll667D4 *);
extern s32 func_80067e6c(s32 *, s32, Coll667D4 *);
extern s32 func_800682dc(s32 *, s32, Coll667D4 *);
extern s32 func_80068e4c(s32 *, s32, Coll667D4 *);
extern s32 func_800691c0(s32 *, s32, Coll667D4 *);
extern void func_80066ec8(Obj66c40 *, s32, ColBox *);
extern s32 func_80067028();

s32 func_800667b0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return (1 << ((u32) (arg0 - arg2) >> 0x1F)) << (((u32) (arg1 - arg3) >> 0x1E) & 2);
}

s16 func_800667d4(Pos667D4 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern Sys667D4 D_800c76b0;

    Coll667D4 *p;
    Coll667D4 *end;
    Actor667D4 *actor;
    s32 px, pz;
    u32 lo_mask;
    s32 area_mask;
    Sys667D4 *sys;

    sys = &D_800c76b0;
    D_80139e34 = sys->hit_list;
    *D_80139e34 = NULL;
    px = arg0->x;
    pz = arg0->z;
    p = sys->room->coll;
    end = p + *(s32 *)&p->w;
    actor = sys->actor;
    lo_mask = arg3 & 0xFFFF;
    arg3 >>= 16;
    area_mask = func_800667b0(px, pz, p->x, p->z);
    px += arg1;
    pz += arg1;
    if (((u32)arg0 << 1) & 1U) { D_80139e30[0] = 1; }
    D_80139e30[0] = 0;

    goto loop_next;
loop_body:
        if (p->mask & area_mask) {
            if (arg1 & 1) {
                s32 ang = func_80040a58((p->z + (p->h >> 1)) - pz, (p->x + (p->w >> 1)) - px) - actor->f66;
                s16 a12 = ang & 0xFFF;
                s16 a = a12;
                u16 r1, r0;
                if ((ang & 0xC00) == 0xC00) {
                    a = 0x1000 - a12;
                } else if (ang & 0x800) {
                    a = a12 - 0x800;
                } else if (ang & 0x400) {
                    a = 0x800 - a12;
                }
                r1 = actor->f12E;
                r0 = actor->f12C;
                if (r1 < r0) {
                    arg1 = r1 + (((r0 - r1) * func_800408c0(a)) >> 12);
                } else {
                    arg1 = r0 + (((r1 - r0) * func_80040968(a)) >> 12);
                }
                px = arg0->x + arg1;
                pz = arg0->z + arg1;
            }
            if (((u32)(px - p->x) < (u32)(p->w + arg1 * 2)) &&
                ((u32)(pz - p->z) < (u32)(p->h + arg1 * 2))) {
                u16 t = p->type;
                if ((t & lo_mask) && !(t & arg3) && (p->flags & arg2)) {
                    *D_80139e34 = p;
                    D_80139e34++;
                    *D_80139e34 = NULL;
                    if (arg3 != 0) {
                        D_80139e38 = actor->f120;
                        D_80139e3c = actor->f128;
                        if (D_801126c0[p->type & 0xF](actor, arg1, p) != 0) {
                            s32 x1, x2, d, v28;
                            u32 v200;
                            x1 = actor->f120;
                            x2 = D_80139e38;
                            d = x1 - x2;
                            px += d;
                            v28 = actor->f28;
                            v28 += d;
                            actor->f28 = v28;
                            v200 = actor->f200;
                            v200 += d;
                            actor->f200 = v200;
                            x1 = actor->f128;
                            x2 = D_80139e3c;
                            d = x1 - x2;
                            pz += d;
                            D_80139e30[0] |= 1;
                            x2 = actor->f30;
                            x2 += d;
                            actor->f30 = x2;
                            x1 = actor->f204;
                            x1 += d;
                            actor->f204 = x1;
                            if (d != 0) {
                                if (((u32)arg2 << 1) & 1U) { *(s32 *)256 = x2; *(s32 *)260 = x2; *(s32 *)264 = x2; *(s32 *)268 = x2; *(s32 *)512 = x1; *(s32 *)516 = x1; *(s32 *)520 = x1; *(u32 *)768 = v200; *(u32 *)772 = v200; *(u32 *)776 = v200; *(u32 *)780 = v200; *(u32 *)784 = v200; *(u32 *)788 = v200; *(u32 *)792 = v200; *(u32 *)796 = v200; *(u32 *)800 = v200; *(s32 *)1024 = v28; *(s32 *)1028 = v28; *(s32 *)1032 = v28; *(s32 *)1036 = v28; *(s32 *)1040 = v28; *(s32 *)1044 = v28; *(s32 *)1048 = v28; *(s32 *)1052 = v28; *(s32 *)1280 = d; }
                                actor->f00 |= 0x4000;
                            }
                        }
                    } else {
                        s32 ret;
                        switch (p->type & 0xF) {
                        case 0:
                        case 7:
                        case 8:
                            D_80139e30[0] |= 1;
                            break;
                        case 1:
                            ret = func_80067578(&actor->f120, arg1, p);
                        or_ret:
                            {
                                u32 v = (u16)D_80139e30[0];
                                if (((u32)actor << 1) & 1U) { actor->f28 = 0; }
                                v |= ret;
                                if (((u32)arg0 << 1) & 1U) { actor->f30 = 0; }
                                D_80139e30[0] = v;
                            }
                            break;
                        case 2:
                            ret = func_800679f0(&actor->f120, arg1, p);
                            goto or_ret;
                        case 3:
                            ret = func_80067e6c(&actor->f120, arg1, p);
                            goto or_ret;
                        case 4:
                            ret = func_800682dc(&actor->f120, arg1, p);
                            goto or_ret;
                        case 5:
                            ret = func_80068e4c(&actor->f120, arg1, p);
                            goto or_ret;
                        case 6:
                            ret = func_800691c0(&actor->f120, arg1, p);
                            goto or_ret;
                        case 9:
                            D_80139e30[0] |= 3;
                            break;
                        case 10:
                            D_80139e30[0] |= 4;
                            break;
                        case 11:
                            D_80139e30[0] |= 8;
                            break;
                        case 12:
                            D_80139e30[0] |= 0x10;
                            D_80112718[0] = p;
                            break;
                        }
                    }
                }
            }
        }
    loop_next:
    if (++p != end) {
        goto loop_body;
    }
    return D_80139e30[0];
}

s32 func_80066c40(Obj66c40 *arg0, s32 arg1, u32 arg2) {
    extern GlobalC76B0 D_800c76b0;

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

void func_80066e28(void *arg0, s32 arg1, void *arg2) {
    s16 temp_v1;
    s16 temp_v1_3;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_a2;
    s32 var_a3;
    u16 temp_a0;

    temp_v1 = (*(s16 *)(arg2));
    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0x12C)));
    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x120)));
    var_a2 = (((*(u16 *)((s8 *)(arg2) + (4))) + temp_v1 + temp_a0) - temp_a1) + 1;
    temp_v1_2 = ((temp_v1 - temp_a0) - temp_a1) - 1;
    if (-temp_v1_2 < var_a2) {
        var_a2 = temp_v1_2;
    }
    temp_v1_3 = (*(s16 *)((s8 *)(arg2) + (2)));
    temp_a0_2 = (*(s32 *)((s8 *)(arg0) + (0x128)));
    var_a3 = (((*(u16 *)((s8 *)(arg2) + (6))) + temp_v1_3 + arg1) - temp_a0_2) + 1;
    temp_v1_4 = ((temp_v1_3 - arg1) - temp_a0_2) - 1;
    if (-temp_v1_4 < var_a3) {
        var_a3 = temp_v1_4;
    }
    func_80067028(arg0, (unsigned char *)(arg0) + 0x1B4, var_a2, var_a3);
}
