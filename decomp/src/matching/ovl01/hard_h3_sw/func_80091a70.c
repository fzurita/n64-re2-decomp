typedef unsigned int u32;
typedef int s32;

s32 func_80091a70(u32 arg0, u32 arg1) {
    switch (arg0) {
    case 0:
        if (arg1 < 24) {
            return arg1;
        }
        return arg1 - 20;
    case 2:
        if (arg1 == 22) {
            return 17;
        }
        return arg1;
    case 3:
        if (arg1 == 27) {
            return 14;
        }
        if (arg1 >= 18) {
            arg1--;
        }
        return arg1 - 8;
    case 4:
        if (arg1 == 23) {
            arg1 = 16;
        }
        return arg1 - 16;
    case 5:
        if (arg1 == 8) {
            return 2;
        }
        if (arg1 >= 25) {
            return arg1 - 16;
        }
        if (arg1 < 17) {
            return arg1;
        }
        return arg1 - 14;
    case 6:
        if (arg1 >= 9) {
            return arg1 - 3;
        }
        return arg1 - 2;
    case 7:
        if (arg1 == 9) {
            return 4;
        }
        if (arg1 == 11) {
            return 5;
        }
        return arg1;
    case 8:
        if (arg1 < 2) {
            return arg1;
        }
        if (arg1 < 6) {
            return arg1 - 1;
        }
        if (arg1 < 9) {
            return arg1 - 2;
        }
        if (arg1 < 11) {
            return arg1 - 3;
        }
        if (arg1 >= 17) {
            return arg1;
        }
    case 1:
        return arg1 - 4;
    case 9:
        if (arg1 == 8) {
            return 3;
        }
        return arg1;
    case 10:
        return arg1 - 3;
    case 11:
        if (arg1 == 3) {
            return 0;
        }
        return arg1 - 5;
    case 12:
        return arg1 != 9;
    case 13:
        return arg1;
    case 14:
    case 15:
        return 0;
    case 16:
        if (arg1 == 5) {
            return 12;
        }
        if (arg1 == 1) {
            return 11;
        }
        if (arg1 == 17) {
            return 2;
        }
        return arg1 - 6;
    case 17:
        if (arg1 == 14) {
            return 6;
        }
        return arg1 - 18;
    case 18:
        return arg1;
    case 19:
        return arg1 != 3;
    }
    return 0;
}
