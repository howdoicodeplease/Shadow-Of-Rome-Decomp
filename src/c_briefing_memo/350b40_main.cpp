// Recovered from c_briefing_memo.cpp: main at 0x350b40, 192 bytes.
// exact

#ifndef RECOVERED_MAIN_CPP
#define RECOVERED_MAIN_CPP

class classANM_SPR {
public:
    void work_kill(int);
};

class classBRIEFING_MEMO {
public:
    unsigned char mRno0;
    char pad1[3];
    signed char m4;
    char pad5[7];
    int mc;
    int main();
};

extern classANM_SPR DAT_00550148;
extern unsigned int DAT_004bd31c;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

int classBRIEFING_MEMO::main()
{
    int ret;
    unsigned int trg;

    trg = DAT_004bd31c;
    ret = 0;
    switch (mRno0) {
    case 0:
        if (!(trg & 3)) {
            m4 = 1;
            if (mc >= 0) {
                m4 |= 2;
                mRno0++;
            }
        }
        break;
    case 1:
        if (trg & 2) {
            DAT_00550148.work_kill(-1);
            se_call(0x8000400, (unsigned int)this, 0, 0, 0, 0);
            ret = 1;
        }
        break;
    }
    return ret;
}

#endif
