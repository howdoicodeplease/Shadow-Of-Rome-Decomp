class classOBJ_MODEL;
struct EM_BATTLE_CTRL_TEAM_BATTLE_FREE;

class classWORK_MAN {
public:
    void* set_no_work_get(int, unsigned int);
};
extern classWORK_MAN DAT_004e69e0;

extern unsigned short DAT_004be2e8;
extern signed char DAT_004b1648[] __attribute__((section(".sdata")));
extern signed char DAT_004b1650[] __attribute__((section(".sdata")));
extern signed char DAT_004b1658[] __attribute__((section(".sdata")));
extern signed char DAT_004b1660[] __attribute__((section(".sdata")));

class classCOLOSSEUM {
public:
    classOBJ_MODEL* team_battle_next_stone_get();
};

classOBJ_MODEL* classCOLOSSEUM::team_battle_next_stone_get()
{
    EM_BATTLE_CTRL_TEAM_BATTLE_FREE* pFree02 =
        (EM_BATTLE_CTRL_TEAM_BATTLE_FREE *)((char*)this + 0x2c);
    signed char* pTbl = 0;
    switch (DAT_004be2e8) {
    case 117:
        pTbl = DAT_004b1648;
        break;
    case 132:
        pTbl = DAT_004b1650;
        break;
    case 261:
        pTbl = DAT_004b1658;
        break;
    case 276:
        pTbl = DAT_004b1660;
        break;
    }
    if (pTbl == 0) {
        return 0;
    }
    int stone = pTbl[*(signed char *)((char*)pFree02 + 0x20)];
    if (stone == -1) {
        return 0;
    }
    classOBJ_MODEL* pObj =
        (classOBJ_MODEL *)DAT_004e69e0.set_no_work_get(2, (unsigned int)stone);
    *(int *)((char*)pFree02 + 0x24) = (int)pObj;
    return pObj;
}
