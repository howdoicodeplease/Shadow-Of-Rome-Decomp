class classMODEL {
public:
    void parts_disp_change(int no, int ctrl);
};

void classMODEL::parts_disp_change(int no, int ctrl)
{
    unsigned int* self = (unsigned int*)this;
    if (no == 0) {
        *(unsigned int *)(((char*)self + 0x128)) &= ~(1 << ctrl);
    }
    else {
        *(unsigned int *)(((char*)self + 0x128)) |= 1 << ctrl;
    }
    return;
}
