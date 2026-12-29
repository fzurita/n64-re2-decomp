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
    s8 f00;
    s8 f01;
    u8 f02;
    u8 pad03[0xF];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[4];
    u8 f1E;
    u8 pad1F[3];
    u16 f22;
    u8 pad24[8];
    s16 f2C;
    u16 f2E;
    u8 pad30[0xA];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
} Slot3FAA0;

extern u8 func_80033604(void);
extern void func_80038a20(u32, s16, s32, s16 *);

extern Slot3FAA0 *D_800ebb94;

void func_8003faa0(void) {
    u8 st;
    u8 flags;

    st = D_800ebb94->f02;
    flags = D_800ebb94->f1E & 0xF8;
    switch (st) {
    case 0:
        {
            Slot3FAA0 *p = D_800ebb94;
            p->f02 = 1;
            p->f18 = 0x8002;
        }
        D_800ebb94->f12 = D_800ebb94->f2E;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 180) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E -= (D_800ebb94->f3A * 300) / 4096;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 150) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E -= (D_800ebb94->f3A * 290) / 4096;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 120) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 1:
        D_800ebb94->f02 = 2;
        D_800ebb94->f2E -= (D_800ebb94->f3A * 260) / 4096;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 115) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E -= (D_800ebb94->f3A * 230) / 4096;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | D_800ebb94->f3A, D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 2:
        D_800ebb94->f02 = 3;
        D_800ebb94->f2E -= (D_800ebb94->f3A * 190) / 4096;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 90) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 3:
        D_800ebb94->f02 = 4;
        D_800ebb94->f2E += (D_800ebb94->f3A * 190) / 4096;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 90) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E += (D_800ebb94->f3A * 230) / 4096;
        func_80038a20(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 105) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 4:
        D_800ebb94->f2E += (D_800ebb94->f3A * 260) / 4096;
        func_80038a20(((flags + 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 110) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E += (D_800ebb94->f3A * 290) / 4096;
        func_80038a20(((flags + 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 140) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E += (D_800ebb94->f3A * 300) / 4096;
        func_80038a20(((flags + 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 170) / 100), D_800ebb94->f22 + (func_80033604() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        func_80038a20(((flags + 4) << 16) | 0x1A000000 | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, &D_800ebb94->f2C);
        {
            Slot3FAA0 *p = D_800ebb94;
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
        break;
    }
}
