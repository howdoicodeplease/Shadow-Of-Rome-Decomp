// CPK_get_type  0x29ff40  (88 bytes)  from bzip2.cpp
// Validates the "CPK" magic one byte at a time and returns the numeric type
// digit that follows it, or -1 when any magic byte differs.
//
// Separate `if` returns are required; the short-circuit `||` form lays the
// branches out differently.  This unit uses the 3.0-011126 toolchain.

unsigned int CPK_get_type(void *pSrc)
{
    unsigned char *pHeader = (unsigned char *)pSrc;
    if (pHeader[0] != 'C') {
        return 0xffffffff;
    }
    if (pHeader[1] != 'P') {
        return 0xffffffff;
    }
    if (pHeader[2] != 'K') {
        return 0xffffffff;
    }
    return pHeader[3] - '0';
}
