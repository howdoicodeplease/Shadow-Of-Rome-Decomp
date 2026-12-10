class classEMNPC_CORE;

class IFace {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(void*);
};

void emf8_move(classEMNPC_CORE* pEm)
{
    void* object = *(void **)(((char*)pEm + 0x218));
    ((IFace*)object)->v4((char*)pEm + 0x90);
    return;
}
