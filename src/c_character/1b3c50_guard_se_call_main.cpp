// guard_se_call_main  0x1b3c50  (124 B)  from c_character.cpp
// classCHARACTER::guard_se_call_main.  Selects one of four SE request ids from
// the character's byte at +1 and se_mode, then tail-calls se_call_setid_com:
//
//   se_mode == 0: +1 == 0 ? 0x14000600 : 0x32000600
//   se_mode != 0: +1 == 0 ? 0x16000600 : 0x34000600
//
//   se_call_setid_com((unsigned int)req, (unsigned int)this, 4, wep_id,
//                     (float *)((char *)this + 0x90), 0, 0, 0);
//
// `req` must be `unsigned long`: that keeps retail's 32-bit select followed by
// the dsll32/dsra32 sign-extension before the call.  An unsigned int/int req
// is eleven words off.  Verified byte-exact.

extern "C" void se_call_setid_com(unsigned int, unsigned int,
                                  unsigned char, unsigned char, float *,
                                  unsigned int, signed char, unsigned char);

class classCHARACTER {
public:
    char pad1[1];
    unsigned char m1;
    char pad90[0x90 - 0x2];
    void guard_se_call_main(unsigned char wep_id, unsigned char se_mode);
};

void classCHARACTER::guard_se_call_main(unsigned char wep_id,
                                        unsigned char se_mode)
{
    unsigned long req;
    if (se_mode == 0) {
        if (m1 == 0)
            req = 0x14000600;
        else
            req = 0x32000600;
    }
    else {
        if (m1 == 0)
            req = 0x16000600;
        else
            req = 0x34000600;
    }
    se_call_setid_com((unsigned int)req, (unsigned int)this, 4, wep_id,
                      (float *)((char *)this + 0x90), 0, 0, 0);
}
