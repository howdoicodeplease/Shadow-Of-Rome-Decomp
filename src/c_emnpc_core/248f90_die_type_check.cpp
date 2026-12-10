// Recovered from c_emnpc_core.cpp: die_type_check at 0x248f90, 3456 bytes.
// big10 clean C

#ifndef RECOVERED_DIE_TYPE_CHECK_CPP
#define RECOVERED_DIE_TYPE_CHECK_CPP

class classSAVEDATA {
public:
    int gain_career(int no, int num);
};

extern classSAVEDATA DAT_00551c00;

class classWEAPON {
public:
    unsigned char m0;
    unsigned char mType;            // +0x01
    unsigned char mKind;            // +0x02
};

class classEMNPC_CORE {
public:
    unsigned char m0[2];
    unsigned char mKind;            // +0x02
    unsigned char _pad_3[0x450 - 3];
    unsigned char m450;             // +0x450
    unsigned char _pad_451[0x474 - 0x451];
    classWEAPON *mpWep;             // +0x474
    unsigned char _pad_478[4];
    int m47c;                       // +0x47c
    int m480;                       // +0x480
    void die_type_check(void);
};

void classEMNPC_CORE::die_type_check(void)
{
    classWEAPON *pWep;

    pWep = 0;
    if (m450 >= 4) return;
    if (m47c) {
        DAT_00551c00.gain_career(2, 1);
        pWep = mpWep;
    } else if (m480) {
        DAT_00551c00.gain_career(2, 1);
        DAT_00551c00.gain_career(10, 1);
        pWep = mpWep;
    }
    {
        if (pWep) {
            if (pWep->mType == 4) {
                switch (pWep->mKind) {
                case 0:
                    DAT_00551c00.gain_career(50, 1);
                    break;
                case 1:
                    DAT_00551c00.gain_career(51, 1);
                    break;
                case 2:
                    DAT_00551c00.gain_career(52, 1);
                    break;
                case 3:
                    DAT_00551c00.gain_career(53, 1);
                    break;
                case 4:
                    DAT_00551c00.gain_career(54, 1);
                    break;
                case 5:
                    DAT_00551c00.gain_career(55, 1);
                    break;
                case 6:
                    DAT_00551c00.gain_career(56, 1);
                    break;
                case 9:
                    DAT_00551c00.gain_career(57, 1);
                    break;
                case 10:
                    DAT_00551c00.gain_career(58, 1);
                    break;
                case 11:
                    DAT_00551c00.gain_career(59, 1);
                    break;
                case 24:
                    DAT_00551c00.gain_career(60, 1);
                    break;
                case 16:
                    DAT_00551c00.gain_career(61, 1);
                    break;
                case 34:
                    DAT_00551c00.gain_career(62, 1);
                    break;
                case 18:
                    DAT_00551c00.gain_career(63, 1);
                    break;
                case 20:
                    DAT_00551c00.gain_career(64, 1);
                    break;
                case 23:
                    DAT_00551c00.gain_career(65, 1);
                    break;
                case 184:
                    DAT_00551c00.gain_career(66, 1);
                    break;
                case 176:
                    DAT_00551c00.gain_career(67, 1);
                    break;
                case 160:
                    DAT_00551c00.gain_career(68, 1);
                    break;
                case 19:
                    DAT_00551c00.gain_career(69, 1);
                    break;
                case 150:
                    DAT_00551c00.gain_career(70, 1);
                    break;
                case 209:
                    DAT_00551c00.gain_career(71, 1);
                    break;
                case 208:
                    DAT_00551c00.gain_career(72, 1);
                    break;
                case 45:
                    DAT_00551c00.gain_career(73, 1);
                    break;
                case 212:
                    DAT_00551c00.gain_career(74, 1);
                    break;
                case 213:
                    DAT_00551c00.gain_career(75, 1);
                    break;
                case 214:
                    DAT_00551c00.gain_career(76, 1);
                    break;
                case 215:
                    DAT_00551c00.gain_career(77, 1);
                    break;
                case 216:
                    DAT_00551c00.gain_career(78, 1);
                    break;
                case 226:
                    DAT_00551c00.gain_career(79, 1);
                    break;
                case 13:
                    DAT_00551c00.gain_career(80, 1);
                    break;
                case 15:
                    DAT_00551c00.gain_career(81, 1);
                    break;
                case 17:
                    DAT_00551c00.gain_career(82, 1);
                    break;
                case 57:
                case 61:
                case 70:
                case 83:
                case 86:
                case 97:
                case 102:
                case 152:
                case 155:
                case 165:
                case 168:
                case 171:
                case 237:
                case 244:
                case 247:
                    DAT_00551c00.gain_career(83, 1);
                    break;
                case 58:
                case 59:
                case 62:
                case 63:
                case 71:
                case 72:
                case 98:
                case 99:
                case 103:
                case 104:
                case 153:
                case 154:
                case 156:
                case 157:
                case 166:
                case 167:
                case 169:
                case 170:
                case 172:
                case 173:
                case 238:
                case 239:
                case 245:
                case 246:
                case 248:
                case 249:
                    DAT_00551c00.gain_career(84, 1);
                    break;
                case 48:
                    DAT_00551c00.gain_career(85, 1);
                    break;
                case 49:
                    DAT_00551c00.gain_career(86, 1);
                    break;
                case 161:
                    DAT_00551c00.gain_career(87, 1);
                    break;
                case 146:
                    DAT_00551c00.gain_career(88, 1);
                    break;
                case 149:
                    DAT_00551c00.gain_career(89, 1);
                    break;
                case 7:
                case 8:
                    DAT_00551c00.gain_career(91, 1);
                    break;
                case 219:
                    DAT_00551c00.gain_career(92, 1);
                    break;
                case 189:
                    DAT_00551c00.gain_career(93, 1);
                    break;
                }
            } else if (pWep->mType == 0) {
                DAT_00551c00.gain_career(90, 1);
            }
            switch (mKind) {
            case 0:
                DAT_00551c00.gain_career(110, 1);
                break;
            case 1:
            case 11:
                DAT_00551c00.gain_career(111, 1);
                break;
            case 2:
                DAT_00551c00.gain_career(112, 1);
                break;
            case 3:
                DAT_00551c00.gain_career(113, 1);
                break;
            case 4:
                DAT_00551c00.gain_career(114, 1);
                break;
            case 5:
                DAT_00551c00.gain_career(115, 1);
                break;
            case 10:
                DAT_00551c00.gain_career(116, 1);
                break;
            case 14:
                DAT_00551c00.gain_career(117, 1);
                break;
            case 13:
                DAT_00551c00.gain_career(118, 1);
                break;
            case 32:
                DAT_00551c00.gain_career(119, 1);
                break;
            case 242:
                DAT_00551c00.gain_career(120, 1);
                break;
            case 34:
                DAT_00551c00.gain_career(121, 1);
                break;
            case 35:
            case 250:
                DAT_00551c00.gain_career(122, 1);
                break;
            case 46:
                DAT_00551c00.gain_career(123, 1);
                break;
            case 47:
                DAT_00551c00.gain_career(124, 1);
                break;
            case 48:
                DAT_00551c00.gain_career(125, 1);
                break;
            case 49:
                DAT_00551c00.gain_career(126, 1);
                break;
            case 50:
                DAT_00551c00.gain_career(127, 1);
                break;
            case 64:
                DAT_00551c00.gain_career(128, 1);
                break;
            case 66:
            case 77:
                DAT_00551c00.gain_career(129, 1);
                break;
            case 67:
                DAT_00551c00.gain_career(130, 1);
                break;
            case 16:
                DAT_00551c00.gain_career(131, 1);
                break;
            case 17:
            case 20:
                DAT_00551c00.gain_career(132, 1);
                break;
            case 18:
                DAT_00551c00.gain_career(133, 1);
                break;
            case 19:
                DAT_00551c00.gain_career(134, 1);
                break;
            }
        }
    }
}

#endif
