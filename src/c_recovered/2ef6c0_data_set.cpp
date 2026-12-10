class classOM_COLOR {
public:
    int data_set(unsigned char* pBuf, unsigned int bank, unsigned char set_no);
};

int classOM_COLOR::data_set(unsigned char* pBuf, unsigned int bank, unsigned char set_no)
{
    unsigned int off = bank << 2;
    *(void **)(off + (unsigned int)this + 8) = pBuf;
    if (pBuf == (void *)0x0) {
        return 0;
    }
    else {
        *(unsigned char *)((int)this + bank) = set_no;
        return 1;
    }
}
