class classENEMY_MAN {
public:
    unsigned char pad[0x2d4];
    int m0;
    int m1;
    int m2;
    int m3;
    int m4;
    int m5;
    int scene_kill_char_cnt_get(int no);
};

int classENEMY_MAN::scene_kill_char_cnt_get(int no)
{
    int result = 0;
    if (no < 0 || no >= 6) {
        result += m0;
        result += m1;
        result += m2;
        result += m3;
        result += m4;
        result += m5;
        return result;
    }
    unsigned int off = no * 4;
    return *(int *)((char *)(off + (unsigned int)this) + 0x2d4);
}
