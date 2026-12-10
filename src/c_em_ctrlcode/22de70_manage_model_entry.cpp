class classWORK_CORE;
class classEM_CTRLCODE {
public:
    unsigned char pad[0x5dc];
    int mNum;
    classWORK_CORE** mpTable;
    classWORK_CORE** manage_model_entry(int i, classWORK_CORE* work);
};

classWORK_CORE** classEM_CTRLCODE::manage_model_entry(int i, classWORK_CORE* work)
{
    if (i < 0 || i >= mNum) {
        return 0;
    }
    classWORK_CORE** p = &mpTable[i];
    if (*p != 0) {
        return 0;
    }
    *p = work;
    return &mpTable[i];
}
