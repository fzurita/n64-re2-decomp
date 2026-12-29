typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
extern void func_80065f50(s32, s32);
extern void func_80066048(s32, s32, s32, s32);
void func_800666ec(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 pad[2];
    s32 i = 1;
    s32 base;
    s32 a = *(s32 *)arg3;
    s32 b = *(s32 *)(arg0 + 0x258);
    s32 t = a + b;
    s32 cnt;
    u32 step, off;
    s32 k;
    base = (s32)((u32)t | (((u32)t << 1) & 1U));
    func_80065f50(arg1, t);
    k = 0x1000;
    cnt = *(u16 *)(arg3 + 0xA);
    step = *(u32 *)(arg3 + 4) >> i;
    off = step;
loop:
    {
        s16 v = *(s16 *)(arg3 + i * 4 + 8);
        s32 d = k - v;
        if (v != 0) {
            func_80066048(arg1, base + off * 2, d, v);
        }
    }
    off += step;
    cnt--;
    i++;
    if (cnt != 0) goto loop;
    if ((off << 1) & 1U) { s32 q = *(s32 *)(off + 40); a = *(s32 *)(off + 44); *(s32 *)(off + 48) = q; *(s32 *)(off + 52) = a; t = *(s32 *)(off + 64); *(s32 *)(off + 68) = t;  *(s32 *)(off + 0) = i; *(s32 *)(off + 4) = i; *(s32 *)(off + 8) = i; *(s32 *)(off + 12) = i; *(s32 *)(off + 16) = arg1; *(s32 *)(off + 20) = arg1; *(s32 *)(off + 24) = (s32)step; }
}
