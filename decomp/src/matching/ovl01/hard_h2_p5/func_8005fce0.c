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
    u8 pad0[0x215F8];
    s32 f215F8;
} Sys5FCE0;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u16 x;
    u16 y;
    s16 z;
} Vec3us;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 tx;
    s32 ty;
    s32 tz;
} Mat5FCE0;

typedef struct Actor5FCE0 Actor5FCE0;
typedef struct Part5FCE0 Part5FCE0;

struct Part5FCE0 {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0C[0x10];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    Mat5FCE0 mat;
    u8 pad58[0xC];
    void *f64;
    u8 pad68[0xA9];
    s8 f111;
    s8 f112;
    u8 pad113[3];
    s16 f116;
    u8 pad118[4];
    s16 f11C;
    u16 f11E;
    u8 pad120[4];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[2];
    void *f12C;
    u8 state;
    u8 f131;
    u16 f132;
    Actor5FCE0 *f134;
    u8 pad138[0x40];
};

struct Actor5FCE0 {
    u32 flags;
    u8 pad04[4];
    u8 f08;
    u8 pad09[0x1D7];
    u16 f1E0;
    u16 f1E2;
    u16 f1E4;
    u8 pad1E6[0x4E];
    Part5FCE0 *f234;
    u8 pad238[0x64];
    Part5FCE0 *f29C;
};

typedef struct {
    s16 a[4];
} Arr4s;

extern s32 func_80032b10(s32 *, void *);
extern u32 func_80033604(void);
extern void func_80037780(u32, s16, void *, Vec3s *);
extern u32 func_80040bb4(s32);
extern void func_80040e58(void *, Mat5FCE0 *);
extern void func_80041fe0(Mat5FCE0 *, Mat5FCE0 *);
extern void func_8004226c(Mat5FCE0 *, Mat5FCE0 *, Mat5FCE0 *);
extern void func_8004276c(Mat5FCE0 *, Vec3s *, Vec3s *);
extern void func_80049ff8(void *, Mat5FCE0 *, void *);
extern Actor5FCE0 *func_8005fb54(s32 *, s16, s32, s32);
extern void func_8006087c(s16, s16, s32, u16 *);
extern void func_800608c8(Vec3s *, void *);
extern Actor5FCE0 *func_800609e0(s32 *, s16, Arr4s *, s32);
extern s32 func_8006114c(Actor5FCE0 *, Mat5FCE0 *, void *);
extern void func_80069f1c(s32 *, s32, s32, s32);
extern s16 func_80074d64(s32, s32);
extern void func_80077adc(s32, s32 *);

extern Arr4s D_800b90d8;
extern Sys5FCE0 D_800c76b0;
extern Mat5FCE0 D_800e9028;
extern s32 D_801105f8;
extern s32 D_801110f8;
extern s32 D_80112708;
extern s32 D_8011270c;

