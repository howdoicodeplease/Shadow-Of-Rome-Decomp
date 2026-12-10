// Recovered from c_savedata.cpp: set_career at 0x2f1630, 392 bytes.
// inline gain_career; value <= num

// classSAVEDATA::set_career at 0x2f1630, 392 bytes.

#ifndef RECOVERED_SET_CAREER_CPP
#define RECOVERED_SET_CAREER_CPP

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
    int set_career(int idx, int value);
};

inline int classSAVEDATA::gain_career(int idx, int value)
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

int classSAVEDATA::set_career(int idx, int value)
{
    int ret;

    ret = -1;
    if (idx >= 138)
        return ret;
    if (value < 0)
        return Career[idx].num;
    if (value <= Career[idx].num) {
        Career[idx].num = value;
        ret = Career[idx].num;
    } else {
        ret = gain_career(idx, value - Career[idx].num);
    }
    return ret;
}

#endif
