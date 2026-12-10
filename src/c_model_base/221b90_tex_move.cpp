typedef struct MOD_GROUP_TBL MOD_GROUP_TBL;
class classMODEL_BASE {
public:
    void tex_move(MOD_GROUP_TBL* pGroup_tbl, MOD_GROUP_TBL* pGroup_tbl_o, int ofs_u, int ofs_v);
};

void classMODEL_BASE::tex_move(MOD_GROUP_TBL* pGroup_tbl, MOD_GROUP_TBL* pGroup_tbl_o, int ofs_u, int ofs_v)
{
    unsigned short* dst;
    unsigned short* src;
    unsigned int n;
    src = *(unsigned short **)(((char*)pGroup_tbl_o + 0xc));
    dst = *(unsigned short **)(((char*)pGroup_tbl + 0xc));
    n = (unsigned int)*(unsigned short *)pGroup_tbl;

    do {
        n = n - 1;
        dst[0] = src[0] + ofs_u;
        dst[1] = src[1] + ofs_v;
        src = src + 2;
        dst = dst + 2;
    } while (0 < (int)n);
    return;
}
