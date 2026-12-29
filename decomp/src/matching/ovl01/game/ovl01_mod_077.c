typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
void func_8002fbbc(void *arg0, void *arg1, s16 *arg2, s32 *arg3, s32 arg4) {
    s32 tmp = (*arg2) * (*(*(s32 **)((s8 *)(arg1) + 0x4C)));
    tmp = ((tmp + 4) >> 3) & 0x3FF;
    (*(u8 *)(*arg3 + arg4)) = (*(u8 *)((s8 *)((*(s32 *)((s8 *)(arg0) + 0x114)) + tmp) + 0x80));
}