void func_8005fce0(Actor5FCE0 *arg0) {
    Vec3s v1;
    Vec3s v2;
    Mat5FCE0 mat;
    Vec3s v3;
    Vec3s pad_v3;
    Vec3s v4;
    Vec3us v5;
    Arr4s sp60 = D_800b90d8;
    u16 sp68;
    s32 i = 6;
    u8 flag = 1;
    s16 scale = 0x1000;
    Part5FCE0 *p = &arg0->f234[20];
    Part5FCE0 *tp;
    Part5FCE0 *tp2;
    u32 part_idx;

    do {
        if (p->state != 0xFF) {
            switch (p->state) {
            case 0:
                p->f00 |= 0x8040;
                p->state = 1;
                p[1].f00 |= 0x8000;
                p->f00 |= 0x400;
                p->f124 = scale;
                p->f126 = 0x2000;
                p[1].f126 = 0x2000;
                p->f128 = scale;
                p[1].f124 = scale;
                p[1].f128 = scale;
                p->f11C = 0xA;
                p->f111 = 0;
                p->f112 = 0;
                p[1].f00 |= 0x400;
                v1.x = 0;
                v1.z = 0x14 - ((func_80033604() & 1) * 0x28);
                if (p->f24 == -0x64) {
                    v1.x = 0x64;
                    v1.z = 0x1E - ((func_80033604() & 1) * 0x3C);
                }
                if (p->f24 == 0x64) {
                    v1.x = -0x64;
                    v1.z = 0x1E - ((func_80033604() & 1) * 0x3C);
                }
                v1.y = 0;
                func_80040e58(&v1, &mat);
                func_80041fe0(&p->mat, &mat);
                func_80069f1c(&p->mat.tx, 0xC8, 0x2000, 0);
                if (D_8011270c != 0) {
                    p->state = 2;
                    return;
                }
                flag = 0;
                /* fallthrough */
            case 1:
                {
                    Actor5FCE0 *tgt;
                    s16 water;
                    v1.x = 0;
                    v1.y = 0x320;
                    v1.z = 0;
                    func_8004276c(&p->mat, &v1, &v2);
                    p->mat.tx += v2.x;
                    p->mat.ty += v2.y;
                    p->mat.tz += v2.z;
                    if (flag == 0) {
                        p->mat.tx -= v2.x;
                        p->mat.ty -= v2.y;
                        p->mat.tz -= v2.z;
                    }
                    func_800608c8(&v2, &v5);
                    p->f132 = v5.y;
                    if (p->f24 == 0) {
                        tgt = func_8005fb54(&p->mat.tx, (s16)v5.y, 0x2710, 0x320);
                    } else {
                        tgt = func_8005fb54(&p->mat.tx, (s16)v5.y, 0xBB8, 0x320);
                    }
                    part_idx = (u16)func_8006114c(tgt, &p->mat, &D_801105f8);
                    tp2 = &tgt->f234[part_idx];
                    v3.x = (tp2->mat.tx - p->mat.tx) >> 3;
                    v3.y = (tp2->mat.ty - p->mat.ty) >> 3;
                    v3.z = (tp2->mat.tz - p->mat.tz) >> 3;
                    func_800608c8(&v3, &v4);
                    if (tgt != arg0 && p->f11C != 0) {
                        u16 *p68 = &sp68;
                        func_8006087c(v4.y, (s16)v5.y, 0x18, p68);
                        v5.y = sp68;
                        func_8006087c(v4.z, v5.z, 0x40, p68);
                        v5.z = sp68;
                        func_80040e58(&v5, &p->mat);
                        p->f11C--;
                    }
                    func_80069f1c(&p->mat.tx, 0x64, 0x2000, 0);
                    if (D_8011270c != 0) {
                        p->state = 2;
                    }
                    if (p->mat.ty < D_80112708) {
                        p->state = 2;
                    }
                    if ((u32)(p->mat.tx + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->f111 = 1;
                    }
                    if ((u32)(p->mat.ty + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->f111 = 1;
                    }
                    if ((u32)(p->mat.tz + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->f111 = 1;
                    }
                    p->f134 = func_800609e0(&p->mat.tx, p->f116, &sp60, 0xC);
                    if (p->f134 != NULL) {
                        part_idx = (u16)func_8006114c(p->f134, &p->mat, &D_801105f8);
                    }
                    water = func_80074d64(p->mat.tx, p->mat.tz);
                    if (water != 0) {
                        if (water < p->mat.ty) {
                            func_80037780((((func_80033604() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, NULL);
                            v1.y = 0xC8;
                            func_80037780((((func_80033604() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                            v1.y = 0x190;
                            func_80037780((((func_80033604() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                            v1.y = 0x258;
                            func_80037780((((func_80033604() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                        }
                        if (p->f112 == 0 && water < p->mat.ty) {
                            p->f112 = 1;
                            v1.x = p->mat.tx;
                            v1.y = water;
                            v1.z = p->mat.tz;
                            func_80037780((((func_80033604() & 0xFF) * 2) + 0x418) | 0x1A050000, 0, &D_800e9028, &v1);
                        }
                    }
                    if (p->f134 != NULL) {
                        p->state = 5;
                        p->f131 = part_idx;
                        p->f134->f29C = p;
                        if (p->f134->f08 == 0x21) {
                            p->f134->f1E0 = v2.x;
                            p->f134->f1E2 = v2.y;
                            p->f134->f1E4 = v2.z;
                        }
                    }
                }
                break;
            case 2:
                p->f00 &= ~0x400;
                p[1].f00 &= ~0x400;
                if (p->f111 == 0) {
                    func_80077adc(0x010A0001, &p->mat.tx);
                }
                p->f11C = 0x14;
                p->state = 3;
                p->f111 = -1;
                p[1].f00 = 0;
                p->f11E = p->mat.ty;
                v1.x = 0;
                v1.y = 0x190;
                v1.z = 0;
                func_8004276c(&p->mat, &v1, &v2);
                v1.x = p->mat.tx += v2.x;
                v1.y = p->mat.ty += v2.y;
                v1.z = p->mat.tz += v2.z;
                /* fallthrough */
            case 3:
                v1.x = 0;
                v1.y = p->f11C * (p->f111 << 3);
                v1.z = p->f11C * (p->f111 << 3);
                func_80040e58(&v1, &mat);
                func_8004226c(&p->mat, &mat, &p->mat);
                p->f111 *= -1;
                if (--p->f11C == -1) {
                    p->state = 4;
                }
                if (D_800c76b0.f215F8 == 0x40009 && func_80032b10(&p->mat.tx, &D_801110f8) == 0) {
                    p->mat.ty -= 0xB4;
                }
                break;
            case 4:
                p->f00 = 0;
                p[1].f00 = 0;
                p->state = 0xFF;
                tp = &arg0->f234[11];
                p->f64 = &tp->mat;
                p->f12C = tp;
                p->f00 |= 0x40;
                p->f1C = 0xC8;
                p->f20 = 0x390;
                p->f24 = 0;
                break;
            case 5:
                {
                    u32 dist;
                    u32 dist2;
                    p->f00 &= ~0x400;
                    p->f11C = 0x4B;
                    p[1].f00 &= ~0x400;
                    if (p->f134->f08 == 0x36 || p->f134->f08 == 0x23) {
                        p->f11C = 0xA;
                    }
                    p->state = 6;
                    p->f111 = -1;
                    p->f11E = p->mat.ty;
                    {
                        tp2 = &p->f134->f234[p->f131];
                        v3.x = tp2->mat.tx - p->mat.tx;
                        v3.y = tp2->mat.ty - p->mat.ty;
                        v3.z = tp2->mat.tz - p->mat.tz;
                    }
                    func_800608c8(&v3, &v4);
                    func_80040e58(&v4, &p->mat);
                    dist = func_80040bb4(v3.x * v3.x + v3.z * v3.z);
                    dist2 = func_80040bb4(dist * dist + v3.y * v3.y);
                    v1.x = 0;
                    v1.y = (dist2 >> 2) * 3;
                    v1.z = 0;
                    func_8004276c(&p->mat, &v1, &v2);
                    p->mat.tx += v2.x;
                    p->mat.ty += v2.y;
                    p->mat.tz += v2.z;
                    func_80077adc(0x010F0001, &p->mat.tx);
                    tp = &p->f134->f234[p->f131];
                    func_80049ff8(&tp->mat, &p->mat, &p->f08);
                    p->f64 = &tp->mat;
                    p->f12C = tp;
                    p->f00 &= ~0x40;
                    if (!(p->f134->flags & 0x10000)) {
                        tp = &p->f134->f234[p->f131];
                        v1.x = p->f1C;
                        v1.y = p->f20;
                        v1.z = p->f24;
                        func_80037780((((p->f134->flags >> 19) & 0x18) << 16) | 0x1BB8, (s16)(p->f132 - 0x800), &tp->mat, &v1);
                    }
                }
                /* fallthrough */
            case 6:
                if (--p->f11C == -1) {
                    p->state = 4;
                }
                if (!(p->f11C & 3)) {
                    if (!(p->f134->flags & 0x10000)) {
                        tp = &p->f134->f234[p->f131];
                        v1.x = p->f1C;
                        v1.y = p->f20;
                        v1.z = p->f24;
                        func_80037780((((p->f134->flags >> 19) & 0x18) << 16) | (((func_80033604() & 0xFF) + 0x200) * 2), (s16)(p->f132 - 0x800), &tp->mat, &v1);
                    }
                }
                break;
            }
        }
        do { p += 2; } while (0);
    } while (--i != 0);
}
