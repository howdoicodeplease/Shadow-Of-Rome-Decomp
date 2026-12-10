class classWORK_MAN {
public:
    void* set_no_work_get(int idx, unsigned int type);
};

void* classWORK_MAN::set_no_work_get(int idx, unsigned int type)
{
    int* p = ((int **)((char*)this))[idx];

    while (p != 0) {
        int* sub = *(int **)(((char*)p + 4));
        if ((*(unsigned char *)(((char*)sub + 0)) & 8) == 0 &&
            *(unsigned char *)(((char*)sub + 5)) == type) {
            return sub;
        }
        p = *(int **)(((char*)p));
    }
    return 0;
}
