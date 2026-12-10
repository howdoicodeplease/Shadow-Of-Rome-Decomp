extern "C" void retail_set_parts_disp_control__10classMODELFUcUcUc(void*, unsigned char, unsigned char, unsigned char);

class classWORK_CORE {
public:
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
};

class classMODEL {
public:
    void set_parts_disp(classWORK_CORE* pWork);
};

void classMODEL::set_parts_disp(classWORK_CORE* pWork)
{
    retail_set_parts_disp_control__10classMODELFUcUcUc((void*)this, pWork->b1, pWork->b2, pWork->b4);
}
