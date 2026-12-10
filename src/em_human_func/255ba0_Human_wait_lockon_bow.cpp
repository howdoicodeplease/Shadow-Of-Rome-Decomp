#ifndef RECOVERED_C_EM_HUMAN_FUNC_HUMAN_WAIT_LOCKON_BOW_CPP
#define RECOVERED_C_EM_HUMAN_FUNC_HUMAN_WAIT_LOCKON_BOW_CPP

// Recovered from em_human_func.cpp: Human_wait_lockon_bow at 0x255ba0,
// 112 bytes.  Asks the controller for the target position; when
// com_task_dst_pos_calc returns 1 it sets pEm->m4f5, computes the direction
// to the target with Dir_get(pEm->m90, pEm->m98, tg_pos[0], tg_pos[2]) and
// turns pEm->mB2 toward it with Dir_move(..., 128).
//
// The guard must be `switch (com_task_dst_pos_calc(tg_pos)) { case 1: ... }`:
// the equivalent `if (... != 1) return;` makes MWCC fall through into the
// body with `bne` to the epilogue, while the switch emits retail's
// `beq v0,v1,body; b epilogue` layout and the same body schedule.

class classEM_CONTROLLER {
public:
    int com_task_dst_pos_calc(float *dst_pos);
};

class classEMNPC_EX {
public:
    char pad0[0x90];
    float m90;
    float m94;
    float m98;
    char pad1[0xb2 - 0x9c];
    short mB2;
    char pad2[0x4f5 - 0xb4];
    unsigned char m4f5;
};

extern signed short Dir_get(float Pos_x, float Pos_z, float Tgt_x,
                            float Tgt_z);
extern int Dir_move(short *pDir, short tgt_dir, short add_dir);

void Human_wait_lockon_bow(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    float tg_pos[4];
    int tdir;
    switch (pCtrl->com_task_dst_pos_calc(tg_pos)) {
    case 1:
        pEm->m4f5 = 1;
        tdir = Dir_get(pEm->m90, pEm->m98, tg_pos[0], tg_pos[2]);
        Dir_move(&pEm->mB2, (short)tdir, 128);
        break;
    }
}

#endif
