// Recovered from the retail tail call at 0x1e6500.
//
// The function loads three signed 16-bit globals and tail-jumps to
// FUN_001e6430 with them as arguments.  The retail code uses absolute
// lui/lh addressing, so it was built with small-data addressing disabled.

extern short DAT_004ce2e8;
extern short DAT_00552b30;
extern short DAT_004ce2e0;
extern int FUN_001e6430(short, short, short);

int Search_scene_info_tbl()
{
    return FUN_001e6430(DAT_004ce2e8, DAT_00552b30, DAT_004ce2e0);
}
