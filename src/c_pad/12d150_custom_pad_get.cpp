struct PAD_CUSTOM_INFO {
    unsigned int key[32];
    unsigned int value[32];
    int num;
};

class classPAD {
public:
    unsigned int custom_pad_get(int no, unsigned int key);
};

unsigned int classPAD::custom_pad_get(int no, unsigned int key)
{
    PAD_CUSTOM_INFO* pCustom_info =
        (PAD_CUSTOM_INFO *)((char*)this + no * 508 + 0x5f8);
    unsigned int ret = 0;
    for (int i = 0; i < pCustom_info->num; i++) {
        if (pCustom_info->key[i] == key) {
            ret = pCustom_info->value[i];
            break;
        }
    }
    return ret;
}
