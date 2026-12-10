class classEMNPC_EX;
class classEM_CONTROLLER;

typedef void (*ACTION_FN)(classEMNPC_EX*, classEM_CONTROLLER*);

extern ACTION_FN DAT_00485530[];
extern ACTION_FN DAT_0046f1a0[];
void npc11_action_ex_entrypoint(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, int idx)
{
    ACTION_FN fn = DAT_00485530[idx];
    if (fn == 0) {
        *(signed char *)((char*)pCtrl + 0x698) = 1;
    }
    else {
        fn(pEm, pCtrl);
    }
}
