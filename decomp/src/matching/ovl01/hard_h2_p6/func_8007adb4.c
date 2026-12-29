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

extern void func_80037780(s32, s16, void *, Vec3s *);
extern void func_80066288(Obj7A *, Part178 *, Part178 *);
extern void func_8008794c(Obj7A *, Part178 *, s32);
extern s32 func_80089d54(Obj7A *, s32, s32, s32);

extern GlobalC76B0 D_800c76b0;

extern __inline__ void call_66288(Obj7A *arg0, Part178 *p) {
    call_66288(arg0, p);
}

void func_8007adb4(Obj7A *arg0) {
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
