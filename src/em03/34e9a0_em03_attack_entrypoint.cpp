class classEMNPC_EX;
class classEM_CONTROLLER;

typedef void (*ACTION_FN)(classEMNPC_EX*, classEM_CONTROLLER*);
extern ACTION_FN DAT_0046fd60[];

void Human_action_end(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl);

void em03_attack_entrypoint(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, int idx)
{
    ACTION_FN fn = DAT_0046fd60[idx];
    if (fn == 0) {
        Human_action_end(pEm, pCtrl);
    }
    else {
        fn(pEm, pCtrl);
    }
}
