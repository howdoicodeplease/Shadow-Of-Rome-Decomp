class classMODEL_BASE {
public:
    int get_parts_no(unsigned int unique_id);
};

int classMODEL_BASE::get_parts_no(unsigned int unique_id)
{
    unsigned int* self = (unsigned int*)this;
    int n = *(unsigned short *)(((char*)self + 0x68));
    int i = 0;
    if (0 < n) {
        int p = *(int *)(((char*)self + 0x78));
        do {
            if (*(unsigned int *)(p + 0x58) == unique_id) break;
            i = i + 1;
            p = p + 0x50;
        } while (i < n);
    }
    if (i == n) {
        i = -1;
    }
    return i;
}
