typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x, y, z, pad;
} SVec4;

typedef struct {
    u8 pad0[0x14];
    void *f14;
} Sub208;

typedef struct {
    u8 pad0[0x4C];
    s32 x, y, z;
} Part234;

typedef struct {
    u32 f0;
    union {
        s32 w;
        struct {
            u8 b4, b5, f6, b7;
        } s;
    } f4;
    u8 pad8[0xC];
    u8 mat14[0x18E];
    u8 f1A2;
    u8 pad1A3[0x45];
    union {
        s32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207;
    Sub208 *f208;
    u8 pad20C[8];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[8];
    s32 f22C;
    s32 f230;
    Part234 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x3E];
    u16 f2AE;
} Obj57;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} GlobalC76B0;

typedef struct {
    s32 x, y, z;
} Vec3i;

extern void func_80032b5c(Obj57 *, s32);
extern void func_80032bd8(Obj57 *, s32, s32);
extern void func_80032ef4(Obj57 *, s32, s32);
extern s32 func_80032f64(Obj57 *, s32, s32);
extern void func_800334c8(Obj57 *, s32, s32, s32);
extern void func_8004276c(void *, SVec4 *, SVec4 *);
extern void func_800551e0(void);
extern void func_80077f30(s32, s32, Obj57 *);
extern s32 func_80089d54(Obj57 *, s32, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern Vec3i D_8010dcb8;

void func_80057f74(Obj57 *arg0) {
    u8 tbl[2] = { 0, 3 };
    SVec4 sp18;
    Part234 *p;
    s32 flags;
    sp18.pad = 0;
    sp18.z = 0;
    sp18.y = 0;
    sp18.x = 0;

    switch (arg0->f4.s.f6) {
        case 0:
            arg0->f1E8.w = 0x700;
            arg0->f4.s.f6 = 1;
            D_800c76b0.f19A5C |= 0x40;
            arg0->f26F |= 0x80;
            arg0->f0 |= 4;
        case 1:
            func_80032ef4(arg0, arg0->f1F4, 0x50);
            if (func_80032f64(arg0, arg0->f1F4, 0x28) == 0) {
                arg0->f4.s.f6 = 2;
                func_80032ef4(arg0, arg0->f1F4, 0x50);
            }
            func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
            break;
        case 2:
            arg0->f1E8.w = (tbl[arg0->f206] << 24) + 0x300;
            arg0->f4.s.f6 = 3;
            arg0->f1A2 += arg0->f1F6.b.lo;
            if (arg0->f206 != 0) {
                arg0->f1A2 = arg0->f1A2 - (arg0->f1F6.b.lo << 1);
            }
            arg0->f208->f14 = &D_8010dcb8;
            arg0->f1F4 = 0;
        case 3:
            func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
            if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
                arg0->f4.s.f6 = 4;
                arg0->f1E8.w = (tbl[arg0->f206] + 1) << 24;
                if (--arg0->f1F6.h == 0) {
                    arg0->f4.s.f6 = 5;
                    arg0->f1E8.w = (tbl[arg0->f206] + 2) << 24;
                }
            }
            func_80032bd8(arg0, 0, 0);
            if (arg0->f206 == 0) {
                arg0->f1F4 -= 0x14;
                arg0->f2AE += 0x14;
                if (arg0->f1F4 < -0xC8) {
                    arg0->f1F4 = -0xC8;
                    arg0->f2AE = 0xC8;
                }
            } else {
                arg0->f1F4 += 0x14;
                arg0->f2AE += 0x14;
                if (arg0->f1F4 > 0xC8) {
                    arg0->f1F4 = 0xC8;
                    arg0->f2AE = 0xC8;
                }
            }
            sp18.x = arg0->f1F4;
            goto do_xform;
        case 4:
            func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
            if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
                if (--arg0->f1F6.h == 0) {
                    arg0->f4.s.f6 = 5;
                    arg0->f1E8.w = (tbl[arg0->f206] + 2) << 24;
                }
            }
            goto case45_tail;
        case 5:
            func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
            if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
                arg0->f4.s.f6 = 6;
            }
case45_tail:
            func_80032bd8(arg0, 0, 0);
            sp18.x = 0xC8;
            if (arg0->f206 == 0) {
                sp18.x = -0xC8;
            }
do_xform:
            func_8004276c(arg0->mat14, &sp18, &sp18);
            p = arg0->f234;
            D_8010dcb8.x = sp18.x + p->x;
            D_8010dcb8.y = sp18.y + p->y;
            D_8010dcb8.z = sp18.z + p->z;
            break;
        case 6:
            arg0->f1E8.w = 0x700;
            arg0->f4.s.f6 = 7;
            arg0->f1F4 = 0xC8;
            if (arg0->f206 == 0) {
                arg0->f1F4 = -0xC8;
            }
        case 7:
            if (arg0->f206 != 0) {
                arg0->f1F4 -= 0x32;
                arg0->f2AE -= 0x32;
                if (arg0->f1F4 < 0) {
                    arg0->f1F4 = 0;
                    arg0->f2AE = 0;
                }
            } else {
                arg0->f1F4 += 0x32;
                arg0->f2AE -= 0x32;
                if (arg0->f1F4 > 0) {
                    arg0->f1F4 = 0;
                    arg0->f2AE = 0;
                }
            }
            sp18.x = arg0->f1F4;
            func_8004276c(arg0->mat14, &sp18, &sp18);
            p = arg0->f234;
            D_8010dcb8.x = sp18.x + p->x;
            D_8010dcb8.y = sp18.y + p->y;
            D_8010dcb8.z = sp18.z + p->z;
            func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
            func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
            func_80032b5c(arg0, 0);
            if (arg0->f1E8.b[1] >= 0xAU) {
                arg0->f0 &= ~8;
                func_800551e0();
                arg0->f4.w = 0x01000000;
                D_800c76b0.f19A5C &= ~0x40;
                arg0->f26F &= ~0x80;
                arg0->f0 &= ~4;
                arg0->f208->f14 = &arg0->f234->x;
            }
            break;
    }

    flags = *arg0->f214;
    if (flags & 0x4000) {
        func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 4;
    }
}
