// set_free_status  0x2f0730  (96 bytes)  from c_free_man.cpp
// classFREE_MAN::set_free_status.  Finds the 16-byte free entry with matching
// id: returns its status byte, or when that is zero sets it to 1 and returns 1.
// Returns -1 when no entry matches.
//
// The status must be read into `ret` first and then tested (`ret = m0[i].mc;
// if (ret == 0) { ... }`); testing m0[i].mc in place makes MWCC emit an extra
// branch to a second loop-exit block.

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

    int set_free_status(int id);
};

int classFREE_MAN::set_free_status(int id)
{
    int ret = -1;
    int i;
    for (i = 0; i < m200; i++) {
        if (id == m0[i].m4) {
            ret = m0[i].mc;
            if (ret == 0) {
                m0[i].mc = 1;
                ret = 1;
            }
            break;
        }
    }
    return ret;
}
