#pragma opt_strength_reduction off
struct MD_PARTS_WORK {
    char pad0[2];
    unsigned char Vu_type;
    char pad1[384 - 3];
};

class classMODEL_BASE {
public:
    char pad0[0x68];
    unsigned short mParts_num;
    char pad1[0x7c - 0x6a];
    MD_PARTS_WORK* mpParts;
    void set_parts_all_vu_type(unsigned int code);
};

void classMODEL_BASE::set_parts_all_vu_type(unsigned int code)
{
    for (int parts_no = mParts_num - 1; parts_no >= 0; parts_no--) {
        mpParts[parts_no].Vu_type = (unsigned char)code;
    }
}
