/* Merged Pure-C TU: ovl01/game/ovl01_mod_203 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
} Pair2;
typedef struct {
    s32 f00;
    u8 pad04[0xA4];
    s32 fa8; s32 fac; s32 fb0; s32 fb4;
    u8 padb8[0xC];
    u16 fc4; u16 fc6; s32 fc8; s32 fcc;
    u8 padd0[0x178 - 0xD0];
} S7aElem;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1aa;
    u8 pad1ac[0x88];
    S7aElem *f234;
} S7aArg;
typedef struct {
    u8 pad[0x21962];
    u8 f21962;
} S7ac14Glob;
typedef struct {
    u8 pad[0x234];
    u8 *f234;
} S7ac14Obj;
typedef struct {
    u8 pad0[5];
    u8 f05;
    u8 pad6[2];
    u8 f08;
} Obj7ad70;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
} Sub120;
typedef struct {
    u32 f0;
    u8 pad4[0x34];
    u8 f38[0xE8];
    Sub120 *f120;
    u8 pad124[0x54];
} Part178;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    s16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0x24];
    s32 f22C;
    s32 f230;
    Part178 *f234;
} Obj7A;
typedef struct {
    u8 pad0[6];
    u8 f6;
} Player7A;
typedef struct {
    u8 pad0[0x19D44];
    Player7A *f19D44;
    u8 pad19D48[0x7C1A];
    u8 f21962;
} GlobalC76B0;
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef struct {
    s16 x, y, z;
} Vec16;
typedef struct {
    u8 pad_0[0xC];
    s16 f_0xC;
} Sub7B;
typedef struct {
    s32 f_0x0;
    u8 pad_4[0x34];
    u8 f_0x38[0xE8];
    Sub7B *f_0x120;
    u8 pad_124[0x54];
} Part7B;
typedef struct {
    u8 pad_0[6];
    u8 f_0x6;
    u8 pad_7[0x5F];
    s16 f_0x66;
    u8 pad_68[0x180];
    union {
        s32 w;
        struct {
            u8 f_0x1E8;
            u8 f_0x1E9;
            u8 f_0x1EA;
            u8 f_0x1EB;
        } b;
    } u1E8;
    u8 pad_1EC[8];
    s16 f_0x1F4;
    u8 pad_1F6[0x10];
    s8 f_0x206;
    s8 f_0x207;
    u8 pad_208[0x24];
    s32 f_0x22C;
    s32 f_0x230;
    Part7B *f_0x234;
} Obj7B;
typedef struct {
    u8 pad_0[0x19D44];
    Obj7B *f_0x19D44;
    u8 pad_19D48[0x21962 - 0x19D48];
    u8 f_0x21962;
} S_800c76b0;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec4;
typedef struct {
    s16 a0, a1, a2;
    s16 b0, b1, b2;
} EntryC;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x28 - 9];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x254 - 0x34];
    void *f254;
    u8 pad258[0x274 - 0x258];
    s16 f274;
    s16 f276;
    u8 pad278[0x2B4 - 0x278];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    s16 f2BA;
} Obj7ba00;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x19AA8 - 0x19A60];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19D3C - 0x19AB4];
    Obj7ba00 *f19D3C;
} GlobalC76B0_u2;

extern Pair2 D_8011a860[];
extern s32 D_80124838;
extern s32 (*D_8011aae0[][8])(Obj7ad70 *, s32, s32);
extern s32 D_800e1130;
extern EntryC D_8011af30[];

extern s32 func_80040bb4(s32);
extern void func_800653d0(Obj7ba00 *, Vec32 *, s32, s32);
extern u8 func_8006568c(s32, s32);
extern void func_800805fc(s32, s32, s32, SVec4 *);
extern s32 func_8007bc9c();
extern s32 func_8007efe8();

void func_8007a7e4(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a2;
    void *temp_v1;

    var_a2 = 7;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x200) {
        do {
            temp_v1 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + (D_8011a860[var_a2 - 1].f0 * 0x178));
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 0) {
                temp_v0 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0x10101;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0;
                if ((temp_v0 & 0xFFFFFF) == 0x404040) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 1;
                }
            }
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 1) {
                temp_v0_2 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0xFFFEFEFF;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0_2;
                if (!(temp_v0_2 & 0xFFFFFF)) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 2;
                    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFDFF);
                    (*(s32 *)((s8 *)(temp_v1) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (4))) & ~2);
                }
            }
            var_a2 -= 1;
        } while (var_a2 != 0);
        temp_v0_3 = D_80124838 - 2;
        D_80124838 = temp_v0_3;
        if (temp_v0_3 < 0) {
            D_80124838 = 0;
        }
    }
}

void func_8007a8e0(void) {

}

void func_8007a8e8(void *arg0) {
    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
    }
}

void func_8007a904(S7aArg *arg0) {
    extern s32 func_8008794c();

    if (arg0->f1aa & 0x100) {
        S7aElem *arr = arg0->f234;
        S7aElem *src = &arr[16];
        S7aElem *dst = &arr[1];
        arg0->f1aa &= 0xFEFF;
        dst->fa8 = src->fa8;
        dst->fac = src->fac;
        dst->fb0 = src->fb0;
        dst->fb4 = src->fb4;
        dst->fc4 = src->fc4;
        dst->fc6 = src->fc6;
        dst->fcc = src->fcc;
        dst->fc8 = src->fc8;
        if (((u32)dst << 1) & 1U) { dst->f00 = 0; }
        arr[16].f00 = 0;
        arg0->f234[2].f00 = 0;
        arg0->f234[3].f00 = 0;
        arg0->f234[4].f00 = 0;
        arg0->f234[5].f00 = 0;
        do { arg0->f234[6].f00 = 0; } while (0);
        arg0->f234[7].f00 = 0;
        func_8008794c(arg0, &arg0->f234[8], 1);
        func_8008794c(arg0, &arg0->f234[0], 1);
        func_8008794c(arg0, &arg0->f234[9], 1);
        func_8008794c(arg0, &arg0->f234[10], 1);
        func_8008794c(arg0, &arg0->f234[12], 1);
        func_8008794c(arg0, &arg0->f234[13], 1);
    }
}

void func_8007aa2c(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
    }
}

void func_8007aaa8(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
    }
}

void func_8007ab24(void *arg0) {
    extern void func_8008794c(void *, s32, s32);

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x178, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x758, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xEB0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1318, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
    }
}

void func_8007ac14(S7ac14Obj *arg0) {
    extern S7ac14Glob D_800c76b0;

    extern void func_8008794c(S7ac14Obj *, void *, s32);

    if (D_800c76b0.f21962 & 0xC) {
        func_8008794c(arg0, arg0->f234, 1);
        func_8008794c(arg0, arg0->f234 + 0xBC0, 1);
        func_8008794c(arg0, arg0->f234 + 0xD38, 1);
        func_8008794c(arg0, arg0->f234 + 0xEB0, 1);
        func_8008794c(arg0, arg0->f234 + 0x11A0, 1);
        func_8008794c(arg0, arg0->f234 + 0x1318, 1);
    }
}

void func_8007acc0(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 **)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + 0xBC0, 1);
    }
}

void func_8007ad14(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x200) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFDFF);
        func_8008794c(arg0, (*(s32 **)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + 0xBC0, 1);
    }
}

void func_8007ad68(void) {

}

s32 func_8007ad70(Obj7ad70 *arg0, s32 arg1, s32 arg2) {
    return D_8011aae0[arg0->f08 - 0x40][arg0->f05](arg0, arg1, arg2);
}

extern __inline__ void call_66288(Obj7A *arg0, Part178 *p) {
    call_66288(arg0, p);
}

void func_8007adb4(Obj7A *arg0) {
    extern void func_80037780(s32, s16, void *, Vec3s *);
    extern void func_8008794c(Obj7A *, Part178 *, s32);
    extern s32 func_80089d54(Obj7A *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;

    Vec3s sp10;
    s32 s3 = arg0->f22C;
    s32 s4 = arg0->f230;
    Part178 *p;

    switch (arg0->f6) {
        case 0:
            arg0->f1E8.w = 0xF00;
            arg0->f6 = 1;
            if (D_800c76b0.f21962 & 8) {
                arg0->f234[16].f0 |= 1;
                p = &arg0->f234[0];
                p->f120->f10 = 0x200;
                call_66288(arg0, p);
                p = &arg0->f234[16];
                p->f120->f10 = 0x200;
                call_66288(arg0, p);
            }
            {
                void *pos;
                p = arg0->f234;
                sp10.x = 0xC8;
                sp10.y = -0x190;
                sp10.z = -0xC8;
                pos = p->f38;
                func_80037780(0x1770, arg0->f66, pos, &sp10);
                sp10.x = 0x96;
                sp10.y = -0x15E;
                sp10.z = -0xC8;
                func_80037780(0x1770, arg0->f66 + 0x800, pos, &sp10);
            }
            arg0->f1F4 = 0;
            arg0->f206 = 5;
            arg0->f207 = 0;
            arg0->f234[9].f0 |= 0x8000;
            arg0->f234[10].f0 |= 0x8000;
            arg0->f234[11].f0 |= 0x8000;
        case 1:
            if (arg0->f1E8.b[1] < 0x2AU) {
                if (!(arg0->f1E8.b[1] & 3)) {
                    void *pos;
                    p = arg0->f234;
                    sp10.x = 0xC8;
                    sp10.y = arg0->f1F4 * 0x1E - 0x190;
                    sp10.z = arg0->f1F4 * 0xF - 0xC8;
                    pos = p->f38;
                    func_80037780(0x10BB8, arg0->f66, pos, &sp10);
                    sp10.x = 0x64;
                    sp10.y = arg0->f1F4 * 0x19 - 0x15E;
                    sp10.z = arg0->f1F4 * 0xF - 0xC8;
                    func_80037780(0x1388, arg0->f66 + 0x800, pos, &sp10);
                    arg0->f1F4++;
                }
                if (arg0->f1E8.b[1] < 0x2AU) {
                    if (D_800c76b0.f21962 & 8) {
                        if (arg0->f206 >= 4) {
                            p = &arg0->f234[0];
                            p->f120->f10 += 0xC8;
                            call_66288(arg0, p);
                            p = &arg0->f234[16];
                            p->f120->f10 += 0xC8;
                            call_66288(arg0, p);
                        } else {
                            p = &arg0->f234[0];
                            p->f120->f10 -= 0x50;
                            call_66288(arg0, p);
                            p = &arg0->f234[16];
                            p->f120->f10 -= 0x50;
                            call_66288(arg0, p);
                        }
                    }
                    arg0->f206--;
                    if (arg0->f206 == -1) {
                        arg0->f206 = 5;
                    }
                }
            }
            if (arg0->f1E8.b[1] == 0x28) {
                if (D_800c76b0.f21962 & 0xC) {
                    func_8008794c(arg0, &arg0->f234[0], 1);
                }
            }
            if (arg0->f1E8.b[1] == 0x32 && (D_800c76b0.f21962 & 0xC)) {
                func_8008794c(arg0, &arg0->f234[8], 1);
                func_8008794c(arg0, &arg0->f234[9], 1);
                func_8008794c(arg0, &arg0->f234[10], 1);
                func_8008794c(arg0, &arg0->f234[12], 1);
                func_8008794c(arg0, &arg0->f234[13], 1);
            }
            if (arg0->f1E8.b[1] >= 0x33U && arg0->f207 == 0 && (D_800c76b0.f21962 & 8)) {
                p = &arg0->f234[0];
                p->f120->f10 += 0xC8;
                if (p->f120->f10 >= 0x1001) {
                    p->f120->f10 = 0x1000;
                    arg0->f207 = 1;
                }
                call_66288(arg0, p);
                p = &arg0->f234[16];
                p->f120->f10 += 0xC8;
                if (p->f120->f10 >= 0x1001) {
                    p->f120->f10 = 0x1000;
                }
                call_66288(arg0, p);
            }
            if (arg0->f1E8.b[1] >= 0x24U && arg0->f1E8.b[1] < 0x37U && !(arg0->f1E8.b[1] & 3)) {
                func_80037780(0x21770, arg0->f66, arg0->f234[0].f38, NULL);
            }
            if (arg0->f1E8.b[1] == 0x46) {
                D_800c76b0.f19D44->f6 = 5;
            }
            arg0->f6 += func_80089d54(arg0, s3, s4, 0x100);
            break;
        case 2:
            arg0->f1F4 = 0x96;
            arg0->f6 = 3;
        case 3:
            if (arg0->f1F4 == 0x82) {
                D_800c76b0.f19D44->f6++;
            }
            if (D_800c76b0.f21962 & 8) {
                if (arg0->f1F4 >= 0x78 && arg0->f1F4 < 0x82) {
                    p = &arg0->f234[0];
                    p->f120->f10 += 0x64;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 += 0x64;
                    call_66288(arg0, p);
                }
                if (arg0->f1F4 >= 0x72 && arg0->f1F4 < 0x77) {
                    p = &arg0->f234[0];
                    p->f120->f10 -= 0xC8;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 -= 0xC8;
                    call_66288(arg0, p);
                }
                if (arg0->f1F4 >= 0x67 && arg0->f1F4 < 0x71) {
                    p = &arg0->f234[0];
                    p->f120->f10 += 0x50;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 += 0x50;
                    call_66288(arg0, p);
                }
                if (arg0->f1F4 >= 0x61 && arg0->f1F4 < 0x66) {
                    p = &arg0->f234[0];
                    p->f120->f10 -= 0xA0;
                    call_66288(arg0, p);
                    p = &arg0->f234[16];
                    p->f120->f10 -= 0xA0;
                    call_66288(arg0, p);
                }
            }
            if ((u16)arg0->f1F4 >= 0x74U && (u16)arg0->f1F4 < 0x8CU && !(arg0->f1F4 & 7)) {
                func_80037780(0x20FA0, arg0->f66, arg0->f234[0].f38, NULL);
            }
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                arg0->f6 = 4;
                D_800c76b0.f19D44->f6++;
            }
            break;
        case 4:
            break;
    }
}

void func_8007b514(Obj7B *arg0) {
    extern void func_80037780(s32, s16, void *, Vec16 *);
    extern void func_80066288(Obj7B *, Part7B *);
    extern void func_8008794c(Obj7B *, Part7B *, s32);
    extern u8 func_80089d54(Obj7B *, s32, s32, s32);
    extern S_800c76b0 D_800c76b0;

    Vec16 v;
    s32 s3 = arg0->f_0x22C;
    s32 s4 = arg0->f_0x230;
    Part7B *p;

    switch (arg0->f_0x6) {
    case 0: {
        void *p38;
        arg0->u1E8.w = 0xF00;
        arg0->f_0x6 = 1;
        if (D_800c76b0.f_0x21962 & 8) {
            arg0->f_0x234[15].f_0x0 |= 1;
            p = &arg0->f_0x234[0];
            p->f_0x120->f_0xC = 0x200;
            func_80066288(arg0, p);
            p = &arg0->f_0x234[15];
            p->f_0x120->f_0xC = 0x200;
            func_80066288(arg0, p);
        }
        p = arg0->f_0x234;
        p38 = p->f_0x38;
        v.x = 0xC8;
        v.y = -0x190;
        v.z = -0xC8;
        func_80037780(0x1770, arg0->f_0x66, p38, &v);
        v.x = 0x96;
        v.y = -0x15E;
        v.z = -0xC8;
        func_80037780(0x1770, arg0->f_0x66 + 0x800, p38, &v);
        arg0->f_0x1F4 = 0;
        arg0->f_0x206 = 5;
        arg0->f_0x207 = 0;
    }
    case 1:
        if (arg0->u1E8.b.f_0x1E9 < 0x2A) {
            if (!(arg0->u1E8.b.f_0x1E9 & 3)) {
                void *p38;
                p = arg0->f_0x234;
                p38 = p->f_0x38;
                v.x = 0xC8;
                v.y = arg0->f_0x1F4 * 0x1E - 0x190;
                v.z = arg0->f_0x1F4 * 0xF - 0xC8;
                func_80037780(0x10BB8, arg0->f_0x66, p38, &v);
                v.x = 0x64;
                v.y = arg0->f_0x1F4 * 0x19 - 0x15E;
                v.z = arg0->f_0x1F4 * 0xF - 0xC8;
                func_80037780(0x1388, arg0->f_0x66 + 0x800, p38, &v);
                arg0->f_0x1F4++;
            }
            if (arg0->u1E8.b.f_0x1E9 < 0x2A) {
                if (D_800c76b0.f_0x21962 & 8) {
                    if (arg0->f_0x206 >= 4) {
                        Sub7B *s;
                        p = &arg0->f_0x234[0];
                        p->f_0x120->f_0xC += 0xC8;
                        func_80066288(arg0, p);
                        p = &arg0->f_0x234[15];
                        s = p->f_0x120;
                        s->f_0xC += 0xC8;
                        func_80066288(arg0, p);
                    } else {
                        Sub7B *s;
                        p = &arg0->f_0x234[0];
                        p->f_0x120->f_0xC -= 0x50;
                        func_80066288(arg0, p);
                        p = &arg0->f_0x234[15];
                        s = p->f_0x120;
                        s->f_0xC -= 0x50;
                        func_80066288(arg0, p);
                    }
                }
                if (--arg0->f_0x206 == -1) {
                    arg0->f_0x206 = 5;
                }
            }
        }
        if (arg0->u1E8.b.f_0x1E9 == 0x28) {
            if (D_800c76b0.f_0x21962 & 0xC) {
                func_8008794c(arg0, &arg0->f_0x234[9], 1);
                func_8008794c(arg0, &arg0->f_0x234[0], 1);
            }
        }
        if (arg0->u1E8.b.f_0x1E9 == 0x32 && (D_800c76b0.f_0x21962 & 0xC)) {
            func_8008794c(arg0, &arg0->f_0x234[8], 1);
            func_8008794c(arg0, &arg0->f_0x234[12], 1);
        }
        if (arg0->u1E8.b.f_0x1E9 >= 0x33 && arg0->f_0x207 == 0 && (D_800c76b0.f_0x21962 & 8)) {
            p = &arg0->f_0x234[0];
            p->f_0x120->f_0xC += 0xC8;
            if (p->f_0x120->f_0xC > 0x1000) {
                p->f_0x120->f_0xC = 0x1000;
                arg0->f_0x207 = 1;
            }
            func_80066288(arg0, p);
            p = &arg0->f_0x234[15];
            p->f_0x120->f_0xC += 0xC8;
            if (p->f_0x120->f_0xC > 0x1000) {
                p->f_0x120->f_0xC = 0x1000;
            }
            func_80066288(arg0, p);
        }
        if (arg0->u1E8.b.f_0x1E9 >= 0x24 && arg0->u1E8.b.f_0x1E9 <= 0x36 && !(arg0->u1E8.b.f_0x1E9 & 3)) {
            func_80037780(0x21770, arg0->f_0x66, arg0->f_0x234[0].f_0x38, NULL);
        }
        if (arg0->u1E8.b.f_0x1E9 == 0x46) {
            D_800c76b0.f_0x19D44->f_0x6 = 5;
        }
        arg0->f_0x6 += func_80089d54(arg0, s3, s4, 0x100);
        break;
    case 2:
        arg0->f_0x1F4 = 0x96;
        arg0->f_0x6 = 3;
    case 3:
    case 4:
        break;
    }
}

void func_8007ba00(Obj7ba00 *arg0) {
    extern GlobalC76B0_u2 D_800c76b0;

    Vec32 sp10;
    SVec4 sp20;
    s32 idx;
    s32 dx, dz;

    idx = 0;
    if (arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
        idx = 1;
    }
    if (!(D_800c76b0.f19A5C & 0x10000000) || arg0 != D_800c76b0.f19D3C) {
        sp10.x = arg0->f274;
        sp10.z = arg0->f276;
        sp10.y = 0;
        func_800653d0(arg0, &sp10, 0, 0);
        return;
    }
    switch (arg0->f2B8 & 3) {
    case 0:
        func_800805fc(D_8011af30[idx].a0, D_8011af30[idx].a1, D_8011af30[idx].a2, &sp20);
        arg0->f2B4 = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->f2B6 = sp10.z = sp20.z;
        break;
    case 1:
        sp10.x = arg0->f2B4;
        sp10.y = 0;
        sp10.z = arg0->f2B6;
        break;
    case 2:
        func_800805fc(D_8011af30[idx].b0, D_8011af30[idx].b1, D_8011af30[idx].b2, &sp20);
        arg0->f2B4 = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->f2B6 = sp10.z = sp20.z;
        break;
    }
    if (func_8006568c((s16)sp10.x, (s16)sp10.z) == 0xFF) {
        arg0->f2B4 = D_800c76b0.f19AA8;
        arg0->f2B6 = D_800c76b0.f19AB0;
        sp10.x = D_800c76b0.f19AA8;
        sp10.z = D_800c76b0.f19AB0;
    }
    func_800653d0(arg0, &sp10, 0, 0);
    dx = arg0->x - arg0->f2B4;
    dz = arg0->z - arg0->f2B6;
    arg0->f254 = &D_800e1130;
    arg0->f2BA = func_80040bb4(dx * dx + dz * dz);
}

s32 func_8007bc10(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    if ((*(u16 *)((s8 *)(arg0) + (0xE))) & 0x8000) {
        temp_v1 = ((*(u8 *)((s8 *)(arg0) + (0x2BF))) + 1) & 0x7F;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = temp_v1;
        if (temp_v1 >= 0x3DU) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = (u8) (temp_v1 | 0x80);
        }
    } else {
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
    }
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2C6)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2C6))) = (u8) (temp_v0 - 1);
    }
    temp_v1_2 = (*(u8 *)((s8 *)(arg0) + (8)));
    if ((temp_v1_2 == 0x45) || (temp_v1_2 == 0x4F)) {
        return func_8007efe8(arg0, arg1, arg2);
    }
    return func_8007bc9c(arg0, arg1, arg2);
}

void func_8007bc94(void) {

}
