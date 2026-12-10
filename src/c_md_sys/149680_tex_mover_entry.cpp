// Recovered from c_md_sys.cpp: tex_mover_entry at 0x149680, 308 bytes.
// big10 clean C

// Recovered from c_md_sys.cpp: classMD_SYS::tex_mover_entry at 0x149680.
// Adds a texture-mover (UV scroll) request for a model part: the sequence,
// the group of the part that uses the texture (or its first group), and
// the texture's width/height masks.

#ifndef RECOVERED_TEX_MOVER_ENTRY_CPP
#define RECOVERED_TEX_MOVER_ENTRY_CPP

struct MOD_TM_SEQ;

struct MOD_GROUP_TBL {
    unsigned short Num;             // +0x00
    unsigned char Tex_no;           // +0x02
};

struct MD_GROUP_REF {
    MOD_GROUP_TBL *pGroup_tbl;      // +0x00
    void *pGe;                      // +0x04
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x20];
    void *pGroup_tbl;               // +0x20
    unsigned char Group_num;        // +0x24
    unsigned char _pad_25[0x50 - 0x25];
};

struct MOD_HEAD {
    unsigned char _pad_0[0x10];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x14];
    MD_GROUP_REF *pGroup;           // +0x14
    unsigned char _pad_18[0x180 - 0x18];
};

struct MD_TEX_WORK {
    unsigned char _pad_0[0xb];
    unsigned char Tw;               // +0x0b
    unsigned char Th;               // +0x0c
    unsigned char _pad_d[0x18 - 0xd];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x78];
    MOD_HEAD *mpMod;                // +0x78
    MD_PARTS_WORK *mpParts;         // +0x7c
    unsigned char _pad_80[0x8c - 0x80];
    MD_TEX_WORK *mpTex;             // +0x8c
};

struct TEX_MOVER {
    unsigned char Flag;             // +0x00
    unsigned char Count;            // +0x01
    unsigned char Tm_num;           // +0x02
    unsigned char Seq_no;           // +0x03
    MOD_TM_SEQ *pTm_seq;            // +0x04
    classMODEL_BASE *pModel;        // +0x08
    MD_GROUP_REF *pGroup;           // +0x0c
    void *pGroup_tbl;               // +0x10
    int U;                          // +0x14
    int V;                          // +0x18
    unsigned short Umask;           // +0x1c
    unsigned short Vmask;           // +0x1e
};

class classMD_SYS {
public:
    unsigned char _pad_0[0x10494];
    unsigned char mTm_num;          // +0x10494
    unsigned char _pad_10495[3];
    TEX_MOVER mTm[1];               // +0x10498
    void tex_mover_entry(unsigned int Parts_no, unsigned int Tex_no, unsigned int Tm_num,
                         MOD_TM_SEQ *pTm_seq, classMODEL_BASE *pModel);
};

void classMD_SYS::tex_mover_entry(unsigned int Parts_no, unsigned int Tex_no, unsigned int Tm_num,
                                  MOD_TM_SEQ *pTm_seq, classMODEL_BASE *pModel)
{
    TEX_MOVER *pTml;
    int group_no;
    int group_num;
    MD_GROUP_REF *pGroup;

    pTml = &mTm[mTm_num];
    group_no = 0;
    group_num = pModel->mpMod->Parts_tbl[Parts_no].Group_num;
    pGroup = ((MD_PARTS_WORK *)((char *)pModel->mpParts + Parts_no * sizeof(MD_PARTS_WORK)))->pGroup;
    do {
        if (pGroup->pGroup_tbl->Tex_no == Tex_no) {
            pTml->pGroup = pGroup;
            break;
        }
        group_no++;
        pGroup++;
    } while (group_no < group_num);
    if (pTml->pGroup == 0) {
        pTml->pGroup = pModel->mpParts[Parts_no].pGroup;
    }
    pTml->Flag = 1;
    pTml->Count = 0;
    pTml->Tm_num = Tm_num;
    pTml->pTm_seq = pTm_seq;
    pTml->Seq_no = 0;
    pTml->pModel = pModel;
    pTml->U = 0;
    pTml->V = 0;
    pTml->Umask = (16 << ((MD_TEX_WORK *)((char *)pModel->mpTex + Tex_no * sizeof(MD_TEX_WORK)))->Tw) - 1;
    pTml->Vmask = (16 << ((MD_TEX_WORK *)((char *)pModel->mpTex + Tex_no * sizeof(MD_TEX_WORK)))->Th) - 1;
    pTml->pGroup_tbl = pModel->mpMod->Parts_tbl[Parts_no].pGroup_tbl;
    mTm_num++;
}

#endif
