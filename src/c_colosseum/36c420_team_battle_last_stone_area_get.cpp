class classOBJ_MODEL;
class classEMNPC_CORE;

struct WORK_MAN_LIST {
    WORK_MAN_LIST* next;
    void* pWork;
};

class classWORK_MAN {
public:
    void* set_no_work_get(int, unsigned int);
};
extern classWORK_MAN DAT_004e69e0;
extern WORK_MAN_LIST* DAT_004e69e8;

extern unsigned short DAT_004be2e8;
extern signed char DAT_004b1664[] __attribute__((section(".sdata")));
extern signed char DAT_004b1668[] __attribute__((section(".sdata")));
extern signed char DAT_004b166c[] __attribute__((section(".sdata")));

class classCOLOSSEUM {
public:
    classOBJ_MODEL* team_battle_last_stone_area_get(int team);
};

classOBJ_MODEL* classCOLOSSEUM::team_battle_last_stone_area_get(int team)
{
    signed char set_no = -1;
    classOBJ_MODEL* pObj = 0;
    switch (DAT_004be2e8) {
    case 117:
        set_no = DAT_004b1664[team];
        break;
    case 132:
        set_no = DAT_004b1668[team];
        break;
    case 261:
        set_no = DAT_004b166c[team];
        break;
    case 276:
        break;
    }
    if (set_no != -1) {
        pObj = (classOBJ_MODEL *)DAT_004e69e0.set_no_work_get(2, (unsigned int)set_no);
    }
    if (pObj == 0) {
        int grp = team + 4;
        for (WORK_MAN_LIST* pWork_man_list = DAT_004e69e8;
             pWork_man_list != 0; pWork_man_list = pWork_man_list->next) {
            classEMNPC_CORE* pEm = (classEMNPC_CORE *)pWork_man_list->pWork;
            if ((*(unsigned char *)((char*)pEm + 0) & 8) == 0
                && *(unsigned char *)((char*)pEm + 2) == 15
                && *(unsigned char *)((char*)pEm + 0x450) == grp) {
                pObj = (classOBJ_MODEL *)pEm;
                break;
            }
        }
        if (pObj == 0) {
            return 0;
        }
    }
    return pObj;
}
