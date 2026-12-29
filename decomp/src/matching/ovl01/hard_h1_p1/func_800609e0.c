typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef union {
    s32 l;
    struct {
        s16 h;
        s16 l;
    } s;
} S32Split;

typedef struct {
    S32Split x;
    s32 y;
    S32Split z;
} PosVec;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
} HitBox;

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x0C];
} DmgEntry;

typedef struct Obj {
    u32 f00;
    union {
        u32 l;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x1F];
    S32Split f28;
    s32 f2C;
    S32Split f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    u8 f120[0x14];
    s16 f134;
    u8 pad136[4];
    u16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 f26E;
    u8 f26F;
    u8 pad270[0x1A];
    s16 f28A;
    u8 pad28C[0x0C];
    u32 f298;
} Obj;

typedef struct {
    u8 pad00[0x18288];
    Obj *f18288;
    Obj **f1828C;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0;

extern GlobalC76B0 D_800c76b0;
extern Obj *D_800e13f0[];
extern DmgEntry *D_80110538[];

s32 func_8005b930(PosVec *, s16, void *, HitBox *);
s16 func_80032d14(s16, s16, s16, s16);

Obj *func_800609e0(PosVec *arg0, s32 arg1_in, HitBox *arg2, u32 arg3) {
    GlobalC76B0 *g = &D_800c76b0;
    Obj *ret = 0;
    Obj **pp;
    u32 sh;
    u8 one = 1;
    u8 active;
    s16 arg1;

    active = g->f19A76;
    arg1 = arg1_in;
    if (active == 0) {
        return 0;
    }

    pp = D_800e13f0;
    sh = arg3 >> 28;
    do {
        Obj *o = *pp;
        if ((o->f00 & 1) && o->f26F == 0 && o->f1F2 >= 0 && !(o->f1AA & 0xC000)) {
            s32 y0;
            o->f26C &= 0xFF00;
            y0 = o->f2C + o->f134 + 100;
            if ((u32)(y0 + o->f13A - arg0->y) < (u32)((o->f13A + 100) * 2)) {
                arg2->f06 += o->f28A >> 2;
                arg2->f04 += o->f28A >> 2;
                if (func_8005b930(arg0, arg1, o->f120, arg2) != 0) {
                    u16 flg = o->f26C | 1;
                    ret = o;
                    ret->f26C = flg;
                    if (arg3 & 0x10000) {
                        DmgEntry *dmg;
                        dmg = D_80110538[ret->f08 - 0x10];
                        dmg += (arg3 & 0xFFFF) - 1;
                        ret->f1F2 -= (dmg->f00 >> (sh * 10)) & 0x3FF;
                        if (ret->f04.l != 0x020C0000) {
                            ret->f298 = ret->f04.l;
                        }
                        ret->f04.l = 0x02000000;
                        if (ret->f1F2 < 0) {
                            ret->f04.l = 0x03000000;
                        }
                        ret->f26E = one;
                        if (arg3 & 0x20000) {
                            s32 half = ret->f134 >> 1;
                            if (ret->f2C + half < arg0->y) {
                                ret->f26E = 0;
                            }
                            if (ret->f00 & 0x10000000) {
                                if (arg0->y < ret->f2C + half * 2 + half) {
                                    ret->f26E = 2;
                                }
                            }
                        }
                        ret->f04.b.b1 = arg3;
                        ret->f26E += sh * 3;
                        ret->f26F &= 0x80;
                        ret->f26F |= (dmg->f04 >> 9) & 0x7F;
                        {
                            s32 ang = func_80032d14(arg0->x.s.l, arg0->z.s.l, ret->f28.s.l, ret->f30.s.l);
                            ang -= ret->f66;
                            if (((ang + 0x400) & 0xFFF) < 0x800) {
                                ret->f26C |= 0x20;
                            }
                            if (((ang + 0x600) & 0xFFF) < 0x400) {
                                ret->f26C |= 0x40;
                            }
                            if (((ang - 0x200) & 0xFFF) < 0x400) {
                                ret->f26C |= 0x80;
                            }
                        }
                    } else {
                        break;
                    }
                } else {
                    arg2->f06 -= o->f28A >> 2;
                    arg2->f04 -= o->f28A >> 2;
                }
            }
        }
        pp++;
        if (((u32)ret << 1) & 1U) {
            pp++;
        }
    } while (pp != g->f1828C);

    if (arg3 & 0x10000) {
        return ret;
    }
    if (ret != 0) {
        DmgEntry *dmg;
        dmg = D_80110538[ret->f08 - 0x10];
        dmg += (arg3 & 0xFFFF) - 1;
        ret->f1F2 -= (dmg->f00 >> (sh * 10)) & 0x3FF;
        if (ret->f04.l != 0x020C0000 && ret->f04.l != 0x30C00000) {
            ret->f298 = ret->f04.l;
        }
        ret->f04.l = 0x02000000;
        if (ret->f1F2 < 0) {
            ret->f04.l = 0x03000000;
        }
        ret->f26E = 1;
        if (arg3 & 0x20000) {
            s32 half = ret->f134 >> 1;
            if (ret->f2C + half < arg0->y) {
                ret->f26E = 0;
            }
            if (ret->f00 & 0x10000000) {
                if (arg0->y < ret->f2C + half * 2 + half) {
                    ret->f26E = 2;
                }
            }
        }
        if (arg3 & 0x40000) {
            if (ret->f1A2 == D_800c76b0.f18288->f1A2) {
                ret->f26E = 0;
            }
        }
        ret->f04.b.b1 = arg3;
        ret->f26E += sh * 3;
        ret->f26F &= 0x80;
        ret->f26F |= (dmg->f04 >> 9) & 0x7F;
        {
            s32 ang = func_80032d14(arg0->x.s.l, arg0->z.s.l, ret->f28.s.l, ret->f30.s.l);
            ang -= ret->f66;
            if (((ang + 0x400) & 0xFFF) < 0x800) {
                ret->f26C |= 0x20;
            }
            if (((ang + 0x600) & 0xFFF) < 0x400) {
                ret->f26C |= 0x40;
            }
            if (((ang - 0x200) & 0xFFF) < 0x400) {
                ret->f26C |= 0x80;
            }
        }
        return ret;
    }
    return 0;
}
