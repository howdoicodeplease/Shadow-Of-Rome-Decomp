// Recovered from c_event.cpp: ev_fade_set at 0x2a8f50, 384 bytes.
// small thread clean C

#ifndef RECOVERED_EV_FADE_SET_CPP
#define RECOVERED_EV_FADE_SET_CPP

// classEVENT::ev_fade_set  0x2a8f50  (384 bytes)  from c_event.cpp
// Event command: fade type (1 = in, else out), 16-bit time and an RGB
// colour from the script, started on the fade task.  Skipped (6 bytes)
// while the event is being skipped.

class classFADE_TASK {
public:
    void fade_in(unsigned short time, unsigned int color, unsigned int mode, unsigned char alpha, unsigned int prio);
    void fade_out(unsigned short time, unsigned int color, unsigned int mode, unsigned char alpha, unsigned int prio);
};

extern classFADE_TASK DAT_00503b40;

class classEVENT {
public:
    unsigned char _pad_0[0x284];
    unsigned int mFlag;             // +0x284
    unsigned char _pad_288[0x2b0 - 0x288];
    unsigned char *mpScript;        // +0x2b0
    int ev_fade_set(void);
};

int classEVENT::ev_fade_set(void)
{
    unsigned int r;
    unsigned int g;
    unsigned int b;
    short timer;

    mpScript++;
    if (!(mFlag & 0x802)) {
        if (*mpScript++ == 1) {
            timer = mpScript[0] | (mpScript[1] << 8);
            mpScript += 2;
            r = *mpScript++;
            g = *mpScript++;
            b = *mpScript++;
            DAT_00503b40.fade_in(timer, r + (g << 8) + (b << 16), 0, 255, 0xfffffd);
        } else {
            timer = mpScript[0] | (mpScript[1] << 8);
            mpScript += 2;
            r = *mpScript++;
            g = *mpScript++;
            b = *mpScript++;
            DAT_00503b40.fade_out(timer, r + (g << 8) + (b << 16), 0, 255, 0xfffffd);
        }
    } else {
        mpScript += 6;
    }
    return 1;
}

#endif
