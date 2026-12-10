struct COMBO_TAIL {
    char pad[0x64c];
    signed char field64c;
    signed char pad2;
    signed char field64e;
};

class classCHARACTER {
public:
    void com_attack_combo_check();
};

void classCHARACTER::com_attack_combo_check()
{
    unsigned int* self = (unsigned int*)this;
    COMBO_TAIL* hdr = (COMBO_TAIL*)self;

    if ((*(unsigned long *)(((char*)self + 0x28)) & 0x40000000) == 0) {
        if (hdr->field64e != 0) {
            hdr->field64e = hdr->field64e - 1;
        }
        else {
            hdr->field64c = -1;
        }
    }
    return;
}
