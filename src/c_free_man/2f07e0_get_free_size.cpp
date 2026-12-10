// get_free_size  0x2f07e0  (80 bytes)  from c_free_man.cpp
// classFREE_MAN::get_free_size.  Returns the size field (+8) of the 16-byte free
// entry with matching id, or 0 when none matches.

class FREE_ENTRY {
public:
    void *m0;
    int m4;
    int m8;
    signed char mc;
    char pad[3];
};

class classFREE_MAN {
public:
    FREE_ENTRY m0[32];
    unsigned char m200;

    int get_free_size(int id);
};

int classFREE_MAN::get_free_size(int id)
{
    int ret = 0;
    int i;
    for (i = 0; i < m200; i++) {
        if (id == m0[i].m4) {
            ret = m0[i].m8;
            break;
        }
    }
    return ret;
}
