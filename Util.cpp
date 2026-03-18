//
// Created by Admin on 03/03/2026.
//

#include "Util.h"


uint8_t util::clampByte(int num) {
    if (num > 255) {
        return 255;
    }
    else if (num < 0) {
        return 0;
    }
    return num;
}

