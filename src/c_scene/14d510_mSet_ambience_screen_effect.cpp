// mSet_ambience_screen_effect  0x14d510  (116 B)  from c_scene.cpp
// classSCENE::mSet_ambience_screen_effect.  Scans the 8-byte SCENE_SET_PARAM
// table at 0x428f00 for an entry whose first short matches the current screen
// effect id at 0x4be2e8, stopping at the 0xffff terminator.  A terminated scan
// falls back to entry 0.  It then sets m11228 = 1, copies the entry's +4 word
// into m1122c, and returns 1.  The unsigned short parameter is unused.
//
// The table base is 0x428f00, not 0x438f00: the retail sequence is
// `lui 0x43; addiu -0x7100`, i.e. 0x430000 - 0x7100.  The scan is the natural
// `while (pSp->m0 != 0xffff) { if (pSp->m0 == id) break; pSp++; }` followed by
// the terminator fallback.  Verified byte-exact.

struct SCENE_SET_PARAM {
    unsigned short m0;
    char pad2[2];
    int m4;
};

extern SCENE_SET_PARAM DAT_00428f00[];
extern unsigned short DAT_004be2e8;

class classSCENE {
public:
    char pad[0x11228];
    int m11228;
    int m1122c;
    int mSet_ambience_screen_effect(unsigned short id);
};

int classSCENE::mSet_ambience_screen_effect(unsigned short id)
{
    SCENE_SET_PARAM *pSp = DAT_00428f00;
    while (pSp->m0 != 0xffff) {
        if (pSp->m0 == DAT_004be2e8)
            break;
        pSp++;
    }
    if (pSp->m0 == 0xffff)
        pSp = DAT_00428f00;
    m11228 = 1;
    m1122c = pSp->m4;
    return 1;
}
