// Recovered from c_savedata.cpp: gain_career at 0x2f1520, 272 bytes.
// classSAVEDATA::gain_career: CAREERNUM num:31 bitfield, switch caps

#ifndef RECOVERED_GAIN_CAREER_CPP
#define RECOVERED_GAIN_CAREER_CPP

// classSAVEDATA::gain_career (0x2f1520): adds value to career counter idx,
// capped at 999999 (99999999 for entries 3 and 99, 160934400 for 39 and
// 135-137, 215999999 for entry 1). Returns the new count, or -1 when idx
// is out of range.

class CAREERNUM {
public:
    unsigned int num : 31;
    unsigned int flag : 1;
};

class classSAVEDATA {
public:
    unsigned char _pad_0[0x1134];
    CAREERNUM Career[138];          // +0x1134

    int gain_career(int idx, int value);
};

int classSAVEDATA::gain_career(int idx, int value)
{
    int max;
    int ret;

    max = 999999;
    ret = -1;
    if (idx >= 138) {
        return ret;
    }
    switch (idx) {
    case 1:
        max = 215999999;
        break;
    case 39:
    case 135:
    case 136:
    case 137:
        max = 160934400;
        break;
    case 3:
    case 99:
        max = 99999999;
        break;
    }
    if ((Career[idx].num += value) >= max) {
        Career[idx].num = max;
    }
    ret = Career[idx].num;
    return ret;
}

#endif
