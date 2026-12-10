#ifndef RECOVERED_C_EFC03_EFC_SET_GENERATOR_SUB_MOVE_CPP
#define RECOVERED_C_EFC03_EFC_SET_GENERATOR_SUB_MOVE_CPP

// Recovered from c_efc03.cpp:
// classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_move at 0x1780f0,
// 136 bytes.  Unless the common move helper returns 0 (then the +0x10
// word gets bit 0x8000), adds the +0xac delta to the +0x24 short, raises
// the +0x10 flag when the result is not positive, stores it, then adds the
// +0x9e delta to the +0x26 short and keeps it masked to 12 bits.  The
// 12-bit store needs the (unsigned short) cast before the & 0xfff to
// reproduce retail's andi 0xffff + andi 0xfff pair.

class classEFC_SET_GENERATOR_SUB {
public:
    char pad0[0x10];
    unsigned short m10;
    char pad1[0x24 - 0x12];
    short m24;
    short m26;
    char pad2[0x9e - 0x28];
    short m9E;
    char pad3[0xac - 0xa0];
    short mAC;

    unsigned int efc_set_generator_sub_move_common();
    void efc_set_generator_sub_move();
};

void classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_move()
{
    int temp;
    if (efc_set_generator_sub_move_common() == 0) {
        m10 |= 0x8000;
        return;
    }
    temp = m24 + mAC;
    if (temp <= 0) {
        m10 |= 0x8000;
        return;
    }
    m24 = temp;
    temp = m26 + m9E;
    m26 = (unsigned short)temp & 0xfff;
}

#endif
