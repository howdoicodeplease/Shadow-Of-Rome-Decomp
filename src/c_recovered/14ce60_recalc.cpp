extern "C" void retail_adj_scr_sub__11classPLAYERFv(void*);

struct PL_TAIL {
    char pad[0x298];
    signed char flag;
};

class classPLAYER {
public:
    void recalc();
};

void classPLAYER::recalc()
{
    PL_TAIL* tail = (PL_TAIL*)this;
    unsigned char present = (unsigned char)(tail->flag != 0);
    if (present) {
        retail_adj_scr_sub__11classPLAYERFv((void*)(this));
    }
    tail->flag = 0;
    return;
}
