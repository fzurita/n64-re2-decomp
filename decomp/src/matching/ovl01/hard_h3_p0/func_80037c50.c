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
    u32 f00;
    s16 f04;
    s16 f06;
    u32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} EffHead;

typedef struct {
    s32 w[8];
} Mat32;

typedef struct {
    s32 f0;
    u16 f4;
} Arg4_6;

typedef struct {
    u16 f18;
    s8 f1A;
    s8 f1B;
    u32 f1C;
    s16 f20;
    u16 f22;
    s32 f24;
    u32 f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    s32 f34;
    s16 f38;
    u16 f3A;
    s32 f3C;
    s32 f40;
    s32 f44;
    union {
        s32 w;
        u16 hi;
    } f48;
    Mat32 f4C;
    Mat32 *f6C;
    void *f70;
    void *f74;
    EffHead *f78;
} EffBody;

typedef struct {
    EffHead head;
    EffBody body;
} Eff7C;

extern s16 func_800844cc(s32);
extern u32 func_800844e4(u32);
extern u8 *D_800ebba8[];
extern u8 *D_800ebca8[];
extern Eff7C D_800ebda8[96];
extern u8 D_800ebdc0[];

s32 func_80037c50(u32 arg0, u16 arg1, Mat32 *arg2, s32 *arg3, Arg4_6 *arg4) {
    u32 bank = arg0 >> 24;
    u8 *p_ca8 = D_800ebca8[bank];
    u32 id = (arg0 & 0x00FF0000) >> 16;
    u8 *p_ba8;
    s32 cnt;
    s32 hdr_off;
    s32 idx;
    s32 first_idx;
    Eff7C *e;

    p_ca8 += func_800844cc(*(s16 *)(p_ca8 + (id & 7) * 2)) * 4;
    cnt = func_800844cc(*(s16 *)p_ca8);
    idx = 96;
    p_ca8 += 4;
    p_ba8 = D_800ebba8[bank];
    hdr_off = func_800844cc(*(s16 *)p_ba8) * 4 + 4;

    while (idx != 0) {
        idx--;
        if (D_800ebda8[idx].body.f18 == 0) {
            goto found1;
        }
    }
    return -1;
found1:
    e = &D_800ebda8[idx];
    e->body.f18 = 0xA003;
    e->body.f1A = 0;
    e->body.f1B = 0;
    e->body.f1C = func_800844e4((id << 16) | bank);
    first_idx = idx;
    e->body.f20 = func_800844cc(p_ba8[0xA]);
    e->body.f22 = arg1;
    e->body.f24 = 0;
    e->body.f28 = func_800844e4((u32)func_800844cc(*(s16 *)(p_ba8 + 6)) << 16);
    if (arg3 != NULL) {
        e->body.f2C = arg3[0];
        e->body.f30.w = arg3[1];
    } else {
        e->body.f2C = 0;
        e->body.f30.w = 0;
    }
    e->body.f30.h.lo = *(u16 *)(p_ba8 + 4) + ((id >> 3) << 6);
    e->body.f40 = 0x100;
    e->body.f34 = 0;
    e->body.f38 = 0;
    e->body.f3A = arg0;
    e->body.f3C = 0;
    e->body.f44 = 0;
    e->body.f48.w = 0;
    e->body.f4C = *arg2;
    e->body.f6C = arg2;
    e->body.f70 = p_ba8 + 8;
    e->body.f74 = p_ba8 + hdr_off * 2;
    e->body.f78 = (EffHead *)(p_ca8 + 4);
    e->head.f00 = *(u32 *)(p_ca8 + 4);
    cnt--;
    e->head.f04 = func_800844cc(e->body.f78->f04);
    e->head.f06 = func_800844cc(e->body.f78->f06);
    e->head.f08 = e->body.f78->f08;
    e->head.f0C = func_800844cc(e->body.f78->f0C);
    e->head.f0E = func_800844cc(e->body.f78->f0E);
    e->head.f10 = func_800844cc(e->body.f78->f10);
    e->head.f12 = func_800844cc(e->body.f78->f12);
    e->head.f14 = func_800844cc(e->body.f78->f14);
    e->head.f16 = func_800844cc(e->body.f78->f16);
    e->body.f44 = arg4->f0;
    e->body.f48.hi = arg4->f4;

    while (cnt != 0) {
        u8 *cur;
        s32 step;
        while (idx != 0) {
            idx--;
            if (D_800ebda8[idx].body.f18 == 0) {
                goto found2;
            }
        }
        return -2;
found2:
        e = &D_800ebda8[idx];
        e->body.f18 = 0xA003;
        e->body.f1B = 0;
        e->body = *(EffBody *)(D_800ebdc0 + first_idx * sizeof(Eff7C));
        e->body.f1A = first_idx;
        cur = p_ca8;
        step = cnt;
        do {
            step--;
            cur += func_800844cc(*(s16 *)cur) * 0x18 + 4;
        } while (step != 0);
        cur += 4;
        e->body.f78 = (EffHead *)cur;
        e->head.f00 = *(u32 *)cur;
        cnt--;
        e->head.f04 = func_800844cc(e->body.f78->f04);
        e->head.f06 = func_800844cc(e->body.f78->f06);
        e->head.f08 = e->body.f78->f08;
        e->head.f0C = func_800844cc(e->body.f78->f0C);
        e->head.f0E = func_800844cc(e->body.f78->f0E);
        e->head.f10 = func_800844cc(e->body.f78->f10);
        e->head.f12 = func_800844cc(e->body.f78->f12);
        e->head.f14 = func_800844cc(e->body.f78->f14);
        e->head.f16 = func_800844cc(e->body.f78->f16);
        e->body.f44 = arg4->f0;
        e->body.f48.hi = arg4->f4;
    }
    return first_idx;
}
