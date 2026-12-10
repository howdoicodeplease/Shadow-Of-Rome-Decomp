// Recovered from wep_opt.cpp: Wp36_prog at 0x26e080, 328 bytes.
// big10 clean C

// Recovered from wp36.cpp: Wp36_prog at 0x26e080.
// When the weapon has just been broken (state 9, previous state not 9),
// plays the break effect for its kind and, for the large ones, the break
// sound.

#ifndef RECOVERED_WP36_PROG_CPP
#define RECOVERED_WP36_PROG_CPP

class classWEAPON {
public:
    unsigned char mFlag;            // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x397 - 0xa0];
    signed char mState;             // +0x397
    signed char mState_old;         // +0x398
};

void Set_all_tbl_efc_pos(unsigned short id, unsigned int attr, float *pos);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void Wp36_prog(classWEAPON *pWep)
{
    if (pWep->mState == 9 && pWep->mState_old != 9) {
        switch (pWep->mId) {
        default:
            Set_all_tbl_efc_pos(37, 1024, pWep->mPos);
            break;
        case 66:
        case 67:
        case 78:
        case 79:
        case 177:
            Set_all_tbl_efc_pos(38, 1024, pWep->mPos);
            break;
        case 220:
            Set_all_tbl_efc_pos(39, 1024, pWep->mPos);
            se_call_setid_com(0x35d20600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
            break;
        case 210:
        case 211:
            Set_all_tbl_efc_pos(44, 1024, pWep->mPos);
            se_call_setid_com(0x35d20600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
            break;
        }
    }
}

#endif
