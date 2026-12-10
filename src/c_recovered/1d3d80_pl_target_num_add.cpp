struct TGT {
    char pad[0x1b7];
    signed char f1b7;
    char pad2[6];
    signed char f1be;
    signed char pad3;
    signed char f1c0;
};

class classENEMY_MAN {
public:
    void pl_target_num_add(int add_num);
};

void classENEMY_MAN::pl_target_num_add(int add_num)
{
    TGT* t = (TGT*)this;
    t->f1b7 += (char)add_num;
    if (t->f1b7 < 0) {
        t->f1b7 = 0;
    }
    if (t->f1b7 < t->f1c0) {
        t->f1be = t->f1c0 - t->f1b7;
    }
    else {
        t->f1be = 0;
    }
    return;
}
