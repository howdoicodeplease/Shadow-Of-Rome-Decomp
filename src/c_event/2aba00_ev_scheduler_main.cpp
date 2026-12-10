// Recovered from c_event.cpp: ev_scheduler_main at 0x2aba00, 724 bytes.

#ifndef RECOVERED_EV_SCHEDULER_MAIN_CPP
#define RECOVERED_EV_SCHEDULER_MAIN_CPP

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

class classMESSAGE {
public:
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_check();
};

class classMODEL_SCR {
public:
    void scissor_on();
};

extern classMESSAGE DAT_004f0830;
extern classFADE_TASK DAT_00503b40;
extern classMODEL_SCR DAT_004c45d0;
extern classMODEL_SCR DAT_004c67f0;
extern unsigned int DAT_004bd2f4;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned char DAT_0055140f;
extern short DAT_004f5742;
extern int DAT_004f579c;

class classEVENT {
public:
    char pad0[0x284];
    unsigned int m284;
    char pad288[0x28f - 0x288];
    unsigned char m28f;
    unsigned char m290;
    char pad291[0x29c - 0x291];
    int m29c;
    unsigned short m2a0;
    char pad2a2[4];
    unsigned short m2a6;
    char pad2a8[0x3b0 - 0x2a8];
    unsigned short m3b0;
    unsigned short m3b2;
    unsigned short m3b4;
    unsigned char m3b6;
    unsigned char m3b7;
    char pad3b8[4];
    int m3bc;
    unsigned short m3c0;
    char pad3c2[4];
    unsigned short m3c6;

    int event_main();
    void event_exit();
    unsigned int ev_scheduler_main();
};

unsigned int classEVENT::ev_scheduler_main()
{
    unsigned int ret = 0;
    int result;
    unsigned int pad = DAT_004bd2f4;

    if (DAT_004ea170 & 0x80000) {
        return 0;
    }
    switch (m290) {
    case 0:
        if (DAT_004ea16c & 0x40000000) {
            DAT_004ea16c |= 0x20000;
        }
        m29c = 0;
        m28f = 0;
        m2a0 = 0;
        m2a6 = 0;
        m3bc = 0;
        m3c6 = 0;
        m3c0 = 100;
        m3b4 = 0;
        m3b2 = 0;
        m3b0 = 0;
        m3b6 = 1;
        m3b7 = 1;
        DAT_004c45d0.scissor_on();
        DAT_004c67f0.scissor_on();
        m290++;
    case 1: {
        if (DAT_00503b40.fade_check() == 0 && m2a0 > 5 && !(m284 & 0x8000)) {
            if ((DAT_004ea16c & 0x40000000) && (pad & 8)) {
                m284 |= 0x800;
                m284 &= ~0x1c;
                DAT_00503b40.fade_out(1, 0, 0, 255, 0xfffffd);
                goto skip;
            } else {
                sceVu0IVECTOR size;
                short x = 436;
                DAT_004f0830.get_print_size(size, 667, DAT_0055140f ? 3 : 0, 0x77);
                x -= size[2];
                DAT_004f0830.mess_print(667, DAT_0055140f ? 3 : 0, x, 26, 0x2077, 0xfffffc, 96);
            }
        }
        result = event_main();
    skip:
        if (result != 2) {
            m2a0++;
            m2a6++;
        }
        if (m3c6 && m3c6 == m2a0) {
            m3c6 = 0;
            if (DAT_004f5742 != 0) {
                DAT_004f579c = 1;
            }
        }
        if (result == 2) {
            m290++;
        }
        break;
    }
    case 2:
        event_exit();
    default:
        ret = 1;
        break;
    }
    return ret;
}

#endif
