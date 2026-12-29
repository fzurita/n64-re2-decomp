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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s16 mat3[3][3];
    u8 pad_0x1A[2];
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
    s16 f_0x28;
    s16 f_0x2A;
    s16 f_0x2C;
    u8 pad_0x2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 f_0x14;
        } u;
    } m38;
    s32 f_0x58;
    s16 f_0x5C;
    u8 pad_0x5E[2];
    s32 f_0x60;
    void *f_0x64;
    u8 pad_0x68[0x40];
    s32 f_0xA8;
    s32 f_0xAC;
    u8 pad_0xB0[4];
    s32 f_0xB4;
    u8 pad_0xB8[4];
    s32 f_0xBC;
    u8 pad_0xC0[8];
    s32 f_0xC8;
    s32 f_0xCC;
    u8 pad_0xD0[0x40];
    u8 f_0x110;
    u8 pad_0x111[0x1B];
    s32 f_0x12C;
    u8 pad_0x130[0x48];
} Part5A3D0;

typedef struct {
    u8 pad_0[8];
    u8 f_0x8;
    u8 pad_9[0x19A];
    u8 f_0x1A3;
    u8 pad_1A4[6];
    u16 f_0x1AA;
    u8 pad_1AC[0x70];
    u32 f_0x21C;
    u32 f_0x220;
    u8 pad_224[0x10];
    Part5A3D0 *f_0x234;
} Obj5A3D0;

typedef struct {
    u8 pad_0[0x18274];
    Part5A3D0 *f_18274;
} SysC76B0;

typedef struct {
    u8 pad_0[0x4C];
    void *f_0x4C;
    u8 pad_50[0x58];
} Work5A3D0;

typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
} ModelHdr;

extern s32 func_80004cfc(s32, void *, s32, void *);
extern u32 func_80005e84(u16, u32);
extern u32 func_80005ee8(u16, u32);
extern void func_800824b8(void *);
extern void func_80085398(void *, void *, void *);
extern void *func_800874d4(void *, s32 *, s32 *, s32, s32);
extern void func_80087868(Work5A3D0 *, s32);

extern s32 D_800b907c;
extern s32 D_800b9084;
extern u32 D_800c52dc;
extern SysC76B0 D_800c76b0;
extern MATRIX D_800e9028;
extern s16 D_800e9048[3][3];
extern s32 *D_80110cd0[];
extern s32 *D_80110d10[];
extern u32 *D_80110d50[];
extern u32 *D_80110d90[];
extern void (*D_80110dd0[])(Obj5A3D0 *);
extern u32 D_80110e20;
extern s32 D_80111160;

void func_8005a3d0(Obj5A3D0 *arg0) {
    Work5A3D0 work;
    s32 spC0;
    s32 spC4;
    u8 *buf_start;
    Part5A3D0 *p;
    Part5A3D0 *base;
    u8 *buf;
    u8 *buf_alt;
    ModelHdr *hdr;
    s32 idx;
    s32 kind;
    s32 id2;
    s32 n_parts;
    s32 model_off;
    u8 part_no;
    s32 i, j;

    u16 flg;
    p = D_800c76b0.f_18274;
    flg = arg0->f_0x1AA;
    base = p;
    buf_start = buf = (u8 *)base + 0x1D60;
    idx = flg & 0xFFF;
    kind = arg0->f_0x8;
    if (idx >= 0x14) {
        idx = 0;
        arg0->f_0x1AA = flg & 0xF000;
    }
    buf_alt = (u8 *)base + 0x3D60;
    func_80085398(buf, buf_alt, &D_800b907c);

    id2 = D_80110d10[kind][idx];
    spC0 = 0;
    spC4 = 0;
    if (id2 >= 0) {
        buf = func_800874d4(buf, &spC0, &spC4, id2, 0);
    }
    if ((u32)(buf - buf_start) < 0x2000U) {
        buf = buf_alt;
    }

    hdr = (ModelHdr *)buf;
    buf += func_80004cfc(D_80110cd0[kind][idx], buf, 0, &D_800b9084);
    buf = (u8 *)(((u32)buf + 7) & ~7);
    func_800824b8(hdr);
    work.f_0x4C = hdr;
    func_80087868(&work, id2);

    n_parts = hdr->f_0x4;
    model_off = hdr->f_0x8;
    part_no = arg0->f_0x1A3;
    arg0->f_0x220 = (u32)buf;
    arg0->f_0x1A3 = part_no + n_parts;
    D_80111160 = n_parts;

    buf = (u8 *)((func_80005e84((u16)D_80110d50[kind][idx], (u32)buf) + 7) & ~7);
    arg0->f_0x21C = (u32)buf;
    buf = (u8 *)((func_80005ee8((u16)D_80110d90[kind][idx], (u32)buf) + 7) & ~7);

    do {
        s16 *dst_row;
        s16 *src_row;

        p->f_0x64 = &D_800e9028;
        p->f_0x12C = 0;
        p->f_0x28 = 0;
        p->f_0x1C = 0;
        p->f_0x2A = 0;
        p->f_0x20 = 0;
        p->f_0x2C = 0;
        p->f_0x24 = 0;
        p->m38.m = D_800e9028;
        dst_row = &p->mat3[0][0];
        i = 2;
        src_row = &D_800e9048[0][0];
        do {
            s16 *dst = dst_row;
            s16 *src;
            j = 2;
            src = src_row;
            do {
                *dst++ = *src++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        p->f_0xCC = -1;
        p->f_0x4 = 0;
        p->f_0x60 = 0x808080;
        p->f_0x58 = 0;
        p->f_0x5C = 0;
        p->f_0x0 = 0;
        p->f_0xC8 = model_off;
        model_off += 0x10;
        p->f_0x110 = part_no;
        part_no++;
        p->m38.u.f_0x14 = 0;
        p->f_0xB4 = 0;
        p->f_0xBC = 0;
        p->f_0xA8 = spC0;
        p->f_0xAC = spC4;
        p++;
    } while (--n_parts != 0);

    p = base;
    base = arg0->f_0x234 + 11;
    base->f_0xA8 = p->f_0xA8;
    base->f_0xC8 = p->f_0xC8;
    base->f_0xB4 = p->f_0xB4;
    base->f_0xBC = p->f_0xBC;
    base->f_0xA8 = p->f_0xA8;
    base->f_0xAC = p->f_0xAC;

    D_80110dd0[arg0->f_0x1AA & 0xFFF](arg0);
    if (D_800c52dc + 0x3B800 < (u32)buf) {
        u32 c = 0x3B800;
        D_80110e20 = ((u32)buf - c) - D_800c52dc;
    }
}
