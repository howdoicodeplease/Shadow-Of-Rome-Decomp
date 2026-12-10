class classEMNPC_EX;

class IFace {
public:
    virtual void v0();
    virtual int v1(int);
};

struct EM_TAIL2 {
    unsigned char pad[22];
    signed char flag;
};

void em40_move(classEMNPC_EX* pEm)
{
    EM_TAIL2* tail = (EM_TAIL2*)((char*)pEm + 0x9a0);
    if (tail->flag != 0) {
        void* object = *(void **)(((char*)pEm + 0x21c));
        ((IFace*)object)->v1(2);
    }
    tail->flag = 0;
    return;
}
