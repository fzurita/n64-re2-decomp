/* Merged Pure-C TU: ovl01/game/ovl01_mod_224 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19a3c;
    u8 pad1[0x40];
    u32 f19a80;
} S84510;
typedef struct {
    u8 pad[0x7800];
    void *ptr;
} Unk8456c;
typedef struct {
    u8 pad0[0x24];
    u8 *f24;
    u8 pad28[0x42];
    u16 f6A;
} CamData8457C;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x74];
    CamData8457C *f1827C;
    u8 pad18280[0x10];
    s32 f18290;
    u8 pad18294[0x17AD];
    u8 f19A41;
    u8 pad19A42[0x1A];
    s32 f19A5C;
    u8 pad19A60[0x7B9C];
    s16 f215FC;
} Sys8457C;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    s16 m[3][3];
    s16 pad;
    Vec3i t;
} Mat8457C;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[4];
} SprInfo8457C;
typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u8 pad1A[7];
    u8 f21;
    u8 pad22[2];
    s16 f24;
    s16 f26;
    s16 f28;
    u8 pad2A[2];
    s16 f2C;
    s16 f2E;
    s16 f30;
    u8 pad32[2];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0xA];
    s32 f44;
    s32 f48;
    Mat8457C f4C;
    u8 pad6C[4];
    SprInfo8457C *f70;
    u8 pad74[8];
} Slot8457C;
typedef struct {
    u8 pad0[0x7800];
    void *f7800;
} Buf8457C;

extern Mat8457C D_800e9134;
extern Mat8457C D_800e9154;
extern Slot8457C D_800ebda8[96];
extern Slot8457C D_800eec28[];
extern u8 D_80120524[];

extern void func_80040e58(s32 *, Mat8457C *);
extern void func_800424ec(Mat8457C *, Mat8457C *, Mat8457C *);
extern void func_80042d60(Mat8457C *);
extern void func_80042dac(Mat8457C *);
extern void func_80043620(void);
extern s32 func_80043648(s32, void *, void *);
extern u8 func_8004a328(void *, s32, Vec3i *);
extern s32 func_80083d2c(Vec3i *, s32);
extern u16 func_80084a84(void *, Slot8457C *, s32, s32, u32, s32, s32, s32);
extern void func_80084e04(Slot8457C *, s32, s32, u32, s32, s32, s32);
s32 func_8008457c(void);

void func_80084510(void) {
    extern S84510 D_800c76b0;

    s32 pad[2];
    (void)pad;
    if (!(D_800c76b0.f19a80 & 0x80000) || (D_800c76b0.f19a3c & 0x04000100) != 0x04000000) {
        func_8008457c();
    }
}

void func_8008456c(void) {
    extern Unk8456c D_8011c924;

    D_8011c924.ptr = &D_8011c924;
}

s32 func_8008457c(void) {
    extern Sys8457C D_800c76b0;
    extern Buf8457C D_8011c924;

    Mat8457C m1;
    Mat8457C m2;
    Mat8457C m3;
    Vec3i pos2;
    s32 sp90;
    s32 sp94;
    u32 sp98;
    s32 sp9C;
    Slot8457C *p;
    u8 *dst;
    Sys8457C *g;
    Mat8457C *mat0;
    Mat8457C *mat1;
    u8 *end_buf;
    s32 mode, a2, a6;

    func_80043620();
    g = &D_800c76b0;
    dst = (u8 *)&D_8011c924;
    {
        u8 *cam = (u8 *)g->f1827C;
        sp98 = ((CamData8457C *)(cam + (D_800c76b0.f215FC << 5)))->f6A >> 7;
    }
    p = D_800eec28;
    sp90 = g->f18290;
    mat0 = &D_800e9134;
    mat1 = &D_800e9154;
    end_buf = D_80120524;
    func_80042d60(mat0);
    func_80042dac(mat0);
loop:
    p--;
    {
        u16 flags;
        mode = p->f34;
        a2 = p->f36;
        a6 = p->f38;
        m2.t.x = mode;
        m2.t.y = a2;
        m2.t.z = a6;
        if (((u32)a2 << 1) & 1U) { a2 += 1; }
        flags = p->f18;
        if (flags != 0) {
            SprInfo8457C *info = &p->f70[p->f21];
            s32 cnt = info->f01;
            if ((flags & 0xA000) == 0xA000 && func_80083d2c(&m2.t, sp90) != 0) {
                if (cnt != 0) {
                    mode = 0x2C;
                    if (flags & 0x1000) {
                        mode = 0x2E;
                    }
                    a2 = info->f03;
                    a6 = info->f00;
                    if (flags & 0x200) {
                        m2.t.x = p->f2C + p->f24;
                        m2.t.y = p->f2E + p->f26;
                        m2.t.z = p->f30 + p->f28;
                        func_80040e58(&p->f44, &m2);
                        func_800424ec(&p->f4C, &m2, &m3);
                        func_800424ec(mat0, &m3, &m1);
                        func_80042d60(&m1);
                        func_80042dac(&m1);
                        if (D_800c76b0.f19A5C & 0x10000) {
                            if ((u32)(cnt * 0x50) + (u32)dst < (u32)end_buf) {
                                func_80084e04(p, a2, cnt, sp98, sp94, mode, a6);
                                pos2.x = p->f34;
                                pos2.y = p->f36;
                                pos2.z = p->f38;
                                if (func_8004a328(g->f1827C->f24 + (D_800c76b0.f215FC << 5), g->f19A41, &pos2) != 0) {
                                    func_800424ec(mat1, &m3, &m1);
                                    func_80042d60(&m1);
                                    func_80042dac(&m1);
                                    goto call_e04;
                                }
                                sp9C = 1;
                            } else {
                                p->f18 = 0;
                            }
                        } else if (dst + cnt * 0x28 < end_buf) {
                        call_e04:
                            func_80084e04(p, a2, cnt, sp98, sp94, mode, a6);
                            sp9C = 1;
                        } else {
                            p->f18 = 0;
                        }
                    } else {
                        if (sp9C != 0) {
                            func_80042d60(mat0);
                            func_80042dac(mat0);
                            sp9C = 0;
                        }
                        if (D_800c76b0.f19A5C & 0x10000) {
                            s32 sz = cnt * 0x28;
                            u8 *next = dst + sz;
                            if (next + sz < end_buf) {
                                if (func_80084a84(dst, p, a2, cnt, sp98, sp94, mode, a6) != 0) {
                                    dst = next;
                                }
                                pos2.x = p->f34;
                                pos2.y = p->f36;
                                pos2.z = p->f38;
                                if (func_8004a328(g->f1827C->f24 + (D_800c76b0.f215FC << 5), g->f19A41, &pos2) != 0) {
                                    func_80042d60(mat1);
                                    func_80042dac(mat1);
                                    if (func_80084a84(dst, p, a2, cnt, sp98, sp94, mode, a6) != 0) {
                                        dst += sz;
                                    }
                                    sp9C = 1;
                                }
                            } else {
                                p->f18 = 0;
                            }
                        } else {
                            u8 *next = dst + cnt * 0x28;
                            if (next >= end_buf) {
                                p->f18 = 0;
                            } else if (func_80084a84(dst, p, a2, cnt, sp98, sp94, mode, a6) != 0) {
                                dst = next;
                            }
                        }
                    }
                }
            }
        }
    }
    if (p != D_800ebda8) {
        goto loop;
    }
    D_8011c924.f7800 = dst;
    D_800c76b0.f18204 = func_80043648(D_800c76b0.f18204, &D_8011c924, dst);
    return D_800c76b0.f18204;
}
