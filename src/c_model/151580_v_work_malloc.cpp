// Recovered from c_model.cpp: v_work_malloc at 0x151580, 440 bytes.
// group2: classMODEL::v_work_malloc (do-while loops, pOfs reused for jnt header)

// classMODEL::v_work_malloc at 0x151580, 440 bytes.

#ifndef RECOVERED_V_WORK_MALLOC_CPP
#define RECOVERED_V_WORK_MALLOC_CPP

class QWORD;
struct MOD_SHAPE;

struct MOD_JNT {
    unsigned int mParent_ofs;           // +0x0
    unsigned int mInfo_ofs;             // +0x4
    unsigned int mOffset_ofs;           // +0x8
    unsigned int mNum;                  // +0xc
};

struct MOD_SHAPE_INFO {
    unsigned char _pad_0[0x18];
    MOD_SHAPE *mpShape;                 // +0x18
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[2];
    short m2;                           // +0x02
    unsigned char _pad_4[8];
    MOD_JNT *mpJnt;                     // +0x0c
    unsigned char _pad_10[0x30 - 0x10];
    MOD_SHAPE_INFO *mpShape_info;       // +0x30
    unsigned char _pad_34[0x50 - 0x34];
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x8c];
    unsigned int *mpShape_ofs;          // +0x8c
    unsigned char _pad_90[0x180 - 0x90];
};

class classMODEL {
public:
    unsigned int mAttribute;            // +0x0
    unsigned char _pad_4[0x68 - 4];
    unsigned short mParts_num;          // +0x68
    unsigned short mJnt_num;            // +0x6a
    void *mpJnt_parent;                 // +0x6c
    void *mpJnt_info;                   // +0x70
    void *mpJnt_offset;                 // +0x74
    MOD_PARTS_TBL *mpParts_tbl;         // +0x78
    MD_PARTS_WORK *mpParts;             // +0x7c
    unsigned char *mpJnt_work;          // +0x80
    unsigned char _pad_84[0x90 - 0x84];
    unsigned char *mpWmat;              // +0x90
    unsigned char _pad_94[0x1a0 - 0x94];
    QWORD *mVu_code_tbl;                // +0x1a0
    unsigned char *v_work_malloc(unsigned char *pBuf);
    void jnt_init(void);
    unsigned char *get_parts_work(unsigned char *pBuf);
    unsigned char *get_env_work(unsigned char *pBuf);
    unsigned char *parts_status_exec(unsigned char *pBuf);
    unsigned char *tag_make(void *pBuf);
};

extern QWORD DAT_00429040;
extern char DAT_004d3b20[];
extern char Oya_null[] __attribute__((section(".sdata")));

unsigned char *classMODEL::v_work_malloc(unsigned char *pBuf)
{
    unsigned int *pOfs;
    int parts_no;
    int parts_num;
    int shape_num;
    MOD_SHAPE *ppShape;

    pOfs = (unsigned int *)mpParts_tbl->mpJnt;
    mVu_code_tbl = &DAT_00429040;
    if (pOfs && !(mAttribute & 0x2000)) {
        mJnt_num = pOfs[3];
        mpJnt_parent = (char *)pOfs + pOfs[0];
        mpJnt_info = (char *)pOfs + pOfs[1];
        mpJnt_offset = (char *)pOfs + pOfs[2];
    } else {
        mpParts_tbl->m2 = 1;
        mJnt_num = 1;
        mpJnt_parent = Oya_null;
        mpJnt_info = DAT_004d3b20;
        mpJnt_offset = DAT_004d3b20;
    }
    pBuf = (unsigned char *)(((unsigned int)pBuf + 15) & ~15);
    mpWmat = pBuf;
    pBuf += mJnt_num * 64;
    mpJnt_work = pBuf;
    pBuf += mJnt_num * 224;
    jnt_init();
    pBuf = (unsigned char *)(((unsigned int)pBuf + 15) & ~15);
    mpParts = (MD_PARTS_WORK *)pBuf;
    parts_num = mParts_num;
    pOfs = (unsigned int *)(pBuf + parts_num * sizeof(MD_PARTS_WORK) + 32);
    parts_no = 0;
    do {
        ppShape = mpParts_tbl[parts_no].mpShape_info->mpShape;
        if (ppShape) {
            mpParts[parts_no].mpShape_ofs = pOfs;
            shape_num = ((int *)ppShape)[-2];
            do {
                *pOfs = 0;
                shape_num--;
                pOfs++;
            } while (shape_num > 0);
        }
        parts_no++;
    } while (parts_no < parts_num);
    pBuf = get_parts_work((unsigned char *)(((unsigned int)pOfs + 15) & ~15));
    pBuf = get_env_work((unsigned char *)(((unsigned int)pBuf + 15) & ~15));
    pBuf = parts_status_exec(pBuf);
    return tag_make(pBuf);
}

#endif
