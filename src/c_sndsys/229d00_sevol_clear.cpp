extern "C" int ext_001484c0(int, int);
extern "C" void retail_set_mastervol__11classSNDDRVFiii(void*, int, int, int);
extern unsigned char DAT_00504cc0;

void sevol_clear()
{
    *(unsigned char*)0x507e31 = 0;
    ext_001484c0((int)(0xfe0000), (int)(0));
    *(unsigned char*)0x507e2f = *(unsigned char*)0x507e2c;
    retail_set_mastervol__11classSNDDRVFiii((void*)(&DAT_00504cc0), (int)(0), (int)(-1), (int)(-1));
    return;
}
