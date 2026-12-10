extern "C" int retail_equip_weapon_id_get__15classEMNPC_UNITFi(void*, int);

class classWORK_CORE;
int Emc_env_target_wep_id_get(classWORK_CORE* pWork, int idx)
{
    int* w;

    if (pWork == 0) {
        return -1;
    }
    switch (*(unsigned char *)(((char*)pWork + 1))) {
    case 0:
    case 1:
    case 2:
        w = ((int **)(((char*)pWork + 0x51c)))[idx];
        if (w != 0) {
            return *(unsigned char *)(((char*)w + 2));
        }
        break;
    case 0x40:
    case 0x41:
    case 0x42:
        return retail_equip_weapon_id_get__15classEMNPC_UNITFi((void*)(pWork), (int)(idx));
    default:
        break;
    }
    return -1;
}
