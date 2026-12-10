// Recovered from c_md_sys.cpp: tex_mover at 0x1494b0, 452 bytes.
// inline_miner clean C

#ifndef RECOVERED_TEX_MOVER_CPP
#define RECOVERED_TEX_MOVER_CPP

// classMD_SYS::tex_mover (0x1494b0): runs the texture movers (UV scroll).
// Each live mover adds its sequence step's du/dv to U/V (wrapped by the
// texture masks), pushes the offsets to the model, and after the step's
// time moves on: loop, jump or end.

struct MOD_GROUP_TBL;

struct MOD_TM_SEQ {
    short Du;                       // +0x00
    short Dv;                       // +0x02
    unsigned short Time;            // +0x04
    unsigned char Type;             // +0x06
    unsigned char Next;             // +0x07
};

class classMODEL_BASE {
public:
    void tex_move(MOD_GROUP_TBL *pGroup_tbl, MOD_GROUP_TBL *pGroup_tbl_o, int ofs_u, int ofs_v);
};

struct TEX_MOVE_LIST {
    unsigned char Flag;             // +0x00
    unsigned char Count;            // +0x01
    unsigned char Tm_num;           // +0x02
    unsigned char Seq_no;           // +0x03
    MOD_TM_SEQ *pTm_seq;            // +0x04
    classMODEL_BASE *pModel;        // +0x08
    MOD_GROUP_TBL **pGroup;         // +0x0c
    MOD_GROUP_TBL *pGroup_tbl;      // +0x10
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
    TEX_MOVE_LIST mTm[1];           // +0x10498
    void tex_mover(void);
};

extern unsigned int DAT_004ea170;
extern unsigned char DAT_004ea14a;

void classMD_SYS::tex_mover(void)
{
    TEX_MOVE_LIST *pTml;
    MOD_TM_SEQ *pTms;
    int Num;

    Num = mTm_num;
    if (Num == 0) {
        return;
    }
    for (pTml = mTm; Num > 0; pTml++) {
        if (pTml->Flag == 0) {
            continue;
        }
        pTms = pTml->pTm_seq + pTml->Count;
        if (!(DAT_004ea170 & 0x10000000) && pTml->Seq_no == 0) {
            pTml->U = pTml->Umask & (pTml->U + pTms->Du);
            pTml->V = pTml->Vmask & (pTml->V + pTms->Dv);
        }
        pTml->pModel->tex_move(pTml->pGroup[DAT_004ea14a], pTml->pGroup_tbl, pTml->U, pTml->V);
        if (!(DAT_004ea170 & 0x10000000)) {
            pTml->Seq_no++;
            if (pTml->Seq_no > pTms->Time) {
                switch (pTms->Type) {
                case 0:
                    pTml->Count++;
                    if (pTml->Count >= pTml->Tm_num) {
                        pTml->Count = 0;
                    }
                    break;
                case 1:
                    pTml->Count = pTms->Next;
                    break;
                case 2:
                    mTm_num--;
                    pTml->Flag = 0;
                    break;
                }
                pTml->Seq_no = 0;
            }
        }
        Num--;
    }
}

#endif
