#ifndef RECOVERED_C_MD_SYS_TEX_MOVER_INIT_CPP
#define RECOVERED_C_MD_SYS_TEX_MOVER_INIT_CPP

// Recovered from c_md_sys.cpp: classMD_SYS::tex_mover_init at 0x1497c0.
// Clears the tex-mover enable byte in the class tail.

class classMD_SYS {
public:
    void tex_mover_init();
};

void classMD_SYS::tex_mover_init()
{
    *((unsigned char*)this + 0x10494) = 0;
}

#endif
