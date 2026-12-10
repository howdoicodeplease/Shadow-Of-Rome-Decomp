// Recovered from c_mimeseq.cpp: init at 0x31c4a0, 356 bytes.
// small thread clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classMIMESEQ::init  0x31c4a0  (356 bytes)  from c_mimeseq.cpp
// Resets the sequencer and binds it to a model and an FCE file. When the
// file has the "FCE" magic it switches to mime mode, finds the first part
// whose group table carries shapes and has the mime unit bit (4), looks up
// the eye part, and becomes active; then it sizes the sequence and seeks to
// frame 0.

struct MOD_SHAPE;

struct MOD_GROUP_TBL {
    unsigned short Num;             // +0x00
    unsigned char Tex_no;           // +0x02
    unsigned char Clut_ofs;         // +0x03
    void *pVert;                    // +0x04
    void *pNorm;                    // +0x08
    void *pTex;                     // +0x0c
    void *pMat;                     // +0x10
    void *pMat_w;                   // +0x14
    MOD_SHAPE **ppShape;            // +0x18
};

struct MOD_PARTS_TBL {
    float Culling_sphere[4];        // +0x00
    unsigned char Culling_bitmap[8]; // +0x10
    unsigned char Unit_bit;         // +0x18
    unsigned char Jnt_no;           // +0x19
    unsigned char Format_type;      // +0x1a
    unsigned char Vu_type;          // +0x1b
    unsigned int Status;            // +0x1c
    MOD_GROUP_TBL *pGroup_tbl;      // +0x20
    unsigned char _pad_24[0x50 - 0x24];
};

struct MOD_HEAD {
    unsigned short Parts_num;       // +0x00
    unsigned char _pad_2[0xe];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x78];
    MOD_HEAD *mpMod;                // +0x78
};

class classMIMESEQ {
public:
    unsigned int m0;                // +0x0
    unsigned int m4;                // +0x4
    float m8;                       // +0x8
    unsigned int mc;                // +0xc
    classMODEL_BASE *mpModel;       // +0x10
    unsigned char *mpData;          // +0x14
    unsigned int m18;               // +0x18
    unsigned char mSeq_no;          // +0x1c
    unsigned char mMode;            // +0x1d
    unsigned char _pad_1e[2];
    int mParts_no;                  // +0x20
    int mEye_no;                    // +0x24
    unsigned int mEye_flag;         // +0x28
    unsigned int mTotal_length;     // +0x2c
    unsigned char _pad_30[0x74 - 0x30];
    unsigned int mReq;              // +0x74
    unsigned int mReq_on;           // +0x78
    unsigned char mActive;          // +0x7c
    void init(void *pFile_data, classMODEL_BASE *pModel);
    int get_eye_parts_no();
    void init_length();
    void seek_frame(unsigned int frame);
};

extern char DAT_004a10f0[];

extern "C" void printf(char *, ...);

void classMIMESEQ::init(void *pFile_data, classMODEL_BASE *pModel)
{
    MOD_PARTS_TBL *pParts;
    MOD_HEAD *pMod;
    unsigned int i;

    mSeq_no = 0;
    mpModel = pModel;
    mpData = (unsigned char *)pFile_data;
    m18 = 0;
    mMode = 0;
    mParts_no = -1;
    mEye_no = -1;
    mTotal_length = 0;
    m0 = 0;
    m4 = 0;
    m8 = 1.0f;
    mc = 0;
    mReq = 0;
    mReq_on = 1;
    if (pFile_data == 0)
        return;
    if (mpData != 0) {
        if (mpData[0] == 'F' && mpData[1] == 'C' && mpData[2] == 'E') {
        mMode = 1;
        pMod = mpModel->mpMod;
        for (i = 0; i < pMod->Parts_num; i++) {
            pParts = &pMod->Parts_tbl[i];
            if (pParts->pGroup_tbl->ppShape &&
                pParts->pGroup_tbl->ppShape[-2] &&
                (pParts->Unit_bit & 4))
                break;
        }
        if (i == pMod->Parts_num)
            i = -1;
        else
            printf(DAT_004a10f0);
        mParts_no = i;
        mEye_no = get_eye_parts_no();
        }
        mActive = 1;
    }
    init_length();
    seek_frame(0);
    mEye_flag = 1;
}

#endif
