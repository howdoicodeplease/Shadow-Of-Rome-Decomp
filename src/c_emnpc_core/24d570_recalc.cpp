extern "C" void retail_adj_scr_sub__15classEMNPC_COREFv(void*);

class classEMNPC_CORE {
public:
    void recalc();
};

struct CORE_TAIL {
    char pad[0x298];
    signed char flag;
};

void classEMNPC_CORE::recalc()
{
    CORE_TAIL* tail = (CORE_TAIL*)this;
    unsigned int present = (tail->flag != 0);
    if (present) {
        retail_adj_scr_sub__15classEMNPC_COREFv((void*)(this));
    }
    tail->flag = 0;
}
