class classENEMY_MAN {
public:
    unsigned char pad[0x34c];
    int m0;
    int m1;
    int m2;
    int m3;
    int m4;
    int m5;
    int append_rest_num_get(int no);
};

int classENEMY_MAN::append_rest_num_get(int no)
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
    return *(int *)((char *)(off + (unsigned int)this) + 0x34c);
}
