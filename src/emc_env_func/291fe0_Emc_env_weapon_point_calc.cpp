extern "C" int retail_weapon_point_calc__18classEM_CONTROLLERFP14classCHARACTER(void*, void*);

class classEM_CONTROLLER;

int Emc_env_weapon_point_calc(classEM_CONTROLLER* pCtrl)
{
    switch (*(char *)(((char*)pCtrl + 0x63c))) {
    case 0:
        break;
    default:
        break;
    case 1:
        return retail_weapon_point_calc__18classEM_CONTROLLERFP14classCHARACTER(
            (void*)(pCtrl), (void*)(*(void **)(((char*)pCtrl + 0x640))));
    }
    return 0;
}
