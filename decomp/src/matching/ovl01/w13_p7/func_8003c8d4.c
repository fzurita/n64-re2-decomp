typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 x, y, z;
} Vec32;

typedef struct {
    u8 b[16];
} Blk16U;

typedef struct {
    s8 f_0x0;
    s8 f_0x1;
    u8 pad_2[0x10];
    u16 f_0x12;
    u8 pad_14[4];
    u16 f_0x18;
    u8 pad_1A[8];
    s16 f_0x22;
    u8 pad_24[0x10];
    s16 f_0x34;
    s16 f_0x36;
    s16 f_0x38;
    u8 pad_3A[0x12];
    u8 f_0x4C[0x14];
    Vec32 f_0x60;
} Obj3C;

typedef struct {
    u8 pad_0[9];
    u8 f_0x9;
    u8 pad_A[2];
    u16 f_0xC;
    u8 pad_E[0x3C];
    s16 f_0x4A;
    u8 pad_4C[0x30];
} Ent3C;

extern u32 func_80033604(void);
extern u32 func_80038a20(s32, s16, void *, s32);
extern void func_800609e0(Vec32 *, s16, void *, s32);
extern void func_80077adc(s32, Vec32 *);
extern Blk16U D_800b8774;
extern Obj3C *D_800ebb94;
extern Ent3C D_800ebda8[];

void func_8003c8d4(void) {
    Vec32 saved;
    Blk16U blk;
    Obj3C *obj;
    u32 idx;

    blk = D_800b8774;
    obj = D_800ebb94;
    switch (obj->f_0x12) {
    case 0:
        saved.x = obj->f_0x60.x;
        saved.y = obj->f_0x60.y;
        saved.z = obj->f_0x60.z;
        obj->f_0x12 = 1;
        obj->f_0x18 = 0x8000;
        obj->f_0x60.x = obj->f_0x34;
        obj->f_0x60.y = obj->f_0x36;
        obj->f_0x60.z = obj->f_0x38;
        obj->f_0x0 = 0;
        D_800ebb94->f_0x1 = 0x30;
        func_80077adc(0x01120001, &D_800ebb94->f_0x60);
        if (!(D_800ebb94->f_0x18 & 0x80)) {
            func_800609e0(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[0], 0x2000A);
            saved.y += 0x708;
            func_800609e0(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[0], 0x2000A);
            saved.y += 0x708;
            func_80038a20(0x040C2800, 0, D_800ebb94->f_0x4C, 0);
            func_80038a20(0x041D2700, 0, D_800ebb94->f_0x4C, 0);

            idx = (u8)func_80038a20((((func_80033604() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(D_800ebb94->f_0x22 + (u8)((u8)func_80033604() % 40)),
                                    D_800ebb94->f_0x4C, 0);
            if (idx < 0xFFU) {
                D_800ebda8[idx].f_0xC += (u8)((u8)func_80033604() % 25);
                D_800ebda8[idx].f_0x9 += func_80033604() & 7;
                D_800ebda8[idx].f_0x4A = 1;
            }

            idx = (u8)func_80038a20((((func_80033604() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(D_800ebb94->f_0x22 + (u8)((u8)func_80033604() % 80) + 0x190),
                                    D_800ebb94->f_0x4C, 0);
            if (idx < 0xFFU) {
                D_800ebda8[idx].f_0xC += (u8)((u8)func_80033604() % 25);
                D_800ebda8[idx].f_0x9 += func_80033604() & 7;
                D_800ebda8[idx].f_0x4A = 1;
            }

            idx = (u8)func_80038a20((((func_80033604() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(D_800ebb94->f_0x22 + (u8)((u8)func_80033604() % 80) - 0x190),
                                    D_800ebb94->f_0x4C, 0);
            if (idx < 0xFFU) {
                D_800ebda8[idx].f_0xC += (u8)((u8)func_80033604() % 25);
                D_800ebda8[idx].f_0x9 += func_80033604() & 7;
                D_800ebda8[idx].f_0x4A = 1;
            }
        } else {
            func_800609e0(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[8], 0x2000A);
            saved.y -= 0x708;
            func_800609e0(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[8], 0x2000A);
            saved.y += 0x708;
            func_80038a20(0x040C2800, 0, D_800ebb94->f_0x4C, 0);
            func_80038a20(0x041D2700, 0, D_800ebb94->f_0x4C, 0);
        }
        D_800ebb94->f_0x60.x = saved.x;
        D_800ebb94->f_0x60.y = saved.y;
        D_800ebb94->f_0x60.z = saved.z;
        break;
    case 1:
        obj->f_0x1 = 0;
        obj->f_0x0 = 0;
        obj->f_0x18 = 0;
        break;
    }
}
