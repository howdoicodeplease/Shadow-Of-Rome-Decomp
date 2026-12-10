// Recovered from area0e7.cpp: Roman_Soldier_Rumor_voice_control at 0x3be580, 1060 bytes.
// soldier rumour voices for area 0e7

// Recovered from area0e7.cpp: Roman_Soldier_Rumor_voice_control at 0x3be580, 1060 bytes.
// Plays the Roman soldiers' rumour conversation in area 0e7 as five lines
// shared between three soldiers: each line shows its message, starts the
// voice at the speaker and keeps it updated until its timer runs out.
// flag 0 stops all five voices; flag 1 restarts from the first line.

#ifndef RECOVERED_ROMAN_SOLDIER_RUMOR_VOICE_CONTROL_CPP
#define RECOVERED_ROMAN_SOLDIER_RUMOR_VOICE_CONTROL_CPP

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

class classMESSAGE {
public:
    int queue(short no, unsigned char pri, unsigned int flag);
};

extern classMESSAGE DAT_004f0830;

classEMNPC_CORE *Ckp_get_work(unsigned char kind, unsigned char grp, unsigned char no);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);
void Se_kill(unsigned int G_I_T_R, unsigned int dis_id);

// The original keeps these as statics of the function.
extern unsigned char rno __attribute__((section(".sdata")));
extern unsigned short voice_timer __attribute__((section(".sdata")));

void Roman_Soldier_Rumor_voice_control(unsigned char flag)
{
    classEMNPC_CORE *pEm0;
    classEMNPC_CORE *pEm1;
    classEMNPC_CORE *pEm2;

    if (flag == 0) {
        Se_kill(0x1050f00, 3696);
        Se_kill(0x2050f00, 3697);
        Se_kill(0x3050f00, 3698);
        Se_kill(0x4050f00, 3699);
        Se_kill(0x5050f00, 3700);
        return;
    }
    pEm0 = Ckp_get_work(2, 9, 1);
    pEm1 = Ckp_get_work(2, 9, 4);
    pEm2 = Ckp_get_work(2, 9, 3);
    if ((pEm0 == 0) | (pEm1 == 0) | (pEm2 == 0)) {
        return;
    }
    if (flag == 1) {
        rno = 0;
    }
    switch (rno) {
    case 0:
        DAT_004f0830.queue(30, 255, 0);
        se_call(0x1050f00, 3696, pEm0->mPos, 0, 0, 0);
        voice_timer = 218;
        rno++;
        break;
    case 1:
        voice_timer--;
        se_call(0x1050f00, 3696, pEm0->mPos, 4, 0, 0);
        if (voice_timer == 0) {
            rno++;
        }
        break;
    case 2:
        DAT_004f0830.queue(31, 255, 0);
        se_call(0x2050f00, 3697, pEm1->mPos, 0, 0, 0);
        voice_timer = 230;
        rno++;
        break;
    case 3:
        voice_timer--;
        se_call(0x2050f00, 3697, pEm1->mPos, 4, 0, 0);
        if (voice_timer == 0) {
            rno++;
        }
        break;
    case 4:
        DAT_004f0830.queue(32, 255, 0);
        se_call(0x3050f00, 3698, pEm2->mPos, 0, 0, 0);
        voice_timer = 266;
        rno++;
        break;
    case 5:
        voice_timer--;
        se_call(0x3050f00, 3698, pEm2->mPos, 4, 0, 0);
        if (voice_timer == 0) {
            rno++;
        }
        break;
    case 6:
        DAT_004f0830.queue(33, 255, 0);
        se_call(0x4050f00, 3699, pEm1->mPos, 0, 0, 0);
        voice_timer = 284;
        rno++;
        break;
    case 7:
        voice_timer--;
        se_call(0x4050f00, 3699, pEm1->mPos, 4, 0, 0);
        if (voice_timer == 0) {
            rno++;
        }
        break;
    case 8:
        DAT_004f0830.queue(34, 255, 0);
        se_call(0x5050f00, 3700, pEm2->mPos, 0, 0, 0);
        voice_timer = 410;
        rno++;
        break;
    case 9:
        voice_timer--;
        se_call(0x5050f00, 3700, pEm2->mPos, 4, 0, 0);
        if (voice_timer == 0) {
            rno++;
        }
        break;
    }
}

#endif
