extern unsigned char g_addr_451fc0[];
extern unsigned char g_addr_4be354[];
extern unsigned char g_addr_4be35a[];

// Recovered from c_area.cpp: Pl_wep_set at 0x1e6230, 100 bytes.
// The three tables are addressed through linker symbols so that the compiler
// materialises them with lui/addiu exactly as retail does.

void Pl_wep_set(unsigned char pl_no, unsigned char parts_no, unsigned char wep_id)
{
    unsigned char* p;

    p = (unsigned char*)(g_addr_4be354 + pl_no * 136 + parts_no * 8);
    *(unsigned short*)p = wep_id;
    *(unsigned short*)(g_addr_4be35a + pl_no * 136 + parts_no * 8) =
        *(short*)(g_addr_451fc0 + wep_id * 40);
}
