// Recovered from c_lockon_man.cpp: sight_obstruct_check at 0x173bf0, 96 bytes.
// sight_obstruct_check: ternary avoids aligned join label

// Recovered from c_lockon_man.cpp: sight_obstruct_check at 0x173bf0, 96 bytes.
// Checks whether the line from the target's chosen part to null_pos is
// blocked. A part id below zero uses joint 0; otherwise the joint comes from
// the target's resource info, at the byte the part table points to.

#ifndef RECOVERED_SIGHT_OBSTRUCT_CHECK_CPP
#define RECOVERED_SIGHT_OBSTRUCT_CHECK_CPP

typedef float sceVu0FMATRIX[4][4];

class classWORK_CORE;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;       // +0x8
    unsigned char mRes_id;          // +0x9
    unsigned char _pad_a[0xd6];
    sceVu0FMATRIX *mpWmat;          // +0xe0
};

class classLOCKON_MAN {
public:
    int sight_obstruct_check(classOBJ_MODEL *pObj, float *null_pos, classOBJ_MODEL *pTarget, int parts_id);
};

extern unsigned char **DAT_00432c40[];
extern signed char DAT_004b0ad0[] __attribute__((section(".sdata")));

int Obstruct_check(classWORK_CORE *pWork, float *pos0, float *pos1, unsigned int opt_flag);

int classLOCKON_MAN::sight_obstruct_check(classOBJ_MODEL *pObj, float *null_pos, classOBJ_MODEL *pTarget, int parts_id)
{
    int jnt = (parts_id >= 0) ? DAT_00432c40[pTarget->mRes_group][pTarget->mRes_id][DAT_004b0ad0[parts_id]] : 0;

    return Obstruct_check((classWORK_CORE *)pObj, pTarget->mpWmat[jnt][3], null_pos, 261);
}

#endif
