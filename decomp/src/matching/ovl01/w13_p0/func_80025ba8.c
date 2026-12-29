typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct Entry28 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Entry28;

extern Entry28 D_800c4f80[];
extern u32 D_801137f0;
extern u32 D_801137f4;
extern u32 D_801137d8;
extern u32 D_801137dc;
extern s32 D_800c7640;
extern s32 D_800c4f60;
extern s32 D_800c4eb4;
extern s32 D_800c56e0;
extern s32 D_800c764c;
extern s32 D_800c7650;
extern s32 D_800c7654;
extern s32 D_800c7658;
extern s32 D_800c765c;
extern s32 D_800c7660;
extern s32 D_800c7664;
extern s32 D_800c7668;
extern s32 D_800c766c;
extern s32 D_800c7670;
extern void func_80025b1c(s32);
extern void func_80042a90(void);
extern void func_80025a60(void);

void func_80025ba8(s32 arg0) {
    u32 area;
    Entry28 *p;

    area = D_801137f0 * D_801137f4;
    while (area < (u32)((D_800c4f80[arg0].f0 - D_800c4f80[arg0].fC - D_800c4f80[arg0].f8) *
                        (D_800c4f80[arg0].f4 - D_800c4f80[arg0].f14 - D_800c4f80[arg0].f10))) {
        arg0--;
    }
    D_800c7640 = arg0;
    func_80025b1c(arg0);
    func_80042a90();
    D_800c4f60 = 1;
    D_800c4eb4 = ((D_801137d8 * D_801137dc) + 0x1FF) >> 9;
    func_80025a60();
    D_800c56e0 = D_800c7640;
    D_800c764c = D_800c4f80[D_800c7640].f0;
    D_800c7650 = D_800c4f80[D_800c7640].f4;
    D_800c7654 = D_800c4f80[D_800c7640].f8;
    D_800c7658 = D_800c4f80[D_800c7640].fC;
    D_800c765c = D_800c4f80[D_800c7640].f10;
    D_800c7660 = D_800c4f80[D_800c7640].f14;
    D_800c7664 = D_800c4f80[D_800c7640].f18;
    D_800c7668 = D_800c4f80[D_800c7640].f1C;
    D_800c766c = D_800c4f80[D_800c7640].f20;
    D_800c7670 = D_800c4f80[D_800c7640].f24;
}
