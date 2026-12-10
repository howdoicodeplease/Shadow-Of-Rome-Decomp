#ifndef RECOVERED_C_SAVELOAD_ICON_ADR_SET_CPP
#define RECOVERED_C_SAVELOAD_ICON_ADR_SET_CPP

// Recovered from c_saveload.cpp: classSAVELOAD::icon_adr_set at 0x33f330,
// 48 bytes. Appends an icon buffer and size to the save-load table.

class classSAVELOAD {
public:
    void icon_adr_set(unsigned char* ptr, int size);
};

void classSAVELOAD::icon_adr_set(unsigned char* ptr, int size)
{
    unsigned char index = *(unsigned char*)((char*)this + 0x4a);
    *(unsigned char**)((char*)this + 0x30 + index * 4) = ptr;
    *(int*)((char*)this + 0x3c + index * 4) = size;
    *(unsigned char*)((char*)this + 0x4a) = index + 1;
}

#endif
