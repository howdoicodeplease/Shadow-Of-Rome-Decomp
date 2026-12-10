class classOBJ_MODEL;
class EMPLOT_INDICATE_AREA_WORK;
class classENEMY_PLOT {
public:
    classOBJ_MODEL* indicate_area_model_get(EMPLOT_INDICATE_AREA_WORK*, int, int);
};
extern classENEMY_PLOT DAT_00556a10;

class classCOLOSSEUM {
public:
    classOBJ_MODEL* team_battle_stone_target_get(int team);
    classOBJ_MODEL* team_battle_stone_lever_get(int team);
};

classOBJ_MODEL* classCOLOSSEUM::team_battle_stone_target_get(int team)
{
    classOBJ_MODEL* ret = 0;
    EMPLOT_INDICATE_AREA_WORK* w =
        ((EMPLOT_INDICATE_AREA_WORK **)((char*)this + 0x3c))[team];
    if (w != 0) {
        ret = DAT_00556a10.indicate_area_model_get(w, 2, 15);
    }
    return ret;
}

classOBJ_MODEL* classCOLOSSEUM::team_battle_stone_lever_get(int team)
{
    classOBJ_MODEL* ret = 0;
    EMPLOT_INDICATE_AREA_WORK* w =
        ((EMPLOT_INDICATE_AREA_WORK **)((char*)this + 0x3c))[team];
    if (w != 0) {
        ret = DAT_00556a10.indicate_area_model_get(w, 8, 0x52);
    }
    return ret;
}
