extern unsigned char ctrl06_tbl[];

class classCTRL {
public:
    int mField;
};

void ctrl06_move_init(classCTRL* pCtrl)
{
    *(short*)((char*)pCtrl + 948) = 1;
    int idx = *(unsigned char*)((char*)pCtrl + 24);
    *(int*)((char*)pCtrl + 944) = (int)(ctrl06_tbl + idx * 0x30);
    *(unsigned char*)((char*)pCtrl + 21) = 1;
    *(unsigned char*)((char*)pCtrl + 22) = 0;
    *(unsigned char*)((char*)pCtrl + 23) = 0;
}
