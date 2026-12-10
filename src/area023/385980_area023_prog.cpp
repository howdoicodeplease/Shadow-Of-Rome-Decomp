// Recovered from area023.cpp: area023_prog at 0x385980, 1716 bytes.
// group3 clean C

#ifndef RECOVERED_AREA023_PROG_CPP
#define RECOVERED_AREA023_PROG_CPP

// area023_prog at 0x385980, 1716 bytes (area023.cpp).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    unsigned char motion_no_get(unsigned int);
};
struct CHR_WORK {
    char pad0[2];
    unsigned char m2;
};
class classPLAYER {
public:
    unsigned char m0;
    char pad1[0x30 - 1];
    unsigned long m30;
    char pad2[0x21c - 0x38];
    classMOTION_SPLINE *mpMot;
    char pad3[0x51c - 0x220];
    CHR_WORK *mpTarget;
};
struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short Flags;
};
class classWORK_MAN { public: classPLAYER *get_pl_work_adr(int, float (*)[4]); };
class classACT_ATR {
public:
    ACT_ATR_PARAM *data_get(unsigned char, unsigned char, unsigned char);
    void *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char);
};
class classAREA { public: int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char); };
class classMESSAGE { public: int set(short, unsigned char, unsigned int); int queue(short, unsigned char, unsigned int); };

struct GAME_FLAG {
    unsigned int mFlag[0xb5];
};

extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern classAREA DAT_004ea0d0;
extern classMESSAGE DAT_004f0830;
extern GAME_FLAG DAT_00552230;
extern short DAT_004be2e0;
extern unsigned char DAT_004be304;
extern unsigned short DAT_0053e320;
extern short DAT_004f573e;
extern unsigned char DAT_00552504;
extern unsigned char DAT_00552505;
extern unsigned char DAT_0055140f;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_023(int);
void Torch_SE_Controler_023_Small(int);

#define FLAG (DAT_00552230.mFlag)
#define VFLAG(n) (*(volatile unsigned int *)&DAT_00552230.mFlag[n])

void area023_prog(classAREA *pArea, int rno)
{
    classPLAYER *pPl;
    ACT_ATR_PARAM *pAtr;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (pPl->m0 & 4) {
        if (!(FLAG[2] & 4) && pPl->mpTarget && pPl->mpTarget->m2 == 28) {
            DAT_004f0830.set(20, 255, 0);
            FLAG[2] |= 4;
        }
        if (!(FLAG[2] & 8) && pPl->mpMot->motion_no_get(0) == 215 && (pPl->m30 & 0x4fe) && pPl->mpMot->end_check(0)) {
            DAT_004f0830.set(21, 255, 0);
            FLAG[2] |= 8;
        }
    }
    if (rno == 0) {
        if (DAT_004be304 != 3 && (pAtr = DAT_004e8080.data_get(9, 0, 1)))
            pAtr->Flags |= 2;
        switch (DAT_004be2e0) {
        case 2:
            if (DAT_00552505 < 37) {
                DAT_00552504 = 0;
                DAT_00552505 = 37;
                VFLAG(1) &= ~0x100000;
                VFLAG(1) &= ~0x200000;
                VFLAG(1) &= ~0x400000;
                VFLAG(1) &= ~0x800000;
                VFLAG(1) &= ~0x1000000;
                VFLAG(1) &= ~0x2000000;
            } else if (DAT_00552505 == 37 && DAT_00552504 < 0) {
                DAT_00552504 = 0;
                FLAG[1] &= ~0x2000000;
            }
            VFLAG(0) &= ~0x20000000;
            VFLAG(0) &= ~0x20000000;
            se_call(0x200c00, 0x230, 0, 0, 0, 0);
            break;
        case 3:
            Torch_SE_Controler_023(rno);
            break;
        case 4:
            if (DAT_00552505 < 40) {
                DAT_00552504 = 0;
                DAT_00552505 = 40;
                VFLAG(1) &= ~0x100000;
                VFLAG(1) &= ~0x200000;
                VFLAG(1) &= ~0x400000;
                VFLAG(1) &= ~0x800000;
                VFLAG(1) &= ~0x1000000;
                VFLAG(1) &= ~0x2000000;
            } else if (DAT_00552505 == 40 && DAT_00552504 < 0) {
                DAT_00552504 = 0;
                FLAG[1] &= ~0x2000000;
            }
            Torch_SE_Controler_023_Small(rno);
            se_call(0x200c00, 0x230, 0, 0, 0, 0);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 2:
            if (DAT_0053e320 == 660) {
                float pos[4];
                pos[0] = 1110.0f;
                pos[1] = 48.0f;
                pos[2] = -1469.0f;
                pos[3] = 1.0f;
                se_call(0x520c00, 0x231, pos, 0, 0, 0);
            }
            Torch_SE_Controler_023(rno);
            break;
        case 3:
            if (!(FLAG[0] & 0x20000000)) {
                if ((pAtr = DAT_004e8080.data_get(3, 2, 255)))
                    pAtr->Flags &= ~2;
            } else {
                if ((pAtr = DAT_004e8080.data_get(3, 2, 255)))
                    pAtr->Flags |= 2;
            }
            if (FLAG[1] & 0x40000000) {
                if ((pAtr = DAT_004e8080.data_get(3, 1, 255)))
                    pAtr->Flags |= 2;
                if ((pAtr = DAT_004e8080.data_get(5, 0, 255)))
                    pAtr->Flags &= ~2;
            } else {
                if ((pAtr = DAT_004e8080.data_get(3, 1, 255)))
                    pAtr->Flags &= ~2;
                if ((pAtr = DAT_004e8080.data_get(5, 0, 255)))
                    pAtr->Flags |= 2;
            }
            if (DAT_004e8080.act_atr_check(1, 5, 0, 255))
                DAT_004f0830.queue(730, DAT_0055140f ? 3 : 0, 0);
            Torch_SE_Controler_023(rno);
            break;
        case 4:
            Torch_SE_Controler_023_Small(rno);
            break;
        }
        if (DAT_004f573e == 5)
            DAT_004ea0d0.area_jump_req_set(4, 15, 0, 255);
    }
}

#endif
