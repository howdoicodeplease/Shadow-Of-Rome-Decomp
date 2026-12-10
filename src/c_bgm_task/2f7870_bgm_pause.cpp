class classBGM_TASK {
public:
    void bgm_pause(unsigned char no, unsigned char track, float vol);
};

void classBGM_TASK::bgm_pause(unsigned char no, unsigned char track, float vol)
{
    unsigned int base = (unsigned int)this;
    unsigned int idx = no;
    unsigned char* slot = (unsigned char*)(idx + base);
    unsigned char flags = *(unsigned char *)(slot + 0x38);
    if ((flags & 2) != 0 && (flags & 4) == 0) {
        *(unsigned char *)(slot + 0x30) = 4;
        *(unsigned char *)(slot + 0x34) = 0;
        unsigned int off = idx * 4;
        unsigned int faddr = off + base;
        *(float *)(faddr + 0x4c) = vol;
    }
}
