class classPAD {
public:
    void custom_add(int no, unsigned int output, unsigned int input);
};

void classPAD::custom_add(int no, unsigned int output, unsigned int input)
{
    char* p = (char*)this + no * 0x1fc + 0x5f8;
    if (*(int *)(p + 0x100) != 0x20) {
        *(unsigned int *)(p + *(int *)(p + 0x100) * 4) = output;
        int off2 = *(int *)(p + 0x100) * 4;
        *(unsigned int *)(off2 + (int)p + 0x80) = input;
        *(int *)(p + 0x100) = *(int *)(p + 0x100) + 1;
    }
    return;
}
