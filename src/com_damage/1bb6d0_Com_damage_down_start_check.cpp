// Com_damage_down_start_check  0x1bb6d0  (156 bytes)  from com_damage.cpp
// Com_damage_down_start_check.  Fires the career reward when damage knocks the
// character down: the 64-bit word at +0x30 must have bit 3 while the word at
// +0x38 must not, then either the 12th career reward runs (byte at +1 clear)
// or the 13th (one of the two ints at +0x47c/+0x480 set).  Returns 1 when the
// reward fired.
//
// The guard must be a bitwise expression, `(m30 & 8) & ~(m38 & 8)`, so MWCC
// emits retail's `ld`/`ld`/`andi`/`andi`/`nor`/`and`/`bnez`; a `&&` chain gives
// two branches.  The body is entered through the inverted form
// (`if (!cond) return 0; ... return 1;`), which keeps the success block out of
// line and the `move v0,zero` in the `bnez` delay slot.  The global save object
// at 0x551c00 is passed as `this` to gain_career (a member of classSAVEDATA).

class classCHARACTER {
public:
    char pad0[1];
    unsigned char m1;
    char pad1[0x30 - 0x2];
    unsigned long m30;
    unsigned long m38;
    char pad2[0x47c - 0x40];
    int m47c;
    int m480;
};

extern unsigned char DAT_00551c00[];
extern "C" void gain_career__13classSAVEDATAFii(void *, int, int);

int Com_damage_down_start_check(classCHARACTER *p)
{
    if (!((p->m30 & 8) & ~(p->m38 & 8))) {
        return 0;
    }
    {
        if (p->m1 == 0) {
            gain_career__13classSAVEDATAFii(DAT_00551c00, 12, 1);
        }
        else if (p->m47c != 0 || p->m480 != 0) {
            gain_career__13classSAVEDATAFii(DAT_00551c00, 13, 1);
        }
        return 1;
    }
}
