// Recovered from area061.cpp: area061_prog at 0x39b880, 728 bytes.
// group3 clean C

#ifndef RECOVERED_AREA061_PROG_CPP
#define RECOVERED_AREA061_PROG_CPP

class classAREA {
public:
    unsigned char _pad_0[0x54];
    int m54;                        // +0x54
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
extern unsigned short DAT_00552b30;
extern unsigned char DAT_00552527;
extern unsigned char DAT_00552512;
extern short DAT_004f5740;
extern unsigned char DAT_00551c00[];
extern unsigned char DAT_00481bc0[][4];

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Torch_SE_Controler_061__Fi(int);
extern "C" void Torch_SE_Controler_061_Small__Fi(int);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void pl_change(void *, unsigned char, unsigned char);

void area061_prog(classAREA *pArea, int rno)
{
    float pos[4];

    pos[0] = 0.0f;
    pos[1] = 10.0f;
    pos[2] = -170.0f;
    pos[3] = 1.0f;

    if (rno == 0) {
        switch (DAT_00552b30) {
        case 290:
            if (DAT_00552505 < 42) {
                DAT_00552504 = 0;
                DAT_00552505 = 42;
                FLAG[1] &= ~0x100000;
                FLAG[1] &= ~0x200000;
                FLAG[1] &= ~0x400000;
                FLAG[1] &= ~0x800000;
                FLAG[1] &= ~0x1000000;
                FLAG[1] &= ~0x2000000;
            } else if (DAT_00552505 == 42) {
                if (DAT_00552504 < 0) {
                    DAT_00552504 = 0;
                    FLAG[1] &= ~0x2000000;
                }
            }
            break;
        case 360:
            break;
        }
        switch (DAT_004be2e0) {
        case 1:
        case 2:
            se_call(0x200c00, 1552, 0, 0, 0, 0);
            se_call(0x2c0c00, 1553, pos, 0, 0, 0);
            Torch_SE_Controler_061__Fi(rno);
            Torch_SE_Controler_061_Small__Fi(rno);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 1:
        case 2:
            se_call(0x2c0c00, 1553, pos, 4, 0, 0);
            if (DAT_00552527) {
                unsigned char no;

                DAT_00552527 = 0;
                pArea->m54 = DAT_004f5740;
                no = DAT_00552512;
                if (no) {
                    pl_change(DAT_00551c00, 0, 0);
                    area_jump_req_set(pArea, 1, 96, 0, DAT_00481bc0[(unsigned char)(no - 1)][0]);
                }
            }
            Torch_SE_Controler_061__Fi(rno);
            Torch_SE_Controler_061_Small__Fi(rno);
            break;
        }
    }
}

#endif
