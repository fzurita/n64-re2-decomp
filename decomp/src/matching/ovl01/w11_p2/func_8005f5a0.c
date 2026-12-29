typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x124];
} Part; /* 0x178 */

typedef struct Obj Obj;
struct Obj {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x7E];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part *f234;
    u8 pad238[0x18];
    Obj *f250;
    u8 pad254[0x9];
    u8 f25D;
};

typedef struct {
    u8 pad00[0x1828C];
    Obj **f1828C;
    u8 pad18290[0x19A76 - 0x18290];
    u8 f19A76;
    u8 pad19A77[0x2C1];
    Obj *f19D38[1];
} GlobalC76B0;

extern s32 func_80032e74(Obj *, s32, s32, s32);
extern s32 func_8006ab40(s32 *, s32 *, s32, s32);
extern GlobalC76B0 D_800c76b0;

void func_8005f5a0(Obj *arg0) {
    s32 sp10[3];
    s32 idx;
    s32 seen;
    s32 best;
    s32 prev;
    s32 total;
    s32 cnt;
    s32 start;
    Obj *e;

    idx = 2;
    seen = 0;
    best = 0;
    prev = 0;
    total = D_800c76b0.f19A76;
    cnt = total;
    if (cnt == 0) {
        arg0->f250 = arg0;
        return;
    }
    while (!((e = D_800c76b0.f19D38[idx])->f00 & 1) || (++seen, arg0->f250 != e)) {
        idx++;
        if (--cnt == 0) {
            break;
        }
    }
    start = idx;
    idx = start + 1;
    if (total == seen) {
        idx = 2;
    }
    cnt = total;
    do {
        e = D_800c76b0.f19D38[idx];
        if (e->f00 & 1) {
            s32 ok;
            sp10[0] = e->f120;
            sp10[1] = e->f234[arg0->f25D].f50;
            sp10[2] = e->f128;
            ok = 0;
            if (e->f1F2 >= 0 && func_80032e74(arg0, e->f28, e->f30, 0x400) == 0) {
                ok = (func_8006ab40(&arg0->f234[arg0->f25D].f4C, sp10, 0x80, 1) == 0);
            }
            if (ok != 0 && !(e->f1AA & 0xC000)) {
                prev = best;
                best = idx;
            }
        }
        if (&D_800c76b0.f19D38[idx] == D_800c76b0.f1828C) {
            idx = 2;
        } else {
            idx++;
        }
        cnt--;
    } while (cnt != 0);

    if (best == 0) {
        arg0->f250 = arg0;
        return;
    }
    if (start == best && prev != 0) {
        best = prev;
    }
    arg0->f250 = D_800c76b0.f19D38[best];
}
