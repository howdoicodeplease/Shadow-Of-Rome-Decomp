#ifndef RECOVERED_C_ADJ_SCR_VERTICAL_SIZE_GET_CPP
#define RECOVERED_C_ADJ_SCR_VERTICAL_SIZE_GET_CPP

// Recovered from c_adj_scr.cpp: classADJ_SCR_CYLINDER::vertical_size_get at
// 0x1578c0, 48 bytes. Reads the upper/lower radii of one work item.

class classADJ_SCR_CYLINDER {
public:
    void vertical_size_get(float* pUpper, float* pLower, int no);
};

void classADJ_SCR_CYLINDER::vertical_size_get(float* pUpper, float* pLower, int no)
{
    int work = *(int*)((char*)this + 0x1c) + no * 0x50;
    if (*(int*)((char*)this + 0x1c) != 0) {
        *pUpper = *(float*)(work + 0x14);
        *pLower = *(float*)(work + 0x18);
    }
}

#endif
