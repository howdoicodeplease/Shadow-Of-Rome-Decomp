#ifndef RECOVERED_C_EM_CTRLCODE_MAN_INFO_SEARCH_BY_PROG_ID_CPP
#define RECOVERED_C_EM_CTRLCODE_MAN_INFO_SEARCH_BY_PROG_ID_CPP

#include "include/recovered_types.h"

class EMC_INFO {
public:
    EMC_INFO* pNext;
    int file_id;
    unsigned int program_id;
    int entry_type;
};

EMC_INFO* classEM_CTRLCODE_MAN::info_search_by_prog_id(unsigned int prog_id)
{
    EMC_INFO* pInfo;
    int env;

    for (env = 0; env < 2; env++) {
        pInfo = ((EMC_INFO**)this)[env];
        while (pInfo != 0) {
            if (pInfo->program_id == prog_id) {
                return pInfo;
            }
            pInfo = pInfo->pNext;
        }
    }
    return 0;
}

#endif
