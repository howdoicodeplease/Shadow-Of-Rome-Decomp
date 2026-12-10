// Recovered from ctrl04.cpp: ctrl04_move_init at 0x2efb00, 128 bytes.
// local vector initializers; .data pinned to the retail initializers

#ifndef RECOVERED_CTRL04_MOVE_INIT_CPP
#define RECOVERED_CTRL04_MOVE_INIT_CPP

#include "include/vu0.h"
class classWORK_CORE;
class classADJ_OBJ {
public:
    void init(classWORK_CORE* pWork, int num, unsigned int attr);
    void work_set(float (*size)[4], float (*mat)[4][4], float (*offset)[4]);
};
class classCTRL { public: char pad[21]; unsigned char mRno1; unsigned char mRno2; unsigned char mRno3; char pad2[640-24]; classADJ_OBJ adj_obj; };
void ctrl04_move_init(classCTRL* pCtrl)
{
    sceVu0FVECTOR size = { 50.0f, 100.0f, 100.0f, 0.0f };
    sceVu0FVECTOR offset = { -25.0f, 0.0f, 0.0f, 0.0f };
    pCtrl->adj_obj.init((classWORK_CORE*)pCtrl, 1, 4195);
    pCtrl->adj_obj.work_set((float (*)[4])size, 0, (float (*)[4])offset);
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif
