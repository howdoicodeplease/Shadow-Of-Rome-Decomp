class classADJ_OBJ {
public:
    signed char mWork_num;
    signed char mEntry_num;
    unsigned char _pad[2];
    char* mpWork_adr;
    char* work_adr_get(int i);
};

char* classADJ_OBJ::work_adr_get(int i)
{
    char* result;

    if (mpWork_adr == 0 || i >= mEntry_num) {
        result = 0;
    } else {
        result = mpWork_adr + i * 160;
    }
    return result;
}
