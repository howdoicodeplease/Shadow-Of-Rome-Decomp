#ifndef RECOVERED_C_EM_CTRLCODE_MODEL_WORK_SET_CPP
#define RECOVERED_C_EM_CTRLCODE_MODEL_WORK_SET_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::model_work_set at
// 0x22dd60, 204 bytes.  Allocates a classOBJ_MODEL through the WORK_MAN at
// 0x4e69e0 using the core group/id/type/kind bytes (+1..+4), copies
// free0..free3 (+8..+0xb) into the object's +0x18..+0x1b, calls
// 0x16e8e0(WORK_MAN, pObj, pTbl), and for object type 1 or 2 stores
// pTbl->ctrl_type (+0x1c) as a byte at +0x10 and pTbl->ctrl_attr (+0x20) at
// +0x710.
//
// The type test is `switch (m1) { case 1: case 2: ... }`: MWCC probes 2 then
// 1 and branches both to the shared body (`beq`/`beq` + `b`), whereas the
// equivalent `m1 == 2 || m1 == 1` short-circuits with a `bne` and loses the
// closing branch.  The WORK_MAN must be passed as the symbol pointer (not an
// unsigned int cast) so the address is rematerialised per call instead of
// being cached in an extra saved register.

struct WORK_INIT_TBL {
    signed char be_flag;
    unsigned char group;
    unsigned char id;
    unsigned char type;
    unsigned char kind;
    unsigned char set_no;
    char reserved[2];
    signed char free0;
    signed char free1;
    signed char free2;
    signed char free3;
    float pos_x;
    float pos_y;
    char pad[0x1c - 0x14];
};

struct EMC_WORK_INIT_TBL {
    WORK_INIT_TBL core;
    int ctrl_type;
    int ctrl_attr;
};

class classOBJ_MODEL {
public:
    char pad0[0x18];
    signed char m18;
    signed char m19;
    signed char m1a;
    signed char m1b;
};

class classEM_CTRLCODE {
public:
    classOBJ_MODEL *model_work_set(EMC_WORK_INIT_TBL *pTbl);
};

extern unsigned char DAT_004e69e0[];
extern "C" void *ext_0016f040(void *, int, int, int, int);
extern "C" void ext_0016e8e0(void *, void *, void *);

classOBJ_MODEL *classEM_CTRLCODE::model_work_set(EMC_WORK_INIT_TBL *pTbl)
{
    classOBJ_MODEL *pObj = (classOBJ_MODEL *)ext_0016f040(
        DAT_004e69e0, pTbl->core.group, pTbl->core.id, pTbl->core.type,
        pTbl->core.kind);
    if (pObj == 0)
        return 0;
    pObj->m18 = pTbl->core.free0;
    pObj->m19 = pTbl->core.free1;
    pObj->m1a = pTbl->core.free2;
    pObj->m1b = pTbl->core.free3;
    ext_0016e8e0(DAT_004e69e0, pObj, pTbl);
    switch (*(unsigned char *)((char *)pObj + 1)) {
    case 1:
    case 2:
        *(unsigned char *)((char *)pObj + 0x10) = pTbl->ctrl_type;
        *(unsigned int *)((char *)pObj + 0x710) = pTbl->ctrl_attr;
        break;
    }
    return pObj;
}

#endif
