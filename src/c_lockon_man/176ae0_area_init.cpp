// area_init  0x176ae0  (72 B)  from lockon_man.cpp
// Points mpPl_check_model at the static ADJ_SCR_MAN instance 0x4c8ad0, then
// sets mPl_lockon_floor_flag to 0 when Get_area_gimmick() has bit 0x20000,
// otherwise 2.  Using a symbol for 0x4c8ad0 makes MWCC emit retail's
// lui 0x4d / addiu -0x7530 pair instead of lui+ori.  Verified byte-exact.

class classADJ_SCR_MAN;

class classLOCKON_MAN {
public:
    char pad0[0x408];
    classADJ_SCR_MAN *mpPl_check_model;
    unsigned int mPl_lockon_floor_flag;
    void area_init();
};

extern "C" unsigned int Get_area_gimmick();
extern unsigned char DAT_004c8ad0;

void classLOCKON_MAN::area_init()
{
    mpPl_check_model = (classADJ_SCR_MAN *)&DAT_004c8ad0;
    mPl_lockon_floor_flag = (Get_area_gimmick() & 0x20000) ? 0 : 2;
}
