extern unsigned int DAT_00552230[];

class classCOLOSSEUM;

int Colosseum_prog04(classCOLOSSEUM* pColo)
{
    char* self = (char*)pColo;
    int ok_flag = 1;
    {
        unsigned int id = *(unsigned int *)(self + 4);
        if (id != 0xffffffffu) {
            unsigned int t = DAT_00552230[id >> 5];
            if ((t & (1 << (id & 0x1f))) == 0) {
                ok_flag = 0;
            }
        }
    }
    {
        unsigned int id = *(unsigned int *)(self + 8);
        if (id != 0xffffffffu) {
            unsigned int t = DAT_00552230[id >> 5];
            if ((t & (1 << (id & 0x1f))) == 0) {
                ok_flag = 0;
            }
        }
    }
    {
        unsigned int id = *(unsigned int *)(self + 12);
        if (id != 0xffffffffu) {
            unsigned int t = DAT_00552230[id >> 5];
            if ((t & (1 << (id & 0x1f))) == 0) {
                ok_flag = 0;
            }
        }
    }
    {
        unsigned int id = *(unsigned int *)(self + 16);
        if (id != 0xffffffffu) {
            unsigned int t = DAT_00552230[id >> 5];
            if ((t & (1 << (id & 0x1f))) == 0) {
                ok_flag = 0;
            }
        }
    }
    return (*(signed char *)(self + 0x1a) == -1) ? -1 : ok_flag;
}
