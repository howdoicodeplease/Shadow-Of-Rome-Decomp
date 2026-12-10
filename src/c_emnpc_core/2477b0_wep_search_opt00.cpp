extern "C" int retail_weapon_equip_able_check__14classCHARACTERFP11classWEAPON(void*, void*);

class classEMNPC_CORE;
class classWEAPON;

int wep_search_opt00(classEMNPC_CORE* pEm, classWEAPON* pWep, unsigned long arg)
{
    if (*(char *)(((char*)pWep + 0x397)) != '\0') goto ret0;
    if (retail_weapon_equip_able_check__14classCHARACTERFP11classWEAPON((void*)(pEm), (void*)(pWep)) != 0) goto ret1;
ret0:
    return 0;
ret1:
    return 1;
}
