typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 f05;
    u8 pad06[0xE];
    u8 f14[0x14];
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2A];
    u8 f64[0xBC];
    u8 f120[0x82];
    s8 f1A2;
    u8 pad1A3[0x5];
    s16 f1A8;
} Actor50964;

extern s32 func_80069f1c(void *, s32, s32, s32);
extern void func_800838c0(s32 *, void *, void *, Vec3s *);

extern s16 D_8010bf80;
extern s16 D_8010bf84;
extern s16 D_80139bc0;
extern s16 D_80139bc2;
extern s16 D_80139bc4;
extern s16 D_80139bc6;
extern s16 D_80139bc8;
extern s16 D_80139bca;
extern s16 D_80139bcc;
extern Vec3s D_80139bd0;
extern u8 D_80139bd8;

void func_80050964(Actor50964 *arg0) {
    Vec3i pos;

    switch (arg0->f04) {
    case 0:
        return;
    case 1:
        D_80139bca = 0;
        D_80139bc2 = 0xD;
        D_80139bc0 = 0xD;
        D_80139bc4 = 0;
        D_80139bc6 = 8;
        D_80139bd0.x = 0;
        D_80139bd0.y = 0;
        D_80139bd0.z = 0;
        D_80139bc8 = 0;
        D_80139bd8 = 0;
        arg0->f04 = 2;
        arg0->f05 = 0;

    case 2:
        arg0->f28.w += D_80139bc0 * D_8010bf80;
        arg0->f30.w += D_80139bc0 * D_8010bf84;
        if (D_80139bca < 0x400) {
            D_80139bca += D_80139bc4;
            if (D_80139bca > 0x400) {
                D_80139bc4 -= D_80139bca - 0x400;
            }
            D_80139bd0.x = D_80139bc4 * -D_8010bf84;
            D_80139bd0.z = (u16)D_80139bc4 * (u16)D_8010bf80;
        } else {
            D_80139bd0.z = 0;
            D_80139bd0.x = 0;
        }
        D_80139bc4 += D_80139bc6;
        D_80139bc0 += D_80139bc2;
        if (++arg0->f05 >= 0xD) {
            D_80139bc2 = 0;
            arg0->f2C += D_80139bc8;
            D_80139bc8 += 0xA0;
            if (arg0->f05 == 0xD) {
                s32 floor_y = func_80069f1c(arg0->f120, 0x1C2, 0x4000, 0);
                D_80139bcc = floor_y;
                arg0->f34 = arg0->f28.h.lo;
                arg0->f38 = arg0->f30.h.lo;
                arg0->f1A2 = (s16)floor_y / -1800;
            }
            if (D_80139bd8 == 0) {
                if (arg0->f1A8 != 0) {
                    if (arg0->f1A8 < arg0->f2C) {
                        D_80139bd8 = 1;
                        pos.y = arg0->f2C;
                        pos.x = arg0->f28.w + 900;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w + 225;
                        pos.z = arg0->f30.w - 225;
                        pos.z = arg0->f30.w - 900;
                        pos.x = arg0->f28.w + 225;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w - 900;
                        pos.x = arg0->f28.w - 225;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w - 900;
                        pos.x = arg0->f28.w - 900;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w + 225;
                        pos.z = arg0->f30.w - 225;
                        pos.z = arg0->f30.w - 900;
                    }
                }
            }
            if (D_80139bcc < arg0->f2C) {
                arg0->f2C = D_80139bcc;
                arg0->f04 = 3;
            }
        } else {
            arg0->f2C += (s16)(D_80139bc0 / 3);
        }
        break;

    case 3:
        arg0->f2C -= 0x1E;
        arg0->f28.w += D_8010bf80 * 0x14;
        arg0->f30.w += D_8010bf84 * 0x14;
        D_80139bd0.x = -(D_8010bf84 * 0x1E);
        D_80139bd0.z = D_8010bf80 * 0x1E;
        arg0->f04++;
        break;

    case 4:
        arg0->f2C += 0x1E;
        arg0->f28.w += D_8010bf80 * 0x14;
        arg0->f30.w += D_8010bf84 * 0x14;
        D_80139bd0.x = D_8010bf84 * 0x1E;
        D_80139bd0.z = -(D_8010bf80 * 0x1E);
        arg0->f04 = 0;
        break;
    }
    func_800838c0(&arg0->f28.w, arg0->f64, arg0->f14, &D_80139bd0);
}
