// Recovered from area043.cpp: Roman_soldier_fall_down at 0x3150d0, 756 bytes.
// group3 clean C

#ifndef RECOVERED_ROMAN_SOLDIER_FALL_DOWN_CPP
#define RECOVERED_ROMAN_SOLDIER_FALL_DOWN_CPP

// Roman_soldier_fall_down at 0x3150d0, 756 bytes.
// Sound sequence for the four Roman soldiers (group 4, nos 2 to 5) falling:
// step 1 starts a 66-frame wait, step 2 counts it down, step 3 starts each
// soldier's fall sound and step 4 keeps the sounds following the soldiers,
// killing each one whose soldier is gone; once all four are gone the
// sequence goes back to idle.

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

classEMNPC_CORE *Ckp_get_work(unsigned char kind, unsigned char grp, unsigned char no);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);
void Se_kill(unsigned int G_I_T_R, unsigned int dis_id);

// The original keeps this as a static of the function.
extern unsigned char DAT_004b1e24 __attribute__((section(".sdata")));

void Roman_soldier_fall_down(unsigned char *rno)
{
    classEMNPC_CORE *pEm0;
    classEMNPC_CORE *pEm1;
    classEMNPC_CORE *pEm2;
    classEMNPC_CORE *pEm3;
    unsigned char cnt;

    pEm0 = Ckp_get_work(2, 4, 2);
    pEm1 = Ckp_get_work(2, 4, 3);
    pEm2 = Ckp_get_work(2, 4, 4);
    pEm3 = Ckp_get_work(2, 4, 5);
    switch (*rno) {
    case 1:
        DAT_004b1e24 = 66;
        (*rno)++;
        break;
    case 2:
        DAT_004b1e24--;
        if (DAT_004b1e24 == 0) {
            (*rno)++;
        }
        break;
    case 3:
        if (pEm0 != 0) {
            se_call(0x450c00, (unsigned int)pEm0, pEm0->mPos, 0, 0, 0);
        }
        if (pEm1 != 0) {
            se_call(0x1450c00, (unsigned int)pEm1, pEm1->mPos, 0, 0, 0);
        }
        if (pEm2 != 0) {
            se_call(0x2450c00, (unsigned int)pEm2, pEm2->mPos, 0, 0, 0);
        }
        if (pEm3 != 0) {
            se_call(0x3450c00, (unsigned int)pEm3, pEm3->mPos, 0, 0, 0);
        }
        (*rno)++;
        break;
    case 4:
        cnt = 0;
        if (pEm0 != 0) {
            se_call(0x450c00, (unsigned int)pEm0, pEm0->mPos, 4, 0, 0);
        } else {
            Se_kill(0x450c00, (unsigned int)pEm0);
            cnt++;
        }
        if (pEm1 != 0) {
            se_call(0x1450c00, (unsigned int)pEm1, pEm1->mPos, 4, 0, 0);
        } else {
            Se_kill(0x1450c00, (unsigned int)pEm1);
            cnt++;
        }
        if (pEm2 != 0) {
            se_call(0x2450c00, (unsigned int)pEm2, pEm2->mPos, 4, 0, 0);
        } else {
            Se_kill(0x2450c00, (unsigned int)pEm2);
            cnt++;
        }
        if (pEm3 != 0) {
            se_call(0x3450c00, (unsigned int)pEm3, pEm3->mPos, 4, 0, 0);
        } else {
            Se_kill(0x3450c00, (unsigned int)pEm3);
            cnt++;
        }
        if (cnt == 4) {
            *rno = 0;
        }
        break;
    }
}

#endif
