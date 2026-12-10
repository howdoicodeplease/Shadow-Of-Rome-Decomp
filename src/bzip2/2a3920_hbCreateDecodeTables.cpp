// bzip2 Huffman decode tables at 0x2a3920.
// Reuse i across the loops to preserve CodeWarrior register allocation.
void hbCreateDecodeTables(int* limit, int* base, int* perm, unsigned char* length, int minLen, int maxLen, int alphaSize)
{
    int i, j, pp, vec;
    pp = 0;
    for (i = minLen; i <= maxLen; ++i)
        for (j = 0; j < alphaSize; ++j)
            if (length[j] == i)
                perm[pp++] = j;

    for (i = 0; i < 23; ++i)
        base[i] = 0;
    for (i = 0; i < alphaSize; ++i)
        base[length[i] + 1]++;
    for (i = 1; i < 23; ++i)
        base[i] += base[i - 1];

    for (i = 0; i < 23; ++i)
        limit[i] = 0;
    vec = 0;
    for (i = minLen; i <= maxLen; ++i) {
        vec += base[i + 1] - base[i];
        limit[i] = vec - 1;
        vec <<= 1;
    }
    for (i = minLen + 1; i <= maxLen; ++i)
        base[i] = ((limit[i - 1] + 1) << 1) - base[i];
}
