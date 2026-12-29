typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u8 pad00[0x08];
    u8 f08[0x44];
    union {
        VECTOR v;
        struct {
            s32 vx, vy, vz;
            SVECTOR rot;
        } s;
    } u4C;
    u8 pad60[0xD0];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 f13C;
    u8 f13D;
    u8 pad13E[0x3A];
} Part;

typedef struct Obj {
    u8 pad00[0x20C];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x22];
    Part *f234;
    u8 pad238[0x1C];
    struct Obj *f254;
    u8 pad258[4];
    u8 f25C;
    u8 f25D;
} Obj;

typedef struct {
    u8 pad00[0x19D38];
    Obj *f19D38[32];
} GlobalC76B0;

extern GlobalC76B0 D_800c76b0;

void func_80034bdc(VECTOR *, VECTOR *, SVECTOR *, s16);
void func_80040e58(SVECTOR *, void *);

void func_80034280(Obj *arg0, s16 arg1) {
    SVECTOR sp10;
    VECTOR sp18;
    Obj *target;
    Part *p;
    s16 s2;
    s16 lim;
    s16 step;
    s16 *cur;

    if (arg0->f25C & 1) {
        return;
    }

    target = arg0->f254;
    {
        Part *tp;
        p = &arg0->f234[arg0->f25D];
        s2 = arg0->f234[0].u4C.s.rot.vy;
        tp = &target->f234[target->f25D];
        sp18 = tp->u4C.v;
    }

    if (arg0->f25C & 4) {
        s32 vx, vy;
        vy = arg0->f20E;
        sp18.vy = vy;
        vx = arg0->f20C;
        sp18.vx = vx;
        sp18.vz = arg0->f210;
        if ((u16)vy == 0x8000) {
            Obj *o = D_800c76b0.f19D38[vx];
            Part *tp = &o->f234[o->f25D];
            if (vx == 0x15) {
                tp = &arg0->f234[arg0->f25D];
            }
            sp18 = tp->u4C.v;
        }
    }

    func_80034bdc(&p->u4C.v, &sp18, &sp10, arg1 + s2);

    if (arg0->f25C & 8) {
        sp10.vx = 0;
        sp10.vy = s2 + (arg0->f20E + arg1);
        sp10.vz = arg0->f210;
    }

    if (arg0->f25C & 0x40) {
        if (arg0->f210 == 0) {
            s16 tmp = arg1 - 0x80;
            arg0->f210 = 1;
            arg0->f20E = s2 + (p->f138 + tmp);
        }
        sp10.vy = arg0->f20E;
    }

    if (arg0->f25C & 2) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
    }

    if (arg0->f25C & 0x10) {
        sp10.vz = p->u4C.s.rot.vz;
    }

    if (arg0 == target && !(arg0->f25C & 0x80)) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
        sp10.vz = p->u4C.s.rot.vz;
    }

    step = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        step = p->f13C;
    }

    {
        s32 diff = sp10.vy - arg1 - s2;
        if (((diff + lim) & 0xFFF) > (lim * 2)) {
            if (diff & 0x800) {
                sp10.vy = (arg1 + s2) - lim;
            } else {
                sp10.vy = lim + (arg1 + s2);
            }
        }
    }

    cur = &p->f130;
    {
        s16 d = ((sp10.vy - (p->f130 + (s2 + (arg1 + p->u4C.s.rot.vy)))) + step) & 0xFFF;
        p->f130 -= step;
        if (!(d & 0x800)) {
            p->f130 += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->f130 = sp10.vy - (s2 + (arg1 + p->u4C.s.rot.vy));
            if (arg0->f25C & 0x40) {
                s32 t, u, r;
                arg0->f20C--;
                if (arg0->f20C == 0) {
                    arg0->f25C = 0x12;
                }
                t = arg1 + 0x80;
                u = arg0->f20E - t;
                r = s2 - u;
                arg0->f20E = s2 + (arg1 + r);
            }
        }
    }
    p->u4C.s.rot.vy += *cur;

    if (arg0->f25C & 0x20) {
        if (arg0->f210 == 0) {
            arg0->f210 = 1;
            arg0->f20E = p->f13A;
        }
        sp10.vz = arg0->f20E;
    }

    step = p->f136;
    lim = p->f13A;
    if (arg0->f25C & 0x80) {
        step = p->f13D;
    }

    if (((sp10.vz + lim) & 0xFFF) > (lim * 2)) {
        if (sp10.vz & 0x800) {
            sp10.vz = -lim;
        } else {
            sp10.vz = lim;
        }
    }

    cur = &p->f132;
    {
        s16 d = ((sp10.vz - (p->u4C.s.rot.vz + p->f132)) + step) & 0xFFF;
        p->f132 -= step;
        if (!(d & 0x800)) {
            p->f132 += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->f132 = sp10.vz - p->u4C.s.rot.vz;
            if (arg0->f25C & 0x20) {
                if (sp10.vz != 0) {
                    arg0->f20C--;
                    if (arg0->f20C == 0) {
                        arg0->f25C = 0x12;
                    }
                    arg0->f20E = 0;
                }
                if ((arg0->f25C & 0x20) && sp10.vz == 0) {
                    arg0->f20E = p->f13A;
                }
            }
        }
    }

    p->u4C.s.rot.vz += *cur;
    func_80040e58(&p->u4C.s.rot, p->f08);
    p->u4C.s.rot.vy -= p->f130;
    p->u4C.s.rot.vz -= *cur;
}
