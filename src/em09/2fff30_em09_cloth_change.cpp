// em09_cloth_change  0x2fff30  (72 bytes)  from em09.cpp
// When flag is zero, restarts the model's part display state and clears the
// cloth-change byte at 0x4d2.
//
// The test must be a single-case `switch` on flag: it emits retail's
// `beqz flag, body; b end; body:` dispatch.  An `if (flag == 0)` inverts to
// `bnez flag, end` and loses 16 bytes.

class classEMNPC_EX {
};

extern "C" void parts_disp_change__10classMODELFii(void *, int, int);

void em09_cloth_change(classEMNPC_EX *pEm, int flag)
{
    switch (flag) {
    case 0:
        parts_disp_change__10classMODELFii((void *)((char *)pEm + 0x50), 1, 8);
        *(unsigned char *)((char *)pEm + 0x4d2) = 0;
        break;
    }
}
