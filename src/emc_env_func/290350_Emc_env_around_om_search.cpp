extern "C" void* retail_em_om_around_search__15classEMNPC_COREFfiUl(void*, float, int, unsigned long);

class classEM_CONTROLLER;

void* Emc_env_around_om_search(classEM_CONTROLLER* pCtrl, float rad, int search_opt, unsigned long search_arg)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        return retail_em_om_around_search__15classEMNPC_COREFfiUl(
            (void*)(*(void **)(((char*)pCtrl + 0x640))), (rad), (int)(search_opt), (unsigned long)(search_arg));
    }
    return 0;
}
