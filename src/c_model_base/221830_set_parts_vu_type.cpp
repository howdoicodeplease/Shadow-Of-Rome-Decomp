class classMODEL_BASE {
public:
    void set_parts_vu_type(unsigned int no, unsigned int type);
};

void classMODEL_BASE::set_parts_vu_type(unsigned int no, unsigned int type)
{
    struct PART {
        unsigned char pad0[2];
        unsigned char vu_type;
        unsigned char pad1[381];
    };
    PART* parts = (PART *)*(int *)((char*)this + 0x7c);
    parts[no].vu_type = (unsigned char)type;
}
