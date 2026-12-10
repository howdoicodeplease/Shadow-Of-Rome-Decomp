#ifndef RECOVERED_EMC_ENV_COM_ACTION_END_TERM_SET_CPP
#define RECOVERED_EMC_ENV_COM_ACTION_END_TERM_SET_CPP

// Recovered from emc_env_func.cpp: Emc_env_com_action_end_term_set at
// 0x28e260, 224 bytes.  Reads the work pointer at controller+0xb54 and switches
// on its signed +0x48 action type.  Type 2 stores the +0x4c int into the
// controller +0xb70 short.  Type 3 calls classEM_CTRLCODE::read_reg on the
// controller with a long/float buffer and the +0x4c id, then stores 0 / the
// long buffer low half / the converted float into +0xb70 for results 0/1/2.
// Types 0/1 fall through; the outer default returns 0, every other path 1.

class classEM_CTRLCODE {
public:
    int read_reg(long *pIbuff, float *pFbuff, int id);
};

class classEM_CONTROLLER {
public:
    char pad0[0xb54];
    int *mpWork;
    char pad1[0xb70 - 0xb58];
    short mB70;
};

int Emc_env_com_action_end_term_set(classEM_CONTROLLER *pCtrl)
{
    int *work = pCtrl->mpWork;
    long ibuf;
    float fbuf;

    switch (*(signed char *)((char *)work + 0x48)) {
    case 0:
    case 1:
        break;
    case 2:
        pCtrl->mB70 = *(int *)((char *)work + 0x4c);
        break;
    case 3:
        switch (((classEM_CTRLCODE *)pCtrl)->read_reg(
            &ibuf, &fbuf, *(int *)((char *)work + 0x4c))) {
        case 0:
            pCtrl->mB70 = 0;
            break;
        case 1:
            pCtrl->mB70 = (short)ibuf;
            break;
        case 2:
            pCtrl->mB70 = (short)(int)fbuf;
            break;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

#endif
