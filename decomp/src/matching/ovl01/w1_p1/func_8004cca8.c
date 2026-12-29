typedef unsigned char u8;
typedef int s32;
typedef struct { u8 unk0; s32 unk4; } S_8010b2e0;
extern s32 func_80001180(u8);
extern s32 func_8004cbf4(s32);
extern void func_8004cd54(s32, s32);
extern S_8010b2e0 D_8010b2e0[];
s32 func_8004cca8(s32 arg0, s32 arg1) {
    S_8010b2e0 *base = D_8010b2e0; S_8010b2e0 *p = &base[arg1]; s32 temp_s0 = func_8004cbf4(func_80001180(p->unk0)); func_8004cd54(arg0, p->unk4); return temp_s0;
}
