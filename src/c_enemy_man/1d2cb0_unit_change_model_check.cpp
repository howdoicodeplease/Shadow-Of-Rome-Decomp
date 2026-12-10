// Recovered from c_enemy_man.cpp: classENEMY_MAN::unit_change_model_check
// at 0x1d2cb0, 244 bytes.
// DAT_004be2e8 is an unsigned short (lhu), and the flag at +0x6cc is a
// signed char (lb); both were the last two words.

#ifndef RECOVERED_UNIT_CHANGE_MODEL_CHECK_CPP
#define RECOVERED_UNIT_CHANGE_MODEL_CHECK_CPP

extern unsigned char g_addr_4be2e8[];
extern unsigned char g_addr_526aa4[];
extern unsigned char g_addr_526aa8[];
extern "C" void* retail_unit_change_model__14classENEMY_MANFP15classEMNPC_UNIT(void*, void*);

class classENEMY_MAN {
public:
    void unit_change_model_check();
};

void classENEMY_MAN::unit_change_model_check()
{
    unsigned int *puVar1;
    unsigned int *puVar2;
    unsigned char *pbVar3;
    
    puVar1 = *(unsigned int **)(unsigned int **)g_addr_526aa8;
    while (puVar1 != (unsigned int *)0x0) {
        pbVar3 = (unsigned char*)((unsigned char *)puVar1[1]);
        puVar1 = (unsigned int*)((unsigned int *)*puVar1);
        if ((*(unsigned int *)(pbVar3 + 0x44) == (unsigned int)*(unsigned short*)(unsigned short*)g_addr_4be2e8) && 
            (*(signed char *)(pbVar3 + 0x6cc) != 1) && 
            ((*(unsigned short *)(pbVar3 + 6) & 4) != 0) && 
            ((*pbVar3 & 8) == 0)) {
            retail_unit_change_model__14classENEMY_MANFP15classEMNPC_UNIT((void*)this, (void*)(pbVar3));
        }
    }
    puVar2 = *(unsigned int **)(unsigned int **)g_addr_526aa4;
    while (puVar2 != (unsigned int *)0x0) {
        pbVar3 = (unsigned char*)((unsigned char *)puVar2[1]);
        puVar2 = (unsigned int*)((unsigned int *)*puVar2);
        if ((*(unsigned int *)(pbVar3 + 0x44) == (unsigned int)*(unsigned short*)(unsigned short*)g_addr_4be2e8) && 
            (*(signed char *)(pbVar3 + 0x6cc) != 1) && 
            ((*(unsigned short *)(pbVar3 + 6) & 4) != 0) && 
            ((*pbVar3 & 8) == 0)) {
            retail_unit_change_model__14classENEMY_MANFP15classEMNPC_UNIT((void*)this, (void*)(pbVar3));
        }
    }
    return;
}

#endif
