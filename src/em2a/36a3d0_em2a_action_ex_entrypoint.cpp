class classEMNPC_EX;
class classEM_CONTROLLER;

typedef void (*ACTION_FN)(classEMNPC_EX*, classEM_CONTROLLER*);
extern ACTION_FN g_entry_tbl[] __attribute__((section(".sdata")));

void em2a_action_ex_entrypoint(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, int idx)
{
    ACTION_FN fn = g_entry_tbl[idx];
    if (fn == 0) {
        *(signed char *)((char*)pCtrl + 0x698) = 1;
    }
    else {
        fn(pEm, pCtrl);
    }
}
