// em09_model_ctrl  0x2fff80  (108 bytes)  from em09.cpp
// em09_model_ctrl.  Only models 9 and 12 drive the part display: show it when
// the model pointer at +0x544 is non-null, hide it otherwise.
//
// The two-case switch with *stacked* labels is required.  Writing
// `case 9: case 12:` makes MWCC emit the tests in descending order (12 then 9),
// but retail tests 9 first; listing `case 12: case 9:` gives retail's ascending
// `beq 9 / beq 12` dispatch.  A plain `||` chain instead compiles to
// `beq 9` plus an inverted `bne 12` and is one branch short.

class classEMNPC_EX {
};

extern "C" void parts_disp_change__10classMODELFii(void *, int, int);

void em09_model_ctrl(classEMNPC_EX *pEm)
{
    unsigned char m2 = *(unsigned char *)((char *)pEm + 2);
    switch (m2) {
    case 12:
    case 9:
        if (*(int *)((char *)pEm + 0x544) != 0) {
            parts_disp_change__10classMODELFii((char *)pEm + 0x50, 1, 9);
        }
        else {
            parts_disp_change__10classMODELFii((char *)pEm + 0x50, 0, 9);
        }
        break;
    }
}
