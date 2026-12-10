class classEFFECT;

class classEFC0E {
public:
    void efc0e00_move();
    void efc0e02_move();
};

void Efc0e(classEFFECT *pEfc)
{
    switch (*(unsigned char *)((char *)pEfc + 3)) {
    case 0:
        ((classEFC0E *)pEfc)->efc0e00_move();
        break;
    case 1: {
        unsigned char v = *(unsigned char *)((char *)pEfc + 0x23);
        if (v < 4) {
            *(unsigned char *)((char *)pEfc + 0x23) = 0;
        }
        else {
            *(unsigned char *)((char *)pEfc + 0x23) = v - 4;
        }
        break;
    }
    case 2:
        ((classEFC0E *)pEfc)->efc0e02_move();
        break;
    }
}
