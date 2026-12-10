// classFREE_MAN::overwrite_check  0x2f0880  (80 bytes)  from c_free_man.cpp
// Retail scans the 32-entry record table downwards from m200-1 and shrinks the
// count as it goes.  The table access must stay an indexed member expression
// (`m0[cnt].m0`); hoisting a pointer local makes MWCC schedule the address
// formation above the guard instead of strength-reducing it into the loop.

class FREE_ENTRY {
public:
    unsigned char *m0;
    char pad[12];
};

class classFREE_MAN {
public:
    FREE_ENTRY m0[32];
    unsigned char m200;
    int overwrite_check(unsigned char *ptr);
};

int classFREE_MAN::overwrite_check(unsigned char *ptr)
{
    int cnt = m200 - 1;
    int ret = 1;
    for (; cnt >= 0; cnt = cnt - 1) {
        if (m0[cnt].m0 >= ptr) {
            break;
        }
        ret = 0;
        m200 = m200 - 1;
    }
    return ret;
}
