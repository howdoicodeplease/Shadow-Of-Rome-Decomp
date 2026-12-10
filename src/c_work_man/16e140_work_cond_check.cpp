class classWORK_MAN {
public:
    int work_cond_check(int idx, unsigned long mask, int flag);
};

int classWORK_MAN::work_cond_check(int idx, unsigned long mask, int flag)
{
    int* p = ((int **)((char*)this))[idx];

    while (p != 0) {
        int* sub = *(int **)(((char*)p + 4));
        if ((*(unsigned char *)(((char*)sub + 0)) & 8) == 0) {
            if (flag == 0) {
                if ((*(unsigned long *)(((char*)sub + 0x20)) & mask) != 0) {
                    return 1;
                }
            }
            else {
                if ((*(unsigned long *)(((char*)sub + 0x30)) & mask) != 0) {
                    return 1;
                }
            }
        }
        p = *(int **)(((char*)p));
    }
    return 0;
}
