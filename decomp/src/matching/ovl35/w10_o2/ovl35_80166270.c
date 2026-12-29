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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u16 unk_2;
    u16 unk_4;
} Entry6;

extern s32 func_80032d14();
extern s32 func_80037780();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e9028;
extern Entry6 ovl35_D_80166858[];

void ovl35_80166270(void *arg0, s32 arg1, u8 arg2) {
    SVECTOR sp10;
    s32 a1;
    void *v0;
    u8 *a0;
    Entry6 *s0;
    u8 flag;
    u32 id;

    void *p;
    s0 = &ovl35_D_80166858[arg2];
    p = (void *)((u32)arg0 | (((u32)arg0 << 1) & 1U));
    if (*(u8 *)((s8 *)p + 0x2B4) != 0) {
        v0 = D_800c76b0.unk_19D3C;
    } else {
        v0 = &D_800e1130;
    }
    a1 = (s16)func_80032d14(
        *(s16 *)((s8 *)arg0 + 0x2A),
        *(s16 *)((s8 *)arg0 + 0x32),
        *(s16 *)((s8 *)v0 + 0x2A),
        *(s16 *)((s8 *)v0 + 0x32));
    a0 = *(u8 **)((s8 *)p + 0x234) + (arg1 & 0xFF) * 0x178;
    flag = s0->unk_0;
    id = flag & 0x7F;
    if (!(flag & 0x80)) {
        sp10.vx = *(s16 *)(a0 + 0x4E);
        sp10.vy = *(s16 *)(a0 + 0x52);
        sp10.vz = *(s16 *)(a0 + 0x56);
        func_80037780((id << 0x18) | ((s0->unk_1 + s0->unk_2) << 0x10) | s0->unk_4, a1, &D_800e9028, &sp10);
    } else {
        sp10.vz = 0;
        sp10.vy = 0;
        sp10.vx = 0;
        func_80037780((id << 0x18) | ((s0->unk_1 + s0->unk_2) << 0x10) | s0->unk_4, a1, a0 + 0x38, &sp10);
    }
}
