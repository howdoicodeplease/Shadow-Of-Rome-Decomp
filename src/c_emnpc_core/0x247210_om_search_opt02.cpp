extern "C" int Emc_condition_convert__FUli(unsigned long mask, int value);

class classEMNPC_CORE;
class classOM;

unsigned char om_search_opt02(classEMNPC_CORE* unused, classOM* pOm, unsigned int flags)
{
    unsigned long mask = *(unsigned long *)((char*)pOm + 0x20) | *(unsigned long *)((char*)pOm + 0x28);
    int result = Emc_condition_convert__FUli(mask, 0);
    return (unsigned char)(((result & flags) != 0) ^ 1);
}
