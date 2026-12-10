// Recovered from em01.cpp: Em01_action_use_food at 0x1ae2d0, 212 bytes.
// Use food: a failed func_250e30(...,1) tail-calls func_253ba0; state 0 plays 34 with thread_mask and advances; state 1 waits on func_1b9f00 then advances.

#ifndef RECOVERED_EM01_ACTION_USE_FOOD_CPP
#define RECOVERED_EM01_ACTION_USE_FOOD_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
};
extern "C" int func_250e30(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void func_22da80(classEM_CONTROLLER *, int);
extern "C" void func_1b9f40(classEMNPC_EX *, int, int, int);
extern "C" int func_1b9f00(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);

void Em01_action_use_food(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (func_250e30(pEm, pCtrl, 1) == 0) {
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        func_1b9f40(pEm, 34, 0, 0);
        func_22da80(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (func_1b9f00(pEm) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
}

#endif
