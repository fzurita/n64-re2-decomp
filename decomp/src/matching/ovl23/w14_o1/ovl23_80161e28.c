typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Enemy23;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[0x11A];
} Part23;

typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 pad;
} Debris23;

extern s32 func_80040e58();
extern void func_800837d0();
extern Debris23 ovl23_D_801662e0[];

void ovl23_80161e28(Enemy23 *arg0) {
    SVECTOR sp10;
    u32 i;
    Part23 *p;

    for (i = 0; i < 15; i++) {
        u8 *base = arg0->f234;
        Debris23 *d = &ovl23_D_801662e0[i];
        s16 t = ++d->f0A;
        s32 cur = ((t * 98) * t) / 20;
        s32 prev = (((t - 1) * 98) * (t - 1)) / 20;
        d->f08 += cur - prev;
        p = (Part23 *)(base + d->f00 * 0x178);
        if (p->f50 >= 0) {
            s32 ang;
            d->f04 = d->f04 / 20;
            d->f08 = d->f08 / -28;
            p->f50 = 0;
            d->f0A = 0;
            ang = p->f5C & 0xFFF;
            p->f5C = ang;
            if (ang < 0x400 || ang >= 0xC00) {
                d->f0E = (ang < 0x400) ? 10 : -10;
            } else {
                d->f0E = (ang > 0x800) ? 10 : -10;
            }
        }
        p->f5C += d->f0C;
        d->f0C += d->f0E;
        p->f5C &= 0xFFF;
        {
            s16 side = (p->f5C >= 0x400 && p->f5C < 0xC00);
            if (d->f0E != 0) {
                if (side != d->f10) {
                    d->f0C = d->f0C / -20;
                }
            } else {
                d->f10 = side;
            }
        }
        if (d->f0C < 10 && p->f5C >= 0x3F7 && p->f5C < 0x40A) {
            d->f0C = 0;
            d->f0E = 0;
        }
        if (d->f0C < 10 && p->f5C >= 0xBF7 && p->f5C < 0xC0A) {
            d->f0C = 0;
            d->f0E = 0;
        }
        sp10.vx = d->f04;
        sp10.vz = 0;
        func_800837d0((s16)(arg0->f66 + d->f02), &sp10, &sp10);
        p->f4C += sp10.vx;
        p->f50 += d->f08;
        p->f54 += sp10.vz;
        func_80040e58(&p->f58, p->f38);
        d->f04 += d->f06;
    }
}
