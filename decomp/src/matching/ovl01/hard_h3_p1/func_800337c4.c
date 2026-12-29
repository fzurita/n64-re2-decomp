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
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u8 *f14;
    u8 *f18;
} Hdr337c4;

typedef struct {
    u8 pad0[0xE];
    u8 fE;
    u8 padF[9];
    u32 f18;
    u8 pad1C[0x24];
    u8 f40[0x28];
} Entry337c4;

typedef struct {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx337c4;

extern void func_80004cfc(s32, void *, s32, void *);
extern void func_80082474(void *, void *, s32);

extern s32 D_800b86ac;
extern Hdr337c4 D_800eb960;
extern Entry337c4 D_800efc14[50];
extern Vtx337c4 D_80137a10[50][4];
extern Hdr337c4 D_801386a0;

void func_800337c4(void) {
    u32 sz1, sz2;
    u8 *src1, *dst1;
    u8 *src2;
    s32 i;

    func_80004cfc(0x1EC2, &D_801386a0, 1, &D_800b86ac);
    D_800eb960 = D_801386a0;
    {
        u32 p1 = D_800eb960.f4 * D_800eb960.f8;
        u32 p2 = D_800eb960.fC * D_800eb960.f10;
        dst1 = (u8 *)(((u32)&D_801386a0 + 27) & ~7);
        src1 = (u8 *)&D_801386a0 + 20;
        D_800eb960.f14 = dst1;
        sz1 = p1 >> 1;
        sz2 = p2 << 1;
    }
    if (dst1 != src1) {
        u32 n = sz1 + sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src1 + n - 1);
        }
    }
    src2 = D_800eb960.f14 + sz1;
    dst1 = (u8 *)(((u32)src2 + 7) & ~7);
    D_800eb960.f18 = dst1;
    if (src2 != dst1) {
        u32 n = sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src2 + n - 1);
        }
    }
    {
        Entry337c4 *ep = D_800efc14;
        Vtx337c4 *vp = D_80137a10[0];
        i = 50;
        do {
            ep->fE = 0;
            ep->f18 = 0x80808000;
            vp[0].tc[0] = (D_800eb960.f4 - 1) << 6;
            vp[0].tc[1] = (D_800eb960.f8 - 1) << 6;
            vp[1].tc[0] = 0;
            vp[1].tc[1] = (D_800eb960.f8 - 1) << 6;
            vp[2].tc[0] = 0;
            vp[2].tc[1] = 0;
            vp[3].tc[0] = (D_800eb960.f4 - 1) << 6;
            vp[3].tc[1] = 0;
            vp[0].ob[1] = 0;
            vp[1].ob[1] = 0;
            vp[2].ob[1] = 0;
            vp[3].ob[1] = 0;
            func_80082474(ep->f40, &ep->f18, 40);
            vp += 4;
            ep++;
        } while (--i != 0);
    }
}
