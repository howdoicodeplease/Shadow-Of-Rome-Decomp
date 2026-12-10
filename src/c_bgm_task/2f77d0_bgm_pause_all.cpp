class classBGM_TASK {
public:
    void bgm_pause_all(unsigned char no, float vol);
};

void classBGM_TASK::bgm_pause_all(unsigned char no, float vol)
{
    for (int i = 0; i < 4; i++) {
        unsigned int idx = i & 0xff;
        unsigned char* slot = (unsigned char*)this + idx;
        unsigned char flags = *(unsigned char *)(slot + 0x38);
        if ((flags & 2) != 0 && (flags & 4) == 0) {
            *(unsigned char *)(slot + 0x30) = 4;
            *(unsigned char *)(slot + 0x34) = 0;
            *(float *)((char*)this + idx * 4 + 0x4c) = vol;
        }
    }
}
