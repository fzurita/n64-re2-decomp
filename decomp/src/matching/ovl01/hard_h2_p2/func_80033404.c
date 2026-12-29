typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u16 f0; u16 f2; u16 f4; } Out_33404;
typedef struct { u16 f0; u16 f2; u16 f4; } In_33404;
typedef struct { u8 pad0[4]; u16 f4; u8 pad6[2]; u16 f8; u16 fA; } Frame_33404;
typedef struct { u8 pad0[0x1E8]; u8 f1E8; u8 f1E9; } Sub_18288;
typedef struct { u8 pad0[0x18288]; Sub_18288 *f18288; } S_800c76b0;
extern S_800c76b0 D_800c76b0;
void func_80033404(Out_33404 *arg0, s32 arg1, In_33404 *arg2, u32 *arg3) {
    u32 *p;
    u32 entry;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *fr_base;
    u16 f4;
    u32 off;
    p = &arg3[D_800c76b0.f18288->f1E8];
    entry = *p;
    cnt = entry & 0xFFFF;
    if (arg1 != 0) {
        off = entry >> 16;
        idx = cnt - D_800c76b0.f18288->f1E9 - 1;
        base = (u8 *)arg3 + off;
    } else {
        off = entry >> 16;
        idx = D_800c76b0.f18288->f1E9;
        base = (u8 *)arg3 + off;
    }
    p = (u32 *)(base + idx * 4);
    fr_base = (u8 *)arg2 + arg2->f0;
    f4 = arg2->f4;
    if (*p & 0x8000) {
        do {
            p++;
        } while (*p & 0x8000);
    }
    fr_base += (f4 >> 2) * (*p & 0xFFF) * 4;
    arg0->f0 = ((Frame_33404 *)fr_base)->f4;
    arg0->f2 = ((Frame_33404 *)fr_base)->fA;
    arg0->f4 = ((Frame_33404 *)fr_base)->f8;
    if (((u32)arg0 << 1) & 1U) {
        do { do { do { arg0->f0 = *(u16 *)((u8 *)arg3 + (u32)arg0); } while (0); } while (0); } while (0);
    }
}