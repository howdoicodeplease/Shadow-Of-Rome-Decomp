extern "C" void* retail_em_useful_weapon_indicator_search__15classEMNPC_COREFiiUliUl(void*, int, int, unsigned long, int, unsigned long);

class classEM_CONTROLLER;

void* Emc_env_indicator_wep_search(classEM_CONTROLLER* pCtrl, int id, int type, unsigned long equip_type, int search_opt, unsigned long search_arg)
{
    int sub;
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        sub = *(int *)(((char*)pCtrl + 0x640));
        {
            void* pv = 0;
            if (*(short *)(((char*)sub + 0x7c0)) <= 0) {
                pv = retail_em_useful_weapon_indicator_search__15classEMNPC_COREFiiUliUl(
                (void*)(sub), (int)(id), (int)(type), (unsigned long)(equip_type), (int)(search_opt), (unsigned long)(search_arg));
            }
            return pv;
        }
    }
    return 0;
}
