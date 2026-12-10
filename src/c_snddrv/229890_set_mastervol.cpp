extern "C" int ext_00148da0(int, int);
extern "C" void retail_Loop_SE_Manager__11classSNDSYSFv(void*);
extern unsigned char DAT_004c8cc0;
extern unsigned char DAT_00504cc0;

class classSNDDRV {
public:
    void set_mastervol(int se_m_vol, int sq_m_vol, int cd_m_vol);
};

void classSNDDRV::set_mastervol(int se_m_vol, int sq_m_vol, int cd_m_vol)
{
    if ((se_m_vol >= 0) && (se_m_vol < 0x100)) {
        *(unsigned char *)(((char*)this + 0x316f)) = *(unsigned char *)(((char*)this + 0x316c));
        *(char *)(((char*)this + 0x316c)) = (char)se_m_vol;
        *(int*)0x4c8cc8 = se_m_vol;
        ext_00148da0((int)(0x230000), (int)(&DAT_004c8cc0));
    }
    if ((sq_m_vol >= 0) && (sq_m_vol < 0x100)) {
        *(char *)(((char*)this + 0x316d)) = (char)sq_m_vol;
    }
    if ((cd_m_vol >= 0) && (cd_m_vol < 0x100)) {
        *(char *)(((char*)this + 0x316e)) = (char)cd_m_vol;
    }
    retail_Loop_SE_Manager__11classSNDSYSFv((void*)(&DAT_00504cc0));
    return;
}
