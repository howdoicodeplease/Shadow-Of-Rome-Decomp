extern int DAT_004e69f0;

class classWEAPON_MAN {
public:
    int wait_wep_num_get();
};

int classWEAPON_MAN::wait_wep_num_get()
{
    int num = 0;
    for (int* p = (int *)DAT_004e69f0; p != 0; p = (int *)*p) {
        unsigned char* q = *(unsigned char **)((char *)p + 4);
        if ((q[0] & 8) != 0) {
            continue;
        }
        switch (*(signed char *)(q + 0x397)) {
        case 2:
        case 8:
        case 9:
        case 11:
        case 13:
            break;
        default:
            num++;
            break;
        }
    }
    return num;
}
