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

extern void func_8004ac04(s32, s32, s32, s32);
extern s32 func_8008c408(s32);
extern s32 func_8008c4b8(s32);

typedef struct {
    u8 f0, f1;
    u16 f2;
    u8 pad4[4];
} Sub_t0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0xA];
    Sub_t0 fC;
    Sub_t0 f14;
} Sub_18530;

typedef struct {
    u8 id;
    u8 qty;
    u8 f2;
    u8 pad;
} Item4;

typedef struct {
    u8 pad0[0x18530];
    Sub_18530 *f18530;
    u8 pad18534[0x1528];
    s32 f19A5C;
    u8 pad19A60[0x74F5];
    u8 f20F55;
    u8 pad20F56[0x532];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 f21818[12];
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0x13];
    u8 f17;
} S_8012bf98;

typedef struct {
    u8 max_qty;
    u8 pad[7];
} ItemInfo8;

extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;
extern ItemInfo8 D_8012ffa8[];

void func_80094c08(void) {
    s32 free_cnt = func_8008c4b8(1);
    u32 i = 0;
    Sub_t0 *p = (D_800c76b0.f18530->f1 & 0x80) ? &D_800c76b0.f18530->f14 : &D_800c76b0.f18530->fC;
    s32 special = 0x4E;

    if (D_800c76b0.f19A5C >= 0) {
        special = 0x52;
    }
    if (D_800c76b0.f20F55 == special) {
        D_8012bf98.f1 = 3;
        D_8012bf98.f2 = 0x13;
        D_8012bf98.f3 = 0;
        return;
    }
    if ((u32)(D_800c76b0.f20F55 - 20) < 12) {
        do {
            if (D_800c76b0.f20F55 == D_800c76b0.f21818[i].id) {
                if ((D_8012ffa8[D_800c76b0.f21818[i].id].max_qty - p->f2) >= D_800c76b0.f21818[i].qty) {
                    D_8012bf98.f17 = i;
                    D_8012bf98.f3 = 1;
                    goto do_ok;
                }
            }
            i++;
        } while (i < D_800c76b0.f21488);
    }
    if (free_cnt > 0) {
        if (free_cnt == 1 && func_8008c408(D_800c76b0.f20F55) != 0) {
            func_8004ac04(0xAF0010, 0xE400, 4, 0);
        } else {
do_ok:
            func_8004ac04(0xAF0010, 0xE400, 0, 0);
            D_8012bf98.f2 = 1;
        }
    } else {
        func_8004ac04(0xAF0010, 0xE400, 1, 0);
    }
    D_8012bf98.f1 = 3;
}
