/* Merged Pure-C TU: ovl01/game/ovl01_mod_190 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 state;
    u8 pad[7];
    u64 t_start;
    u64 t_end;
    u64 t_sum;
    u64 t_min;
    u64 t_max;
    u32 count;
    u32 pad34;
} TimerSlot;
typedef struct {
    u8 raw[0x40];
} Task64;
typedef struct {
    u8 pad[4];
    u8 f04;
} S80112968;

extern TimerSlot D_80113488[16][3];
extern u32 D_801137d0;
extern void *D_80112778;
extern u8 D_8011277c;
extern u8 D_8011277d;
extern u8 D_8011277e;
extern Task64 D_80112868[];
extern s32 D_801127c8;
extern s32 D_801127cc;
extern s32 D_80112bf0;
extern s32 D_80112da0;
extern s32 D_80112f50;
extern s32 D_80113100;
extern s32 D_80139e60;
extern volatile s32 D_801137d4;
extern s32 D_80139fd0;
extern s32 D_801127b8;
extern u8 D_80112781;
extern s32 D_80112a24;
extern volatile s32 D_801127dc;
extern volatile s32 D_80112a1c;
extern s32 D_80139f50;
extern s32 D_80139f30;
extern volatile s32 D_801127e0;
extern volatile s32 D_801127e4;
extern s32 D_80139f70;
extern volatile s32 D_801127e8;
extern s32 D_80139f90;

extern u64 osGetTime(void);
extern s32 func_8006b364(u32, u32);
extern void func_80006f50(s32);
extern s32 func_800072e0(void);
extern void func_80007300(s32);
extern void func_8000d460(void *);
extern void func_8000d66c(void *);
extern void func_8000f020(void);
extern void func_8000cdf0(void *, s32);
extern void func_8000db90(void *);
extern void func_8000dcb0(void *);

void func_8006b3dc(s32 arg0, s32 arg1, s32 arg2) {
    u64 dt;

    if (arg1 == 3) {
        func_8006b3dc(arg0, 1, arg2);
        func_8006b3dc(arg0, 2, arg2);
    }

    switch (arg2) {
        case 0:
            D_80113488[arg0][arg1].state = 1;
            break;
        case 1:
            if (D_80113488[arg0][arg1].state == 1) {
                D_80113488[arg0][arg1].state = 2;
            }
            D_80113488[arg0][arg1].t_start = (osGetTime() * 64ULL) / 3000ULL;
            break;
        case 2:
            D_80113488[arg0][arg1].t_end = (osGetTime() * 64ULL) / 3000ULL;
            dt = (s64)func_8006b364((u32)D_80113488[arg0][arg1].t_start, (u32)D_80113488[arg0][arg1].t_end);
            if (D_80113488[arg0][arg1].state == 2) {
                D_80113488[arg0][arg1].t_sum = dt;
                D_80113488[arg0][arg1].count = 1;
                D_80113488[arg0][arg1].t_min = dt;
                D_80113488[arg0][arg1].t_max = dt;
                D_80113488[arg0][arg1].state = 0;
            } else if (D_80113488[arg0][arg1].count < D_801137d0) {
                D_80113488[arg0][arg1].t_sum += dt;
                if (D_80113488[arg0][arg1].t_max < dt) {
                    D_80113488[arg0][arg1].t_max = dt;
                }
                if (dt < D_80113488[arg0][arg1].t_min) {
                    D_80113488[arg0][arg1].t_min = dt;
                }
                D_80113488[arg0][arg1].count++;
            }
            break;
    }
}

void func_8006b6b4(void) {
    extern u8 D_80112968[5];
    extern void *D_80112a20;

    s32 mask = func_800072e0();

    if (D_8011277e == 5) {
        func_80007300(mask);
        return;
    }
    {
        u8 s3;
        u8 a0 = 10;
        if (D_80112968[4] == 4) {
            a0 = 4;
        }
        if (D_8011277c == 4) {
            s3 = 11;
        } else if (D_80112968[3] == 4) {
            s3 = 3;
        } else if (D_80112968[0] == 4) {
            s3 = 0;
        } else if (D_80112968[1] == 4) {
            s3 = 1;
        } else if (D_80112968[2] == 4) {
            s3 = 2;
        } else {
            s3 = 10;
        }
        if (D_80112968[D_8011277d] == 4) {
            s3 = D_8011277d;
        }
        if (D_8011277e != 10) {
            func_80007300(mask);
            return;
        }
        {
            s32 id = s3;
            if (id == 11) {
                func_8000d460(D_80112778);
                func_8000d66c(D_80112778);
                D_8011277c = 6;
                D_8011277e = id;
            } else if (a0 != 10) {
                D_80112968[4] = 6;
                D_8011277e = 4;
                func_8000f020();
                func_8000d460(D_80112a20);
                func_8000d66c(D_80112a20);
                func_8006b3dc(a0, 1, 1);
            } else if (s3 != 10 && (D_8011277d == 10 || s3 == D_8011277d)) {
                Task64 *t;
                D_80112968[id] = 6;
                D_8011277e = id;
                func_8000f020();
                t = &D_80112868[id];
                func_8000d460(t);
                func_8000d66c(t);
                func_8006b3dc(id, 3, 1);
                D_8011277d = s3;
                func_80006f50(960);
            }
        }
    }
    func_80007300(mask);
}

void func_8006b8a0(void) {
    if (D_801127c8 == 0) {
        func_8000dcb0(&D_80112da0);
    } else {
        func_8000db90(&D_80112da0);
    }
    if (D_801127cc != 0) {
        func_8000cdf0(&D_80112da0, 0x1E);
        func_8000cdf0(&D_80112bf0, 0x14);
        func_8000cdf0(&D_80112f50, 0x15);
        func_8000cdf0(&D_80113100, 0x15);
    } else if (D_80139e60 & 8) {
        func_8000cdf0(&D_80112da0, 0x1E);
        func_8000cdf0(&D_80112bf0, 0x14);
        func_8000cdf0(&D_80112f50, 0x15);
        func_8000cdf0(&D_80113100, 0x15);
    } else {
        func_8000cdf0(&D_80112bf0, 0x1E);
        func_8000cdf0(&D_80112f50, 0x1F);
        func_8000cdf0(&D_80113100, 0x1F);
        func_8000cdf0(&D_80112da0, 0x14);
    }
}

void func_8006b9bc(s32 arg0) {
    extern s32 D_801127d8;

    D_801127d8 = arg0;
}

void func_8006b9c8(void) {
    extern s32 D_801127d8;

    D_801127d8 = 0;
}

void func_8006b9d4(s32 arg0) {
    extern s32 D_80112a20;

    D_80112a20 = arg0;
    D_801137d4 = 1;
}

void func_8006b9f0(void) {
    extern s32 func_8000c9e0();

    s32 sp10;

    func_8000c9e0(&D_80139fd0, &sp10, 1);
}

void func_8006ba18(s32 arg0) {
    D_801127b8 = arg0;
}

void func_8006ba24(void) {
    extern void func_8000c9e0(void *, s32, s32);
    extern void (*D_801127d8)(void);
    extern S80112968 D_80112968;

    func_8000c9e0(&D_80112a24, 0, 1);
    if (D_80112968.f04 == 0) {
        D_801137d4 = 0;
        func_8006b3dc(4, 0, 1);
        D_80112781 = 4;
        D_80112968.f04 = 1;
        if (D_801127d8 != NULL) {
            D_801127d8();
        }
        D_80112968.f04 = 4;
        if (D_801137d4 == 0) {
            D_80112968.f04 = 8;
        }
        D_80112781 = 0xA;
        func_8006b6b4();
        func_8006b8a0();
        func_8006b3dc(4, 0, 2);
    }
}

void func_8006baf4(void) {
    do {
        func_8006ba24();
    } while (1);
}

s32 func_8006bb0c(s32 arg0) {
    extern s32 func_8000c9e0(void *, s32 *, s32);

    s32 sp10;
    s32 var_s0;

    if (arg0 == 1) {
        return 0;
    }
    if (arg0 < 0) {
        return D_80112a1c;
    }
    var_s0 = arg0;
    if (var_s0 == 0) {
        var_s0 = 1;
        D_801127dc = D_80112a1c;
    }
    do {
        func_8000c9e0(&D_80139f50, &sp10, 1);
    } while (sp10 < (var_s0 + D_801127dc));
    D_801127dc = D_80112a1c;
}

void func_8006bbbc(void) {
    extern s32 func_8000c9e0();

    func_8000c9e0(&D_80139f30, 0, 1);
}

void func_8006bbe4(void) {
    extern s32 func_8000c9e0();

    while (1) {
        if (D_801127e4 == D_801127e0) {
            break;
        }
        func_8000c9e0(&D_80139f70, &D_801127e4, 1);
    }
}

s32 func_8006bc40(s32 arg0) {
    extern s32 func_8000c9e0();

    if (arg0 != 0) {
        return 0;
    }
    if (D_801127e8 != D_801127e0) {
        while (D_801127e8 != D_801127e0) {
            func_8000c9e0(&D_80139f90, &D_801127e8, 1);
        }
    }
    return 1;
}
