class classEMNPC_EX;
class classEM_CONTROLLER;

typedef void (*ACTION_FN)(classEMNPC_EX*, classEM_CONTROLLER*);
extern ACTION_FN DAT_00484f10[];

void em4c_action_ex_entrypoint(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, int idx)
{
    ACTION_FN fn = DAT_00484f10[idx];
    if (fn == 0) {
        *(signed char *)((char*)pCtrl + 0x698) = 1;
    }
    else {
        fn(pEm, pCtrl);
    }
}
