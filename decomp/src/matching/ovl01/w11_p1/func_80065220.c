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
    u32 f0;
    u32 f4;
    u8 f8;
    u8 pad9[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s8 f1E8;
    u8 pad1E9[0xB];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0x70];
    u16 f268;
} Ent65220;

typedef void (*EntFn)(Ent65220 *);

typedef struct {
    u8 pad0[0x18288];
    Ent65220 *cur;
    Ent65220 **end;
    u8 pad18290[0x17D0];
    u32 f19A60;
    u8 pad19A64[0x35C];
    EntFn fn_tbl[1];
} S_c76b0;

extern S_c76b0 D_800c76b0;
extern Ent65220 *D_800e13ec[];

void func_80065220(void) {
    Ent65220 **pp;
    s32 flag;

    if (D_800c76b0.f19A60 & 0x20000000) {
        D_800c76b0.f19A60 &= ~0x20000000;
        flag = 1;
    } else {
        flag = 0;
    }
    pp = D_800e13ec;
    if (pp != D_800c76b0.end) {
        do {
            Ent65220 *ent = *pp;
            D_800c76b0.cur = ent;
            if (ent->f0 & 1) {
                u16 tmp = ent->f1AA;
                s32 f1f4 = ent->f1F4;
                u32 saved;
                ent->f1AA = tmp & 0x7FFF;
                saved = (u16)(tmp & 0x8000);
                D_800c76b0.fn_tbl[ent->f8 - 0x10](ent);
                if (f1f4 != 0) {
                    ent->f4 = (((f1f4 & 0xFF00) - 0x100) << 8) | 0x04000000;
                    ent->f1E8 = f1f4;
                    ent->f268 = ent->f1F6;
                    D_800c76b0.fn_tbl[ent->f8 - 0x10](ent);
                }
                ent->f1AA |= saved;
            }
            pp++;
        } while (pp != D_800c76b0.end);
    }
    if (flag) {
        D_800c76b0.f19A60 |= 0x20000000;
    }
}
