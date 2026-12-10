class classLOCKON_MAN {
public:
    int char_exist_check(int);
};
extern classLOCKON_MAN DAT_004e7080;
extern int DAT_0055223c;

class classCOLOSSEUM;

int Colosseum_battle_ctrl_prog05(classCOLOSSEUM* pColo)
{
    char* pFree = (char*)pColo + 0x2c;
    pFree[0] = 0;
    if (*(unsigned short *)0x4be2e8 == 135) {
        if (DAT_004e7080.char_exist_check(2) != 0) {
            pFree[0] = 1;
        }
        else {
            pFree[0] = 0;
        }
    }
    else {
        int x = DAT_0055223c;
        int a = (x & 0x800) ? 1 : 0;
        int b = (x & 4) ? 1 : 0;
        pFree[0] |= b ^ a;
    }
    return 0;
}
