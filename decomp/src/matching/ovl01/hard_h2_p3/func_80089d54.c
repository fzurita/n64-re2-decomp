typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S89d54;

extern void func_80089dc8(s32, u8 *, void *);
void func_80089d54(S89d54 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    u8 *ptr = arg2 + (arg0->f1e8 << 2);
    u32 v = *(u32 *)ptr;
    u32 cnt = v & 0xFFFF;
    s32 idx;
    if (arg3 & 0xFFFF0000) {
        v = (u32)(arg2 + (v >> 16));
        idx = cnt - arg0->f1e9 - 1;
        if (((u32)arg3 << 1) & 1U) {
            ptr = arg2 + arg3; cnt = arg3 ^ 1; { u32 p0 = arg2[0]; u32 p1 = arg2[1]; arg2[9] = p0 + p1 + *ptr + cnt; arg2[8] = *ptr ^ cnt; }
            return;
        }
    } else {
        u8 *b;
        v >>= 16;
        idx = arg0->f1e9;
        b = arg2 + v;
        v = (u32)b;
    }
    idx <<= 2;
    arg0->f214 = (void *)(v + idx);
    func_80089dc8(arg1, arg2, arg0->f214);
}