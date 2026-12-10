extern unsigned long DAT_004587f0[];
extern unsigned long DAT_00458ad0[];

unsigned long Emc_condition_convert(unsigned long cond, int which)
{
    unsigned long *e;
    unsigned long acc;
    acc = 0;
    if (which == 0) {
        e = DAT_004587f0;
    }
    else {
        e = DAT_00458ad0;
    }
    while (*e != 0) {
        if ((cond & e[0]) != 0) {
            acc |= 1UL << e[1];
        }
        e += 2;
    }
    return acc;
}
