class classCTRL { public: int mField; };

void ctrl37_move_main(classCTRL* pCtrl)
{
    short t = *(short*)((char*)pCtrl + 0x270) - 1;
    *(short*)((char*)pCtrl + 0x270) = t;
    if (t == 0) {
        *(unsigned char*)((char*)pCtrl + 0x15) = 2;
        *(unsigned char*)((char*)pCtrl + 0x16) = 0;
        *(unsigned char*)((char*)pCtrl + 0x17) = 0;
    }
}
