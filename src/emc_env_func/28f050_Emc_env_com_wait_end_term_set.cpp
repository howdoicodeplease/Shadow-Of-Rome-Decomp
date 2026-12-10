#ifndef RECOVERED_EMC_ENV_COM_WAIT_END_TERM_SET_CPP
#define RECOVERED_EMC_ENV_COM_WAIT_END_TERM_SET_CPP

// Recovered from emc_env_func.cpp: Emc_env_com_wait_end_term_set at
// 0x28f050, 224 bytes.  Same body as Emc_env_com_action_end_term_set, but the
// type is the unsigned byte at work+1 and the value/id is the int at work+4;
// case 0 alone falls through, cases 1/2 store the value, case 3 runs
// read_reg and stores 0 / the long low half / the converted float.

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

int Emc_env_com_wait_end_term_set(classEM_CONTROLLER *pCtrl)
{
    int *work = pCtrl->mpWork;
    long ibuf;
    float fbuf;

    switch (*(unsigned char *)((char *)work + 1)) {
    case 0:
        break;
    case 1:
    case 2:
        pCtrl->mB70 = *(int *)((char *)work + 4);
        break;
    case 3:
        switch (((classEM_CTRLCODE *)pCtrl)->read_reg(
            &ibuf, &fbuf, *(int *)((char *)work + 4))) {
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
