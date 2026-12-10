struct ADJ_SCR_WORK {
    unsigned char pad[0x1c];
    void* mpInfo;
};

class classADJ_SCR {
public:
    unsigned char pad[0x18];
    int mNum;
    unsigned char* mpData;
    void* adj_info_get(int i);
};

void* classADJ_SCR::adj_info_get(int i)
{
    ADJ_SCR_WORK* p = (ADJ_SCR_WORK *)(mpData + i * 80);
    if (mpData == 0) {
        return 0;
    }
    if (i >= mNum) {
        return 0;
    }
    return p->mpInfo;
}
