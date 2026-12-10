class classEMNPC_CORE;

typedef void (*emf6_move_FN)(classEMNPC_CORE*);

extern void* DAT_GP __attribute__((section(".sdata")));
extern emf6_move_FN g_move_tbl[];

void emf6_think(classEMNPC_CORE* p);

void emf6_move(classEMNPC_CORE* p)
{
    DAT_GP = (char*)p + 0x9a0;
    emf6_think(p);
    g_move_tbl[*(unsigned char *)((char*)p + 0x738)](p);
}
