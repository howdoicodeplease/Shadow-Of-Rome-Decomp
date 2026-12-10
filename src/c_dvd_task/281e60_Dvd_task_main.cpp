// Dvd_task_main  0x281e60  (88 bytes)  from cms_ee.c
// Dvd_task_main.  Endless DVD driver loop: while the state word at 0x524658 is
// non-negative, run Cms_DvdMain0 and, if the status check still succeeds, the
// main DVD pump and its follow-up; always run the final tick.
//
// The two helper functions at 0x10ed30/0x10ed00/0x10ec00 have no linkage name in
// the retail symbol table, so they are declared here under FUN_ names and bound
// with --defsym.  Each `bltz` in retail skips directly to the common final tick.

extern "C" void Cms_DvdMain0__Fv();
extern "C" int FUN_0010ed30(int);
extern "C" void Cms_DvdMain__Fv();
extern "C" void FUN_0010ed00(int);
extern "C" void FUN_0010ec00();

extern int DAT_00524658;

void Dvd_task_main()
{
    while (1) {
        if (DAT_00524658 >= 0) {
            Cms_DvdMain0__Fv();
            if (FUN_0010ed30(DAT_00524658) >= 0) {
                Cms_DvdMain__Fv();
                FUN_0010ed00(DAT_00524658);
            }
        }
        FUN_0010ec00();
    }
}
