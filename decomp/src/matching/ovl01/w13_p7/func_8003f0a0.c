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
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[4];
    u8 f1E;
    u8 pad1F[3];
    s16 f22;
    u8 pad24[8];
    s16 f2C;
    s16 f2E;
    s16 f30;
    u8 pad32[8];
    u16 f3A;
    u8 pad3C[0x30];
    void *f6C;
} S3f0a0;

extern u32 func_80033604(void);
extern void func_80038a20(s32, s16, void *, s16 *);
extern S3f0a0 *D_800ebb94;

void func_8003f0a0(void) {
    s16 pos[4];
    u32 base_hi;
    s32 off;

    base_hi = D_800ebb94->f1E & 0xF8;
    pos[0] = D_800ebb94->f2C;
    pos[1] = D_800ebb94->f2E;
    pos[2] = D_800ebb94->f30;

    {
        s32 r = (func_80033604() & 7) << 7;
        s32 p;
        s32 q;
        base_hi <<= 16;
        p = (((s32)(D_800ebb94->f3A * 60) / 100) + r) | 0x1A000000;
        q = base_hi | p;
        off = ((u8)((u8)func_80033604() % 10U) * 12) - 0x270;
        func_80038a20(q, (s16)(D_800ebb94->f22 - off), D_800ebb94->f6C, pos);
    }
    {
        s32 r = (func_80033604() & 7) << 7;
        s32 p = (((s32)(D_800ebb94->f3A * 60) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)func_80033604() % 10U) * 12) + 0xD90;
        func_80038a20(q, (s16)(D_800ebb94->f22 + off), D_800ebb94->f6C, pos);
    }

    {
        s32 tmp = D_800ebb94->f3A;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (func_80033604() & 7) << 7;
        s32 p = (((s32)(D_800ebb94->f3A * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)func_80033604() % 10U) * 12) - 0x270;
        func_80038a20(q, (s16)(D_800ebb94->f22 - off), D_800ebb94->f6C, pos);
    }
    {
        s32 r = (func_80033604() & 7) << 7;
        s32 p = (((s32)(D_800ebb94->f3A * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)func_80033604() % 10U) * 12) + 0xD90;
        func_80038a20(q, (s16)(D_800ebb94->f22 + off), D_800ebb94->f6C, pos);
    }

    {
        s32 tmp = D_800ebb94->f3A;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (func_80033604() & 7) << 7;
        s32 p = (D_800ebb94->f3A + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)func_80033604() % 10U) * 12) - 0x270;
        func_80038a20(q, (s16)(D_800ebb94->f22 - off), D_800ebb94->f6C, pos);
    }
    {
        s32 r = (func_80033604() & 7) << 7;
        s32 p = (D_800ebb94->f3A + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)func_80033604() % 10U) * 12) + 0xD90;
        func_80038a20(q, (s16)(D_800ebb94->f22 + off), D_800ebb94->f6C, pos);
    }

    {
        S3f0a0 *obj = D_800ebb94;
        obj->f1 = 0;
        obj->f0 = 0;
        obj->f18 = 0;
    }
}
