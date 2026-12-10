// get_effect  0x2e6320  (112 B)  from c_screen_effect.cpp
// classSCREFC::get_effect.  Scans the 16 screen-effect slots of 512 bytes
// starting at `this`, optionally resuming just after pStart, and returns the
// slot whose first byte matches the requested SCREFC_ID, or null.
//
//   start = pStart ? ((char *)pStart - (char *)this) / 512 + 1 : 0;
//   for (i = start; i < 16; i++)
//       if ((unsigned char)id == slot[i].mId)
//           return (SCREFC_HDR *)((char *)this + i * 512);
//   return 0;
//
// Two details are load-bearing.  The return must re-form the address from
// `this + i*512` rather than returning the loop pointer, which makes MWCC
// recompute it in the return delay slot.  The comparison must be written with
// the id on the left and cast to unsigned char: that yields retail's
// `bne v1,v0` (id vs lbu) and the single hoisted `andi`.  The `SCREFC_ID` enum
// is kept as the parameter type for the mangled symbol.  Verified byte-exact.

enum SCREFC_ID {
    SCREFC_ID_0 = 0,
    SCREFC_ID_MAX = 0xff
};

struct SCREFC_HDR {
    unsigned char mId;
    char pad[0x200 - 1];
};

class classSCREFC {
public:
    SCREFC_HDR *get_effect(SCREFC_ID id, SCREFC_HDR *pStart);
};

SCREFC_HDR *classSCREFC::get_effect(SCREFC_ID id, SCREFC_HDR *pStart)
{
    unsigned int start = 0;
    if (pStart != 0)
        start = ((char *)pStart - (char *)this) / 512 + 1;
    unsigned int i;
    for (i = start; i < 16; i++) {
        SCREFC_HDR *p = (SCREFC_HDR *)((char *)this + i * 512);
        if ((unsigned char)id == p->mId)
            return (SCREFC_HDR *)((char *)this + i * 512);
    }
    return 0;
}
