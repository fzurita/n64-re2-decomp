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

extern void func_800068d0(void *, void *, void *);
extern void func_80006d30(void *, void *, s32);
extern void func_8000c9e0(void *, void *, s32);
extern void func_8000cc90(s32, void *, s32);
extern void func_800879d0(s32);
extern void func_80087a28(s32);
extern void func_80087af0(void *);
extern void func_80087c60(void *);
extern void func_80087cf8(s32);
extern void func_80087d90(s32);
extern void func_80087e30(s32);
extern void func_80087f24(s32);

extern s32 D_80129e90;
extern s32 D_8012a038;
extern s32 D_8013a230;
extern s32 D_8013a250;
extern s32 D_8013a2f0;
extern s32 D_8013a310;
extern s32 D_8013a340;

typedef struct {
    s32 type;
    s32 arg;
} Msg_880d0;

void func_800880d0(void) {
    Msg_880d0 *msg;

    func_80006d30(&D_8013a2f0, &D_8013a310, 4);
    func_8000cc90(5, &D_8013a2f0, 1);
    func_80006d30(&D_8013a230, &D_8013a250, 0x28);
    func_800068d0(&D_8013a2f0, &D_80129e90, &D_8013a340);

    while (1) {
        D_8012a038 = 1000;
        func_8000c9e0(&D_8013a230, &msg, 1);
        D_8012a038 = msg->type;
        switch (msg->type) {
        case 1:
            func_800879d0(msg->arg);
            break;
        case 2:
            func_80087a28(msg->arg);
            break;
        case 4:
            func_80087cf8(msg->arg);
            break;
        case 3:
            func_80087c60(msg);
            break;
        case 8:
            func_80087af0(msg);
            break;
        case 5:
            func_80087d90(msg->arg);
            break;
        case 6:
            func_80087e30(msg->arg);
            break;
        case 7:
            func_80087f24(msg->arg);
            break;
        }
    }
}
