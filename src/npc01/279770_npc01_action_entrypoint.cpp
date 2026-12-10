// Recovered from npc01.cpp: npc01_action_entrypoint at 0x279770, 292 bytes.
// group3 clean C

#ifndef RECOVERED_NPC01_ACTION_ENTRYPOINT_CPP
#define RECOVERED_NPC01_ACTION_ENTRYPOINT_CPP

class classEM_CONTROLLER;

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0x3a6 - 0xa0];
    short mSecall_check;           // +0x3a6
};

typedef void (*NPC_ACTION_FUNC)(classEMNPC_EX *, classEM_CONTROLLER *, int);

extern NPC_ACTION_FUNC DAT_00459600[];
extern float DAT_004c8b40[];

extern "C" void Se_kill(unsigned int, classEMNPC_EX *);
extern "C" float Fpu_distance(float *, float *);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);

void npc01_action_entrypoint(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl, int id)
{
    float distance;

    DAT_00459600[id](pNpc, pCtrl, id);
    if (id <= 2) {
        if (pNpc->mSecall_check & 0x4000) {
            Se_kill(0x5100600, pNpc);
        } else {
            distance = Fpu_distance(DAT_004c8b40, pNpc->mPos);
            if (distance < 500.0f) {
                if ((unsigned char)pNpc->mSecall_check) {
                    se_call(0x5100600, pNpc, pNpc->mPos, 4, 0, 0);
                    pNpc->mSecall_check--;
                } else {
                    se_call(0x5100600, pNpc, pNpc->mPos, 0, 0, 0);
                    pNpc->mSecall_check |= 0x3c;
                }
            } else {
                Se_kill(0x5100600, pNpc);
                pNpc->mSecall_check &= 0xff00;
            }
        }
    }
}

#endif
