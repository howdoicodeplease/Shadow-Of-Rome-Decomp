class classEMNPC_EX;
class classEM_CONTROLLER;

typedef void (*ACTION_FN)(classEMNPC_EX*, classEM_CONTROLLER*);

void Human_action_end(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl);
extern ACTION_FN DAT_0042beb0[];

void em00_action_ex_entrypoint(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, int idx)
{
    ACTION_FN fn = DAT_0042beb0[idx];
    if (fn == 0) {
        Human_action_end(pEm, pCtrl);
    }
    else {
        fn(pEm, pCtrl);
    }
}
