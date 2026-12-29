typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x120];
    s32 x, y, z;
} Target3A;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0xE];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u8 pad24[8];
    u16 f2C;
    u16 f2E;
    u16 f30;
    u8 pad32[2];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x12];
    u8 f4C[0x30];
} Work3A;

typedef struct {
    u8 pad0[0x44];
    s16 f44;
    s16 f46;
    s16 f48;
    u8 pad4A[0x32];
} Eff7C;

typedef struct {
    s16 v[4];
} Pair8;

extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, s32);
extern void func_80027650(s32);
extern u32 func_80033604(void);
extern u8 func_80038a20(u32, s16, void *, u16 *);
extern u32 func_80040bb4(s32);
extern void func_800609e0(s32 *, s32, Pair8 *, s32);
extern void func_80077adc(s32, s32 *);
extern s16 func_80078824(s32, s32, s32, s32);

extern Pair8 D_800b8710;
extern Target3A *D_800e13a4;
extern Work3A *D_800ebb94;
extern Eff7C D_800ebda8[];
extern u8 D_80131781[];

void func_8003a590(void) {
    u16 sp10[3];
    s32 sp18[3];
    Pair8 sp28 = D_800b8710;
    Target3A *tgt;
    s32 dy, dx, dz, step_y;
    u32 dist, steps;
    s32 ang;

    switch (D_800ebb94->f2) {
        case 0: {
            s32 ty, dy2;
            s16 tmp_ang;
            D_800ebb94->f18 = D_800ebb94->f12;
            D_80131781[0] = 1;
            sp18[0] = D_800ebb94->f34;
            sp18[1] = D_800ebb94->f36;
            sp18[2] = D_800ebb94->f38;
            func_80077adc(0x01100001, sp18);
            tgt = D_800e13a4;
            func_800609e0(&tgt->x, D_800ebb94->f22, &sp28, 0x3000E);
            ty = tgt->y;
            dy = 0;
            if (sp18[1] < ty) {
                dy = (ty - sp18[1]) / 5;
            } else if (ty < sp18[1]) {
                dy = (sp18[1] - ty) / 5;
            }
            dx = tgt->x - D_800ebb94->f34;
            if (dx < 0) dx = -dx;
            sp18[0] = dx;
            dy2 = tgt->y - D_800ebb94->f36;
            if (dy2 < 0) dy2 = -dy2;
            sp18[1] = dy2;
            dz = tgt->z - D_800ebb94->f38;
            if (dz < 0) dz = -dz;
            sp18[2] = dz;
            {
                u32 d1 = func_80040bb4(dx * dx + dz * dz);
                dist = func_80040bb4(sp18[1] * sp18[1] + d1 * func_80040bb4(sp18[0] * sp18[0] + sp18[2] * sp18[2]));
            }
            tmp_ang = func_80078824(D_800ebb94->f34, D_800ebb94->f38, tgt->x, tgt->z);
            steps = dist / 432U;
            ang = tmp_ang - D_800ebb94->f22;
            sp10[0] = D_800ebb94->f2C;
            sp10[1] = D_800ebb94->f2E;
            sp10[2] = D_800ebb94->f30;
            if (steps == 0) {
                steps = 1;
            }
            step_y = (u32)(tgt->y - D_800ebb94->f36) / steps;
            do {
                u32 idx;
                steps--;
                idx = func_80038a20(0x06012600, (s16)ang, D_800ebb94->f4C, sp10);
                if (idx < 0xFFU) {
                    Eff7C *e = &D_800ebda8[idx];
                    s32 r, v;
                    e->f44 = ((u8)((func_80033604() & 0xFFU) % 30U)) * 0xA - 0x96;
                    e->f46 = ((u8)((func_80033604() & 0xFFU) % 50U)) * 0x28 - 0x3E8;
                    r = ((u8)((func_80033604() & 0xFFU) % 20U)) * 0x1E + 0x338;
                    if (func_80033604() & 2) {
                        s32 d = dy + 0x800;
                        v = r + d;
                    } else {
                        v = r + dy;
                    }
                    e->f48 = v;
                } else {
                    steps = 0;
                }
                sp10[1] += 0x1B0;
                sp10[0] -= step_y;
            } while (steps != 0);
            func_800274f8(0x100, 0, 7, 1);
            func_800275c0(0, 0x2000, 0x8421, 0);
            break;
        }
        case 1:
            func_800275c0(0, 0x1800, 0x8421, 0);
            break;
        case 2:
            func_800275c0(0, 0x1600, 0x8421, 0);
            break;
        case 3:
            func_80027650(0);
            break;
        case 4:
            func_800274f8(0x100, 0, 7, 1);
            func_800275c0(0, 0x1400, 0x8421, 0);
            break;
        case 5:
            func_800275c0(0, 0x1200, 0x8421, 0);
            break;
        case 6: {
            Work3A *w;
            func_80027650(0);
            w = D_800ebb94;
            w->f1 = 0;
            w->f0 = 0;
            w->f18 = 0;
            break;
        }
        case 7:
            break;
    }
    D_800ebb94->f2++;
}
