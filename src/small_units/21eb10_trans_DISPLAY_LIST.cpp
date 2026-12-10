// trans  0x21eb10  (136 B)  from display_list.cpp
// VIF1 setup: func_10ef60(0), func_1024d8(0x10009000,0,0), clears 0x10009020,
// sets 0x1000e010=2, stores this + no*0x150 into 0x10009030 and 453 into
// 0x10009000.  The stride is 0x150 (336), which makes MWCC emit retail's
// 8n/7n/28n/21n/336n strength-reduction chain.  Verified byte-exact.

extern "C" void func_10ef60(int);
extern "C" void func_1024d8(unsigned int, int, int);

class classDISPLAY_LIST {
public:
    void trans(unsigned int);
};

void classDISPLAY_LIST::trans(unsigned int no)
{
    func_10ef60(0);
    func_1024d8(0x10009000, 0, 0);
    *(volatile int *)0x10009020 = 0;
    *(volatile int *)0x1000e010 = 2;
    *(volatile unsigned int *)0x10009030 =
        (unsigned int)((char *)this + no * 0x150);
    *(volatile int *)0x10009000 = 453;
}
