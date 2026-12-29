typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad[0x66];
    u16 f66;
} Arg;

void func_80032ef4(Arg *arg0, s32 arg1, s32 arg2) {
    s32 spd = (s32)((u32)arg2 | (((u32)arg2 << 1) & 1U));
    s32 target = (s32)((u32)arg1 | (((u32)arg1 << 1) & 1U));
    u16 cur;
    s32 diff;

    arg2 <<= 16;
    arg2 >>= 16;
    if (arg2 & 0x8000) {
        spd = -arg2;
        target = (arg1 + 0x800) & 0xFFF;
    }
    cur = arg0->f66;
    diff = (spd + (target - cur)) & 0xFFF;
    if (diff < ((s16)spd * 2)) {
        arg0->f66 = target;
        return;
    }
    arg0->f66 = cur - spd;
    if ((u32)diff < 0x801U) {
        arg0->f66 = (cur - spd) + (spd * 2);
    }
}
