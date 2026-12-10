// Recovered from c_salvo_check.cpp: classSALVO_CHECK::om_trg_check at
// 0x3af760, 200 bytes. Walks the OM target list and dispatches each unflagged
// target through the callback table until one accepts it.

#ifndef RECOVERED_OM_TRG_CHECK_CPP
#define RECOVERED_OM_TRG_CHECK_CPP

class classPLAYER;
class classSALVO_CHECK {
public:
    void om_trg_check();
};
class OM_TARGET {
public:
    unsigned char m0;
};
class OM_NODE {
public:
    OM_NODE *m0;
    OM_TARGET *m4;
};
typedef int (*OM_CALLBACK)(classSALVO_CHECK *, classPLAYER *, OM_TARGET *);

extern classPLAYER *DAT_004e6e60;
extern OM_NODE *DAT_004e6a00;
extern OM_CALLBACK DAT_004b1830[];

void classSALVO_CHECK::om_trg_check()
{
    classPLAYER *pPlayer = DAT_004e6e60;
    for (OM_NODE *node = DAT_004e6a00; node != 0; ) {
        OM_TARGET *target = node->m4;
        node = node->m0;
        if ((target->m0 & 8) != 0)
            continue;
        int hit = 0;
        for (int i = 0; DAT_004b1830[i] != 0; i++) {
            hit = DAT_004b1830[i](this, pPlayer, target);
            if (hit != 0)
                break;
        }
        if (hit != 0)
            return;
    }
}

#endif
