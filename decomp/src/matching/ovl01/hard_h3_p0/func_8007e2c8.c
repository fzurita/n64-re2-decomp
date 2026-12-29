typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 f00;
    u8 pad04[1];
    s8 f05;
    u8 f06;
    u8 pad07[0x19B];
    u8 f1A2;
    u8 pad1A3[0x45];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    union {
        s16 f1F6;
        struct {
            u8 f1F6_hi;
            u8 f1F7;
        } b;
    } u1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xD];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[8];
    s32 f22C;
    s32 f230;
    u8 pad234[0x33];
    u8 f267;
    u8 pad268[7];
    u8 f26F;
} Obj7e2c8;

typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} Global7e2c8;

extern void func_80032bd8(Obj7e2c8 *, s32, s32);
extern void func_80032ef4(Obj7e2c8 *, s32, s32);
extern s32 func_80032f64(Obj7e2c8 *, s32, s32);
extern void func_800334c8(Obj7e2c8 *, s32, s32, s32);
extern void func_80077f30(s32, s32, Obj7e2c8 *);
extern void func_80083758(void *, s32, s8);
extern s32 func_80089d54(Obj7e2c8 *, s32, s32, s32);
extern Global7e2c8 D_800c76b0;
extern s32 D_800e8d00;

void func_8007e2c8(Obj7e2c8 *arg0) {
    u8 tbl[2] = { 0, 3 };
    s32 v1;
    s32 a0;
    s32 a1;
    s32 t;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x700;
        arg0->f06 = 1;
        arg0->f26F |= 0x80;
    case 1:
        func_80032ef4(arg0, arg0->f1F4, 0x50);
        if (func_80032f64(arg0, arg0->f1F4, 0x28) == 0) {
            arg0->f06 = 2;
            func_80032ef4(arg0, arg0->f1F4, 0x50);
        }
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    case 2:
        {
            s32 tmp;
            t = tbl[arg0->f206];
            tmp = arg0->f1A2;
            a0 = arg0->u1F6.b.f1F7;
            a1 = tmp + a0;
            arg0->f06 = 3;
            arg0->f1A2 = a1;
            arg0->f1E8 = (t << 24) + 0x300;
            if (arg0->f206 != 0) {
                s32 v;
                do { do { v = a0; } while (0); } while (0);
                if (((u32)a0 << 1) & 1U) { v = 0; }
                arg0->f1A2 = a1 - (v << 1);
                if (((u32)arg0 << 1) & 1U) { tmp = arg0->f00; arg0->f1E8 = tmp; }
            }
        }
    case 3:
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
            arg0->f06 = 4;
            arg0->f1E8 = (tbl[arg0->f206] + 1) << 24;
            if (--arg0->u1F6.f1F6 == 0) {
                arg0->f06 = 5;
                arg0->f1E8 = (tbl[arg0->f206] + 2) << 24;
            }
        }
        func_80032bd8(arg0, 0, 0);
        break;
    case 4:
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
            if (--arg0->u1F6.f1F6 == 0) {
                arg0->f06 = 5;
                arg0->f1E8 = (tbl[arg0->f206] + 2) << 24;
            }
        }
        func_80032bd8(arg0, 0, 0);
        break;
    case 5:
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
            arg0->f00 &= ~8;
            arg0->f26F &= 0x7F;
            func_80083758(&D_800e8d00, arg0->f267, -9 | (s32)(((u32)arg0 << 1) & 1U));
            arg0->f05 = 6;
            arg0->f06 = 0;
        }
        func_80032bd8(arg0, 0, 0);
        break;
    }
    v1 = *arg0->f214;
    if (v1 & 0x4000) {
        func_80077f30(1, (((u32)(v1 & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 4;
    }
}
