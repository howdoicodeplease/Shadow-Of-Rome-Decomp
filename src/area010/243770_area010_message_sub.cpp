// Recovered from area010.cpp: area010_message_sub at 0x243770, 356 bytes.
// area010_message_sub

#ifndef RECOVERED_AREA010_MESSAGE_SUB_CPP
#define RECOVERED_AREA010_MESSAGE_SUB_CPP

// area010_message_sub  0x243770  (356 bytes)
// Tutorial area message step: shows message mess_no after a 30-frame wait;
// once the message is closed either jumps to scene_no (sw 0) or fades out
// to the next tutorial stage (sw 1 or -1) and returns 1.

class classAREA {
public:
    unsigned char m0;               // +0x0
    unsigned char _pad_1[2];
    unsigned char m3;               // +0x3
    unsigned char _pad_4[4];
    short m8;                       // +0x8
    void area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};

class classMESSAGE {
public:
    void set(short no, unsigned char, unsigned int);
};

class classFADE_TASK {
public:
    void fade_out(unsigned short time, unsigned int, unsigned int, unsigned char, unsigned int);
};

extern classMESSAGE DAT_004f0830;
extern short DAT_004f5742;
extern classFADE_TASK DAT_00503b40;
extern short DAT_004be2e0;

int area010_message_sub(classAREA *pArea, unsigned char mess_no, unsigned char scene_no, signed char sw)
{
    int ret;

    ret = 0;
    if (pArea->m0 == 0) {
        if (++pArea->m8 >= 30) {
            pArea->m0++;
            pArea->m8 = 0;
            DAT_004f0830.set(mess_no, 255, 0);
        }
    } else if (DAT_004f5742 == 0) {
        switch (sw) {
        case 1:
            DAT_00503b40.fade_out(30, 0, 0x100000, 255, 0xfffffd);
            pArea->m3 = scene_no;
            DAT_004be2e0 = 41;
            ret = 1;
            break;
        case 0:
            pArea->area_jump_req_set(5, 16, 0, scene_no);
            break;
        case -1:
            DAT_00503b40.fade_out(30, 0, 0x100000, 255, 0xfffffd);
            pArea->m3 = scene_no;
            DAT_004be2e0 = 42;
            ret = 1;
            break;
        }
    }
    return ret;
}

#endif
