typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

extern void func_80032c6c(void *, s32, s32);
extern s32 func_800334c8();
extern s32 func_8006a880(s32, void *);
extern void func_800837d0(s16, void *, void *);
extern s32 func_8008a994();
extern s32 ovl14_801621c4();
extern s32 *ovl14_80162768(void *);
extern s32 ovl14_D_80168bec;
extern SVECTOR ovl14_D_80168d58;

void ovl14_8016517c(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    s32 res;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x01000F00;
        *(s8 *)(arg0 + 0x2CE) = 4;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x2C8) |= 2;
    case 1:
        res = ovl14_801621c4(arg0, &ovl14_D_80168bec);
        if (ovl14_80162768(arg0) != NULL || (res & 0x20000000)) {
            *(s32 *)(arg0 + 4) = 0x010D0000;
            return;
        }
        if (res >= 0) {
            *(u32 *)arg0 |= 4;
            if (res & 0x40000000) {
                *(u8 *)(arg0 + 6) = 5;
                goto case5;
            }
            *(u8 *)(arg0 + 6) = 3;
            *(u8 *)(arg0 + 0x2B4) = res;
            goto case3;
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_8008a994(arg0, arg1, arg2, 0x100);
        func_80032c6c(arg0, 0, 0);
        break;
    case 3:
    case3:
        *(s32 *)(arg0 + 0x1E8) = 0x11000F00;
        *(u8 *)(arg0 + 6) = 4;
    case 4:
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            ovl14_D_80168d58.vy = (*(u8 *)(arg0 + 0x206) - *(u8 *)(arg0 + 0x207)) * 0x400;
            ovl14_D_80168d58.vy += (*(u8 *)(arg0 + 0x206) - *(u8 *)(arg0 + 0x2B4)) * 0x400;
            sp10.vx = 0x69D;
            sp10.vz = 0;
            func_800837d0(ovl14_D_80168d58.vy + (*(u8 *)(arg0 + 0x206) * 0x400), &sp10, &sp10);
            if (*(u8 *)(arg0 + 0x2B4) & 1) {
                *(s32 *)(arg0 + 0x28) += sp10.vx;
                *(s32 *)(arg0 + 0x30) = func_8006a880(*(u8 *)(arg0 + 0x2B4), *(void **)(arg0 + 0x2BC));
            } else {
                *(s32 *)(arg0 + 0x30) += sp10.vz;
                *(s32 *)(arg0 + 0x28) = func_8006a880(*(u8 *)(arg0 + 0x2B4), *(void **)(arg0 + 0x2BC));
            }
            *(u16 *)(arg0 + 0x2C8) |= 0x100;
            *(u8 *)(arg0 + 6) = 0;
            *(u8 *)(arg0 + 0x207) = *(u8 *)(arg0 + 0x2B4);
            *(u32 *)arg0 &= ~4;
        }
        break;
    case 5:
    case5:
        *(s32 *)(arg0 + 0x1E8) = 0x10000F00;
        *(u8 *)(arg0 + 6) = 6;
    case 6:
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            ovl14_D_80168d58.vy = (*(u8 *)(arg0 + 0x206) - *(u8 *)(arg0 + 0x207)) * 0x400;
            sp10.vx = 0x670;
            sp10.vz = 0;
            func_800837d0(ovl14_D_80168d58.vy + (*(u8 *)(arg0 + 0x206) * 0x400), &sp10, &sp10);
            *(u8 *)(arg0 + 0x207) = (*(u8 *)(arg0 + 0x207) + (ovl14_D_80168d58.vy >> 10)) & 3;
            if (*(u8 *)(arg0 + 0x207) & 1) {
                *(s32 *)(arg0 + 0x28) += sp10.vx;
                *(s32 *)(arg0 + 0x30) = func_8006a880(*(u8 *)(arg0 + 0x207), *(void **)(arg0 + 0x2BC));
            } else {
                *(s32 *)(arg0 + 0x30) += sp10.vz;
                *(s32 *)(arg0 + 0x28) = func_8006a880(*(u8 *)(arg0 + 0x207), *(void **)(arg0 + 0x2BC));
            }
            *(u8 *)(arg0 + 6) = 0;
            *(u32 *)arg0 &= ~4;
        }
        break;
    }
}
