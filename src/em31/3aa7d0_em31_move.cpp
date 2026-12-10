class classEMNPC_CORE;

typedef void (*em31_move_FN)(classEMNPC_CORE*);

extern void* DAT_GP __attribute__((section(".sdata")));
extern em31_move_FN g_move_tbl[];

void em31_think(classEMNPC_CORE* p);

void em31_move(classEMNPC_CORE* p)
{
    DAT_GP = (char*)p + 0x9a0;
    em31_think(p);
    g_move_tbl[*(unsigned char *)((char*)p + 0x738)](p);
}
