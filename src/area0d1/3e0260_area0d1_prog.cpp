// Recovered from area0d1.cpp: area0d1_prog at 0x3e0260, 308 bytes.
// area0d1_prog: unsigned-index member inlines stop strength reduction

#ifndef RECOVERED_AREA0D1_PROG_CPP
#define RECOVERED_AREA0D1_PROG_CPP

class classAREA {
public:
    void area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};

class classSHOP {
public:
    unsigned char goods_num_get(unsigned char);
};

class classSAVEDATA {
public:
    char pad0[0x908];
    unsigned char mGoods_flag[32];
    unsigned char goods_flag_get(unsigned int no)
    {
        return mGoods_flag[no];
    }
    void goods_flag_set(unsigned int no)
    {
        if (no < 32)
            mGoods_flag[no] = 1;
    }
};

extern classSAVEDATA DAT_00551c00;
extern classSHOP DAT_00555920;
extern short DAT_004f573e;
extern unsigned char DAT_00552513;
extern volatile unsigned char DAT_004be2fe;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void area0d1_prog(classAREA *pArea, int rno)
{
    int i;

    if (rno == 0) {
        se_call(0x240c00, 0xd10, 0, 0, 0, 0);
    } else if (DAT_004f573e == 5) {
        pArea->area_jump_req_set(4, 15, 0, 255);
    } else if (DAT_00552513) {
        DAT_004be2fe = DAT_00552513;
        if (DAT_004be2fe > 8)
            DAT_004be2fe = 8;
        DAT_00552513 = 0;
        pArea->area_jump_req_set(4, 6, 0, 255);
    } else {
        for (i = 1; i < 9; i++) {
            if (!DAT_00551c00.goods_flag_get(i)) {
                unsigned char n = DAT_00555920.goods_num_get(i);
                if (!n)
                    DAT_00551c00.goods_flag_set(i);
            }
        }
    }
}

#endif
