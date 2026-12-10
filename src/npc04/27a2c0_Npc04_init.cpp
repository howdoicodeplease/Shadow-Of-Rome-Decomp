// Npc04_init  0x27a2c0  (96 B)  from npc04.cpp
// NPC04 initialiser.  Runs Human_init, then calls code_adr_get on the control
// object at +0xa00 with request 0 and flag (byte +0x10 | 0x00010100), installs
// npc04_mot_set at 0x27a0b0 as the motion entry, and seeds the character state
// bytes +0x15..+0x17 to 1/0/0.
//
// The 0xa00 control pointer and the +0x10 byte are loaded directly; the motion
// entry is a link-time address (lui/addiu), not an integer cast.  Verified
// byte-exact.

class classEMNPC_CORE {
public:
    char pad[0x1000];
};

extern "C" void Human_init(void *);
extern "C" unsigned int code_adr_get(void *, unsigned int, unsigned int);
extern "C" void Human_motion_set_func_entry(void *, void *);
extern char g_npc04_mot;

void Npc04_init(classEMNPC_CORE *p)
{
    char *q = (char *)p;
    Human_init(p);
    unsigned char m10 = *(unsigned char *)(q + 0x10);
    code_adr_get(*(void **)(q + 0xa00), 0, m10 | 0x00010100);
    Human_motion_set_func_entry(p, &g_npc04_mot);
    q[0x15] = 1;
    q[0x16] = 0;
    q[0x17] = 0;
}
