// Recovered from area000.cpp: area000_prog at 0x1ea540, 192 bytes.
// inline_miner clean C, #pragma opt_propagation off

#ifndef RECOVERED_AREA000_PROG_CPP
#define RECOVERED_AREA000_PROG_CPP

// area000_prog  0x1ea540  (192 bytes)  from area000.cpp
// Update 0 resets the hit manager's weapon relation, binds the texture
// fixer to the stage model's two groups and starts the cloud generator;
// later updates run the scenario and the audience.

class classAREA {
public:
    unsigned char _pad_0[8];
    short m8;
};

class classMODEL_BASE {
public:
    char pad0[0x78];
    struct MODEL_DATA { char pad[0x3a0]; char *pGroup; } *pData;
};

extern unsigned char DAT_004b1c08[] __attribute__((section(".sdata")));
extern unsigned char DAT_00523ec8[];
class classSCR {
public:
    classMODEL_BASE *mpModel;
};

extern classSCR DAT_004c45c0;
extern unsigned char DAT_004fe920[];

extern "C" void relation_weapon_type_set(void *, int);
extern "C" void init(void *, classMODEL_BASE *, int);
extern "C" void group_set(void *, void *, void *, int);
extern "C" unsigned int Set_cloud_generator_batch(unsigned int, unsigned short);
extern "C" int area000_scenario_move(classAREA *);
extern "C" int move(void *);

#pragma opt_propagation off
void area000_prog(classAREA *pArea, int rno)
{
    classSCR *pScr;

    if (rno == 0) {
        relation_weapon_type_set(DAT_004b1c08, 0);
        pArea->m8 = 0;
        pScr = &DAT_004c45c0;
        init(DAT_00523ec8, pScr->mpModel, 2);
        group_set(DAT_00523ec8, pScr->mpModel->pData->pGroup, 0, 0);
        group_set(DAT_00523ec8, pScr->mpModel->pData->pGroup + 0x1c, 0, 1);
        Set_cloud_generator_batch(0, 1500);
    } else {
        area000_scenario_move(pArea);
        move(DAT_004fe920);
    }
}
#pragma opt_propagation reset

#endif
