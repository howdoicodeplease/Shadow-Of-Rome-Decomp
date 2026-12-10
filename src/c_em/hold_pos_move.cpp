// Recovered from the retail tail call at 0x1b4460 (hold_pos_move).
//
// Shifts the register arguments by one slot and substitutes the object's
// +178 signed halfword as the fourth argument.

extern int FUN_001b4300(int, void *, int, int, int, int, int, int);

extern "C" int hold_pos_move(int a0, void *a1, int a2, int a3,
                             int t0, int t1, int t2)
{
    return FUN_001b4300(a0, a1, a2, *(short *)((char *)a1 + 178),
                        a3, t0, t1, t2);
}
