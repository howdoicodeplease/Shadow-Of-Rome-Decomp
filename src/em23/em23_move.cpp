extern "C" void* FUN_003d4b40(void *);
extern "C" void FUN_0037db60(void *);
extern unsigned char DAT_00567640[];
extern unsigned char* DAT_004b1fe4 __attribute__((section(".sdata")));
typedef void (*FN)(void*);
extern FN DAT_004856f0[];

class classEMNPC_CORE;

void em23_move(classEMNPC_CORE* em)
{
    DAT_004b1fe4 = (unsigned char *)em + 0x9a0;
    FUN_003d4b40((void *)em);
    DAT_004856f0[*(unsigned char *)((char *)em + 0x738)]((void *)em);
    FUN_0037db60((void *)DAT_00567640);
    int* p = *(int **)((char *)em + 0xcc);
    p[0x1804 / 4] = 0x08000000;
    p[0x1984 / 4] = 0x08000000;
    p[0x1b04 / 4] = 0x08000000;
}
