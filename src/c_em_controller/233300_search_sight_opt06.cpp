class classCHARACTER;
class classWORK_CORE;

unsigned long Emc_env_target_wep_equip_type_get(classWORK_CORE *, int);

int search_sight_opt06(classCHARACTER *p, unsigned long id)
{
    unsigned long lo = id & 0xffffffffUL;
    unsigned long hi = (id >> 32) & 0xffffffffUL;
    if (lo == Emc_env_target_wep_equip_type_get((classWORK_CORE *)p, 0)) goto R1;
    if (hi != Emc_env_target_wep_equip_type_get((classWORK_CORE *)p, 1)) goto R0;
R1:
    return 1;
R0:
    return 0;
}
