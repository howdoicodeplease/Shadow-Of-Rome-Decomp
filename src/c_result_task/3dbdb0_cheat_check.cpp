// Recovered from c_result_task.cpp: cheat_check at 0x3dbdb0, 904 bytes.
// group2: from tooling draft; if-chain skip instead of switch (switch stopped delay-slot filling), inverted ternary

#ifndef RECOVERED_CHEAT_CHECK_CPP
#define RECOVERED_CHEAT_CHECK_CPP

// classRESULT_TASK::cheat_check (0x3dbdb0): finds each of the twelve
// cheats whose battle-rank condition is now met, shows its message and
// sets its flag.

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

struct BATTLE_REC {
    int Score;
    unsigned char Rank;
    unsigned char Flag;
    unsigned char _pad_6[2];
};

struct CAREER {
    unsigned char _pad_0[0x18];
    unsigned int Cheat_flag[2];
    BATTLE_REC Battle[(0x180 - 0x20) / 8];
};

class classRESULT_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    char pad4[0x130 - 0x4];
    unsigned char mCheat_no;

    void cheat_check();
};

extern classMESSAGE DAT_004f0830;
extern CAREER DAT_00551400[];
extern short DAT_004f5742;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;

static inline unsigned int cheat_flag_ck(unsigned int no)
{
    return DAT_00551400[0].Cheat_flag[no >> 5] & (1 << (no & 31));
}

static inline unsigned int min_rank(unsigned int difficulty)
{
    unsigned int i;
    unsigned int min = 4;

    for (i = 1; i <= 33; i++) {
        if (i != 17 && i != 12 && i != 31 && i != 32) {
            if (DAT_00551400[difficulty].Battle[i].Rank < min)
                min = DAT_00551400[difficulty].Battle[i].Rank;
        }
    }
    return min;
}

void classRESULT_TASK::cheat_check()
{
    unsigned int difficulty;
    unsigned int rank;

    switch (m3) {
    case 0:
        mCheat_no = 0;
        m3 = 1;
    case 1:
        for (; mCheat_no < 12; mCheat_no++) {
            if (cheat_flag_ck(mCheat_no))
                continue;
            if (mCheat_no < 3)
                difficulty = 0;
            else if (mCheat_no < 6)
                difficulty = 1;
            else
                difficulty = 2;
            rank = mCheat_no % 3 + 2;
            if (min_rank(difficulty) >= rank)
                break;
        }
        if (mCheat_no >= 12) {
            m2++;
            m3 = 0;
        } else {
            m3 = 2;
        }
        break;
    case 2:
        if (mCheat_no == 0) {
            DAT_004f0830.queue(695, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 153 : 136) | 0xc00);
        } else if (mCheat_no < 6) {
            DAT_004f0830.queue(698, DAT_0055140f ? 3 : 0, 2);
            DAT_004f0830.queue(mCheat_no + 777, DAT_0055140f ? 3 : 0, 2);
            DAT_004f0830.queue(699, DAT_0055140f ? 3 : 0, 0);
        } else {
            DAT_004f0830.queue(696, DAT_0055140f ? 3 : 0, 2);
            DAT_004f0830.queue(mCheat_no + 777, DAT_0055140f ? 3 : 0, 2);
            DAT_004f0830.queue(697, DAT_0055140f ? 3 : 0, 0);
        }
        DAT_00551400[0].Cheat_flag[(unsigned int)mCheat_no >> 5] |= 1 << (mCheat_no & 31);
        m3 = 3;
        break;
    case 3:
        if (DAT_004f5742 == 0) {
            mCheat_no++;
            m3 = 1;
        }
        break;
    }
}

#endif
