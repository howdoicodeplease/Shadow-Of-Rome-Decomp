#include "include/recovered_types.h"

// Recovered from c_cockpit.cpp: after_search_awaken at 0x2014e0, 48 bytes.
// The search work table is indexed by the byte just before it and consists
// of 16-byte records whose first word is the target character.

extern classEMNPC_CORE* gEnemy_work[][4];
extern signed char gEnemy_work_no[];

void after_search_awaken()
{
    classEMNPC_CORE* p = gEnemy_work[gEnemy_work_no[0]][0];
    if (p != 0)
        p->mAwake_flag = 1;
}
