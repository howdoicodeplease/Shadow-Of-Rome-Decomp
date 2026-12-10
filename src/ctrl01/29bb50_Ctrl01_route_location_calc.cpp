extern "C" void retail_Ctrl01_route_location_calc_main__FPfsPfii(float*, short, float*, int, int);

class classMODEL;

void Ctrl01_route_location_calc(classMODEL* a, classMODEL* b, int c, int d)
{
    retail_Ctrl01_route_location_calc_main__FPfsPfii((float*)((char*)a + 0x40), *(short*)((char*)a + 0x62), (float*)((char*)b + 0x40), c, d);
}
