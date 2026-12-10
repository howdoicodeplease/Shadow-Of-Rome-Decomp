extern "C" void *memcpy(void *, const void *, unsigned int);

struct PAD_DATA {
    char pad[0x100];
};
struct PAD_CUSTOM {
    char pad[0x100];
};

class classPAD {
public:
    void pad_data_copy(PAD_DATA *pData, PAD_CUSTOM *pCustom, int index);
};

void classPAD::pad_data_copy(PAD_DATA *pData, PAD_CUSTOM *pCustom, int index)
{
    char *base = (char *)this + index * 508;
    memcpy(pData, base + 0x5c0, 36);
    memcpy(pCustom, base + 0x5e4, 20);
}
