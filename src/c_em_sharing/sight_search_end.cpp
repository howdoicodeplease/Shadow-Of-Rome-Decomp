#ifndef RECOVERED_C_EM_SHARING_SIGHT_SEARCH_END_CPP
#define RECOVERED_C_EM_SHARING_SIGHT_SEARCH_END_CPP

#include "include/recovered_types.h"

// Recovered from c_em_sharing.cpp: sight_search_end at 0x32f0f0, 16 bytes, linkage sight_search_end__15classEM_SHARINGFv, return classOBJ_MODEL*.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 120; sw 116) ending in jr ra.
// Member names come from the DWARF record for classEM_SHARING,
// resolved through its base-class chain.

classOBJ_MODEL* classEM_SHARING::sight_search_end()
{
    classOBJ_MODEL* result = mpSight_search_target;
    mSight_search_task_result = 0;
    mpSight_search_target = 0;
    return result;
}

#endif
