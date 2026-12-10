#ifndef RECOVERED_C_SAVEDATA_GET_CAREER_CPP
#define RECOVERED_C_SAVEDATA_GET_CAREER_CPP

// Recovered from c_savedata.cpp: classSAVEDATA::get_career at 0x2f17c0,
// 44 bytes.

class classSAVEDATA {
public:
    int get_career(int idx);
};

int classSAVEDATA::get_career(int idx)
{
    if (idx >= 0x8a)
        return -1;
    return *(int*)((char*)this + idx * 4 + 0x1134) & 0x7fffffff;
}

#endif
