class classEMNPC_CORE;
typedef void (*FN)(classEMNPC_CORE*);
extern FN DAT_485700[];

void em23_move_normal(classEMNPC_CORE* em)
{
    DAT_485700[*(unsigned char *)((char *)em + 0x739)](em);
}
