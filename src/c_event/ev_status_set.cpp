class classEVENT {
public:
    unsigned char pad0[0x2b0];
    unsigned char* mpProc;
    unsigned char pad1[0x380 - 0x2b4];
    unsigned char mCtrl_work_status[48];
    int ev_status_set();
};

int classEVENT::ev_status_set()
{
    unsigned char idx;
    unsigned char status;

    mpProc++;
    idx = *mpProc++;
    status = *mpProc++;
    if (*mpProc++ == 0) {
        mCtrl_work_status[idx] &= ~status;
    } else {
        mCtrl_work_status[idx] |= status;
    }
    return 1;
}
