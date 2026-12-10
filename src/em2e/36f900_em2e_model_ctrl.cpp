// em2e_model_ctrl  0x36f900  (84 bytes)  from em2e.cpp
// classEMNPC_EX::em2e_model_ctrl.  Looks up the ADJ_OBJ_WORK at pEm + 0x280
// with FUN_00171eb0, and if it returns a pointer, stores 0 or 1 at that
// byte depending on the flag at pEm + 0x9a0 + 0x3b (EM2E_FREE::m3b), then
// clears the flag.
//
// The EM2E_FREE* local must be a named derived-pointer local used both for
// the test and for the final clear.  MWCC then keeps it in s0 as
// `addiu s0,a0,0x9a0` before the call and accesses `59(s0)`, exactly like
// retail; folding the member through pEm would emit the 0x9db immediate
// and a `move s0,a0` instead.  The flag test must be written positively
// (`if (pFree->m3b != 0) *r = 0; else *r = 1;`) to reproduce retail's
// `beqz`/`b` schedule.

class EM2E_FREE {
public:
    char pad3b[0x3b];
    unsigned char m3b;
};

class classEMNPC_EX {
public:
    char pad9a0[0x9a0];
    EM2E_FREE m9a0;
};

extern "C" void *FUN_00171eb0(void *, int);

void em2e_model_ctrl(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = (EM2E_FREE *)((char *)pEm + 0x9a0);
    unsigned char *r =
        (unsigned char *)FUN_00171eb0((char *)pEm + 0x280, 0);
    if (r != 0) {
        if (pFree->m3b != 0)
            *r = 0;
        else
            *r = 1;
    }
    pFree->m3b = 0;
}
