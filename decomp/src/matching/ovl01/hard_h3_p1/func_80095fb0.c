typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[0xA];
    s16 f0A;
    u8 pad0C[0x8];
} Spr; /* size 0x14 */

typedef struct {
    u8 pad00[0x204];
    void *f204;
} GlobalDF6B0;

extern void *func_80043988(void *, Spr *, s32, s32);
extern void func_800478ac(Spr *, u16, u16);
extern void func_800478b8(Spr *, u16, u16);
extern GlobalDF6B0 D_800df6b0;
extern u8 D_8013a3e0[4];

Spr *func_80095fb0(Spr *arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 xoff;
    s32 i;

    xoff = 0;
    if ((arg3 & 0x7F) == 4) {
        return arg0 + 4;
    }
    if (arg1 == 0xFF ||
        (D_8013a3e0[0] = arg3 >> 16,
         D_8013a3e0[3] = arg1 / 100,
         D_8013a3e0[2] = (arg1 % 100) / 10,
         D_8013a3e0[1] = (arg1 % 100) % 10,
         (arg3 & 0x10) != 0)) {
        i = 2;
        do {
            i--;
            func_800478b8(arg0, (arg2 >> 16) + xoff, arg2);
            func_800478ac(arg0, 96 - i * 8, 26);
            arg0->f0A = ((arg3 & 0xF) + 2) << 5;
            D_800df6b0.f204 = func_80043988(D_800df6b0.f204, arg0, 0, 0);
            xoff += 7;
            arg0++;
        } while (i != 0);
        arg0 += 2;
    } else {
        i = 4;
        do {
            i--;
            if ((D_8013a3e0[3] != 0 || (i != 3 && (D_8013a3e0[2] != 0 || i != 2))) &&
                (D_8013a3e0[0] != 0 || i != 0)) {
                func_800478b8(arg0, (arg2 >> 16) + xoff, arg2);
                func_800478ac(arg0, D_8013a3e0[i] * 8, 26);
                xoff += 7;
                arg0->f0A = ((arg3 & 0xF) + 2) << 5;
                D_800df6b0.f204 = func_80043988(D_800df6b0.f204, arg0, 0, 0);
            }
            { s32 da = i ^ xoff; s32 db = da ^ (s32)arg2; da ^= db; db ^= da; }
            arg0++;
        } while (i != 0);
    }
    return arg0;
}
