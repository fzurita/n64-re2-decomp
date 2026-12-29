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
extern s32 D_800e910c;
extern void func_8002691c(s32, s32, s32, s32, s32, s32);

void func_80026980(s32 arg0) {
    u32 area;

    area = D_801137f0 * D_801137f4;
    while (area < (u32)((D_800c4f80[arg0].f0 - D_800c4f80[arg0].fC - D_800c4f80[arg0].f8) *
                        (D_800c4f80[arg0].f4 - D_800c4f80[arg0].f14 - D_800c4f80[arg0].f10))) {
        arg0--;
    }
    D_800e910c = arg0;
    func_8002691c(D_800c4f80[arg0].f0, D_800c4f80[arg0].f4, D_800c4f80[arg0].f8,
                  D_800c4f80[arg0].fC, D_800c4f80[arg0].f10, D_800c4f80[arg0].f14);
}
