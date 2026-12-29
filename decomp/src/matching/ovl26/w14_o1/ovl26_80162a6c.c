typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x5A];
    s16 f5A;
    u8 pad5C[0x11C];
} Part178;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2C2];
    u8 *f19D3C;
} GlobalC76B0;

extern s16 func_80032e74();
extern void func_80052bd0();
extern void func_80052c6c();
extern s16 ovl26_80166d64();
extern s16 ovl26_80166f84();
extern GlobalC76B0 D_800c76b0;
extern u8 D_800e1130[];

void ovl26_80162a6c(u8 *arg0) {
    s32 sp10;
    u8 *target;
    u8 *sub;
    s32 dist;
    s16 ang;
    s16 res;

    target = (*(u8 *)(arg0 + 0x2B4) != 0) ? D_800c76b0.f19D3C : D_800e1130;
    sub = arg0 + 0x2B4;
    dist = (*(u8 *)(arg0 + 0x2B4) != 0) ? (*(s32 *)(arg0 + 0x290) & 0x3FFFFFFF) : *(s32 *)(arg0 + 0x28C);
    if (*(s16 *)(target + 0x1F2) < 0) {
        return;
    }
    if (D_800c76b0.f19A78 & 0x80) {
        sub[9] = 0x1E;
        sub[8] = 0x1E;
        return;
    }
    {
        s16 res0;
        Part178 *pt = (Part178 *)(*(u8 **)(arg0 + 0x234) + *(u8 *)(arg0 + 0x25D) * 0x178);
        ang = pt->f5A;
        if (sub[0] == 0 && (D_800c76b0.f19A78 & 0x20) && !(*(u16 *)(arg0 + 0x2D4) & 0x8000) && sub[0x19] == 0) {
            res0 = func_80032e74(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), (s16)((*(u8 *)(arg0 + 0x2CD) << 11) + 0x100));
            if (dist < 0xA8D && res0 == 0 && *(s16 *)(target + 0x1F2) == 0) {
                *(s8 *)(arg0 + 5) = 6;
                *(s16 *)(arg0 + 6) = 0;
                *(s16 *)(target + 0x1F2) = -1;
                *(u8 *)(arg0 + 0x26F) |= 0x80;
            }
        } else if (sub[1] == 0 || *(*(u8 **)(sub + 0x1C) + 0x2CD) != 0 || !(D_800c76b0.f19A78 & 0x20)) {
            if (sub[9] == 0) {
                s16 r1 = ovl26_80166f84(arg0, 0xB, 1, &sp10);
                res = ovl26_80166f84(arg0, 0xB, 0x200, &sp10);
                if (sp10 < 0x5DD && res == 0 && ((0x800 - ang) * r1) >= 0 && !(*(u16 *)(arg0 + 0x2D4) & 0x8000) && sub[0] == 0 && !(*(u8 *)(target + 0x26F) & 0x80)) {
                    *(s8 *)(arg0 + 5) = 0xA;
                    *(s16 *)(arg0 + 6) = 0;
                    D_800c76b0.f19A78 |= 0x80;
                    func_80052bd0(3, 0);
                    func_80052c6c(6, 0x96, 0);
                    return;
                }
            }
            *(s16 *)(arg0 + 0x66) += ang;
            res = ovl26_80166d64(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), 0x100);
            *(s16 *)(arg0 + 0x66) -= ang;
            if (dist < 0xFA1 && res == 0 && sub[8] == 0 && !(D_800c76b0.f19A78 & 0x40) && *(u8 *)(target + 4) == 1 && *(u8 *)(target + 5) != 2) {
                *(s8 *)(arg0 + 5) = 4;
                *(s16 *)(arg0 + 6) = 0;
                return;
            }
            *(s16 *)(arg0 + 0x66) += ang;
            res = ovl26_80166d64(arg0, *(s32 *)(target + 0x28), *(s32 *)(target + 0x30), 0x100);
            *(s16 *)(arg0 + 0x66) -= ang;
            if (dist >= 0xFA0 && dist < 0x2329 && res == 0 && sub[0xA] == 0 && !(*(u16 *)(arg0 + 0x2D4) & 0x8000)) {
                *(s8 *)(arg0 + 5) = 5;
                *(s16 *)(arg0 + 6) = 0;
                sub[0x26] = 0;
            }
        }
    }
}
