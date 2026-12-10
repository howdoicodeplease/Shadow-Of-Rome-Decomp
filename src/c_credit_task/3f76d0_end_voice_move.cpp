// Recovered from c_credit_task.cpp: end_voice_move at 0x3f76d0, 384 bytes.
// group2: credit voice table walk

// classCREDIT_TASK::end_voice_move at 0x3f76d0, 360 bytes.

#ifndef RECOVERED_END_VOICE_MOVE_CPP
#define RECOVERED_END_VOICE_MOVE_CPP

class classBGM_TASK {
public:
    void voice_start(unsigned char, short, unsigned short);
};

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

class classCREDIT_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[0x298 - 4];
    int mTimer;                     // +0x298
    short *mpVoice;                 // +0x29c
    int end_voice_move(void);
};

extern classBGM_TASK DAT_00555680;
extern classMESSAGE DAT_004f0830;
extern short DAT_00494b30[];
extern unsigned char DAT_00551402;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_004ecd34;
extern short DAT_004f5742;
extern int DAT_004f579c;

int classCREDIT_TASK::end_voice_move(void)
{
    int ret;
    short mes_id;

    ret = 1;
    switch (mRno3) {
    case 0:
        mRno3++;
        DAT_00555680.voice_start(1, 122, 0xffff);
        mpVoice = DAT_00494b30;
        mTimer = *mpVoice++;
    case 1:
        if (DAT_00551402 == 2) {
            if (!(DAT_004ecd34 % 5))
                mTimer--;
        }
        if (mTimer-- > 0)
            break;
        mes_id = *mpVoice++;
        if (mes_id >= 0) {
            DAT_004f0830.set(mes_id, DAT_0055140f ? 4 : 1, 0);
        } else {
            if (DAT_004f5742)
                DAT_004f579c = 1;
        }
        mTimer = *mpVoice++;
        if (mTimer < 0)
            mRno3++;
        break;
    case 2:
        ret = 0;
        break;
    }
    return ret;
}

#endif
