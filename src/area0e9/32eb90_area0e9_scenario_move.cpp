// Recovered from area0e9.cpp: area0e9_scenario_move at 0x32eb90, 752 bytes.

#ifndef RECOVERED_AREA0E9_SCENARIO_MOVE_CPP
#define RECOVERED_AREA0E9_SCENARIO_MOVE_CPP

struct PL_WORK {
    char pad0[0x20];
    unsigned long m20;
    char pad1[0x382 - 0x28];
    short m382;
};

extern unsigned char DAT_004f0830[];
extern unsigned char DAT_004e69e0[];
extern unsigned int DAT_00552230;
extern unsigned int DAT_00552234;
extern short DAT_004be354;
extern short DAT_004be35c;
extern unsigned short DAT_004be338;
extern short DAT_004e7cf4;
extern signed char DAT_004ea0e0;
extern short DAT_004ea0d8;

extern "C" void queue__12classMESSAGEFsUcUi(void *, short, unsigned char, unsigned int);
extern "C" PL_WORK *get_pl_work_adr__13classWORK_MANFiPA4_f(void *, int, float (*)[4]);
void Call_I_DID_IT(void);

int area0e9_scenario_move()
{
    PL_WORK *pW;

    if (!(DAT_00552234 & 0x1000) && DAT_004be354 == 22) {
        DAT_00552234 |= 0x1000;
        queue__12classMESSAGEFsUcUi(DAT_004f0830, 0, 255, 0);
    }
    if (!(DAT_00552234 & 0x2000) && DAT_004be35c == 198) {
        DAT_00552234 |= 0x2000;
        queue__12classMESSAGEFsUcUi(DAT_004f0830, 4, 255, 0);
    }
    if (!(DAT_00552230 & 0x8000000) && DAT_004be338 == 20) {
        DAT_00552230 |= 0x8000000;
        queue__12classMESSAGEFsUcUi(DAT_004f0830, 2, 255, 0);
    }
    if (!(DAT_00552234 & 0x800) && DAT_004e7cf4 > 2) {
        DAT_00552234 |= 0x800;
        queue__12classMESSAGEFsUcUi(DAT_004f0830, 3, 255, 0);
    }
    pW = get_pl_work_adr__13classWORK_MANFiPA4_f(DAT_004e69e0, 0, 0);
    if (!(DAT_00552234 & 0x4000)) {
        if (DAT_00552230 & 0x10) {
            Call_I_DID_IT();
            DAT_00552234 |= 0x4000;
            DAT_004ea0e0 = 20;
        }
    } else if (DAT_004ea0e0 > 0) {
        DAT_004ea0e0--;
        if (DAT_004ea0e0 == 0 && pW->m382 >= 0) {
            queue__12classMESSAGEFsUcUi(DAT_004f0830, 1, 255, 0);
        }
    }
    if (!(DAT_00552234 & 0x10)) {
        pW = get_pl_work_adr__13classWORK_MANFiPA4_f(DAT_004e69e0, 0, 0);
        if (pW->m20 & 0x20000) {
            if (DAT_004ea0d8++ >= 60) {
                DAT_004ea0d8 = 0;
                DAT_00552234 |= 0x10;
                queue__12classMESSAGEFsUcUi(DAT_004f0830, 15, 255, 0);
            }
        }
    }
    if (!(DAT_00552234 & 0x20000) && DAT_004be338 != 16 && (DAT_004be354 >= 0 || DAT_004be35c >= 0)) {
        DAT_00552234 |= 0x20000;
        queue__12classMESSAGEFsUcUi(DAT_004f0830, 14, 255, 0);
    }
    return 0;
}

#endif
