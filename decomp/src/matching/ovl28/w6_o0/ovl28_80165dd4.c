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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80066288();
extern s32 func_80089d54();
extern s8 ovl28_D_80168f4e;
extern s8 ovl28_D_80168f4f;
extern s8 ovl28_D_80168fe8[];
void ovl28_80165dd4(void *arg0, s32 arg1, s32 arg2) {
    u8 *p;
    s32 i;
    s32 temp_s0;
    s32 temp_s1;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        i = 0x10;
        p = (*(u8 **)((s8 *)(arg0) + (0x234)));
        do {
            i -= 1;
            *(s32 *)p |= 0x4000;
            p += 0x178;
        } while (i != 0);
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x758)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x8D0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0xEB0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1028)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x11A0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1318)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1490)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1608)) &= ~0x4000;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = 0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10)) = 0x1000;
        func_80066288(arg0, p);
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
    case 3:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        func_800334c8(arg0, temp_s0, temp_s1, 0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, temp_s0, temp_s1, 0x80));
        func_80032b5c(arg0, 0);
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        }
        break;
    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x10) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
            func_80089d54(arg0, arg1, arg2, 0x80);
        }
        break;
    case 6:
        break;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 8) {
        u8 *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = *(u8 **)(p + 0x120);
        *(u16 *)(m + 0x10) = (u16)(*(u16 *)(m + 0x10) - ((*(s8 *)((s8 *)(arg0) + (0x207))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x207))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) + 1);
        }
        if (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10) < 0) {
            *(s16 *)((*(u8 **)(p + 0x120)) + 0x10) = 0;
        }
        func_80066288(arg0, p);
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x20) {
        ovl28_D_80168f4e = -0xA;
        ovl28_D_80168f4f = 0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x40) {
        ovl28_D_80168f4e = -0xA;
        ovl28_D_80168f4f = -0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x80) {
        ovl28_D_80168f4e = 0;
        ovl28_D_80168f4f = 0;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x100) {
        u8 *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = *(u8 **)(p + 0x120);
        *(u16 *)(m + 0x10) = (u16)(*(u16 *)(m + 0x10) + ((*(s8 *)((s8 *)(arg0) + (0x206))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x206))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) + 1);
        }
        if (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10) >= 0x1001) {
            *(s16 *)((*(u8 **)(p + 0x120)) + 0x10) = 0x1000;
        }
        func_80066288(arg0, p);
    }
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x178;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (ovl28_D_80168fe8[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    func_80066288(arg0, p);
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x2F0;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (ovl28_D_80168fe8[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    func_80066288(arg0, p);
}
