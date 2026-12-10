// Recovered from c_free_man.cpp: free_mem_load at 0x2f0450, 372 bytes.
// free_mem_load: four inlined free-man lookups

// classFREE_MAN::free_mem_load at 0x2f0450, 372 bytes.

#ifndef RECOVERED_FREE_MEM_LOAD_CPP
#define RECOVERED_FREE_MEM_LOAD_CPP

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

    unsigned char * free_mem_load(int file_id, char * pFn, unsigned char wait);
    int set_free_status(int id)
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
    int get_free_status(int id)
    {
        int i;
        int ret = -1;
        for (i = 0; i < m200; i++) {
            if (id == m0[i].m4) {
                ret = m0[i].mc;
                break;
            }
        }
        return ret;
    }
    int get_free_size(int id)
    {
        int i;
        int ret = 0;
        for (i = 0; i < m200; i++) {
            if (id == m0[i].m4) {
                ret = m0[i].m8;
                break;
            }
        }
        return ret;
    }
    void *get_free_adrs(int id)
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
};

void Dvd_part_load_sub(int, unsigned char *, unsigned int, unsigned int, char *, unsigned char);

unsigned char * classFREE_MAN::free_mem_load(int file_id, char * pFn, unsigned char wait)
{
    unsigned char * pStack;

    pStack = (unsigned char *)get_free_adrs(file_id);
    if (pStack) {
        if ((signed char)get_free_status(file_id) == 0) {
            set_free_status(file_id);
            Dvd_part_load_sub(file_id, pStack, 0, (unsigned int)get_free_size(file_id) >> 11, pFn, wait);
        } else {
            pStack = 0;
        }
    }
    return pStack;
}

#endif
