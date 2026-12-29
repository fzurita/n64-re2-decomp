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
    u8 b[6];
} Str6;

typedef struct {
    u32 w[8];
} Chunk32;

typedef struct {
    s32 f00;
    void *f04;
} MsgCmd;

typedef struct {
    u32 f00;
    void *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    union {
        Chunk32 c;
        struct {
            u32 f14;
            s32 f18;
            s16 f1C;
            u8 f1E[4];
            u8 f22[0x12];
        } s;
    } u;
    void *f34;
    void *f38;
} SaveReq;

typedef struct {
    u8 pad00[8];
    s32 checksum;
    Chunk32 hdr;
    u8 body[0x7F8];
} SaveSlot;

extern void func_8000c9e0(void *, s32, s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000de9c(void *, void *, u32);
extern void func_80082200(void *, s32, s32);
extern void func_80082224(void *, void *, s32);
extern void func_800823b0(void *, s32);
extern void func_800879a0(void *);
extern s32 func_8009c0c4(void);
extern s32 func_8009c28c(void *, s32);

extern s32 D_800c52d0;
extern Str6 ovl04_D_801803ac;
extern u8 *ovl04_D_80180770;
extern volatile s32 ovl04_D_80180ad8;
extern MsgCmd ovl04_D_80180adc;
extern SaveReq ovl04_D_80180d3c;
extern void *ovl04_D_80180d74;
extern s32 ovl04_D_80181f94;
extern SaveSlot ovl04_D_80181fc0[];

s32 ovl04_8017f85c(u8 *arg0, u8 arg1, u8 *arg2, s16 arg3, s32 arg4, s32 arg5, u32 arg6) {
    u8 pad[0x200];
    u8 buf[0x20];
    s32 idx;

    *(Str6 *)buf = ovl04_D_801803ac;
    func_80082200(buf + 6, 0, 0x1A);
    arg0[3] = (arg6 / 0x2000) + ((arg6 % 0x2000) != 0);
    func_800823b0(arg0 + 4, arg5);
    ovl04_D_80180adc.f00 = 7;
    ovl04_D_80180adc.f04 = &ovl04_D_80180d3c;
    ovl04_D_80180d3c.f00 = arg1;
    ovl04_D_80180d3c.f04 = (void *)&ovl04_D_80180ad8;
    ovl04_D_80180d3c.u.s.f14 = arg6;
    ovl04_D_80180d3c.u.s.f18 = arg4;
    ovl04_D_80180d3c.u.s.f1C = arg3;
    func_80082224(ovl04_D_80180d3c.u.s.f22, arg2, 0x10);
    func_80082224(ovl04_D_80180d3c.u.s.f1E, arg2 + 0x10, 4);
    ovl04_D_80180d3c.f0C = 1;
    ovl04_D_80180d3c.f08 = 0;
    ovl04_D_80180d3c.f34 = arg0;
    ovl04_D_80180d3c.f38 = &ovl04_D_80181f94;
    if (*ovl04_D_80180770 == 0) {
        Chunk32 *hdr;
        s32 csum;
        SaveSlot *b;
        idx = (arg2[0x12] - 0x1A) * 10 + (arg2[0x13] - 0x1A);
        {
            u8 *hbase = (u8 *)&ovl04_D_80181fc0[0].hdr;
            hdr = (Chunk32 *)(hbase + idx * (s32)sizeof(SaveSlot));
        }
        *hdr = ovl04_D_80180d3c.u.c;
        func_8000de9c(ovl04_D_80181fc0[idx].body, ovl04_D_80180d3c.f34, ovl04_D_80180d3c.u.s.f14);
        csum = func_8009c28c(hdr, 0x820);
        b = ovl04_D_80181fc0;
        b[idx].checksum = csum;
        if (D_800c52d0 != 0) {
            if (((u32)b << 1) & 1U) { func_800879a0(b); }
            if (func_8009c0c4() != 0) {
                do { ovl04_D_80180ad8 = 0xB; } while (0);
            } else {
                ovl04_D_80180ad8 = 0;
            }
        } else {
            ovl04_D_80180ad8 = 0;
        }
        func_8000cb60(ovl04_D_80180d74, 0, 0);
        return ovl04_D_80180ad8;
    }
    func_800879a0(&ovl04_D_80180adc);
    func_8000c9e0(&ovl04_D_80181f94, 0, 1);
    return ovl04_D_80180ad8;
}
