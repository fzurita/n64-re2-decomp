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

typedef struct S7db74Obj S7db74Obj;
struct S7db74Obj {
    u8 pad0[6];
    union {
        s16 f06;
        struct {
            u8 f06_b;
            u8 f07;
        } b;
    } u06;
    u8 pad1[0x28 - 8];
    s32 f28;
    u8 pad2[4];
    s32 f30;
    u8 pad3[0x1A8 - 0x34];
    s16 f1a8;
    u8 pad4[0x1E8 - 0x1AA];
    union {
        s32 f1e8;
        struct {
            u8 pad[2];
            s8 f1ea;
        } b;
    } u1e8;
    u8 pad5[0x207 - 0x1EC];
    s8 f207;
    u8 pad6[0x250 - 0x208];
    S7db74Obj *f250;
    u8 pad7[0x25C - 0x254];
    u8 f25c;
    u8 pad8[1];
    s16 f25e;
    u8 pad9[0x2B8 - 0x260];
    u16 f2b8;
};

extern void func_80032dbc(S7db74Obj *, s32, s32, s32);
extern void func_8005c3e8(S7db74Obj *);
extern u8 func_80089d54(S7db74Obj *, s32, s32, s32);

void func_8007db74(S7db74Obj *arg0, s32 arg1, s32 arg2) {
    switch (arg0->u06.b.f07) {
    case 0:
        arg0->u1e8.f1e8 = 0x09000700;
        arg0->f25c |= 0x12;
        arg0->u06.b.f07 = 1;
        arg0->f207 = 6;
        arg0->f2b8 |= 0x4000;
        if (arg0->f1a8 != 0 && arg0->f1a8 < arg0->f25e) {
            func_8005c3e8(arg0);
        }
    case 1:
        if (arg0->f250 != arg0) {
            func_80032dbc(arg0, arg0->f250->f28, arg0->f250->f30, 0xD8);
        }
        arg0->u06.b.f07 += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->u06.f06 = 0x100;
        arg0->u1e8.b.f1ea = 7;
        break;
    }
}
