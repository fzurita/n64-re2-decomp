typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern s32 func_80074d64(s32, s32);

s32 ovl18_80162c90(void *arg0) {
    s32 ret = func_80074d64(*(s32 *)((s8 *)arg0 + 0x28), *(s32 *)((s8 *)arg0 + 0x30));
    s32 y10, c;
    if (*(s16 *)((s8 *)arg0 + 0x25E) > *(s32 *)((s8 *)arg0 + 0x2C)) {
        y10 = *(s32 *)((s8 *)arg0 + 0x2C) - 10;
        c = (y10 < ret);
        if (c) {
            return 0;
        }
    } else {
        return 1;
    }
    if ((((u32)arg0) << 1) & 1U) {
        s32 k = *(s32 *)((s8 *)arg0 + 0x28);
        c = *(s32 *)((s8 *)arg0 + 0x30);
        y10 = *(s32 *)((s8 *)arg0 + 0x2C);
        *(s32 *)((s8 *)arg0 + 0x28) = k + c + y10;
    }
}
