typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} USVECTOR;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;

extern s32 func_80032d14(s16, s16, s16, s16);
extern u32 func_80033604(void);
extern s32 func_80037780();
extern void func_80040e58(void *, void *);
extern s32 func_8004276c();
extern GameState D_800c76b0;
extern s32 D_800e9028;

void ovl28_80166fec(u8 *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    USVECTOR sp20;
    MATRIX sp28;
    u16 ang;

    switch (*(u8 *)(arg0 + 0x2C3)) {
    case 0:
        break;
    case 1:
        *(u8 *)(arg0 + 0x2C3) = 2;
        *(s8 *)(arg0 + 0x2C4) = 0;
        *(u16 *)(arg0 + 0x2C6) = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
    case 2:
        sp10.vx = 0;
        ang = *(u16 *)(arg0 + 0x2C6);
        sp10.vz = 0;
        sp10.vy = ang;
        func_80040e58(&sp10, &sp28);
        sp10.vx = -(*(s8 *)(arg0 + 0x2C4) * 0x64);
        sp10.vy = 0xC8;
        func_8004276c(&sp28, &sp10, &sp18);
        sp10.vx = -0x64;
        sp10.vy = -0x1F4;
        sp10.vz = 0;
        if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 0) {
            sp10.vy = 0x1F4;
        }
        func_8004276c(&sp28, &sp10, &sp20);
        {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx;
            sp10.vy = *(u16 *)(p + 0x342) + sp18.vy;
            sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz;
        }
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(sp20.vx + (*(s16 *)(arg0 + 0x2A) + sp18.vx)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(sp20.vz + (*(s16 *)(arg0 + 0x32) + sp18.vz)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x24)), (s16)ang, &D_800e9028, &sp10);
        }
        if (*(s8 *)(arg0 + 0x2C4) == 1) {
            s16 ang2 = ang + 0x800;
            func_80037780(0x217D0, ang2, &D_800e9028, &sp10);
            func_80037780(0x20C18, ang2, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx + (sp20.vx * 2);
        sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz + (sp20.vz * 2);
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(*(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 3)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(*(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 3)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x24)), (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx + (sp20.vx * 4);
        sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz + (sp20.vz * 4);
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(*(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 5)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(*(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 5)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x24)), (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = *(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 6);
        sp10.vz = *(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 6);
        {
            s32 d = 0x65C - (s32)(func_80033604() & 0xFF);
            func_80037780((d - (*(s8 *)(arg0 + 0x2C4) * 0x24)) | 0x10000, (s16)ang, &D_800e9028, &sp10);
        }
        *(s8 *)(arg0 + 0x2C4) += 1;
        sp10.vx = (u16)(*(s16 *)(arg0 + 0x2A) + sp18.vx + ((s16)sp20.vx * 7)) - ((func_80033604() & 0xFF) - 0x80U);
        sp10.vz = (u16)(*(s16 *)(arg0 + 0x32) + sp18.vz + ((s16)sp20.vz * 7)) - ((func_80033604() & 0xFF) - 0x80U);
        {
            u32 r = func_80033604();
            u32 r2 = func_80033604();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            func_80037780(hi | (d - (*(s8 *)(arg0 + 0x2C4) * 0x1E)), (s16)ang, &D_800e9028, &sp10);
        }
        if ((*(s8 *)(arg0 + 0x2C4))++ >= 0x11) {
            *(u8 *)(arg0 + 0x2C3) = 0;
        }
        break;
    }
}
