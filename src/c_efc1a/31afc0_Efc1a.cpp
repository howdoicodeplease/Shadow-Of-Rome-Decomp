class classEFFECT;
class classEFC1A;

class classEFC1A {
public:
    void efc1a00_move();
    void efc1a01_move();
    void efc1a02_move();
    void efc1a03_move();
};

void Efc1a(classEFFECT* pEfc)
{
    switch (*(unsigned char *)((char*)pEfc + 3)) {
    case 0: ((classEFC1A *)pEfc)->efc1a00_move(); break;
    case 1: ((classEFC1A *)pEfc)->efc1a01_move(); break;
    case 2: ((classEFC1A *)pEfc)->efc1a02_move(); break;
    case 3: ((classEFC1A *)pEfc)->efc1a03_move(); break;
    }
}
