// Recovered from area022.cpp: area022_wear_check at 0x3e0b30, 1012 bytes.
// big10 clean C

#ifndef RECOVERED_AREA022_WEAR_CHECK_CPP
#define RECOVERED_AREA022_WEAR_CHECK_CPP

// area022_wear_check at 0x3e0b30: pick the message for the player's
// outfit from the count of worn pieces and the head item.

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mRno1;            // +0x2
};

extern classPLAYER *DAT_004e6e60;
extern unsigned char DAT_004be3b4;

short area022_wear_check(signed char num)
{
    classPLAYER *pPl;
    int mess;
    unsigned char head;
    unsigned char scene;

    pPl = DAT_004e6e60;
    head = DAT_004be3b4;
    mess = 0;
    if (num < 5) {
        scene = 0;
    } else if (num < 10) {
        scene = 1;
    } else if (num < 20) {
        scene = 2;
    } else if (num < 30) {
        scene = 3;
    } else {
        scene = 4;
    }
    switch (pPl->mRno1) {
    case 16:
        switch (scene) {
        case 0:
            switch (head) {
            case 193:
            default:
                mess = 0;
                break;
            case 118:
                mess = 1;
                break;
            }
            break;
        case 1:
            switch (head) {
            case 193:
            default:
                mess = 2;
                break;
            case 118:
                mess = 3;
                break;
            case 119:
                mess = 4;
                break;
            }
            break;
        case 2:
            switch (head) {
            case 193:
            default:
                mess = 5;
                break;
            case 118:
                mess = 6;
                break;
            case 119:
                mess = 7;
                break;
            }
            break;
        case 3:
            switch (head) {
            case 193:
            default:
                mess = 11;
                break;
            case 118:
                mess = 12;
                break;
            case 119:
                mess = 13;
                break;
            case 120:
                mess = 14;
                break;
            }
            break;
        case 4:
            switch (head) {
            case 193:
            default:
                mess = 19;
                break;
            case 118:
                mess = 20;
                break;
            case 119:
                mess = 21;
                break;
            case 120:
                mess = 22;
                break;
            }
            break;
        }
        break;
    case 22:
        switch (scene) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            switch (head) {
            case 193:
            default:
                mess = 8;
                break;
            case 118:
                mess = 9;
                break;
            case 119:
                mess = 10;
                break;
            }
            break;
        case 3:
            switch (head) {
            case 193:
            default:
                mess = 15;
                break;
            case 118:
                mess = 16;
                break;
            case 119:
                mess = 17;
                break;
            case 120:
                mess = 18;
                break;
            }
            break;
        case 4:
            switch (head) {
            case 193:
            default:
                mess = 23;
                break;
            case 118:
                mess = 24;
                break;
            case 119:
                mess = 25;
                break;
            case 120:
                mess = 26;
                break;
            }
            break;
        }
        break;
    case 23:
        switch (scene) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            switch (head) {
            case 193:
            default:
                mess = 27;
                break;
            case 118:
                mess = 27;
                break;
            case 119:
                mess = 27;
                break;
            case 120:
                mess = 27;
                break;
            }
            break;
        }
        break;
    }
    return mess;
}

#endif
