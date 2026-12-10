// Recovered from c_mimeseq.cpp: get_eye_parts_no at 0x31b390, 208 bytes.
// big10 clean C

// Recovered from c_mimeseq.cpp: classMIMESEQ::get_eye_parts_no at 0x31b390.
// Finds the first eye part of the model (unit bit 4, no shape list) and
// returns the lowest matrix number its groups use, or 0xffffffff.

#ifndef RECOVERED_GET_EYE_PARTS_NO_CPP
#define RECOVERED_GET_EYE_PARTS_NO_CPP

struct MOD_MATRIX {
    unsigned char v[2];             // +0x00
};

struct MOD_GROUP_TBL {
    volatile unsigned short Num;    // +0x00 (reloaded every pass in retail)
    unsigned char Tex_no;           // +0x02
    unsigned char Clut_ofs;         // +0x03
    void *pVert;                    // +0x04
    void *pNorm;                    // +0x08
    void *pTex;                     // +0x0c
    MOD_MATRIX *pMat;               // +0x10
    void *pMat_w;                   // +0x14
    void **ppShape;                 // +0x18
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x18];
    unsigned char Unit_bit;         // +0x18
    unsigned char _pad_19[0x20 - 0x19];
    MOD_GROUP_TBL *pGroup_tbl;      // +0x20
    unsigned char Group_num;        // +0x24
    unsigned char _pad_25[0x50 - 0x25];
};

struct MOD_HEAD {
    unsigned short Parts_num;       // +0x00
    unsigned char _pad_2[0x10 - 0x2];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x78];
    MOD_HEAD *mpMod;                // +0x78
};

class classMIMESEQ {
public:
    unsigned char _pad_0[0x10];
    classMODEL_BASE *mpModel;       // +0x10
    unsigned int get_eye_parts_no(void);
};

unsigned int classMIMESEQ::get_eye_parts_no(void)
{
    unsigned int parts;
    unsigned int group;
    unsigned int i;
    unsigned int eye_parts_no;
    MOD_PARTS_TBL *pParts;
    MOD_GROUP_TBL *pGroup;
    MOD_MATRIX *pMat_idx;
    unsigned char idx;

    eye_parts_no = 0xffffffff;
    for (parts = 0; parts < mpModel->mpMod->Parts_num; parts++) {
        pParts = &mpModel->mpMod->Parts_tbl[parts];
        if ((pParts->Unit_bit & 4) && pParts->pGroup_tbl->ppShape == 0) {
            pGroup = pParts->pGroup_tbl;
            for (group = 0; group < pParts->Group_num; group++, pGroup++) {
                pMat_idx = pGroup->pMat;
                for (i = 0; i < pGroup->Num; i++, pMat_idx++) {
                    idx = (unsigned int)pMat_idx->v[0] >> 2;
                    if (idx < eye_parts_no) {
                        eye_parts_no = idx;
                    }
                }
            }
            break;
        }
    }
    return eye_parts_no;
}

#endif
