// efc_con_set_path_mass_polygon_move  0x191160  (96 B)  from efc_con.cpp
// When the EFC_SYS wind-X bits at +0x40 are non-zero, calls
// calc_efc_con_set_pos(sys, mTemp_r, mTemp_g, p+0x40); a zero result
// returns 0, otherwise (and when the bits are clear) falls through to the
// polygon-move setter.  Verified byte-exact.

struct EFC_PCKT_HEAD;
class classEFFECT;

class classEFC_SYS {
public:
    char pad0[0xa4];
    signed char mTemp_r;
    signed char mTemp_g;
};

extern classEFC_SYS *DAT_700002e0;
extern "C" unsigned int calc_efc_con_set_pos(classEFFECT *, unsigned char,
                                             unsigned char, float *);
extern "C" unsigned int efc_set_path_mass_polygon_move(EFC_PCKT_HEAD *);
extern "C" unsigned int efc_set_pckt_gen_polygon_move(EFC_PCKT_HEAD *);

unsigned int efc_con_set_path_mass_polygon_move(EFC_PCKT_HEAD *p)
{
    classEFC_SYS *sys = DAT_700002e0;
    if (*(int *)((char *)sys + 0x40) != 0) {
        if (calc_efc_con_set_pos((classEFFECT *)sys, sys->mTemp_r,
                                 sys->mTemp_g,
                                 (float *)((char *)p + 0x40)) == 0)
            return 0;
    }
    return efc_set_path_mass_polygon_move(p);
}
