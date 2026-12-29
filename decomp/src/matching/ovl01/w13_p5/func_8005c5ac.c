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
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} Mat5C5AC;

typedef struct {
    u8 pad0[0x8];
    u8 f08[0x30];
    u8 f38[0xD08];
    u8 fD40[0x178];
    u8 fEB8[0x178];
    u8 f1030[0x30];
    u8 f1060[0x18];
} Sub5C5AC;

typedef struct {
    u32 f00;
    u8 pad04[0x2];
    s16 f06;
    u8 f08;
    u8 pad09[0xB];
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x4];
    u16 f1F0;
    u8 pad1F2[0x14];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Sub5C5AC *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x14];
    u32 *f274;
} Actor5C5AC;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Entry5C5AC;

extern s32 func_80033604(void);
extern void func_80037780(s32, s16, void *, Vec3s *);
extern void func_80040e58(s16 *, void *);
extern void func_800424ec(void *, void *, void *);
extern void func_8004276c(void *, Vec3s *, Vec3s *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_8005c3e8(Actor5C5AC *);
extern u32 *func_800609e0(s32 *, s16, s16 *, s32);
extern void func_80069f1c(s32 *, s32, s32, s32);
extern void func_80077adc(s32, s32 *);
extern s32 func_80089d54(Actor5C5AC *, s32, s32, s32);

typedef struct {
    s16 v[5];
} Arr5_5C5AC;

extern const Arr5_5C5AC D_800b90ac;
extern Entry5C5AC D_80110e24[];
extern void (*D_8011102c[])(Actor5C5AC *);
extern void (*D_80111078[])(Actor5C5AC *);
extern s32 D_8011270c;

void func_8005c5ac(Actor5C5AC *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Arr5_5C5AC arr1 = D_800b90ac;
    Mat5C5AC mat;
    Vec3s vec;
    s16 arr2[4] = { -200, 0, 250, 125 };
    u32 *hit;
    Sub5C5AC *sub;

    if (((u8 *)arg0)[7] == 0) {
        ((u8 *)arg0)[7] = 1;
        arg0->f1E8 = (arr1.v[arg0->f1F0 >> 13] << 24) + 0x700;
        D_8011102c[(arg0->f1AA & 0xFFF) - 1](arg0);
        arg0->f207 = 0;
        arg0->f206 = 0;
        arg0->f00 &= 0x1FFFFFFF;
        arg0->f00 |= (arg0->f1F0 & 0xE000) << 16;
    }
    if (!(arg3 & 0x100)) {
        if ((u32)(D_80110e24[(arg0->f1AA & 0xFFF) - 1].f2 & 0x7F) < ((u8 *)arg0)[0x1E9]) {
            arg0->f06 = 0x100;
            return;
        }
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f06 = 0x100;
    }
    sub = arg0->f234;
    func_80040e58(&arg0->f64, arg0->f14);
    vec.x = 0;
    vec.z = 0x12C - ((((u8 *)arg0)[0x1E9] - 5) * 0xF);
    vec.y = 0;
    func_8004276c(arg0->f14, &vec, &vec);
    func_800424ec(arg0->f14, sub->f08, &mat);
    func_800424ec(&mat, sub->fD40, &mat);
    func_800424ec(&mat, sub->fEB8, &mat);
    func_800424ec(&mat, sub->f1030, &mat);
    if (arg0->f1A8 != 0) {
        if (arg0->f1A8 < arg0->f25E) {
            u8 st = ((u8 *)arg0)[0x1E9];
            if ((st < 6) && (st & 1)) {
                func_8005c3e8(arg0);
            }
        }
        if (arg0->f1A8 < mat.t[1]) {
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, &mat, NULL);
            if (arg0->f206 == 0) {
                arg0->f206 = 1;
                func_80077adc(0x01070001, &arg0->f28);
            }
        }
    }
    hit = NULL;
    if ((u32)(((u8 *)arg0)[0x1E9] - 7) < 5U) {
        s32 flags = 0x20001;
        mat.t[1] += 0xC8;
        if (arg0->f1F0 & 0x2000) {
            flags = 0x60001;
        }
        hit = func_800609e0(mat.t, arg0->f66, arr2, flags);
        if (hit != NULL) {
            arg0->f274 = hit;
        }
        mat.t[1] -= 0xC8;
    }
    mat.t[0] += vec.x;
    mat.t[2] += vec.z;
    func_80069f1c(mat.t, 0xA, 0x2080, 0);
    if (((u32)(((u8 *)arg0)[0x1E9] - 7) < 6U) && (D_8011270c != 0)) {
        arg0->f06 = 0x600;
        arg0->f1E8 = 0x10000300;
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80077adc(0x01000001, &arg0->f28);
        func_80052bd0(6, 0);
        func_80052c6c(3, 0xC8, 0);
        return;
    }
    if ((hit != NULL) && (hit != (u32 *)0xFF)) {
        func_80077adc(0x01060001, &arg0->f28);
        arg0->f207 = 2;
        func_80052c6c(8, 0xA0, 0);
    }
    if ((arg0->f207 != 0) && (arg0->f274 != NULL)) {
        Sub5C5AC *p = arg0->f234;
        vec.x = 0x32;
        vec.y = 0x64;
        vec.z = 0;
        func_80037780(((((*arg0->f274) >> 19) & 0x18) << 16) | 0xB50, arg0->f66, p->f1060, &vec);
        arg0->f207--;
    }
    if ((arg0->f08 == 0xD) && !(((u8 *)arg0)[0x1E9] & 7)) {
        s32 ang;
        sub = arg0->f234;
        vec.x = 0x100 - ((func_80033604() & 0xFF) * 2);
        vec.y = -0x2E8 - ((func_80033604() & 0xFF) * 2);
        vec.z = 0x100 - ((func_80033604() & 0xFF) * 2);
        ang = ((func_80033604() & 0xFF) * 2) - 0x900;
        func_80037780(0x01262000, arg0->f66 - ang, sub->f38, &vec);
    }
    D_80111078[(arg0->f1AA & 0xFFF) - 1](arg0);
}
