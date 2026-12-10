// Recovered from c_weapon.cpp: classWEAPON::scr_hit_se_set at 0x1a1d60,
// 296 bytes. Emits the weapon's screen-hit SE; a zero flag dispatches the
// material-specific follow-ups 0x0f/0x18 and the two bladed ids, while a
// non-zero flag always emits 0x11000600.

#ifndef RECOVERED_SCR_HIT_SE_SET_CPP
#define RECOVERED_SCR_HIT_SE_SET_CPP

extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char,
                                  unsigned char, float *, unsigned int,
                                  signed char, unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int,
                        signed char, unsigned char);

class classWEAPON {
public:
    void scr_hit_se_set(int flag);
};

void classWEAPON::scr_hit_se_set(int flag)
{
    unsigned char *self = (unsigned char *)this;
    if (flag == 0) {
        se_call_setid_com(0x13000600, (unsigned int)self,
                          *(unsigned char *)(self + 1),
                          *(unsigned char *)(self + 2),
                          (float *)(self + 0x90), 0, 0, 0);
        if (*(unsigned char *)(self + 2) == 0x0e)
            se_call_setid_com(0x13000600, (unsigned int)self,
                              *(unsigned char *)(self + 1), 0x0f,
                              (float *)(self + 0x90), 0, 0, 0);
        if (*(unsigned char *)(self + 2) == 0x28)
            se_call_setid_com(0x13000600, (unsigned int)self,
                              *(unsigned char *)(self + 1), 0x18,
                              (float *)(self + 0x90), 0, 0, 0);
        if (*(unsigned char *)(self + 2) == 0x09 ||
                *(unsigned char *)(self + 2) == 0x23)
            se_call(0x82f0600, (unsigned int)self,
                    (float *)(self + 0x90), 0, 0, 0);
    } else {
        se_call_setid_com(0x11000600, (unsigned int)self,
                          *(unsigned char *)(self + 1),
                          *(unsigned char *)(self + 2),
                          (float *)(self + 0x90), 0, 0, 0);
    }
}

#endif
