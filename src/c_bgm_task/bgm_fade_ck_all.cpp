class classBGM_TASK {
public:
    long bgm_fade_ck_all();
    unsigned char _pad[0x38];
    unsigned char mAttr[4];
};

long classBGM_TASK::bgm_fade_ck_all()
{
    long r = 0;
    r |= (long)(short)(mAttr[0] & 0x10);
    r |= (long)(short)(mAttr[1] & 0x10);
    r |= (long)(short)(mAttr[2] & 0x10);
    r |= (long)(short)(mAttr[3] & 0x10);
    return r;
}
