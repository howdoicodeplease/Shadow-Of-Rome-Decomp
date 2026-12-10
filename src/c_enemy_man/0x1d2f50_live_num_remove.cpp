class classEMNPC_CORE {
public:
    char pad0[0x450];
    unsigned char kind;
    char pad1[0x7c5 - 0x451];
    signed char flag;
};

class classENEMY_MAN {
public:
    void live_num_remove(classEMNPC_CORE* pEm);
};

void classENEMY_MAN::live_num_remove(classEMNPC_CORE* pEm)
{
    unsigned int* self = (unsigned int*)this;
    unsigned int idx = pEm->kind;
    if (pEm->flag != 0) {
        unsigned int off = idx * 4;
        int* p = (int *)(off + (int)self + 0x2ec);
        if (*p != 0) {
            *p = *p - 1;
        }
        pEm->flag = 0;
    }
    return;
}
