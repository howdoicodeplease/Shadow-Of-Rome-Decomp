class classBGM_TASK {
public:
    long bgm_play_ck_all();
    unsigned char _pad[0x30];
    unsigned char mStatus[4];
};

long classBGM_TASK::bgm_play_ck_all()
{
    long r = 0;
    r |= (long)(short)mStatus[0];
    r |= (long)(short)mStatus[1];
    r |= (long)(short)mStatus[2];
    r |= (long)(short)mStatus[3];
    return r;
}
