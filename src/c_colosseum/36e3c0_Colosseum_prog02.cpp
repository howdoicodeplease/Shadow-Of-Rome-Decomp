class classWORK_MAN {
public:
    void* set_no_work_get(int, unsigned int);
};
extern classWORK_MAN DAT_004e69e0;

class classCOLOSSEUM;

int Colosseum_prog02(classCOLOSSEUM* pColo)
{
    char* self = (char*)pColo;
    switch (*(unsigned char *)(self + 1)) {
    case 0:
        unsigned int no2 = *(volatile unsigned int *)(self + 8);
        *(int *)(self + 0x20) =
            (int)DAT_004e69e0.set_no_work_get(*(int *)(self + 4), no2);
        if (*(int *)(self + 0x20) == 0) {
            break;
        }
        *(unsigned char *)(self + 1) = *(unsigned char *)(self + 1) + 1;
    case 1:
        {
            char* p = *(char **)(self + 0x20);
            if (((*(unsigned char *)p & 8) != 0)
                || ((*(unsigned long *)(p + 0x38) & 0x2000000000UL) != 0)) {
                return 1;
            }
        }
        break;
    }
    return (*(signed char *)(self + 0x1a) == -1) ? -1 : 0;
}
