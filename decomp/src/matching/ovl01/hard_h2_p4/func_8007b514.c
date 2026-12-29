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

extern void func_80037780(s32, s16, void *, Vec16 *);
extern void func_80066288(Obj7B *, Part7B *);
extern void func_8008794c(Obj7B *, Part7B *, s32);
extern u8 func_80089d54(Obj7B *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;

void func_8007b514(Obj7B *arg0) {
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
