class classWORK_MAN {
public:
    void* file_set_no_work_get(int idx, int type, unsigned int no);
};

void* classWORK_MAN::file_set_no_work_get(int idx, int type, unsigned int no)
{
    int* p = ((int **)((char*)this))[idx];

    while (p != 0) {
        int* sub = *(int **)(((char*)p + 4));
        if ((*(unsigned char *)(((char*)sub + 0)) & 8) == 0 &&
            *(signed char *)(((char*)sub + 0x12)) == type &&
            *(unsigned char *)(((char*)sub + 5)) == no) {
            return sub;
        }
        p = *(int **)(((char*)p));
    }
    return 0;
}
