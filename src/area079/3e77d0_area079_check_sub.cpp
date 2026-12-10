// Recovered from area079.cpp: area079_check_sub at 0x3e77d0, 328 bytes.
// exact; switch default:return + inner switch(flag){case 0:break; default:...return;} empties delay slots

#ifndef RECOVERED_AREA079_CHECK_SUB_CPP
#define RECOVERED_AREA079_CHECK_SUB_CPP

class classPLAYER {
public:
    char pad0[0x20];
    unsigned long mFlag;
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

class classAREA {
public:
    void area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};

extern classWORK_MAN DAT_004e69e0;
extern short DAT_004be2e0;
extern unsigned char DAT_00552527;
extern unsigned char DAT_00552526;
extern unsigned char DAT_00552525;
extern unsigned char DAT_00552512;
extern unsigned char DAT_00507ec6;

void area079_check_sub(classAREA *pArea)
{
    unsigned char wep_no;
    classPLAYER *pPl;

    switch (DAT_004be2e0) {
    default: return;
    case 1: {
        pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
        if (!pPl || !(pPl->mFlag & 0x20000000000000UL)) {
            switch (DAT_00552527) {
            case 0: break;
            default:
                DAT_00552527 = 0;
                DAT_00507ec6 = 0;
                wep_no = DAT_00552512;
                if (wep_no) {
                    wep_no--;
                    if (wep_no > 6)
                        wep_no = 0;
                }
                pArea->area_jump_req_set(4, 14, 4, wep_no);
                return;
            }
            if (DAT_00552526) {
                DAT_00552526 = 0;
                pArea->area_jump_req_set(4, 13, 4, 0xff);
            } else if (DAT_00552525) {
                DAT_00552525 = 0;
                pArea->area_jump_req_set(4, 10, 0, 0xff);
            }
        }
    }
    }
}

#endif
