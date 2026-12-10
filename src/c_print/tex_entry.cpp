#ifndef RECOVERED_C_PRINT_TEX_ENTRY_CPP
#define RECOVERED_C_PRINT_TEX_ENTRY_CPP

// Recovered from c_print.cpp: classPRINT::tex_entry at 0x13d040, 32 bytes.
// Appends a texture handle to the print texture stack.

class classTEX_HANDLE;

class classPRINT {
public:
    unsigned char _pad0[0x1008];
    classTEX_HANDLE* mTexStack[8];
    unsigned char mTexCount;
    void tex_entry(classTEX_HANDLE* pHandle);
};

void classPRINT::tex_entry(classTEX_HANDLE* pHandle)
{
    unsigned int addr = mTexCount * 4;
    addr += (unsigned int)this;
    *((classTEX_HANDLE**)(addr + 0x1008)) = pHandle;
    mTexCount++;
}

#endif
