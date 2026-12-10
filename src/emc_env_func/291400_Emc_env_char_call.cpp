// Emc_env_char_call  0x291400  (84 B)  from emc_env_func.cpp
// Emc_env_char_call.  When the controller's state byte at +0x63c is 1, calls
// retail_around_char_call__15classLOCKON_MANFP14classOBJ_MODELPffii with the global object at 0x4e7080, the controller's EMNPC base
// pointer (pCtrl+0x640), that base + 0x90, the bit mask 1 << grp, the type and
// the float radius.
//
// The first argument must be the **data symbol** `g_addr_4E7080`, not the
// integer literal 0x4e7080: a literal emits lui+ori into v0, while the symbol
// gives retail's `lui a0,0x4e; addiu a0,a0,0x7080` scheduled into the jal delay
// slot.  The state dispatch is a two-case switch (0 empty, 1 the call), which
// emits retail's compare-1 then compare-0 chain.  Verified byte-exact.

class classEMNPC_CORE;

extern unsigned char g_addr_4E7080[];
extern "C" void retail_around_char_call__15classLOCKON_MANFP14classOBJ_MODELPffii(void *, void *, void *, unsigned int, int,
                              float);

class classEM_CONTROLLER {
public:
    char pad63c[0x63c];
    signed char m63c;
    char pad640[0x640 - 0x63d];
    classEMNPC_CORE *m640;
};

void Emc_env_char_call(classEM_CONTROLLER *pCtrl, int grp, int type, float rad);

void Emc_env_char_call(classEM_CONTROLLER *pCtrl, int grp, int type,
                       float rad)
{
    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        classEMNPC_CORE *pEm = pCtrl->m640;
        retail_around_char_call__15classLOCKON_MANFP14classOBJ_MODELPffii((void *)g_addr_4E7080, pEm, (void *)((char *)pEm + 0x90),
                     1u << grp, type, rad);
        break;
    }
}
