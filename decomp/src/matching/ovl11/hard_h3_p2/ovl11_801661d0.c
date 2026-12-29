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

typedef struct {
    u8 b[8];
} Chunk8;

typedef struct {
    s32 w[8];
} Chunk32;

typedef struct {
    s32 f00;
    s32 f04;
    u16 m[3][3];
    u8 pad1A[0x38 - 0x1A];
    Chunk32 mat;
    s32 f58;
    s16 f5C;
    u8 pad5E[2];
    s32 f60;
    u8 pad64[0x130 - 0x64];
    s16 f130[6];
    u8 pad13C[0x178 - 0x13C];
} Part178;

extern u32 func_80033604(void);
extern void func_8008794c(void *, void *, s32);
extern void func_8008940c(void *, s32);
extern void func_80089d54(void *, s32, s32, s32);

extern Chunk32 D_800e9028;
extern u16 D_800e9048[3][3];
extern Chunk8 ovl11_D_8016ddf4;
extern u16 ovl11_D_8016df90[];

void ovl11_801661d0(u8 *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    Chunk8 sp18;
    s32 var_s1;
    Part178 *p;
    s32 cnt;
    s32 i, j;
    u32 f0;

    sp18 = ovl11_D_8016ddf4;
    *(s32 *)(arg0 + 4) = 0x01000000;
    func_8008940c(arg0, *(s32 *)(arg0 + 0x1A4));
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    *(u16 *)(arg0 + 0x1F2) = ovl11_D_8016df90[func_80033604() & 0xF];
    *(s8 *)(arg0 + 0x1ED) = 0xD;
    *(s8 *)(arg0 + 0x1EE) = 0xD;
    *(s8 *)(arg0 + 0x1EF) = 0xD;
    *(u8 *)(arg0 + 0x2B4) = sp18.b[func_80033604() & 7];
    *(s16 *)(arg0 + 0x2B6) = 0;
    *(s8 *)(arg0 + 0x2B5) = 0;
    *(s8 *)(arg0 + 0x2BE) = 0;
    {
        u32 r;
        r = func_80033604();
        f0 = 0x0C000001 | ((arg1 << 1) & 1);
        do { r &= 0xF; } while (0);
        *(s16 *)(arg0 + 0x136) = 0x1F4;
        *(s16 *)(arg0 + 0x138) = 0x1F4;
        *(s16 *)(arg0 + 0x12C) = 0x1F4;
        *(s16 *)(arg0 + 0x12E) = 0x1F4;
        *(s8 *)(arg0 + 0x2BF) = r + 0x10;
    }
    *(s32 *)(arg0 + 0x284) = 1;
    *(s16 *)(arg0 + 0x134) = -0x5DC;
    *(s16 *)(arg0 + 0x13A) = 0x5DC;
    *(s8 *)(arg0 + 0x2CC) = 0;
    *(s8 *)(arg0 + 0x2CD) = 0;
    *(s16 *)(arg0 + 0x130) = 0;
    *(s16 *)(arg0 + 0x132) = 0;
    *(s32 *)(arg0) = f0;
    if (*(u8 *)(arg0 + 8) == 0x13) {
        *(s16 *)(arg0 + 0x27A) = 0xE66;
    }
    if (*(u8 *)(arg0 + 8) == 0x1E) {
        *(s16 *)(arg0 + 0x27A) = 0xE66;
    }
    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    if ((*(u16 *)(arg0 + 0x1AA) & 0x3F) == 6) {
        *(s32 *)(arg0 + 4) = 0x01010000;
    }
    if (*(u8 *)(arg0 + 8) == 0x1F) {
        if (!(*(u8 *)(arg0 + 0x26B) & 0xC0)) {
            var_s1 = (u8)((func_80033604() & 0xFF) % 3U);
        }
        if (*(u8 *)(arg0 + 0x26B) & 0x3F) {
            var_s1 = (*(u8 *)(arg0 + 0x26B) & 0x3F) - 1;
        }
        p = *(Part178 **)(arg0 + 0x234);
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 1;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 2;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 3;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 4;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 5;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 6;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 7;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 9;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 10;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 12;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 13;
        func_8008794c(arg0, p, var_s1);
        p = *(Part178 **)(arg0 + 0x234) + 16;
        func_8008794c(arg0, p, var_s1);
    }
    p = *(Part178 **)(arg0 + 0x234);
    cnt = *(u8 *)(arg0 + 0x1A3);
    do {
        u16 *d;
        u16 *s;
        p->mat = D_800e9028;
        d = &p->m[0][0];
        i = 2;
        s = &D_800e9048[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
        p->f04 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->f00 = 1;
        p->f60 = 0x808080;
        p->f130[0] = 0;
        p->f130[1] = 0;
        p->f130[2] = 0;
        p->f130[3] = 0;
        p->f130[4] = 0;
        p->f130[5] = 0;
        p++;
        cnt--;
    } while (cnt != 0);
    (*(Part178 **)(arg0 + 0x234))[15].f00 = 0;
    (*(Part178 **)(arg0 + 0x234))[16].f00 = 0;
}
