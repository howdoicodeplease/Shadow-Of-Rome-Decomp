// last_com_init  0x24ebb0  (344 B)  from c_emnpc_core.cpp
// Final common initialiser: clears the combat work fields, sets the
// m662 default to 256, normalises the m4d3 flag from bit 7 / m1, installs
// the dead / attack-result / damage-result callbacks, stores the
// Get_area_gimmick result and 0.2f, looks up the m2 entry in the 20-byte
// table at 0x43bdc0, sets m67c when m710 has 0x60000, initialises the
// sharing block at +0x870 and back-links m90c.
//
// The m4d3 accesses need a separate signed-char base (sq = this): casting
// the unsigned q for each store lets MWCC hoist the address into a0 and
// changes four words.  The m710 test is 0x60000, not 6.  Verified
// byte-exact.

struct COM_ENTRY {
    int m0;
    char pad[16];
};

extern "C" void *Get_area_gimmick();
extern "C" void em_sharing_init(void *, void *);
extern COM_ENTRY g_com_table[];
extern char g_em_npc_dead;
extern char g_em_attack_result_check;
extern char g_em_damage_result_check;

class classEMNPC_CORE {
public:
    char pad[0x1000];
    void last_com_init();
};

void classEMNPC_CORE::last_com_init()
{
    unsigned char *q = (unsigned char *)this;
    signed char *sq = (signed char *)this;
    *(int *)(q + 0x73c) = 0;
    q[0x71c] = 0;
    q[0x71e] = 0;
    q[0x71d] = 0;
    q[0x71f] = 0;
    *(short *)(q + 0x726) = 0;
    q[0x72f] = 0;
    *(int *)(q + 0x514) = 0;
    *(int *)(q + 0x744) = 0;
    *(int *)(q + 0x748) = 0;
    *(short *)(q + 0x72a) = 300;
    q[0x774] = 1;
    ((signed char *)q)[0x7ce] = -1;
    ((signed char *)q)[0x7d5] = -1;
    if (*(short *)(q + 0x662) == 0)
        *(short *)(q + 0x662) = 256;
    if (!(sq[0x4d3] & 0x80)) {
        if (q[1] == 2)
            sq[0x4d3] = 2;
        else
            sq[0x4d3] = 4;
    } else {
        sq[0x4d3] &= 0x7f;
    }
    *(void **)(q + 0x6a4) = &g_em_npc_dead;
    *(void **)(q + 0x6bc) = &g_em_attack_result_check;
    *(void **)(q + 0x6c4) = &g_em_damage_result_check;
    *(void **)(q + 0x7d8) = Get_area_gimmick();
    *(int *)(q + 0x7dc) = 0x3e4ccccd;
    COM_ENTRY *entry = g_com_table;
    while (entry->m0 != -1) {
        if (entry->m0 == q[2]) {
            *(void **)(q + 0x7e0) = entry;
            break;
        }
        entry = (COM_ENTRY *)((char *)entry + 20);
    }
    if (*(int *)(q + 0x710) & 0x60000)
        q[0x67c] = 1;
    em_sharing_init(q + 0x870, 0);
    *(void **)(q + 0x90c) = this;
}
