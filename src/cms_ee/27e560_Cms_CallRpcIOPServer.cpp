#ifndef RECOVERED_CMS_EE_CMS_CALL_RPC_IOPSERVER_CPP
#define RECOVERED_CMS_EE_CMS_CALL_RPC_IOPSERVER_CPP

// Recovered from cms_ee.c: Cms_CallRpcIOPServer at 0x27e560, 192 bytes.
// Takes the 0x524668 lock and retries the 9-argument 0x112c28 RPC call up to
// five times, stopping on a zero result:
//   0x112c28(&DAT_00526960, command, 0, sdata, ssize, rdata, rsize, 0, 0)
// then releases the lock.  The ninth argument lands on the stack.

extern void *DAT_00524668;
extern unsigned char DAT_00526960[];

extern "C" void ext_0010ed20(void *);
extern "C" void ext_0010ed00(void *);
extern "C" int ext_00112c28(void *, unsigned int, int, void *, int, void *,
                            int, int, int);

void Cms_CallRpcIOPServer(unsigned int command, void *sdata, int ssize,
                          void *rdata, int rsize)
{
    ext_0010ed20(DAT_00524668);
    for (int cnt = 0; cnt < 5; cnt++) {
        if (ext_00112c28(DAT_00526960, command, 0, sdata, ssize, rdata,
                         rsize, 0, 0) == 0)
            break;
    }
    ext_0010ed00(DAT_00524668);
}

#endif
