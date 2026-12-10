class classEMNPC_CORE;
typedef void (*FN)(classEMNPC_CORE*);
extern FN DAT_485740[];

void em23_move_attack(classEMNPC_CORE* em)
{
    DAT_485740[*(unsigned char *)((char *)em + 0x739)](em);
}
