#include "include/vu0.h"
class classMODEL_BASE {
public:
    void update_lc(float (*source)[4]);
    unsigned char _p0[392]; float (*mpLc[2])[4]; float (*mpLv[2])[4];
};
void classMODEL_BASE::update_lc(float (*source)[4])
{
    sceVu0CopyMatrix(mpLc[*(unsigned char *)0x4ea14a], source);
}
