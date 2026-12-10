struct MD_OBJ_GROUP_ENV {
    char pad0[0x20];
    unsigned long long m20;
};

struct MD_PARTS_WORK {
    char pad0[1];
    unsigned char num;
    char pad1[0xc - 2];
    MD_OBJ_GROUP_ENV** ppGroup_env;
    char pad2[384 - 0x10];
};

class classMODEL_BASE {
public:
    char pad0[0x7c];
    MD_PARTS_WORK* m7c;
    void set_parts_tex1(unsigned int parts_no, unsigned int lcm, unsigned int lv,
                        unsigned int mmag, unsigned int mmin, unsigned int l,
                        unsigned int k);
};

void classMODEL_BASE::set_parts_tex1(unsigned int parts_no, unsigned int lcm,
                                     unsigned int lv, unsigned int mmag,
                                     unsigned int mmin, unsigned int l,
                                     unsigned int k)
{
    MD_PARTS_WORK* pPw = &m7c[parts_no];
    MD_OBJ_GROUP_ENV** ppGroup_env = pPw->ppGroup_env;
    int i = pPw->num;
    unsigned long long val = (unsigned long long)lcm
        | ((unsigned long long)lv << 2)
        | ((unsigned long long)mmag << 5)
        | ((unsigned long long)mmin << 6)
        | ((unsigned long long)l << 19)
        | ((unsigned long long)k << 32);
    do {
        *(unsigned long long *)((char *)(*ppGroup_env) + 0x20) = val;
        ppGroup_env++;
    } while (--i > 0);
}
