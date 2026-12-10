// Recovered from area025.cpp: area025_prog at 0x37abd0, 664 bytes.
// area 025 script

// Recovered from area025.cpp: area025_prog at 0x37abd0, 664 bytes.
// Area 025 script. Starting the area (rno 0) in the first scenario plays
// sound 592 and starts the torch sounds. Each frame after that, in the first
// scenario: once the 0x8000 story flag is set, a scene number below 30 is
// raised to 30 (clearing bits 20..25 of the scene flags) and the area's exit
// flag 0x8000 is set; when the player triggers action 5/1 the area plays
// sound 593, shows message 14, marks that action as used and sets the story
// flag. The torch sounds are updated every frame.

#ifndef RECOVERED_AREA025_PROG_CPP
#define RECOVERED_AREA025_PROG_CPP

class classAREA;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(unsigned char a0, unsigned char a1, unsigned char a2,
                                 unsigned char a3);
    ACT_ATR_PARAM *data_get(unsigned char a0, unsigned char a1, unsigned char a2);
};

class classMESSAGE {
public:
    int queue(short no, unsigned char pri, unsigned int flag);
};

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern short DAT_004be2e0;
extern unsigned int DAT_004ea16c;
extern volatile unsigned int DAT_00552234;
extern unsigned int DAT_00552244;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_0055140f;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);
void Torch_SE_Controler_025(int rno);

void area025_prog(classAREA *pArea, int rno)
{
    float pos[4] __attribute__((aligned(16))) = {3514.0f, 0.0f, 1708.0f, 1.0f};
    ACT_ATR_PARAM *pParam;

    if (rno == 0) {
        switch (DAT_004be2e0) {
        case 0:
            se_call(0x200c00, 592, 0, 0, 0, 0);
            Torch_SE_Controler_025(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 0:
            if (DAT_00552244 & 0x8000) {
                if (DAT_00552505 < 30) {
                    DAT_00552504 = 0;
                    DAT_00552505 = 30;
                    DAT_00552234 &= ~0x00100000;
                    DAT_00552234 &= ~0x00200000;
                    DAT_00552234 &= ~0x00400000;
                    DAT_00552234 &= ~0x00800000;
                    DAT_00552234 &= ~0x01000000;
                    DAT_00552234 &= ~0x02000000;
                } else if (DAT_00552505 == 30 && DAT_00552504 < 0) {
                    DAT_00552504 = 0;
                    DAT_00552234 &= ~0x02000000;
                }
                DAT_004ea16c |= 0x8000;
            }
            if (DAT_004e8080.act_atr_check(0, 5, 1, 255) != 0) {
                se_call(0x140c00, 593, pos, 0, 0, 0);
                DAT_004f0830.queue(14, DAT_0055140f ? 4 : 1, 0);
                if ((pParam = DAT_004e8080.data_get(5, 1, 255)) != 0) {
                    pParam->mFlag |= 2;
                }
                DAT_00552244 |= 0x8000;
            }
            Torch_SE_Controler_025(rno);
            break;
        }
    }
}

#endif
