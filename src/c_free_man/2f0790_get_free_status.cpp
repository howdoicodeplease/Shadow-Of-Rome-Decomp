// get_free_status  0x2f0790  (80 bytes)  from c_free_man.cpp
// classFREE_MAN::get_free_status.  Returns the status byte of the 16-byte free
// entry with matching id, or -1 when none matches.
//
// The result local must be initialised to -1 and assigned before the break; the
// indexed access in the match arm is what makes the status load use the loop
// counter (retail's `sll ... i*16 + this`).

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

    int get_free_status(int id);
};

int classFREE_MAN::get_free_status(int id)
{
    int ret = -1;
    int i;
    for (i = 0; i < m200; i++) {
        if (id == m0[i].m4) {
            ret = m0[i].mc;
            break;
        }
    }
    return ret;
}
