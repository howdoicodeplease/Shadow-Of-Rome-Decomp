// Recovered from c_memcd.cpp: classMEMCARD::mcd_search_dir_entry
// at 0x1379a0, 180 bytes.
//
// The `unsigned int off` local is load-bearing: it makes the record base the
// first addu operand and gives `i` s0, `countp` s2. The guard reads the count
// through the expression and only then binds countp, which keeps the reload on
// the back edge.

#ifndef RECOVERED_MCD_SEARCH_DIR_ENTRY_CPP
#define RECOVERED_MCD_SEARCH_DIR_ENTRY_CPP

class classMEMCARD {
public:
    int mcd_search_dir_entry(int index, char *name);
};

extern char DAT_004be8c0[];
extern "C" int func_127390(char *, char *);

int classMEMCARD::mcd_search_dir_entry(int index, char *name)
{
    unsigned int off = index * 116;
    char *rec = (char *)(off + (unsigned)this);
    int i = 0;
    if (0 < *(int *)(rec + 0x27c)) {
        char *entry = DAT_004be8c0 + (index << 11);
        int *countp = (int *)(rec + 0x27c);
loop:
        if (func_127390(entry + 0x20, name) == 0)
            return i;
        i++;
        entry += 0x40;
        if (i < *countp)
            goto loop;
    }
    return -1;
}

#endif
