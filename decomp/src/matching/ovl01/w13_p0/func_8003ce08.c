typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 raw[2][8];
} Unaligned16;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;

typedef struct {
    s8 f00;
    s8 f01;
    u8 pad02[6];
    s8 f08;
    s8 f09;
    u8 pad0A;
    u8 f0B;
    s16 f0C;
    s16 f0E;
    u8 pad10[2];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} ObjEbb94;

extern void func_80038a20(s32, s32, void *, s16 *);
extern void func_800609e0(VECTOR *, s32, void *, s32);
extern void func_80077adc(s32, VECTOR *);
extern Unaligned16 D_800b8774;
extern s32 D_800e9028;
extern ObjEbb94 *D_800ebb94;

void func_8003ce08(void) {
    VECTOR pos;
    Unaligned16 buf = D_800b8774;
    void *ptr;

    pos.x = D_800ebb94->f34;
    pos.y = D_800ebb94->f36;
    pos.z = D_800ebb94->f38;

    switch (D_800ebb94->f12) {
    case 0:
        D_800ebb94->f12 = 1;
        D_800ebb94->f18 = 0x8403;
        D_800ebb94->f00 = 0;
        D_800ebb94->f01 = 0x31;
        func_80077adc(0x01130001, &pos);
        if (!(D_800ebb94->f18 & 0x80)) {
            func_800609e0(&pos, D_800ebb94->f22, buf.raw[0], 0x1002000B);
            pos.y += 0x708;
            func_800609e0(&pos, D_800ebb94->f22, buf.raw[0], 0x1002000B);
        } else {
            func_800609e0(&pos, D_800ebb94->f22, buf.raw[1], 0x1002000B);
            pos.y += 0x708;
            func_800609e0(&pos, D_800ebb94->f22, buf.raw[1], 0x1002000B);
        }
        {
            ObjEbb94 *p = D_800ebb94;
            if (p->f0B == 0xFF) {
                p->f0E = 0xF0;
                p->f08 = 0;
                p->f0C = 0;
                p->f36 -= 0x1D6;
                D_800ebb94->f09 = 0;
            } else {
                p->f08 = -0x17;
                p->f0C = 0;
                p->f0E = 0xF0;
                D_800ebb94->f09 = 0;
            }
        }
        func_80038a20(0x030F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        func_80038a20(0x040C2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        func_80038a20(0x041D1800, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        break;
    case 1:
        D_800ebb94->f12 = 2;
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        func_80038a20(0x031F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x1D6;
        }
        break;
    case 2:
        D_800ebb94->f12 = 3;
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        func_80038a20(0x03142000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        break;
    case 3:
        D_800ebb94->f12 = 4;
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        func_80038a20(0x040D2800, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        break;
    case 4:
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        func_80038a20(0x030F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        {
            ObjEbb94 *p = D_800ebb94;
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
        break;
    }
}
