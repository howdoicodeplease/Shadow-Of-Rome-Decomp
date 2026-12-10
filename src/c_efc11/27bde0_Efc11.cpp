class classEFFECT;

class classEFC11 {
public:
    void efc1100_powder();
    void efc1102_powder_mark();
    void efc1103_powder_smoke_screen();
};

void Efc11(classEFFECT *pEfc)
{
    switch (*(unsigned char *)((char *)pEfc + 3)) {
    case 0:
        ((classEFC11 *)pEfc)->efc1100_powder();
        break;
    case 1:
        switch (*(unsigned char *)((char *)pEfc + 0x2c)) {
        case 0:
            *(unsigned short *)((char *)pEfc + 0x24) += 16;
            if (*(unsigned short *)((char *)pEfc + 0x24) >= 256) {
                *(unsigned short *)((char *)pEfc + 0x24) = 256;
                *(unsigned char *)((char *)pEfc + 0x2c) += 1;
            }
            break;
        case 1:
            *(unsigned short *)((char *)pEfc + 0x24) += 1;
            break;
        }
        *(unsigned short *)((char *)pEfc + 0x26) =
            *(unsigned short *)((char *)pEfc + 0x26)
            + *(unsigned short *)((char *)pEfc + 0x90);
        if (*(unsigned char *)((char *)pEfc + 0x23) < 2) {
            *(unsigned short *)((char *)pEfc + 0x10) |= 0x8000;
        }
        else {
            *(unsigned char *)((char *)pEfc + 0x23) -= 2;
        }
        break;
    case 2:
        ((classEFC11 *)pEfc)->efc1102_powder_mark();
        break;
    case 3:
        ((classEFC11 *)pEfc)->efc1103_powder_smoke_screen();
        break;
    }
}
