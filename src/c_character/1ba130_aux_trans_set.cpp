#include "include/vu0.h"
class classCHARACTER {
public:
    void aux_trans_set(float* source);
    unsigned char _p0[0x5f6]; unsigned char m5f6; unsigned char _p1[9]; float mAux[4];
};
void classCHARACTER::aux_trans_set(float* source)
{
    sceVu0CopyVector(mAux, source);
    m5f6 = 1;
}
