// Recovered from area0b8.cpp: area0b8_prog at 0x392e30, 428 bytes.
// area0b8_prog: area jump on scene 5, flag-driven action points, message 730

#ifndef RECOVERED_AREA0B8_PROG_CPP
#define RECOVERED_AREA0B8_PROG_CPP

class classAREA {
public:
    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};
class classACT_ATR;
class classMESSAGE;

struct ACT_ATR_PARAM {
    unsigned char Act_id;
    unsigned char Act_type;
    unsigned char Shape;
    unsigned char Prio;
    unsigned short Flags;
};

extern classAREA DAT_004ea0d0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern short DAT_004f573e;
extern unsigned int DAT_00552230[];
extern unsigned char DAT_0055140f;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);

void area0b8_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *pAa;

    if (rno == 0) {
        se_call(0x200c00, 2944, 0, 0, 0, 0);
        return;
    }
    if (DAT_004f573e == 5)
        DAT_004ea0d0.area_jump_req_set(4, 15, 0, 255);
    if (!(DAT_00552230[1] & 0x40000000) && !(DAT_00552230[1] & 0x80000000) && !(DAT_00552230[2] & 1)) {
        pAa = data_get(&DAT_004e8080, 3, 1, 255);
        if (pAa != 0)
            pAa->Flags &= ~2;
        pAa = data_get(&DAT_004e8080, 5, 0, 255);
        if (pAa != 0)
            pAa->Flags |= 2;
    } else {
        pAa = data_get(&DAT_004e8080, 3, 1, 255);
        if (pAa != 0)
            pAa->Flags |= 2;
        pAa = data_get(&DAT_004e8080, 5, 0, 255);
        if (pAa != 0)
            pAa->Flags &= ~2;
    }
    if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255))
        queue(&DAT_004f0830, 730, DAT_0055140f ? 3 : 0, 0);
}

#endif
