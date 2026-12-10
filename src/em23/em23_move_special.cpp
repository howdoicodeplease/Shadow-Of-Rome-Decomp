class classEMNPC_CORE;
typedef void (*FN)(classEMNPC_CORE*);
extern FN DAT_485790[];

void em23_move_special(classEMNPC_CORE* em)
{
    DAT_485790[*(unsigned char *)((char *)em + 0x739)](em);
}
