// em01_model_ctrl  0x1a8e30  (204 bytes)  from em01.cpp
// classEMNPC_EX::em01_model_ctrl.  Models 1/11 drive part 10 from the model
// pointer at +0x534; models 4/10/14 drive part 9 from +0x544.
//
// The switch case order is the whole shape: MWCC emits the case groups in
// reverse source order and the stacked labels within a group in reverse
// label order.  Listing `case 1: case 11:` then `case 4: case 10: case 14:`
// therefore emits retail's descending chain 14, 10, 4, 11, 1.  Ascending
// groups (the natural source order) produce a different constant schedule
// and an 11-word miss.

class classEMNPC_EX {
};

extern "C" void parts_disp_change__10classMODELFii(void *, int, int);

void em01_model_ctrl(classEMNPC_EX *pEm)
{
    switch (*(unsigned char *)((char *)pEm + 2)) {
    case 1:
    case 11:
        if (*(int *)((char *)pEm + 0x534) != 0) {
            parts_disp_change__10classMODELFii((char *)pEm + 0x50, 1, 10);
        }
        else {
            parts_disp_change__10classMODELFii((char *)pEm + 0x50, 0, 10);
        }
        break;
    case 4:
    case 10:
    case 14:
        if (*(int *)((char *)pEm + 0x544) != 0) {
            parts_disp_change__10classMODELFii((char *)pEm + 0x50, 1, 9);
        }
        else {
            parts_disp_change__10classMODELFii((char *)pEm + 0x50, 0, 9);
        }
        break;
    }
}
