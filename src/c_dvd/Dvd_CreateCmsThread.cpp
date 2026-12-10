// Recovered from the retail tail call at 0x281e10 (Dvd_CreateCmsThread).
//
// Forwards the two incoming arguments after two fixed pointers to the thread
// creation routine.

extern unsigned char DAT_00523f00;
extern void FUN_00281e60(void);
extern int FUN_0027db20(void *, void *, void *, void *);

extern "C" int Dvd_CreateCmsThread(void *a, void *b)
{
    return FUN_0027db20(&DAT_00523f00, &FUN_00281e60, a, b);
}
