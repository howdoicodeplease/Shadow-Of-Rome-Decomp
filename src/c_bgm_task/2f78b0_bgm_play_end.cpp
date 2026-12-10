class classBGM_TASK {
public:
    void bgm_play_end(unsigned char no, unsigned char track, float vol);
};

void classBGM_TASK::bgm_play_end(unsigned char no, unsigned char track, float vol)
{
    unsigned int base = (unsigned int)this;
    unsigned int idx = no;
    unsigned char* slot = (unsigned char*)(idx + base);
    if (*(unsigned char *)(slot + 0x38) & 2) {
        *(unsigned char *)(slot + 0x30) = 3;
        *(unsigned char *)(slot + 0x38) &= ~4;
        *(unsigned char *)(slot + 0x38) |= 0x10;
        *(unsigned char *)(slot + 0x34) = 0;
        unsigned int off = idx * 4;
        unsigned int faddr = off + base;
        float* fp = (float *)(faddr + 0x4c);
        *fp = vol;
        if (*(unsigned char *)(slot + 0x38) & 4) {
            *(unsigned int *)fp = 0;
        }
    } else {
        *(unsigned char *)(slot + 0x30) = 0;
    }
}
