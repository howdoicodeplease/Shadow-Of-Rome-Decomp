// Human_wep_action_move  0x24fad0  (100 B)  from human.cpp
// com_attack_move(npc) gate; on success frame_add_set(npc motion,0,0),
// thread_unmask(ctrl,0), return 1, else 0.  The class is classEMNPC_EX
// (13 chars); the trailing P in the symbol is the next pointer prefix.
// The inline cast form is required for retail s0/s1 allocation.
// Verified byte-exact.

#include "include/recovered_types.h"

class classEMNPC_EX;

extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);

int Human_wep_action_move(classEMNPC_EX *npc, classEM_CONTROLLER *ctrl)
{
    if (((classCHARACTER *)npc)->com_attack_move()) {
        frame_add_set__18classMOTION_SPLINEFiUi(
            ((classCHARACTER *)npc)->mpMotion_spline, 0, 0);
        ctrl->thread_unmask(0);
        return 1;
    }
    return 0;
}
