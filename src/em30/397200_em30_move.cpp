class classEMNPC_CORE;

typedef void (*em30_move_FN)(classEMNPC_CORE*);

extern void* DAT_GP __attribute__((section(".sdata")));
extern em30_move_FN g_move_tbl[];

void em30_think(classEMNPC_CORE* p);

void em30_move(classEMNPC_CORE* p)
{
    DAT_GP = (char*)p + 0x9a0;
    em30_think(p);
    g_move_tbl[*(unsigned char *)((char*)p + 0x738)](p);
}
