// Recovered from c_em_controller.cpp: classEM_CONTROLLER::action_end_term_check
// at 0x234820, 144 bytes.

#ifndef RECOVERED_ACTION_END_TERM_CHECK_CPP
#define RECOVERED_ACTION_END_TERM_CHECK_CPP

class classEMC_WORK {
public:
    char pad0[0x48];
    signed char m48;
};
class classEM_CONTROLLER {
public:
    char pad0[0x698];
    signed char m698;
    char pad1[0xb54 - 0x699];
    classEMC_WORK *mB54;
    char pad2[0xb70 - 0xb58];
    short mB70;
    int action_end_term_check();
};

int classEM_CONTROLLER::action_end_term_check()
{
    switch (mB54->m48) {
    case 0:
        goto ret0;
    case 1:
        if (m698 == 0)
            goto ret0;
        return 1;
    case 2:
    case 3:
        if (mB70 <= 0)
            return 1;
        mB70--;
        goto ret0;
    default:
        return -1;
    }
ret0:
    return 0;
}

#endif
