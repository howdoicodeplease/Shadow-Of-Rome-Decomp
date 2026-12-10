// Recovered from cpsnd_e.cpp: CpMakeSnddrvInitStr at 0x149290, 540 bytes.
// small clean C

// CpMakeSnddrvInitStr at 0x149290, 540 bytes. Recovered from cpsnd_e.c.
// Formats the ten sound-driver thread parameters as decimal strings and
// packs them, NUL-separated, into s (the IOP module argument block).
// Returns the packed length, or 0 (after a warning) when it exceeds 250.

#ifndef RECOVERED_CPMAKESNDDRVINITSTR_CPP
#define RECOVERED_CPMAKESNDDRVINITSTR_CPP

struct arg_cpdriverthread {
    int c0e;
    int c1e;
    int iflg;
    int tspc;
    unsigned short dth;
    unsigned short crth;
    unsigned short cr2th;
    unsigned short weth;
    unsigned short adsth;
    unsigned short comod;
};

extern unsigned short DAT_004b1be4 __attribute__((section(".sdata")));
extern char DAT_0049df50[];
extern char DAT_0049df58[];
extern char DAT_0049df60[];

extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" char *strchr(const char *, int);
extern "C" void FUN_00126f60(char *, ...);

extern "C" char CpMakeSnddrvInitStr(char *s, arg_cpdriverthread *arg)
{
    char *p;
    unsigned char ret;
    char c0e[16];
    char c1e[16];
    char iflg[16];
    char tspc[16];
    char dth[16];
    char crth[16];
    char cr2th[16];
    char weth[16];
    char adsth[16];
    char comod[16];

    sprintf(c0e, DAT_0049df50, arg->c0e);
    sprintf(c1e, DAT_0049df50, arg->c1e);
    sprintf(iflg, DAT_0049df50, arg->iflg);
    sprintf(tspc, DAT_0049df58, arg->tspc);
    sprintf(dth, DAT_0049df58, arg->dth);
    sprintf(crth, DAT_0049df58, arg->crth);
    sprintf(cr2th, DAT_0049df58, arg->cr2th);
    sprintf(weth, DAT_0049df58, arg->weth);
    sprintf(adsth, DAT_0049df58, arg->adsth);
    sprintf(comod, DAT_0049df58, arg->comod);
    DAT_004b1be4 = arg->comod;
    p = s;
    p = strchr(strcpy(p, c0e), 0) + 1;
    p = strchr(strcpy(p, c1e), 0) + 1;
    p = strchr(strcpy(p, iflg), 0) + 1;
    p = strchr(strcpy(p, tspc), 0) + 1;
    p = strchr(strcpy(p, dth), 0) + 1;
    p = strchr(strcpy(p, crth), 0) + 1;
    p = strchr(strcpy(p, cr2th), 0) + 1;
    p = strchr(strcpy(p, weth), 0) + 1;
    p = strchr(strcpy(p, adsth), 0) + 1;
    p = strchr(strcpy(p, comod), 0) + 1;
    if ((unsigned char)(p - s) >= 251) {
        FUN_00126f60(DAT_0049df60);
        ret = 0;
    } else {
        ret = p - s;
    }
    return ret;
}

#endif
