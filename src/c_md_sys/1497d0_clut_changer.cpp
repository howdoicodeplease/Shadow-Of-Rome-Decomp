// Recovered from c_md_sys.cpp: clut_changer at 0x1497d0, 280 bytes.
// exact; Wait_timer > Wait

#ifndef RECOVERED_CLUT_CHANGER_CPP
#define RECOVERED_CLUT_CHANGER_CPP

// classMD_SYS::clut_changer (0x1497d0): steps the CLUT animation of every
// active entry and writes the new CLUT into the group's TEX0.

class classTEX_HANDLE {
public:
    unsigned long get_tex0(unsigned int, unsigned int);
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x8c];
    classTEX_HANDLE *mphTex;            // +0x8c
};

class MD_OBJ_GROUP_ENV {
public:
    unsigned char _pad_0[0x10];
    unsigned long Tex0;                 // +0x10
};

class CLUT_CHG {
public:
    unsigned char Be_flg;
    unsigned char Tex_no;
    unsigned char Clut_no;
    unsigned char Clut_num;
    unsigned short Wait;
    unsigned short Wait_timer;
    classMODEL_BASE *pModel;
    MD_OBJ_GROUP_ENV *pGe;
};

class classMD_SYS {
public:
    unsigned char _pad_0[0x10090];
    unsigned char mClut_chg_num;        // +0x10090
    unsigned char _pad_10091[3];
    CLUT_CHG mClut_chg[1];              // +0x10094

    void clut_changer();
};

extern unsigned int DAT_004ea170;

void classMD_SYS::clut_changer()
{
    CLUT_CHG *pCct;
    int Num;
    unsigned long Tmp;

    Num = mClut_chg_num;
    if (Num && !(DAT_004ea170 & 0x10000000)) {
        for (pCct = mClut_chg; Num > 0; pCct++) {
            if (pCct->Be_flg) {
                pCct->Wait_timer++;
                if (pCct->Wait_timer > pCct->Wait) {
                    pCct->Wait_timer = 0;
                    pCct->Clut_no++;
                    if (pCct->Clut_no >= pCct->Clut_num)
                        pCct->Clut_no = 0;
                    Tmp = pCct->pGe->Tex0 & 0x1fffffffffUL;
                    pCct->pGe->Tex0 = Tmp | pCct->pModel->mphTex->get_tex0(pCct->Tex_no, pCct->Clut_no);
                }
                Num--;
            }
        }
    }
}

#endif
