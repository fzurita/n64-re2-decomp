typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern u32 func_80033604(void);
extern s32 func_800339dc();
extern s32 func_80036ed8();
extern void func_80089d54();
extern void ovl36_80162084(void *, s32, s32, s32);
extern s32 D_800e1130;
extern u8 ovl36_D_80163040[];
extern u8 ovl36_D_8016304c[];

void ovl36_80161d84(u8 *arg0, s32 arg1, s32 arg2) {
    u32 i;
    u8 *p;

    p = arg0 + 0x2B4;
    *(s32 *)(arg0 + 4) = (ovl36_D_80163040[*(u16 *)(arg0 + 0x1AA) & 0xF] << 16) + 0x01000000;
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    for (i = 0; i < 12; i++) {
        *(s32 *)(arg0 + 0x2B4 + i * 4) = 0;
    }
    *(s16 *)(arg0 + 0x1F2) = 1;
    *(s8 *)(arg0 + 0x1ED) = 0xD;
    *(s8 *)(arg0 + 0x1EE) = 0xD;
    *(s8 *)(arg0 + 0x1EF) = 0xD;
    *(u32 *)arg0 |= 0x04400002;
    func_800339dc(arg0 + 0x208, 0, 0xC801F4, 0, arg0 + 0x28);
    *(s32 **)(arg0 + 0x250) = &D_800e1130;
    *(s32 *)(arg0 + 0x284) = 1;
    *(s16 *)(arg0 + 0x134) = -0xC8;
    *(s16 *)(arg0 + 0x136) = 0x64;
    *(s16 *)(arg0 + 0x138) = 0x64;
    *(s16 *)(arg0 + 0x13A) = 0xC8;
    *(s16 *)(arg0 + 0x12C) = 0xC8;
    *(s16 *)(arg0 + 0x12E) = 0xC8;
    *(s16 *)(arg0 + 0x28A) = 0xC8;
    *(s8 *)(arg0 + 0x25C) = 1;
    *(s8 *)(arg0 + 0x25D) = 0;
    *(s16 *)(arg0 + 0x130) = 0;
    *(s16 *)(arg0 + 0x132) = 0;
    *(s8 *)(arg0 + 0x1A2) = 0;
    *(s8 *)(p + 2) = 0;
    *(s8 *)(p + 3) = 0xF;
    *(s8 *)(p + 4) = 0;
    *(s32 *)(arg0 + 0x1E8) = (func_80033604() & 0xF) << 16;
    func_80089d54(arg0, arg1, arg2, 0x80);
    {
        u32 flags = *(u32 *)arg0 | 0x400000;
        s32 sw_id;
        if (((u32)arg0 << 1) & 1U) {
            s32 t0 = *(s32 *)(arg0 + 0x10);
            s32 t1 = *(s32 *)(arg0 + 0x14);
            s32 t2 = *(s32 *)(arg0 + 0x18);
            s32 t3 = *(s32 *)(arg0 + 0x1C);
            s32 t4 = *(s32 *)(arg0 + 0x20);
            s32 t5 = *(s32 *)(arg0 + 0x24);
            s32 t6 = *(s32 *)(arg0 + 0x28);
            flags = t6;
            *(s32 *)(arg0 + 0x2C) = t0 + t1 + t2 + t3 + t4 + t5;
        }
        sw_id = *(u16 *)(arg0 + 0x1AA);
        *(u32 *)arg0 = flags;
        switch (sw_id) {
    case 0x6001:
        {
            u16 a = *(u16 *)(arg0 + 0x1E0);
            u16 b = *(u16 *)(arg0 + 0x1E4);
            *(u32 *)arg0 = flags | 0x400;
            *(s16 *)(arg0 + 0x68) = 0;
            *(s16 *)(arg0 + 0x64) = 0;
            *(u16 *)(arg0 + 0x34) = a;
            *(u16 *)(arg0 + 0x38) = b;
            if (((u32)arg0 << 2) & 1U) *(u16 *)(arg0 + 0x38) = b;
        }
        goto set_y;
    case 0x6002:
        *(u32 *)arg0 = flags | 0x80400;
        *(u8 *)(p + 0xA) = ovl36_D_8016304c[func_80036ed8(arg0, 0, 0x3A, 0)];
        break;
    case 0x2003:
        ovl36_80162084(arg0, (func_80033604() & 0xFF) * 0x10, 0, 0x400);
        break;
    case 0x2004:
        ovl36_80162084(arg0, 0x400, ((func_80033604() & 0xFF) * 0x10) + 0x400, 0);
        break;
    case 0x2005:
        ovl36_80162084(arg0, (func_80033604() & 0xFF) * 0x10, 0, -0x400);
        break;
    case 0x2006:
        ovl36_80162084(arg0, -0x400, ((func_80033604() & 0xFF) * 0x10) + 0x400, 0);
        break;
    case 0x2008:
        *(s8 *)(arg0 + 0x2C0) = 1;
    default:
    set_y:
        *(s16 *)(arg0 + 0x66) = (func_80033604() & 0xFF) * 0x10;
        break;
    }
    }
    *(u16 *)(arg0 + 0x1E0) = 0;
    *(s16 *)(arg0 + 0x1E2) = 0;
    *(u16 *)(arg0 + 0x1E4) = 0;
}
