// get_free_adrs  0x2f0830  (80 bytes)  from c_free_man.cpp
// classFREE_MAN::get_free_adrs.  Returns the address field (+0) of the 16-byte
// free entry with matching id, or null when none matches.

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

    void *get_free_adrs(int id);
};

void *classFREE_MAN::get_free_adrs(int id)
{
    void *ret = 0;
    int i;
    for (i = 0; i < m200; i++) {
        if (id == m0[i].m4) {
            ret = m0[i].m0;
            break;
        }
    }
    return ret;
}
