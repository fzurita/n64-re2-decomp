typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    s16 a[5];
} Arr7ddc0;

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[2];
    s16 f1F4;
} Arg7ddc0;

extern void func_80089d54(Arg7ddc0 *, s32, s32, s32);
extern Arr7ddc0 D_800b9c28;

void func_8007ddc0(Arg7ddc0 *arg0, s32 arg1, s32 arg2) {
    Arr7ddc0 tbl = D_800b9c28;
    s32 idx = arg0->f1F0 >> 13;

    if (*((u8 *)arg0 + 7) == 0) {
        s32 v;
        *((u8 *)arg0 + 7) = 1;
        if (((u32)arg0 << 1) & 1U) { idx = arg1; }
        v = tbl.a[idx & 0xFFFF];
        arg0->f1F4 = 30;
        arg0->f1E8 = (v << 24) + 0x700;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (--arg0->f1F4 == 0) {
        arg0->f6 = 0x300;
    }
}
