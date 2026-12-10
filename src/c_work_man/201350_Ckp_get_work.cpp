// Ckp_get_work  0x201350  (128 bytes)  from c_work_man.cpp
// Scans DAT_004e69e0[group], which points to a chain of NODE objects; each
// node's work pointer is at +4.  A work item matches when its key byte at +2
// equals id and either sub_type is 0xff or the byte at +0x11 equals sub_type.
//
// The two return statements must be at different nesting levels: an inner
// `return pNpc` after the sub_type/0x11 test and an outer `return pNpc` for
// the sub_type == 0xff shortcut.  MWCC then emits retail's `beq sub,0xff`
// shortcut to the out-of-line outer return block placed after the inner
// return block.  Two sibling ifs with separate returns or a short-circuit
// `continue` collapse the blocks (7 and 12 words off respectively).

struct WORK {
    char pad2[2];
    unsigned char m2;
    char pad11[0x11 - 3];
    unsigned char m11;
};

struct NODE {
    NODE *m0;
    WORK *m4;
};

extern NODE *DAT_004e69e0[];

WORK *Ckp_get_work(unsigned char group, unsigned char id,
                   unsigned char sub_type)
{
    for (NODE *pList = DAT_004e69e0[group]; pList != 0; pList = pList->m0) {
        WORK *pNpc = pList->m4;
        if (pNpc->m2 != id) {
            continue;
        }
        if (sub_type != 0xff) {
            if (pNpc->m11 != sub_type) {
                continue;
            }
            return pNpc;
        }
        return pNpc;
    }
    return 0;
}
