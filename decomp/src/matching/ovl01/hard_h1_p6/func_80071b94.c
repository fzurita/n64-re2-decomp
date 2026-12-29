typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 f0;
    u8 f1;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
} CmdA;

typedef struct {
    u8 pad0[0x13C];
    u8 f13C;
    u8 f13D;
} SubBC0;

typedef struct {
    u8 pad0[0x20C];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x22];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
} TargetObj;

typedef struct {
    u8 pad0[0x1C];
    CmdA *f1C;
    u8 pad20[0x134];
    TargetObj *f154;
} ScriptObj;

s32 func_80071b94(ScriptObj *arg0) {
    TargetObj *obj = arg0->f154;
    s32 mode = arg0->f1C->f1;
    CmdA *cmd;
    SubBC0 *sub;
    s32 f8, f2, f4, f6;

    obj->f25C = 0x80;
    cmd = arg0->f1C;
    sub = (SubBC0 *)(obj->f234 + 0xBC0);
    f2 = cmd->f2;
    f4 = cmd->f4;
    f6 = cmd->f6;
    f8 = cmd->f8;
    switch (mode) {
    case 0:
        obj->f25C |= 0x12;
        break;
    case 2:
        obj->f25C |= 8;
        break;
    case 3:
        obj->f25C |= 0x2A;
        break;
    case 4:
        obj->f25C |= 0x58;
        break;
    case 1:
    case 5:
        obj->f25C |= 4;
        break;
    case 6:
        obj->f25C = 0;
        break;
    }
    obj->f20C = f2;
    obj->f20E = f4;
    obj->f210 = f6;
    if (mode == 5) {
        switch (obj->f20C) {
        case 1:
            obj->f20C = 0;
            break;
        case 2:
            obj->f20C = 1;
            break;
        default:
            obj->f20C = obj->f20E + 2;
            break;
        }
        obj->f20E = -0x8000;
    }
    {
        u32 hi;
        do {
            hi = (u32)f8 >> 8;
        } while (0);
        sub->f13C = hi;
    }
    sub->f13D = f8;
    arg0->f1C++;
    return 1;
}
