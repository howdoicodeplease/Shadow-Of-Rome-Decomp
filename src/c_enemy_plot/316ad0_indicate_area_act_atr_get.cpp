extern "C" void retail_act_atr_check__12classACT_ATRFPfUcUcsUi(void*, void*, unsigned char, unsigned char, short, unsigned int);
extern unsigned char DAT_004e8080;

class EMPLOT_INDICATE_AREA_WORK;
class classENEMY_PLOT {
public:
    void indicate_area_act_atr_get(EMPLOT_INDICATE_AREA_WORK* pWork, int a2, int a3);
};

void classENEMY_PLOT::indicate_area_act_atr_get(EMPLOT_INDICATE_AREA_WORK* pWork, int a2, int a3)
{
    retail_act_atr_check__12classACT_ATRFPfUcUcsUi((void*)(&DAT_004e8080), (void*)((char*)pWork + 0x10), (unsigned char)a2, (unsigned char)a3, *(short*)((char*)pWork + 6), (unsigned int)2);
}
