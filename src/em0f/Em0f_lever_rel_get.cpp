extern int DAT_004e69e8;

class classOBJ_MODEL {
public:
    unsigned char pad[0x18];
    unsigned char m18;
};

unsigned char* Em0f_lever_rel_get(classOBJ_MODEL* obj)
{
    for (int* p = (int *)DAT_004e69e8; p != 0; p = (int *)*p) {
        unsigned char* q = *(unsigned char **)((char *)p + 4);
        if ((q[0] & 8) == 0 && q[2] == 15 && obj->m18 == q[0x11]) {
            return q;
        }
    }
    return 0;
}
