#ifndef RECOVERED_C_SCENARIO_ITEM_CHECK_CPP
#define RECOVERED_C_SCENARIO_ITEM_CHECK_CPP

// Recovered from c_scenario.cpp: classSCENARIO::item_check at 0x219f30, 24 bytes.
// Indexes a 256-byte-stride table by the admin id and returns a byte field.
// The address is built as an integer so the add order is shifted-id first.

class classSCENARIO {
public:
    unsigned char item_check(unsigned char admn_id, unsigned int no);
};

unsigned char classSCENARIO::item_check(unsigned char admn_id, unsigned int no)
{
    unsigned int addr = (admn_id << 8) + (unsigned int)this;
    unsigned char* row = (unsigned char*)addr;
    return row[no + 16];
}

#endif
