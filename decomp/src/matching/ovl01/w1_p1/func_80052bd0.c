typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} S_8010bfa0;

extern S_8010bfa0 *func_80052eec(void *);
extern u32 func_80052f10(void *);
extern s32 D_800e90f4;
extern S_8010bfa0 *D_8010bfa0;
extern s32 D_8010bfd8;
void func_80052bd0(s32 arg0, s32 arg1) {
    S_8010bfa0 *p;
    D_800e90f4 = 1;
    if ((func_80052f10(&D_8010bfd8) < 0x20U) && (arg0 != 0)) {
        D_8010bfa0 = func_80052eec(&D_8010bfd8);
        D_8010bfa0->unk0 = 1;
        p = D_8010bfa0;
        p->unk1 = (arg0 != 0);
        p->unk4 = arg0;
        D_8010bfa0->unk2 = arg1;
        D_8010bfa0->unk6 = 0;
    }
}
