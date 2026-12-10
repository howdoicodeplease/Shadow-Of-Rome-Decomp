class classCTRL;

extern "C" int Set_hot_plate_efc(classCTRL* p);

class classCTRL {
public:
    char pad0[0x15];
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    char pad1[0x3b0 - 0x18];
    int* m3b0;
    int m3b4;
};

void ctrl34_move_init(classCTRL* p)
{
    int* pData = (int *)((char*)p + 0x3b0);
    int v = Set_hot_plate_efc(p);
    *pData = v;
    if (v != 0) {
        pData[1] = 0;
        *(int *)((char*)*pData + 0x94) = 0;
        p->m15++;
    }
    else {
        p->m15 = 3;
        p->m16 = 0;
        p->m17 = 0;
    }
}
