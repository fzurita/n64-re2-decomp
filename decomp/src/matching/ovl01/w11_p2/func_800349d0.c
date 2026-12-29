typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x, y, z, pad;
} SVEC;

typedef struct {
    s32 w[4];
} S16B;

typedef struct {
    u8 pad00[0x4C];
    s32 f4C[4];
    u8 pad5C[0xD4];
    u16 f130;
    u8 pad132[2];
    u16 f134;
    u8 pad136[2];
    u16 f138;
    u8 pad13A[2];
    u8 f13C;
    u8 pad13D[0x3B];
} Part; /* 0x178 */

typedef struct Obj Obj;
struct Obj {
    u8 pad00[0x234];
    Part *f234;
    u8 pad238[0x18];
    Obj *f250;
    u8 pad254[8];
    u8 f25C;
    u8 f25D;
};

#define PART_F5A(p) (*(u16 *)((u8 *)(p) + 0x5A))
#define PART_S16B(p) (*(S16B *)((u8 *)(p) + 0x4C))

extern void func_80034bdc(void *, S16B *, SVEC *, s16);

void func_800349d0(Obj *arg0, s16 arg1, u16 *arg2) {
    SVEC sp10;
    S16B sp18;
    Obj *other;
    Part *base;
    Part *p;
    Part *op;
    s16 base_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;
    u32 idx;

    if (arg0->f25C & 1) {
        return;
    }
    other = arg0->f250;
    idx = arg0->f25D;
    base = arg0->f234;
    base_y = PART_F5A(base);
    op = &other->f234[other->f25D];
    p = &base[idx];
    sp18 = PART_S16B(op);
    func_80034bdc(&p->f4C, &sp18, &sp10, (s16)(arg1 + base_y));
    if (arg0->f25C & 2) {
        sp10.y = base_y + (arg1 + PART_F5A(p));
    }
    if (arg0 == other) {
        s16 y = base_y + (arg1 + PART_F5A(p));
        sp10.z = 0;
        sp10.y = y;
    }
    spd = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        spd = p->f13C;
    }
    diff = (sp10.y - arg1) - base_y;
    if (((diff + lim) & 0xFFF) > lim * 2) {
        if (diff & 0x800) {
            sp10.y = (arg1 + base_y) - lim;
        } else {
            sp10.y = lim + (arg1 + base_y);
        }
    }
    {
        u16 py = PART_F5A(p);
        cur = p->f130;
        next_cur = cur - spd;
        delta = spd + (sp10.y - (cur + (base_y + (arg1 + py))));
        delta_mod = delta & 0xFFF;
        p->f130 = next_cur;
        if (!(delta & 0x800)) {
            p->f130 = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->f130 = sp10.y - (base_y + (arg1 + PART_F5A(p)));
        }
    }
    *arg2 = p->f130;
}
