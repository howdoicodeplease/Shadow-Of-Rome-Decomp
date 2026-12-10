// free_work_malloc  0x1e8e90  (84 bytes)  from c_system.cpp
// classSYSTEM::free_work_malloc.  Bumps the 16-byte-aligned free-work cursor at
// 0x2c04 by Size rounded to 4, reports the new cursor to the classFREE_MAN at
// 0x551140, and returns the old aligned position.
//
// pMalloc must be computed before Size is rounded: that ordering keeps the
// rounded size in v0 and pMalloc's temp in v1, matching retail's `addu`.  The
// member must also be reloaded for the check argument, because the store to it
// may alias.

class classSYSTEM {
public:
    char pad[0x2c04];
    unsigned int mFreeWork;

    void *free_work_malloc(unsigned int Size);
};

extern char g_free_man;
extern "C" int overwrite_check__13classFREE_MANFPUc(void *, unsigned char *);

void *classSYSTEM::free_work_malloc(unsigned int Size)
{
    unsigned int pMalloc = (mFreeWork + 15) & ~15;
    Size = (Size + 3) & ~3;
    mFreeWork = pMalloc + Size;
    overwrite_check__13classFREE_MANFPUc(&g_free_man,
                                        (unsigned char *)mFreeWork);
    return (void *)pMalloc;
}
