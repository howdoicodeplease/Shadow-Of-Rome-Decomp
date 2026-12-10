class MD_PARTS_WORK;

MD_PARTS_WORK* get_ex_parts_work(MD_PARTS_WORK* p, unsigned int id)
{
    MD_PARTS_WORK* q = *(MD_PARTS_WORK **)(((char*)p + 0x20));

    while (q != 0) {
        if (*(unsigned int *)(q) == id) {
            break;
        }
        q = *(MD_PARTS_WORK **)(((char*)q + 4));
    }
    return q;
}
