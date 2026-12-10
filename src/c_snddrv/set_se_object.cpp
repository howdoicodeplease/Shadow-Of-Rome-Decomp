#include "include/recovered_types.h"

void classSNDDRV::set_se_object(unsigned int obj_num)
{
    mSe_obj_block = (unsigned short)obj_num;
    mSe_obj_block_num = 40 / mSe_obj_block;
}
