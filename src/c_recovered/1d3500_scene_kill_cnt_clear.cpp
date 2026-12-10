class classENEMY_MAN {
public:
    void scene_kill_cnt_clear(int grp);
};

void classENEMY_MAN::scene_kill_cnt_clear(int grp)
{
    if ((grp < 0) || (grp >= 6)) {
        *(unsigned int *)(((char*)this + 0x2a4)) = 0;
        *(unsigned int *)(((char*)this + 0x304)) = 0;
        *(unsigned int *)(((char*)this + 0x2a8)) = 0;
        *(unsigned int *)(((char*)this + 0x308)) = 0;
        *(unsigned int *)(((char*)this + 0x2ac)) = 0;
        *(unsigned int *)(((char*)this + 0x30c)) = 0;
        *(unsigned int *)(((char*)this + 0x2b0)) = 0;
        *(unsigned int *)(((char*)this + 0x310)) = 0;
        *(unsigned int *)(((char*)this + 0x2b4)) = 0;
        *(unsigned int *)(((char*)this + 0x314)) = 0;
        *(unsigned int *)(((char*)this + 0x2b8)) = 0;
        *(unsigned int *)(((char*)this + 0x318)) = 0;
    }
    else {
        unsigned int idx = (unsigned int)grp << 2;
        *(unsigned int *)(idx + (unsigned int)this + 0x2a4) = 0;
        *(unsigned int *)(idx + (unsigned int)this + 0x304) = 0;
    }
    return;
}
