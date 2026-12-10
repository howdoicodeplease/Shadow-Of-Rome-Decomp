#ifndef RECOVERED_HUMAN_MOVE_ROT_SPD_GET_CPP
#define RECOVERED_HUMAN_MOVE_ROT_SPD_GET_CPP

// Recovered from em_human_func.cpp: Human_move_rot_spd_get at 0x2542d0,
// 80 bytes.  Switches on classEM_CONTROLLER::mpParam->m14 (+0xb54, +0x14):
//   {0,2,3,4,5,6,10} -> m664
//   {1,7,8}          -> m666
//   {9, default}     -> 0
//
// This is a compiler-generated jump table.  The retail table lives at
// 0x49fd10, so the .rodata section must be pinned there (`--rodata
// 0x49fd10`); without it the table is emitted after .text and the two
// base-address words differ.  The table entries themselves are the case
// labels inside this function.

class EMC_TASK_PARAM {
public:
    unsigned char pad0[0x14];
    unsigned char m14;
};

class classEM_CONTROLLER {
public:
    unsigned char pad0[0x664];
    short m664;
    short m666;
    unsigned char pad1[0xb54 - 0x668];
    EMC_TASK_PARAM *mpParam;
};

class classEMNPC_EX {
};

int Human_move_rot_spd_get(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mpParam->m14) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
        return pCtrl->m664;
    case 1:
    case 7:
    case 8:
        return pCtrl->m666;
    default:
        return 0;
    }
}

#endif
