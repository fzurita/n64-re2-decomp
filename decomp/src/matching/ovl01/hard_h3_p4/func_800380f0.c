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
    s32 m[8];
} Mat380F0;

typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
    s32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} Data380F0;

typedef struct {
    u16 f18;
    s8 f1A;
    s8 f1B;
    s32 f1C;
    s16 f20;
    s16 f22;
    s32 f24;
    s32 f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 lo;
            s16 hi;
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
        u16 h;
    } f48;
    Mat380F0 mat;
    Mat380F0 *f6C;
    void *f70;
    void *f74;
    Data380F0 *f78;
} Sub380F0;

typedef struct {
    s32 f00;
    s16 f04;
    s16 f06;
    s32 f08;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    Sub380F0 sub;
} Slot380F0;

typedef struct {
    s16 f00;
    s16 f02;
    u16 f04;
    s16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
} Hdr380F0;

typedef struct {
    s32 f00;
    u16 f04;
} Arg4_380F0;

extern s16 func_800844cc(s16);
extern s32 func_800844e4(s32);

extern Hdr380F0 *D_800ebba8[];
extern s16 *D_800ebca8[];
extern Slot380F0 D_800ebda8[96];
extern u8 D_800ebdc0[];

s32 func_800380f0(u32 arg0, u32 arg1, Mat380F0 *arg2, s32 *arg3, Arg4_380F0 *arg4) {
    u32 bank;
    u32 id;
    s16 *seq;
    Hdr380F0 *hdr;
    s32 cnt;
    s32 sp10;
    s32 idx;
    s32 first_idx;
    Slot380F0 *p;
    Slot380F0 *q;

    bank = arg0 >> 24;
    seq = D_800ebca8[bank];
    id = (arg0 >> 16) & 0xFF;
    seq = (s16 *)((u8 *)seq + (func_800844cc(seq[(id | (((u32)id << 1) & 1U)) & 7]) << 2));
    idx = 96;
    cnt = func_800844cc(*seq);
    seq += 2;
    hdr = D_800ebba8[bank];
    sp10 = (func_800844cc(hdr->f00) << 2) + 4;
    q = &D_800ebda8[idx];
    do {
        q--;
        idx--;
        if (q->sub.f18 == 0) {
            p = q;
            goto found1;
        }
    } while (idx != 0);
    return -1;

found1:
    p->sub.f1A = 0;
    p->sub.f1B = 0;
    p->sub.f18 = 0xA003;
    p->sub.f1C = func_800844e4(bank + ((arg1 << 8) & 0xFFFF) + (id << 16));
    first_idx = idx;
    p->sub.f20 = func_800844cc(hdr->f0A);
    p->sub.f22 = arg1 >> 16;
    p->sub.f24 = 0;
    p->sub.f28 = func_800844e4(func_800844cc(hdr->f06) << 16);
    if (arg3 != NULL) {
        p->sub.f2C = arg3[0];
        p->sub.f30.w = arg3[1];
    } else {
        p->sub.f2C = 0;
        p->sub.f30.w = 0;
    }
    {
        u16 f04 = hdr->f04;
        p->sub.f40 = 0x100;
        p->sub.f34 = 0;
        p->sub.f38 = 0;
        p->sub.f3A = arg0;
        p->sub.f3C = 0;
        p->sub.f44 = 0;
        p->sub.f48.w = 0;
        p->sub.f30.h.hi = f04 + ((id >> 3) << 6);
    }
    p->sub.mat = *arg2;
    p->sub.f6C = arg2;
    p->sub.f70 = (u8 *)hdr + 8;
    p->sub.f74 = (u8 *)hdr + (sp10 * 2);
    p->sub.f78 = (Data380F0 *)(seq + 2);
    p->f00 = p->sub.f78->f00;
    cnt--;
    p->f04 = func_800844cc(p->sub.f78->f04);
    p->f06 = func_800844cc(p->sub.f78->f06);
    p->f08 = p->sub.f78->f08;
    p->f0C = func_800844cc(p->sub.f78->f0C);
    p->f0E = func_800844cc(p->sub.f78->f0E);
    p->f10 = func_800844cc(p->sub.f78->f10);
    p->f12 = func_800844cc(p->sub.f78->f12);
    p->f14 = func_800844cc(p->sub.f78->f14);
    p->f16 = func_800844cc(p->sub.f78->f16);
    if (((u32)p << 1) & 1U) {
        p->f00 = (s32)arg0;
    }
    p->sub.f44 = arg4->f00;
    p->sub.f48.h = arg4->f04;
    if (cnt != 0) {
        Slot380F0 *base_slot = D_800ebda8;
    outer_loop:
        {
            s16 *cur;
            s32 k;
            if (idx == 0) {
                goto err2;
            }
            q = (Slot380F0 *)((u32)(idx * sizeof(Slot380F0)) + (u32)base_slot);
            do {
                q--;
                idx--;
                if (q->sub.f18 == 0) {
                    p = q;
                    goto found2;
                }
            } while (idx != 0);
        err2:
            return -2;

        found2:
            p->sub.f18 = 0xA003;
            p->sub.f1B = 0;
            p->sub = *(Sub380F0 *)(D_800ebdc0 + first_idx * sizeof(Slot380F0));
            p->sub.f1A = first_idx;
            cur = seq;
            k = cnt;
            do {
                k--;
                cur = (s16 *)((u8 *)cur + ((func_800844cc(*cur) * 0x18) + 4));
            } while (k != 0);
            cur += 2;
            p->sub.f78 = (Data380F0 *)cur;
            p->f00 = ((Data380F0 *)cur)->f00;
            cnt--;
            p->f04 = func_800844cc(p->sub.f78->f04);
            p->f06 = func_800844cc(p->sub.f78->f06);
            p->f08 = p->sub.f78->f08;
            p->f0C = func_800844cc(p->sub.f78->f0C);
            p->f0E = func_800844cc(p->sub.f78->f0E);
            p->f10 = func_800844cc(p->sub.f78->f10);
            p->f12 = func_800844cc(p->sub.f78->f12);
            p->f14 = func_800844cc(p->sub.f78->f14);
            p->f16 = func_800844cc(p->sub.f78->f16);
            p->sub.f44 = arg4->f00;
            p->sub.f48.h = arg4->f04;
        }
        if (cnt != 0) {
            goto outer_loop;
        }
    }
    if (((u32)p << 1) & 1U) {
        s32 s0_grab = (s32)first_idx + cnt;
        s32 r = func_800844cc(s0_grab + cnt);
        p->f00 = r + s0_grab;
    }
    return first_idx;
}
