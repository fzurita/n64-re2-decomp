typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
} Sys31C14;

typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad09[0x6F];
    u8 f78[0x40];
    s32 fB8;
    s32 fBC;
    u8 padC0[0x4];
    s32 fC4;
    u8 padC8[0xC];
    s16 fD4;
    s16 fD6;
    u8 padD8[0x4];
    s32 fDC;
    u8 padE0[0xC4];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    s32 f21C;
    s32 f220;
    s32 f224;
    s32 f228;
    u8 pad22C[0x2C];
    s32 f258;
} Obj31C14;

extern s32 func_80004cfc(u16, s32, s32, void *);
extern s32 func_80004ec4(u16, s32, s32, void *);
extern s32 func_80005e84(u16, s32);
extern s32 func_80005ee8(u16, s32);
extern s32 func_80031b80(void *, s32);
extern void func_800824b8(s32);
extern s32 func_800837ac(void *, s32);
extern s32 func_800874d4(s32, s32 *, s32 *, s32, void *);
extern s32 func_8008769c(s32, s32 *, s32 *, s32, void *);
extern void func_80087868(void *, s32);

extern s32 D_800b867c;
extern s32 D_800b8680;
extern Sys31C14 D_800c76b0;
extern s32 D_800e8eb8;
extern u8 D_800eb1d8[];
extern u16 D_800eb1e8[];
extern s32 D_800eb290;
extern u16 D_80126c80[];
extern u16 D_801287b0[];
extern u16 D_80128a10[];
extern u16 D_80128c70[];
extern u16 D_80128ed0[];

s32 func_80031c14(s32 arg0, Obj31C14 *arg1, s32 arg2) {
    u8 id;
    u16 *tbl;
    s32 idx;
    u16 *entry;
    s32 s1, s4;
    s32 ptr;
    u16 i;

    id = arg1->f08;
    if ((u32)(id - 0x50) < 0xBU) {
        if (id & 1) {
            if (func_800837ac(&D_800e8eb8, 6) != 0) {
                id = 0x59;
            }
        } else {
            if (func_800837ac(&D_800e8eb8, 5) != 0) {
                id = 0x58;
            }
            if (func_800837ac(&D_800e8eb8, 0xF) != 0) {
                id = 0x5A;
            }
        }
    }
    idx = ((id - 0x10) * 4) + 2;
    if (D_800c76b0.f19A5C >= 0) {
        if (D_800c76b0.f19A88 == 0xE) {
            tbl = D_80128c70;
        } else {
            tbl = D_801287b0;
        }
    } else if ((u32)(D_800c76b0.f19A88 - 0xC) < 2U) {
        tbl = D_80128ed0;
    } else {
        tbl = D_80128a10;
    }
    ptr = (arg2 + 7) & ~7;
    entry = (u16 *)((u32)(idx * 2) + (u32)tbl);
    s1 = entry[0];
    s4 = entry[1];
    arg1->fC4 = ptr;
    ptr += func_80004cfc(D_80126c80[s4 + 7], ptr, 0, &D_800b867c);
    func_800824b8(arg1->fC4);
    ptr = func_80031b80(arg1->f78, ptr);
    func_80087868(arg1->f78, s1);
    if ((arg0 == 0x1C) || (arg0 == 0x1F) || (arg0 == 0x1E) || (arg0 == 0x21) || (arg0 == 0x22) || (arg0 == 0x24)) {
        D_800eb290 = -2;
    }
    if (s1 >= 0) {
        if (arg0 == 0x4A) {
            ptr = func_8008769c(ptr, &arg1->fB8, &arg1->fBC, s1, arg1->f78);
        } else {
            ptr = func_800874d4(ptr, &arg1->fB8, &arg1->fBC, s1, arg1->f78);
        }
    } else {
        arg1->fB8 = 0;
        arg1->fBC = 0;
        arg1->fD4 = 0;
        arg1->fD6 = 0;
    }
    ptr = (ptr + 7) & ~7;
    arg1->fDC = -1;
    arg1->f218 = ptr;
    ptr = (func_80005e84(D_80126c80[s4 + 1], ptr) + 7) & ~7;
    arg1->f1A4 = ptr;
    ptr = (func_80005ee8(D_80126c80[s4 + 2], ptr) + 7) & ~7;
    arg1->f220 = ptr;
    ptr = (func_80005e84(D_80126c80[s4 + 3], ptr) + 7) & ~7;
    arg1->f21C = ptr;
    ptr = (func_80005ee8(D_80126c80[s4 + 4], ptr) + 7) & ~7;
    arg1->f228 = ptr;
    ptr = (func_80005e84(D_80126c80[s4 + 5], ptr) + 7) & ~7;
    arg1->f224 = ptr;
    ptr = (func_80005ee8(D_80126c80[s4 + 6], ptr) + 7) & ~7;

    for (i = 0; D_800eb1d8[i] != 0xFF; i++) {
        if (arg1->f08 == D_800eb1d8[i]) {
            break;
        }
    }
    if (D_800eb1d8[i] != 0xFF) {
        arg1->f258 = ptr;
        ptr += func_80004ec4(D_800eb1e8[i], ptr, 0, &D_800b8680);
        ptr = (ptr + 7) & ~7;
    } else {
        arg1->f258 = 0;
    }
    return ptr;
}
