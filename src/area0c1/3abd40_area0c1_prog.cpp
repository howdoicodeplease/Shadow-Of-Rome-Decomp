// Recovered from area0c1.cpp: area0c1_prog at 0x3abd40, 880 bytes.
// group3 clean C

#ifndef RECOVERED_AREA0C1_PROG_CPP
#define RECOVERED_AREA0C1_PROG_CPP

class classAREA;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

struct GAME_FLAG {
    unsigned int mFlag[0xb5];       // +0x0
    unsigned char m2d4;             // +0x2d4
    unsigned char m2d5;             // +0x2d5
};
extern GAME_FLAG DAT_00552230;
#define FLAG (DAT_00552230.mFlag)
#define DAT_00552504 (DAT_00552230.m2d4)
#define DAT_00552505 (DAT_00552230.m2d5)

extern short DAT_004be2e0;
extern unsigned char DAT_004e69e0[];
extern unsigned char DAT_004e7ce0[];
extern unsigned char DAT_004e8080[];
extern unsigned int DAT_004ea16c;

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void *malloc__13classWORK_MANFUiUiUiUi(void *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void Virtual_wall_set__Fifffsfffi(int, float, float, float, short, float, float, float, int);
extern "C" ACT_ATR_PARAM *data_get(void *, unsigned char, unsigned char, unsigned char);
extern "C" void Torch_SE_Controler_0c1_49__Fi(int);
extern "C" int scene_set_num_get__14classENEMY_MANFi(void *, int);
extern "C" int scene_kill_cnt_get__14classENEMY_MANFi(void *, int);
extern "C" void NPC_Gauge_on(unsigned char);

void area0c1_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *p;

    if (rno == 0) {
        switch (DAT_004be2e0) {
        case 1:
            malloc__13classWORK_MANFUiUiUiUi(DAT_004e69e0, 12, 38, 2, 0);
            Virtual_wall_set__Fifffsfffi(0, 0.0f, 0.0f, 1100.0f, 2048, 300.0f, 800.0f, 100.0f, 0);
            p = data_get(DAT_004e8080, 3, 0, 255);
            if (p) {
                p->mFlag |= 2;
            }
            p = data_get(DAT_004e8080, 3, 1, 255);
            if (p) {
                p->mFlag |= 2;
            }
            se_call(0x2f0c00, 3088, 0, 0, 0, 0);
            if (DAT_00552505 == 69) {
                FLAG[1] |= 0x100000;
            }
            if (DAT_00552505 < 69) {
                DAT_00552505 = 69;
                DAT_00552504 = 1;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 69) {
                if (DAT_00552504 < 1) {
                    DAT_00552504 = 1;
                    FLAG[1] &= ~0x2000000;
                }
            }
            NPC_Gauge_on(11);
            NPC_Gauge_on(12);
            Torch_SE_Controler_0c1_49__Fi(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 1:
            Torch_SE_Controler_0c1_49__Fi(rno);
            if (scene_set_num_get__14classENEMY_MANFi(DAT_004e7ce0, 1) ==
                scene_kill_cnt_get__14classENEMY_MANFi(DAT_004e7ce0, 1)) {
                if (DAT_00552505 == 69) {
                    FLAG[1] |= 0x200000;
                }
                p = data_get(DAT_004e8080, 3, 0, 255);
                if (p) {
                    p->mFlag &= ~2;
                }
                p = data_get(DAT_004e8080, 3, 1, 255);
                if (p) {
                    p->mFlag &= ~2;
                }
                DAT_004ea16c |= 0x8000;
            }
            break;
        }
    }
}

#endif
