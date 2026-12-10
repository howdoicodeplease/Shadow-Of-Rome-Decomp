class classVRAM {
public:
    void* alloc(void*, unsigned char, unsigned int, unsigned int);
};
extern classVRAM DAT_004ecd50;
extern int DAT_004ea168;

class classRESOURCE {
public:
    int subscreen_data_load(unsigned char* pAdr, unsigned char id,
                            unsigned char type);
};

int classRESOURCE::subscreen_data_load(unsigned char* pAdr, unsigned char id,
                                       unsigned char type)
{
    int ret = 1;
    if (pAdr != 0) {
        switch (id) {
        case 11:
        case 12:
        case 13:
        case 16:
        case 17:
            DAT_004ea168 |= 0x8000;
            DAT_004ecd50.alloc(pAdr, 9, (type << 16) + (id << 8) + 35, 1);
            break;
        case 3:
        case 2:
        case 0:
        case 6:
            DAT_004ea168 |= 0x10000;
            DAT_004ecd50.alloc(pAdr, 8, (type << 16) + (id << 8) + 35, 1);
            break;
        }
    }
    else {
        ret = 0;
    }
    return ret;
}
