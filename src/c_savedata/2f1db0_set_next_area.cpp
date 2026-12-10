// Recovered from c_savedata.cpp: set_next_area at 0x2f1db0, 200 bytes.
// classSAVEDATA::set_next_area

#ifndef RECOVERED_SET_NEXT_AREA_CPP
#define RECOVERED_SET_NEXT_AREA_CPP

class classAREA {
public:
    int get_area_index(short);
};

class classSAVEDATA {
public:
    char pad0[0xa57];
    unsigned char ma57;
    char pada58[0xf32 - 0xa58];
    unsigned short mArea_scene[1];
    void set_next_area(signed char pl_id, unsigned char pl_type, short area, unsigned char door, unsigned char scene);
    void pl_change(unsigned char, unsigned char);
    void Save_SaveData();
};

extern classSAVEDATA DAT_00551c00;
extern classAREA DAT_004ea0d0;
extern unsigned short DAT_004be338;
extern short DAT_004be2e8;
extern unsigned char DAT_004be2f4;
extern unsigned short DAT_004be2e0;
extern short DAT_004be2e4;

void classSAVEDATA::set_next_area(signed char pl_id, unsigned char pl_type, short area, unsigned char door, unsigned char scene)
{
    if (pl_id >= 0 && DAT_004be338 != pl_id)
        DAT_00551c00.pl_change(pl_id, pl_type);
    DAT_004be2e8 = area;
    DAT_004be2f4 = door;
    ma57 = 0;
    DAT_004be2e0 = scene;
    mArea_scene[DAT_004ea0d0.get_area_index(DAT_004be2e8)] = DAT_004be2e0;
    DAT_004be2e4 = -1;
    Save_SaveData();
}

#endif
