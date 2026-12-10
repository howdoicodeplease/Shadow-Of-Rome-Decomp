// Recovered from c_md_sys.cpp: clut_change_entry at 0x1498f0, 232 bytes.
// big10 clean C

// Recovered from c_md_sys.cpp: classMD_SYS::clut_change_entry at 0x1498f0.
// Adds a CLUT change request for a model part: texture, start number and
// wait, and the group environment whose group uses that texture.

#ifndef RECOVERED_CLUT_CHANGE_ENTRY_CPP
#define RECOVERED_CLUT_CHANGE_ENTRY_CPP

class classMODEL_BASE;
struct MD_OBJ_GROUP_ENV;

struct MOD_GROUP_TBL {
    unsigned short Num;             // +0x00
    unsigned char Tex_no;           // +0x02
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x20];
    MOD_GROUP_TBL *pGroup_tbl;      // +0x20
    unsigned char _pad_24[0x50 - 0x24];
};

struct MOD_HEAD {
    unsigned char _pad_0[0x10];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

struct MD_PARTS_WORK {
    unsigned char _pad_0;
    unsigned char Group_num;        // +0x01
    unsigned char _pad_2[0xc - 0x2];
    MD_OBJ_GROUP_ENV **ppGe;        // +0x0c
    unsigned char _pad_10[0x180 - 0x10];
};

struct MD_TEX_WORK {
    unsigned char _pad_0[0xd];
    unsigned char Clut_num;         // +0x0d
    unsigned char _pad_e[0x18 - 0xe];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x78];
    MOD_HEAD *mpMod;                // +0x78
    MD_PARTS_WORK *mpParts;         // +0x7c
    unsigned char _pad_80[0x8c - 0x80];
    MD_TEX_WORK *mpTex;             // +0x8c
};

struct CLUT_CHG {
    unsigned char Flag;             // +0x00
    unsigned char Tex_no;           // +0x01
    unsigned char Start_no;         // +0x02
    unsigned char Num;              // +0x03
    unsigned short Wait;            // +0x04
    unsigned short Count;           // +0x06
    classMODEL_BASE *pModel;        // +0x08
    MD_OBJ_GROUP_ENV *pGe;          // +0x0c
};

class classMD_SYS {
public:
    unsigned char _pad_0[0x10090];
    unsigned char mCct_num;         // +0x10090
    unsigned char _pad_10091[3];
    CLUT_CHG mCct[1];               // +0x10094
    void clut_change_entry(unsigned int Parts_no, unsigned int Tex_no, unsigned int Start_no,
                           unsigned int Wait, classMODEL_BASE *pModel);
};

void classMD_SYS::clut_change_entry(unsigned int Parts_no, unsigned int Tex_no, unsigned int Start_no,
                                    unsigned int Wait, classMODEL_BASE *pModel)
{
    MD_PARTS_WORK *pParts;
    MD_OBJ_GROUP_ENV **ppGe;
    MOD_GROUP_TBL *pGroup_tbl;
    CLUT_CHG *pCct;
    int i;

    pCct = &mCct[mCct_num];
    pCct->Flag = 1;
    pCct->Tex_no = Tex_no;
    pCct->Start_no = Start_no;
    pCct->Wait = Wait;
    pCct->Count = Wait;
    pCct->pModel = pModel;
    pCct->Num = ((MD_TEX_WORK *)((char *)pModel->mpTex + Tex_no * sizeof(MD_TEX_WORK)))->Clut_num;
    pGroup_tbl = pModel->mpMod->Parts_tbl[Parts_no].pGroup_tbl;
    pParts = &pModel->mpParts[Parts_no];
    ppGe = pParts->ppGe;
    for (i = 0; i < pParts->Group_num; i++, ppGe++) {
        if (pGroup_tbl->Tex_no == Tex_no) {
            pCct->pGe = *ppGe;
            break;
        }
    }
    mCct_num++;
}

#endif
