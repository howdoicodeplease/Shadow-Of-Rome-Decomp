// Recovered from c_model.cpp: set_first_trans at 0x150fe0, 336 bytes.
// group3 clean C

#ifndef RECOVERED_SET_FIRST_TRANS_CPP
#define RECOVERED_SET_FIRST_TRANS_CPP

class QWORD {
public:
    unsigned long I64[2];
};

struct MOD_HEAD {
    unsigned char _pad_0[2];
    unsigned short Jnt_num;         // +0x02
};

struct MD_OBJ_FIRST_ENV {
    QWORD Gif_tag;
    QWORD m10;
    QWORD m20;
};

struct MD_OBJ_FIRST_TRANS {
    unsigned char _pad[0xb0];
};

class classMODEL {
public:
    unsigned int mAttribute;        // +0x00
    unsigned char _pad_4[0x74];
    MOD_HEAD *mpMod;                // +0x78
    unsigned char * set_first_trans(MD_OBJ_FIRST_ENV * pFenv, unsigned int wb_id);
};

extern unsigned int DAT_004e4810;

unsigned char *classMODEL::set_first_trans(MD_OBJ_FIRST_ENV *pFenv, unsigned int wb_id)
{
    MD_OBJ_FIRST_TRANS *pFt = (MD_OBJ_FIRST_TRANS *)(pFenv + 1);
    unsigned char *pNext;

    ((MD_OBJ_FIRST_TRANS **)((char *)this + 0x168))[wb_id] = pFt;
    ((MD_OBJ_FIRST_ENV **)((char *)this + 0x180))[wb_id] = pFenv;

    unsigned long *e = (unsigned long *)pFenv;
    e[0] = 0x1000000000008002UL;
    e[1] = 0xe;
    e[2] = DAT_004e4810;
    e[3] = 0x3d;
    e[4] = 0;
    e[5] = 8;

    ((MD_OBJ_FIRST_TRANS **)((char *)this + 0x178))[wb_id] = pFt;
    ((unsigned char **)((char *)this + 0x190))[wb_id] = (unsigned char *)pFt + 0x60;
    ((unsigned char **)((char *)this + 0x188))[wb_id] = (unsigned char *)pFt + 0x20;
    ((unsigned char **)((char *)this + 0x198))[wb_id] = (unsigned char *)pFt + 0xb0;

    unsigned long *q = (unsigned long *)pFt;
    pNext = (unsigned char *)(pFt + 1) + (mpMod->Jnt_num << 6);
    q[0] = (((unsigned long)pFenv) & 0xfffffff) << 32 | 0x30000003;
    *(unsigned int *)((char *)q + 8) = 0;
    *(unsigned int *)((char *)q + 12) = 0x50000003;
    if (!(mAttribute & 0x2000)) {
        q[2] = (((unsigned long)pNext) & 0xfffffff) << 32 | (((mpMod->Jnt_num << 2) + 9) | 0x20000000UL);
    } else {
        q[2] = (((unsigned long)pNext) & 0xfffffff) << 32 | 0x20000008;
    }
    *(unsigned int *)((char *)q + 24) = 0x01000404;
    *(unsigned int *)((char *)q + 28) = 0x6c0803f8;
    *(unsigned int *)((char *)q + 0xa0) = 0;
    *(unsigned int *)((char *)q + 0xa4) = 0;
    *(unsigned int *)((char *)q + 0xa8) = 0;
    *(unsigned int *)((char *)q + 0xac) = (mpMod->Jnt_num << 18) | 0x6c000000;
    return pNext;
}

#endif
