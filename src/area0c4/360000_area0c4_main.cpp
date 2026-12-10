// Recovered from area0c4.cpp: area0c4_main at 0x360000, 696 bytes.
// area 0c4: npc check, two exits, fog distance by player z

// area0c4_main at 0x360000, 696 bytes.

#ifndef RECOVERED_AREA0C4_MAIN_CPP
#define RECOVERED_AREA0C4_MAIN_CPP

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

struct ACT_ATR_PARAM;

class classPLAYER {
public:
    unsigned char _pad_0[0x94];
    float m94;                      // +0x94
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char);
};

class classAREA {
public:
    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};

class classMESSAGE {
public:
    int queue(short id, unsigned char type, unsigned int flg);
};

class classCOLOSSEUM {
public:
    void battle_ctrl();
};

extern classWORK_MAN DAT_004e69e0;
extern classACT_ATR DAT_004e8080;
extern classAREA DAT_004ea0d0;
extern classMESSAGE DAT_004f0830;
extern classCOLOSSEUM DAT_0055f830;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;
extern unsigned int DAT_004ea16c;
extern float DAT_004e74ac;

signed char Get_Npc_situation(unsigned char, unsigned char, unsigned int, unsigned char);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void area0c4_main(classAREA *)
{
    classPLAYER *pPl;
    signed char npc_state;
    sceVu0FVECTOR snd_pos;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    npc_state = Get_Npc_situation(2, 53, 500, 255);
    if (npc_state == -1) {
        DAT_004ea16c |= 0x800;
        DAT_004be2f8 = 2;
        DAT_004be2f9 = 5;
        DAT_004be2fa = 3;
    }
    if (DAT_004e8080.act_atr_check(1, 5, 0, 255)) {
        if (npc_state == 1) {
            DAT_004ea0d0.area_jump_req_set(1, 194, 1, 255);
        } else {
            DAT_004f0830.queue(15, 255, 0);
        }
    }
    if (DAT_004e8080.act_atr_check(1, 5, 1, 255)) {
        if (npc_state == 1) {
            DAT_004ea0d0.area_jump_req_set(1, 194, 2, 255);
        } else {
            DAT_004f0830.queue(15, 255, 0);
        }
    }
    snd_pos[0] = -2573.0f;
    snd_pos[1] = 27.0f;
    snd_pos[2] = 264.0f;
    snd_pos[3] = 1.0f;
    se_call(0x2360c00, 3137, snd_pos, 4, 0, 0);
    if (pPl->m94 > 590.0f) {
        DAT_004e74ac = 3560.0f;
    } else if (pPl->m94 > 290.0f) {
        DAT_004e74ac = 3000.0f + 1.8666667f * (pPl->m94 - 300.0f);
    } else if (pPl->m94 > 90.0f) {
        DAT_004e74ac = 1600.0f + 7.0f * (pPl->m94 - 200.0f);
    } else {
        DAT_004e74ac = 950.0f + 6.5f * (pPl->m94 - 100.0f);
    }
    DAT_0055f830.battle_ctrl();
}

#endif
