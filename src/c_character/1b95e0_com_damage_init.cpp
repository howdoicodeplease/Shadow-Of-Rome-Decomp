// Recovered from c_character.cpp: com_damage_init at 0x1b95e0, 336 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_INIT_CPP
#define RECOVERED_COM_DAMAGE_INIT_CPP

class classMOTION_SPLINE;

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mType;               // +0x1
    unsigned char _pad_2[0x397 - 2];
    signed char mWep_kind;             // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mWep_flag;           // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x38];
    unsigned long mStatus;             // +0x38
    unsigned char _pad_40[0x21c - 0x40];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x458 - 0x220];
    unsigned long mAttr;               // +0x458
    unsigned char _pad_460[0x46f - 0x460];
    unsigned char mHit_stop_result;    // +0x46f
    unsigned char _pad_470[4];
    classWEAPON *mpDamage_work;        // +0x474
    unsigned char _pad_478[0x48e - 0x478];
    signed char mHold_disable_flag;    // +0x48e
    unsigned char _pad_48f[0x4cd - 0x48f];
    signed char mMuteki_flag;          // +0x4cd
    unsigned char _pad_4ce[0x5d9 - 0x4ce];
    signed char mHit_stop_disable_flag; // +0x5d9
    short mHit_stop_frame_add;         // +0x5da
    short mHit_stop_timer;             // +0x5dc
    short mHit_stop_cnt;               // +0x5de
    short mHit_slow_timer;             // +0x5e0
    short mHit_slow_cnt;               // +0x5e2
    unsigned char _pad_5e4[0x661 - 0x5e4];
    unsigned char mButtobi_hit_set_flag; // +0x661
    unsigned char _pad_662[2];
    signed char mCom_damage_id;        // +0x664
    signed char mCom_damage_type;      // +0x665
    short mCom_damage_timer;           // +0x666
    signed char mCom_damage_rno0;      // +0x668
    signed char mCom_damage_rno1;      // +0x669
    signed char mCom_damage_rno2;      // +0x66a
    signed char mCom_damage_rno3;      // +0x66b
    unsigned char _pad_66c[1];
    signed char mCom_damage_stun;      // +0x66d
    signed char mCom_damage_em_ctrl_no; // +0x66e
    unsigned char _pad_66f[1];
    signed char mCom_damage_kind;      // +0x670
    unsigned char _pad_671[2];
    signed char mCom_damage_last_hold_type; // +0x673
    unsigned char _pad_674[4];
    int mpCom_damage_prog_adr;         // +0x678
    void com_damage_init(int id, int type, int timer, int muteki_flag, signed char kind);
};

extern int DAT_004376f0[];

extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

void classCHARACTER::com_damage_init(int id, int type, int timer, int muteki_flag, signed char kind)
{
    classWEAPON *pWep;
    int muteki_add;

    mCom_damage_id = id;
    mCom_damage_type = type;
    mCom_damage_timer = timer;
    mCom_damage_rno0 = 0;
    mCom_damage_rno1 = 0;
    mCom_damage_rno2 = 0;
    mCom_damage_rno3 = 0;
    mCom_damage_kind = kind;
    mCom_damage_stun = 0;
    mCom_damage_em_ctrl_no = 0;
    mCom_damage_last_hold_type = -1;
    mpCom_damage_prog_adr = DAT_004376f0[mCom_damage_id];
    mHold_disable_flag = 0;
    if (muteki_flag >= 0) {
        muteki_add = mHit_stop_result;
        pWep = mpDamage_work;
        if (pWep && pWep->mType == 4 && pWep->mWep_kind == 6 && (pWep->mWep_flag & 0xc00) == 0x800) {
            muteki_add += 20;
        }
        if (mAttr & 0x8000000) {
            mMuteki_flag = muteki_flag / 3 + muteki_add;
        } else {
            mMuteki_flag = muteki_flag + muteki_add;
        }
    } else {
        mMuteki_flag = muteki_flag;
    }
    mHit_stop_disable_flag = 0;
    mHit_stop_frame_add = 256;
    mHit_stop_timer = 0;
    mHit_stop_cnt = 0;
    mHit_slow_timer = 0;
    mHit_slow_cnt = 0;
    frame_add_set(mpMotion_spline, mHit_stop_frame_add, 0);
    if (!(mStatus & 4)) {
        mButtobi_hit_set_flag = 0;
    }
}

#endif
