#include "include/recovered_types.h"

void classLOCKON_MAN::que_clear()
{
    mQue_entry_num[mRead_que_no] = 0;
    mRead_que_no = mRead_que_no ^ 1;
    mSystem_cnt = mSystem_cnt + 1;
    mSearch_parts_no = mSystem_cnt % 6;
}
