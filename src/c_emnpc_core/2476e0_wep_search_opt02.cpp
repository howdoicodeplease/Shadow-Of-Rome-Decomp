extern "C" int retail_weapon_equip_able_check__14classCHARACTERFP11classWEAPON(void*, void*);

class classEMNPC_CORE;
class classWEAPON;
unsigned char wep_search_opt02(classEMNPC_CORE* pEm, classWEAPON* pWep, unsigned long arg)
{
    int iVar1;
    unsigned char uVar2;

    if ((*(char *)(((char*)pWep + 0x397)) != '\0') ||
        (iVar1 = retail_weapon_equip_able_check__14classCHARACTERFP11classWEAPON((void*)(pEm), (void*)(pWep)), iVar1 == 0)) {
        uVar2 = 0;
    }
    else {
        uVar2 = ((*(unsigned long *)(((char*)pWep + 0x4e8)) & arg) != 0) ^ 1;
    }
    return uVar2;
}
