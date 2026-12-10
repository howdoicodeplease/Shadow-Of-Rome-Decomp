// Recovered from c_character.cpp: guard_attr_get at 0x1b7640, 592 bytes.
// group3 clean C

#ifndef RECOVERED_GUARD_ATTR_GET_CPP
#define RECOVERED_GUARD_ATTR_GET_CPP

class classCHARACTER {
public:
    char pad0[0x448];
    unsigned long m448;
    char pad1[0x4c9 - 0x450];
    signed char mGuard_type;
    char pad2[0x4e8 - 0x4ca];
    unsigned long m4e8;
    char pad3[0x51c - 0x4f0];
    classCHARACTER *mp51c;
    classCHARACTER *mp520;
    unsigned long guard_attr_get();
};

unsigned long classCHARACTER::guard_attr_get()
{
    signed char type = mGuard_type;
    classCHARACTER *p51c = mp51c;
    classCHARACTER *p520 = mp520;
    unsigned long attr;

    switch (type) {
    default:
        attr = 0x0010000000000000UL;
        break;
    case 1:
        if (p51c != 0 && !(p51c->m4e8 & 0x0200000000000000UL)) {
            if (p51c->m4e8 & 0x0008000000000000UL)
                attr = 0x0080000000000000UL;
            else
                attr = 0x0040000000000000UL;
            if (!(p51c->m4e8 & 0x0400000000000000UL))
                attr |= 0x0008000000000000UL;
        } else {
            attr = 0x0020000000000000UL;
        }
        break;
    case 2:
        if (p520 != 0) {
            if (p520->m4e8 & 0x20000000)
                attr = 0x0080000000000000UL;
            else
                attr = 0x0048000000000000UL;
        } else {
            attr = 0x0020000000000000UL;
        }
        break;
    case 3:
        attr = 0x008b000000000000UL;
        break;
    case 0x10:
    case 0x11:
    case 0x12:
        attr = 0x0020000000000000UL;
        break;
    case 0x20:
    case 0x21:
    case 0x22:
        attr = 0x0040000000000000UL;
        break;
    case 0x30:
    case 0x31:
    case 0x32:
        attr = 0x0080000000000000UL;
        break;
    }
    if (type >= 0x10) {
        if ((type & 0xf) == 1) {
            if (p51c == 0)
                mGuard_type = type & 0xf0;
        } else if ((type & 0xf) == 2) {
            if (p520 == 0)
                mGuard_type = type & 0xf0;
        }
    }
    switch (m448 & 7) {
    case 1:
        break;
    case 2:
        attr |= 0x0001000000000000UL;
        break;
    case 0:
        attr |= 0x0002000000000000UL;
        break;
    }
    return attr;
}

#endif
