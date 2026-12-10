extern unsigned char* DAT_004bf9e4[];
extern unsigned int DAT_004bfa04;

class classEVENT {
public:
    unsigned char pad0[0x28e];
    unsigned char mScript_version;
    unsigned char pad1[0x2a0 - 0x28f];
    unsigned short mFrame_cnt;
    unsigned char pad2[0x2b0 - 0x2a2];
    unsigned char* mpProc;
    unsigned char* mpRet_proc;
    int ev_script_call();
};

int classEVENT::ev_script_call()
{
    unsigned char id;

    mpProc++;
    id = *mpProc++;
    mpRet_proc = mpProc;
    unsigned char* p;
    if (DAT_004bfa04 <= id) {
        p = 0;
    } else {
        p = DAT_004bf9e4[id];
    }
    mpProc = p + 8;
    mScript_version = p[4];
    mFrame_cnt = 0;
    return 1;
}
