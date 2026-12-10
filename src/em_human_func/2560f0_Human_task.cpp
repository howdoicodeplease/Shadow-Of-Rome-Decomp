// Human_task  0x2560f0  (112 bytes)  from em_human_func.cpp
// Dispatches the controller task through the global function table at
// 0x458ff0 (note: `lui 0x46 / addiu -28688` is 0x458ff0, not 0x468ff0),
// keyed by mTask_id, with (pEm, pCtrl) arguments.  Then, when the NPC's motion
// play hook is installed, calls it with (pEm, motion_no_get(m21c, 0)).
//
// The hook takes an unsigned char motion id, which is what produces the
// `andi a1,v0,0xff` after the motion_no_get call.

class classMOTION {
};

class classEM_CONTROLLER {
public:
    char pad0[0x62c];
    int mTask_id;
};

class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION *m21c;
    char pad1[0xa00 - 0x220];
    classEM_CONTROLLER *mpController_adr;
    char pad2[0xa1c - 0xa04];
    void *mpMot_play_func_adr;
};

typedef void (*TASK_FUNC)(classEMNPC_EX *, classEM_CONTROLLER *);
typedef void (*MOT_FUNC)(classEMNPC_EX *, unsigned char);

extern TASK_FUNC DAT_00458ff0[];

extern "C" unsigned int motion_no_get__18classMOTION_SPLINEFUi(void *,
                                                              unsigned int);

void Human_task(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;
    if (pCtrl == 0) {
        return;
    }
    DAT_00458ff0[pCtrl->mTask_id](pEm, pCtrl);
    if (pEm->mpMot_play_func_adr != 0) {
        ((MOT_FUNC)pEm->mpMot_play_func_adr)(
            pEm,
            motion_no_get__18classMOTION_SPLINEFUi(pEm->m21c, 0));
    }
}
