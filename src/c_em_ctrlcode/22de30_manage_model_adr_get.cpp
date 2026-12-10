class classEM_CTRLCODE {
public:
    unsigned char pad[0x5dc];
    int mNum;
    void** mpTable;
    void* manage_model_adr_get(int i);
};

void* classEM_CTRLCODE::manage_model_adr_get(int i)
{
    if (i < 0 || i >= mNum) {
        return 0;
    }
    return mpTable[i];
}
