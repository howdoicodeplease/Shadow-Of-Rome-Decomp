#include "include/recovered_types.h"

int classEVENT::ev_parent_set()
{
    ++mpProc;
    classOBJ_MODEL* child = mpCtrl_work[*mpProc++];
    classOBJ_MODEL* parent = mpCtrl_work[*mpProc++];
    // The destination field is in the extended work object at offset 0x6b0.
    *(classMODEL**)((char*)child + 0x6b0) = &parent->mModel;
    return 1;
}
