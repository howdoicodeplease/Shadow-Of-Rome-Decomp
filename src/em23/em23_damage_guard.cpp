extern "C" void FUN_003d3aa0(void *);
extern "C" void FUN_003d38d0(void *);
extern "C" void FUN_003d3770(void *);

class classEMNPC_EX;

void em23_damage_guard(classEMNPC_EX* em)
{
    switch (*(unsigned char *)((char *)em + 0x739)) {
    case 0:
        FUN_003d3aa0((void *)em);
        break;
    case 1:
        FUN_003d38d0((void *)em);
        break;
    case 2:
        FUN_003d3770((void *)em);
        break;
    }
}
