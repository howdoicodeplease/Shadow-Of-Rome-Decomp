// unit_clear  0x288980  (120 bytes)  from c_world_unit_man.cpp
// classWORLD_UNIT_MAN::unit_clear.  Frees every node of the list at
// mpList_tag[grp - 0x40] through classHEAP::free at 0x4bd6f0, then clears that
// list head and the matching mpList_last[grp - 0x40] tail.
//
// The lists are the real class members from init (0x288a00): tag[16] at 0x0
// and last[16] at 0x40.  Callers pass a biased index (world_init uses grp =
// 0x44, i.e. element 4), which is why the raw byte addresses look like
// this-0x100 and this-0xc0.  Writing the accesses as the member arrays is
// essential: MWCC then keeps `this` in s3 and the scaled index `grp*4` in s0,
// re-materialises this+index after the call for the second store, and emits
// retail's 0x50 frame.  A raw `(char *)this + grp * 4 - 0x100` form lets the
// compiler fold one base pointer, drops the s3 save and is 25 words off.
// The initial list test plus do/while matches retail's top `beqz` and bottom
// `bnez`; a plain while also verifies.

extern "C" void FUN_0012c5c0(void *, void *);
extern unsigned char DAT_004bd6f0[];

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;
};

class classWORLD_UNIT_MAN {
public:
    WORK_MAN_LIST *mpList_tag[16];
    WORK_MAN_LIST *mpList_last[16];
    void unit_clear(int grp);
};

void classWORLD_UNIT_MAN::unit_clear(int grp)
{
    WORK_MAN_LIST *pNow = mpList_tag[grp - 0x40];
    if (pNow != 0) {
        WORK_MAN_LIST *pNext;
        do {
            pNext = pNow->pNext;
            FUN_0012c5c0((void *)DAT_004bd6f0, pNow);
            pNow = pNext;
        } while (pNow != 0);
    }
    mpList_tag[grp - 0x40] = 0;
    mpList_last[grp - 0x40] = 0;
}
