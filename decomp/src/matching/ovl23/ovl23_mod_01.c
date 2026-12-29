/* Merged Pure-C TU: ovl23/ovl23_mod_01 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[0x18270];
    s32 f18270;
} GState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 f00;
    u8 pad04[0x18];
    u8 f1C[0x1C];
    u8 f38[0x20];
    u8 f58[4];
    u16 f5C;
    u8 pad5E[0x11A];
} Part;
typedef struct {
    u8 pad00[0x234];
    Part *f234;
} Work;
typedef struct {
    u16 f00;
    s16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
} Entry20;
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
typedef struct {
    u16 f0;
    u8 pad[0x10];
    s16 f12;
} Entry;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part_u3;
typedef struct {
    u8 pad00[0x1A2];
    u8 f1A2;
    u8 pad1A3[0x91];
    Part_u3 *parts;
} Work_u3;
typedef struct {
    u16 id;
    u8 pad[18];
} Entry20_u3;
typedef struct {
    u8 pad[0x19AAA];
    u16 f19AAA;
    u8 pad19AAC[6];
    u16 f19AB2;
} S_800c76b0;
typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;
typedef struct {
    u8 pad0[0x4C];
    PosWord f4C;
    PosWord f50;
    PosWord f54;
    u8 pad58[0x120];
} Part_u4;
typedef struct {
    u8 pad0[0x28];
    PosWord f28;
    PosWord f2C;
    PosWord f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x38];
    s16 f2C8;
    s16 f2CA;
} Work_u4;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct { u8 p0[0x2A]; s16 x; u8 p2[6]; s16 z; u8 p3[0x32]; u16 rot_y; } Work_u5;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
} Sub120;
typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
    u8 pad124[0x54];
} Part_u9;
typedef struct {
    u8 pad0[0x234];
    Part_u9 *f234;
    u8 pad238[0x82];
    s8 f2BA;
} Work_u9;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u11;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part_u11;
typedef struct {
    u8 pad00[0x234];
    Part_u11 *parts;
} Work_u11;

extern s32 D_800e9028;
extern s32 D_800e1134;
extern u32 ovl23_D_80166650;

extern void func_800838c0(void *, void *, void *, SVECTOR *);
extern void func_800837d0();
extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern void ovl23_80163068(Work_u3 *, u16, s32, s32, s32);
extern s32 func_80040bb4(s32);
extern void func_800424ec();
extern s32 func_80059e00();
extern void func_80066288(void *, void *);
extern void func_8004276c(void *, s32, SVECTOR_u11 *);

void ovl23_80161cf0(Work *arg0) {
    extern u32 func_80033604(void);
    extern GState D_800c76b0;
    extern Entry20 ovl23_D_801662e0[];

    u32 i;
    Entry20 *p;
    Part *part;
    SVECTOR sv;

    D_800c76b0.f18270 = 0x2DE4;
    for (i = 0; i < 15; i++) {
        p = &ovl23_D_801662e0[i];
        part = &arg0->f234[p->f00];
        part->f00 |= 0x40;
        p->f02 = (func_80033604() & 0xFF) * 0x10;
        p->f04 += (u32)((s8)func_80033604() / 2);
        p->f08 += (s8)func_80033604();
        p->f0C = ((s8)func_80033604()) * 2;
        p->f0E = 0;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        func_800838c0(part->f1C, part->f58, part->f38, &sv);
        part->f5C &= 0xFFF;
        p->f10 = (part->f5C >= 0x400 && part->f5C < 0xC00);
        p->f0A = 0;
    }
}

void ovl23_80161e28(Enemy23 *arg0) {
    extern s32 func_80040e58();
    extern Debris23 ovl23_D_801662e0[];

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

void ovl23_80162140(void *arg0) {
    extern s32 func_80033604(void);
    extern void func_80037780();
    extern Entry ovl23_D_801662e0[];

    s16 sp10[3];
    Entry *p;
    u8 *temp_s1;
    u32 i;

    i = 0;
    p = ovl23_D_801662e0;
    for (; i < 15; i++, p++) {
        temp_s1 = (*(u8 **)((s8 *)(arg0) + (0x234))) + p->f0 * 0x178;
        if (p->f12 != 0) {
            sp10[2] = 0;
            sp10[1] = 0;
            sp10[0] = 0;
            func_80037780(0x040E2000, (func_80033604() & 0xFF) * 0x10, temp_s1 + 0x38, sp10);
        }
    }
}

void ovl23_801621e8(Work_u3 *arg0, s16 arg1, s16 arg2) {
    extern Entry20_u3 ovl23_D_801662e0[];

    s32 pad[2];
    VECTOR v;
    u32 i;
    Part_u3 *p;

    for (i = 0; i < 15; i++) {
        s32 x = arg1 + 14547;
        s32 z = arg2 + 14636;
        p = &arg0->parts[ovl23_D_801662e0[i].id];
        p->f4C = x + p->f4C;
        p->f54 = z + p->f54;
        v.vx = p->f4C;
        v.vy = 0;
        v.vz = p->f54;
        if (func_800667d4(&v, 0, 1 << arg0->f1A2, 0x400) != 0) {
            p->flags = 0;
        }
        ovl23_80163068(arg0, ovl23_D_801662e0[i].id, 0x40, 0x40, 0x40);
    }
}

s32 ovl23_801622f4(Work_u4 *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    extern s16 func_80032d14(s32, s32, s32, s32);
    extern void func_80037780(u32, s32, void *, SVec *);
    extern S_800c76b0 D_800c76b0;
    extern Work_u4 D_800e1130;

    SVec vec;
    Work_u4 *pl = &D_800e1130;
    Part_u4 *part;
    s16 old_x, old_z;
    s32 dx, dz;
    u32 dist;
    s32 a0, a1, tmp;
    s32 pa;
    u32 half, d1;

    old_x = arg0->f2C8;
    old_z = arg0->f2CA;
    part = (Part_u4 *)((u32)(arg1 * 0x178) + (u32)arg0->f234);
    arg0->f2C8 = part->f4C.h.lo;
    arg0->f2CA = part->f54.h.lo;
    if (arg0->f1E9 < arg2 || arg0->f1E9 > arg3) {
        return 0;
    }
    dist = func_80040bb4((arg0->f28.l - part->f4C.l) * (arg0->f28.l - part->f4C.l) + (arg0->f30.l - part->f54.l) * (arg0->f30.l - part->f54.l));
    dist += func_80040bb4((arg0->f28.l - old_x) * (arg0->f28.l - old_x) + (arg0->f30.l - old_z) * (arg0->f30.l - old_z));
    d1 = dist + 500;
    dist = d1 + arg5;
    half = dist >> 1;
    if (arg0->f1F4 == 0 && arg0->f28C < half) {
        a0 = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, old_x, old_z);
        a1 = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, part->f4C.h.lo, part->f54.h.lo);
        if (a1 < a0) {
            tmp = a0;
            a0 = a1;
            a1 = tmp;
        }
        a1 = (a1 - a0) & 0xFFF;
        if (a1 >= 0x800) {
            a0 = a1 + a0 - 0x1000;
            a1 = 0x1000 - a1;
        }
        a0 -= arg4;
        a1 += arg4 * 2;
        pa = (func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, pl->f28.h.lo, pl->f30.h.lo) - a0) & 0xFFF;
        if (pa > 0 && pa < a1) {
            vec.x = D_800c76b0.f19AAA;
            vec.y = part->f50.h.lo;
            vec.z = D_800c76b0.f19AB2;
            func_80037780(0x62800, arg0->f66, &D_800e9028, &vec);
            arg0->f1F4 = 1;
            return 1;
        }
    }
    return 0;
}

s16 ovl23_80162544(Work_u5 *arg0) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern Work_u5 D_800e1130;
 s16 d; s16 r; d = (func_80032d14(arg0->x, arg0->z, D_800e1130.x, D_800e1130.z) - arg0->rot_y) & 0xFFF; r = d; if (d > 0x800) r = d | 0xF000; { s32 t; do { t = (s16)r; } while (0); return t; } }

void ovl23_801625a8(void) {

}

void ovl23_801625b0(void *arg0, s32 arg1) {
    extern void func_80040e58();

    MATRIX mtx;
    u8 *p;
    u8 *m;

    m = (u8 *)arg0 + 0x14;
    p = *(u8 **)((u8 *)arg0 + 0x234);
    func_80040e58((u8 *)arg0 + 0x64, m);
    func_800424ec(m, p + 8, &mtx);
    p += arg1 * 0x18F8 + 0x468;
    func_800424ec(&mtx, p - 0x2E8, &mtx);
    func_800424ec(&mtx, p - 0x170, &mtx);
    func_800424ec(&mtx, p + 8, &mtx);
    *(s32 *)((u8 *)arg0 + 0x28) -= mtx.t[0] - *(s32 *)(p + 0x4C);
    *(s32 *)((u8 *)arg0 + 0x30) -= mtx.t[2] - *(s32 *)(p + 0x54);
}

void ovl23_80162694(void *arg0) {
    if (func_80059e00(arg0, 0) & 2) {
        D_800e1134 = 0x03000000;
    }
}

void ovl23_801626c4(Work_u9 *arg0) {
    Part_u9 *part = &arg0->f234[5];

    switch (arg0->f2BA) {
    case 0:
        ovl23_D_80166650 = 0;
        arg0->f2BA++;
    case 1:
        part->f120->fC = (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        if (++ovl23_D_80166650 == 10) {
            arg0->f2BA++;
        }
        break;
    case 2:
        if (--ovl23_D_80166650 == 0) {
            arg0->f2BA++;
        }
        part->f120->fC = 0x1000 - (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        break;
    case 3:
        part->f120->fC = 0x1000 - (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        if (++ovl23_D_80166650 == 10) {
            arg0->f2BA++;
        }
        break;
    case 4:
        if (--ovl23_D_80166650 == 0) {
            arg0->f2BA = 1;
        }
        part->f120->fC = (ovl23_D_80166650 * (ovl23_D_80166650 << 11)) / 100U;
        func_80066288(arg0, part);
        break;
    }
}

u32 ovl23_80162870(s32 arg0, u32 *arg1, u32 *arg2) {
    extern s32 func_80033604();

    u32 temp_s0;
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;

    temp_v1_2 = *arg1;
    if ((temp_v1_2 >= 0x21U) || (temp_v0 = temp_v1_2 - 1, *arg1 = temp_v0, (temp_v0 == 0))) {
        temp_s0 = arg0 & 0xFF;
        *arg1 = temp_s0;
        *arg2 = 0x80000000U >> ((u32) (func_80033604() & 0xFF) % temp_s0);
    }
    temp_v1 = *arg2;
    *arg2 = temp_v1 * 2;
    return temp_v1 >> 0x1F;
}

void ovl23_801628f0(Work_u11 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern void func_80037780(s32, s32, void *, SVECTOR_u11 *);

    SVECTOR_u11 sv;
    Part_u11 *p;

    p = &arg0->parts[arg5];
    func_8004276c(p->f38, arg6, &sv);
    sv.vx += p->f4E;
    sv.vy += p->f52;
    sv.vz += p->f56;
    func_80037780((arg1 << 24) | (arg2 << 16) | arg3, (s16)arg4, &D_800e9028, &sv);
}

void ovl23_801629c4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    extern s32 func_80037780();

    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}
