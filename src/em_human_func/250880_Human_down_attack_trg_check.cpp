extern "C" int retail_sys_call_thread_exec__18classEM_CONTROLLERFi(void*, int);

class classEMNPC_EX;

int Human_down_attack_trg_check(classEMNPC_EX* pEm)
{
    void* target = *(void **)(((char*)pEm + 0xa00));
    int r;
    if (target == 0) {
        return 0;
    }
    if (*(char *)(((char*)pEm + 0x66e)) == 1) {
        r = retail_sys_call_thread_exec__18classEM_CONTROLLERFi((void*)(target), (int)(2));
    }
    else {
        r = 0;
    }
    return r;
}
