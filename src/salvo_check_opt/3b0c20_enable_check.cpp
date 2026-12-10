extern "C" int retail_salvo_area_check__13classAUDIENCEFUsUc(void*, unsigned short, unsigned char);
extern unsigned char g_addr_4fe920[];

class classSALVO_CHECK {
public:
    unsigned char pad[0x710];
    signed char flag;
    int enable_check();
};

int classSALVO_CHECK::enable_check()
{
    flag = 0;
    if ((*(int *)(0x552230) & 0x02000000) != 0) {
        int r = retail_salvo_area_check__13classAUDIENCEFUsUc(
            (void*)(g_addr_4fe920), *(unsigned short *)(0x4be2e8), (unsigned char)(7));
        if (r > 0) {
            flag = 1;
        }
    }
    return flag;
}
