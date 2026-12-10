// Recovered from em_human_func.cpp: Human_action_wep_drop at 0x2535b0, 300 bytes.
// Weapon drop: selects an index from table 0x4590d0 by controller+0xb54->+0x39; if the m51c slot is empty it unmasks the thread, sets m698 and plays Human_motion_set(0,10,80), else it calls com_attack_init(33,sel,0) and masks the thread; state 1 completes after com_attack_move.

#ifndef RECOVERED_HUMAN_ACTION_WEP_DROP_CPP
#define RECOVERED_HUMAN_ACTION_WEP_DROP_CPP

class classEMNPC_EX;
class classEM_CONTROLLER;
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
extern unsigned int DAT_004590d0[];
extern "C" void com_attack_init(void *, int, int, int);
extern "C" void thread_mask(void *, int);
extern "C" void thread_unmask(void *, int);
extern "C" int com_attack_move(void *);
extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int, unsigned int, unsigned int);

void Human_action_wep_drop(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned char *e = (unsigned char *)pEm;
    unsigned char *c = (unsigned char *)pCtrl;
    *(unsigned long long *)(e + 0x20) |= 1;
    e[0x4c9] = 0;
    switch (c[0x631]) {
    case 0: {
        unsigned int sel = DAT_004590d0[*(unsigned char *)((char *)*(unsigned int *)(c + 0xb54) + 0x39)];
        if (((unsigned int *)((char *)e + 0x51c))[sel] == 0) {
            thread_unmask(pCtrl, 0);
            c[0x698] = 1;
            Human_motion_set__FP13classEMNPC_EXUiUiUi(pEm, 0, 10, 80);
            break;
        }
        com_attack_init(pEm, 33, (int)sel, 0);
        thread_mask(pCtrl, 0);
        c[0x631]++;
    }
    case 1:
        if (com_attack_move(pEm) != 0) {
            thread_unmask(pCtrl, 0);
            c[0x698] = 1;
            Human_motion_set__FP13classEMNPC_EXUiUiUi(pEm, 0, 10, 80);
            c[0x631]++;
        }
        break;
    case 2:
        break;
    }
}

#endif
