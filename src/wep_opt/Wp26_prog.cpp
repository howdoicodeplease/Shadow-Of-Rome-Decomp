class classWEAPON {
public:
    unsigned char pad0[4];
    unsigned char mBe_flag;
    unsigned char pad1[0x380 - 5];
    short mLife_max;
    short mLife;
};

void Wp26_prog(classWEAPON* pWep)
{
    if (pWep->mLife > pWep->mLife_max / 2) {
        pWep->mBe_flag = 0;
    } else {
        pWep->mBe_flag = 1;
    }
}
