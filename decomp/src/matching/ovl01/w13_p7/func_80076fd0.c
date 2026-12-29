typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u16 a[9];
} SndArg;

typedef struct {
    u8 pad_0[0x19A3C];
    s32 f_19A3C;
} S_800c76b0;

typedef struct {
    u8 pad_0[6];
    s8 f_6;
    s8 f_7;
} S_80119ea8;

typedef struct {
    u8 pad_0[8];
    u8 f_8;     /* 80119eec */
    u8 pad_9;
    s8 f_A;     /* 80119eee */
    u8 pad_B;
    s16 f_C;    /* 80119ef0 */
    u8 pad_E[2];
    u8 f_10;    /* 80119ef4 */
    u8 pad_11;
    s8 f_12;    /* 80119ef6 */
    u8 pad_13;
    s16 f_14;   /* 80119ef8 */
} S_80119ee4;

extern void func_8004cd88(s32);
extern s8 func_80075140(SndArg, void *);
extern u8 func_800752dc(u16, s32, s32);
extern void func_80075608(s32, s32);
extern s16 func_80078af8(s32);
extern void func_80078b5c(s32);
extern void func_80078c48(s32, s32, s32, s32);
extern void func_800790a4(s32);
extern void func_80079344(s32, s32, s32);
extern s16 func_80079418(s32, s32);

extern S_800c76b0 D_800c76b0;
extern u8 *D_800c52dc;
extern u16 D_80119a50[][5];
extern u8 D_80119d04[];
extern s32 D_80119d84;
extern u8 *D_80119ea0;
extern S_80119ea8 D_80119ea8;
extern u8 D_80119eaf;
extern S_80119ee4 D_80119ee4;
extern u8 D_80119eec;
extern u8 D_80119ef4;

s32 func_80076fd0(void) {
    SndArg arg;
    u32 idx;
    u8 id1, id2;
    u16 *p;

    if (D_800c76b0.f_19A3C & 0x2000) {
        return 0;
    }

    if (D_80119ee4.f_A >= 0) {
        if (D_80119ee4.f_8 != 0) {
            if (func_80079418(D_80119ee4.f_A, 0) != 0) {
                func_800790a4(D_80119ee4.f_A);
                while (func_80079418(D_80119ee4.f_A, 0) != 0) {
                    func_8004cd88(1);
                }
            }
            D_80119eec = 0;
        }
        func_80078b5c(D_80119ee4.f_A);
        D_80119ee4.f_A = -1;
    }

    if (D_80119ee4.f_12 >= 0) {
        if (D_80119ee4.f_10 != 0) {
            if (func_80079418(D_80119ee4.f_12, 0) != 0) {
                func_800790a4(D_80119ee4.f_12);
                while (func_80079418(D_80119ee4.f_12, 0) != 0) {
                    func_8004cd88(1);
                }
            }
            D_80119ef4 = 0;
        }
        func_80078b5c(D_80119ee4.f_12);
        D_80119ee4.f_12 = -1;
    }

    if (D_80119ea8.f_6 >= 0) {
        func_80075608(2, 1);
        D_80119ea8.f_6 = -1;
    }
    if (D_80119ea8.f_7 >= 0) {
        func_80075608(3, 1);
        D_80119ea8.f_7 = -1;
    }

    idx = D_80119ea0[1];
    if (idx == 0xFF) {
        return -1;
    }

    id1 = D_80119d04[(idx & 0x3F) * 2];
    id2 = D_80119d04[(idx & 0x3F) * 2 + 1];

    if (id1 != 0xFF) {
        p = D_80119a50[id1];
        arg.a[0] = *p++;
        arg.a[1] = *p++;
        arg.a[2] = *p++;
        arg.a[4] = 0xFFFF;
        arg.a[3] = 0xFFFF;
        arg.a[5] = *p;
        arg.a[6] = p[1];
        arg.a[8] = 0xFFFF;
        arg.a[7] = 0xFFFF;
        D_80119ea8.f_6 = func_800752dc(arg.a[0], 2, 1);
        D_80119ee4.f_A = func_80075140(arg, D_800c52dc + 0x9400);
        if (D_80119ee4.f_A >= 0) {
            if (D_80119d84 != 0) {
                s16 v = func_80078af8(id1);
                func_80078c48(D_80119ee4.f_A, 0, 1, v);
            }
            func_80079344(D_80119ee4.f_A, D_80119ee4.f_C, D_80119ee4.f_C);
        }
        D_80119eec = 0;
    }

    id1 = (u8)id2;
    if (id1 != 0xFF) {
        p = D_80119a50[id1];
        arg.a[0] = *p++;
        arg.a[1] = *p++;
        arg.a[2] = *p++;
        arg.a[5] = *p;
        arg.a[6] = p[1];
        D_80119eaf = func_800752dc(arg.a[0], 3, 1);
        D_80119ee4.f_12 = func_80075140(arg, D_800c52dc + 0xC400);
        if (D_80119ee4.f_12 >= 0) {
            if (D_80119d84 != 0) {
                s16 v = func_80078af8(id1);
                func_80078c48(D_80119ee4.f_12, 0, 1, v);
            }
            func_80079344(D_80119ee4.f_12, D_80119ee4.f_14, D_80119ee4.f_14);
        }
        D_80119ef4 = 0;
    }

    return 0;
}
