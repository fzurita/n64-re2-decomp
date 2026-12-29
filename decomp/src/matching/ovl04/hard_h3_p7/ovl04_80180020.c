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
    s32 w[8];
} Header;

typedef struct {
    s32 f00;
    void *f04;
} Req;

typedef struct {
    s32 f00;
    volatile s32 *f04;
    u8 pad08[0x40];
    Header headers[16];
    void *f248;
} ListParam;

typedef struct {
    u32 pad00[2];
    u32 crc;
    Header hdr;
    u8 body[0x7F8];
} SaveSlot;

extern void func_80006650(void *, s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_800879a0(Req *);
extern s32 func_8009bf04(void *);
extern u32 func_8009c28c(void *, s32);

extern s32 D_800c52d0;
extern s32 D_800c52d4;
extern volatile s32 ovl04_D_80180ad8;
extern Req ovl04_D_80180adc;
extern ListParam ovl04_D_80180af0;
extern Header ovl04_D_80180b38[15];
extern s32 ovl04_D_80181f94;
extern SaveSlot ovl04_D_80181fc0[15];

s32 ovl04_80180020(s32 arg0) {
    s32 res;
    s32 i;

    ovl04_D_80180adc.f00 = 6;
    ovl04_D_80180adc.f04 = &ovl04_D_80180af0;
    ovl04_D_80180af0.f00 = arg0 >> 4;
    ovl04_D_80180af0.f04 = &ovl04_D_80180ad8;
    ovl04_D_80180af0.f248 = &ovl04_D_80181f94;
    if ((arg0 >> 4) == 0) {
        if (D_800c52d0 != 0) {
            res = func_8009bf04(ovl04_D_80181fc0);
        } else {
            res = (D_800c52d4 != 0);
        }
        switch (res) {
        case -3:
        case -2:
        case -1:
            ovl04_D_80180ad8 = 10;
            break;
        case 1:
            D_800c52d4 = 0;
        case 0:
            i = 0;
            while (1) {
                Header *h;
                if (i >= 15) {
                    break;
                }
                h = &ovl04_D_80181fc0[i].hdr;
                if (func_8009c28c(h, 0x820) != ovl04_D_80181fc0[i].crc) {
                    func_80006650(&ovl04_D_80181fc0[i].crc, 0x824);
                }
                ovl04_D_80180b38[i] = *h;
                i++;
            }
            ovl04_D_80180ad8 = 0;
            break;
        }
        func_8000cb60(ovl04_D_80180af0.f248, 0, 0);
        return 1;
    }
    func_800879a0(&ovl04_D_80180adc);
    return 1;
}
