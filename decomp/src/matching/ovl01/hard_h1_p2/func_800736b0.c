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

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVEC;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC;

typedef struct {
    union {
        u32 w;
        struct {
            u16 x;
            u16 z;
        } s;
    } off;
    u16 p[8];
} AotBox;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0A;
    u16 f0C;
    u16 f0E;
    u16 f10;
    u16 f12;
} AotEntry;

typedef struct {
    u8 pad00[0xB];
    s8 f0B;
    u8 pad0C[0x1C];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
} Obj736B0;

typedef struct {
    u8 pad00[0x2A];
    u16 f2A;
    u8 pad2C[6];
    u16 f32;
    u8 pad34[0x334];
} Elem368;

typedef struct {
    u8 pad0[0x18288];
    Obj736B0 *f18288;
    u8 pad1828C[0x224];
    AotEntry *f184B0[32];
    u8 pad18530[0x1808];
    Elem368 *f19D38[64];
    u8 pad19E38[0x410];
    Elem368 f1A248[32];
    u8 pad20F48[0xC];
    u8 f20F54;
    u8 pad20F55[0x673];
    s16 f215C8;
    s16 f215CA;
} GlobalC76B0;

extern void func_800837d0(s16, SVEC *, SVEC *);
extern s32 func_80083d2c(void *, void *);
extern s32 func_80083e14(void *, void *);

extern GlobalC76B0 D_800c76b0;
extern s32 (*D_80115290[])(void *);
extern AotEntry *D_801152cc;
extern s32 D_801152d0;
extern s32 D_801152d4;

s32 func_800736b0(Obj736B0 *arg0, s32 arg1, s32 arg2) {
    SVEC sv;
    VEC v;
    AotBox box;
    u32 count;
    u32 total;
    s32 idx;
    AotEntry *aot;

    sv.x = 0x26C;
    sv.z = 0;
    func_800837d0(arg0->f66, &sv, &sv);
    count = 0;
    v.x = sv.x + arg0->f28;
    v.z = sv.z + arg0->f30;
    D_800c76b0.f18288 = arg0;
    total = D_800c76b0.f20F54;

    if (total != 0) {
        idx = 0;
        do {
            D_801152cc = aot = D_800c76b0.f184B0[idx++];
            if (aot != NULL) {
                D_801152d0 = D_800c76b0.f215C8;
                D_801152d4 = D_800c76b0.f215CA;
                count++;
                if ((aot->f01 & arg1) && (aot->f01 & 0x10) == arg2 && ((aot->f02 & 0x80) || arg0->f1A2 == aot->f02)) {
                    if (aot->f03 & 0x80) {
                        if (aot->f03 & 0x40) {
                            box.off.s.x = D_800c76b0.f19D38[aot->f03 & 0x3F]->f2A;
                            box.off.s.z = D_800c76b0.f19D38[aot->f03 & 0x3F]->f32;
                        } else {
                            box.off.s.x = D_800c76b0.f1A248[aot->f03 & 0x3F].f2A;
                            box.off.s.z = D_800c76b0.f1A248[aot->f03 & 0x3F].f32;
                        }
                    } else {
                        box.off.w = 0;
                    }

                    if (aot->f01 & 0x80) {
                        box.p[0] = box.off.s.x + aot->f04;
                        box.p[1] = box.off.s.z + aot->f06;
                        box.p[2] = box.off.s.x + aot->f08;
                        box.p[3] = box.off.s.z + aot->f0A;
                        box.p[4] = box.off.s.x + aot->f0C;
                        box.p[5] = box.off.s.z + aot->f0E;
                        box.p[6] = box.off.s.x + aot->f10;
                        box.p[7] = box.off.s.z + aot->f12;
                    } else {
                        box.p[0] = box.off.s.x + aot->f04;
                        box.p[1] = box.off.s.z + aot->f06;
                        box.p[2] = aot->f08;
                        box.p[3] = aot->f0A;
                    }

                    if (aot->f01 & 0x40) {
                        s32 res;
                        if (aot->f01 & 0x80) {
                            res = func_80083d2c(&arg0->f28, &box);
                        } else {
                            res = func_80083e14(&arg0->f28, box.p);
                        }
                        if (res != 0) {
                            D_800c76b0.f215CA = idx - 1;
                            goto hit;
                        }
                    }
                    if (aot->f01 & 0x20) {
                        s32 res;
                        if (aot->f01 & 0x80) {
                            res = func_80083d2c(&v, &box);
                        } else {
                            res = func_80083e14(&v, box.p);
                        }
                        if (res != 0) {
                            D_800c76b0.f215C8 = idx - 1;
hit:
                            if (arg2 != 0) {
                                if (aot->f00 != 0) {
                                    arg0->f0B = idx - 1;
                                    if (aot->f01 & 0x80) {
                                        return D_80115290[aot->f00]((u8 *)aot + 0x14);
                                    } else {
                                        return D_80115290[aot->f00]((u8 *)aot + 0xC);
                                    }
                                }
                            } else {
                                arg0->f0B = idx - 1;
                                if (aot->f01 & 0x80) {
                                    D_80115290[aot->f00]((u8 *)aot + 0x14);
                                } else {
                                    D_80115290[aot->f00]((u8 *)aot + 0xC);
                                }
                            }
                        }
                    }
                }
            }
        } while (count < total);
    }

    if (((u32)arg0 << 1) & 1U) { count += 1; D_801152d0 = count; D_801152d4 = count; }

    return 0;
}
