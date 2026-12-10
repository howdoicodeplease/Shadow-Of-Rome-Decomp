class classMESSAGE { public: void default_data_init(); int mField; };

void classMESSAGE::default_data_init()
{
    *(unsigned short*)((char*)this + 0x4f30) = 1;
    *(unsigned short*)((char*)this + 0x4f28) = 0x30;
    *(unsigned short*)((char*)this + 0x4f2a) = 0x15a;
    *(unsigned short*)((char*)this + 0x4f16) = 0x100;
    *(unsigned short*)((char*)this + 0x4f18) = 3;
    *(unsigned short*)((char*)this + 0x4f1a) = 0;
    *(unsigned short*)((char*)this + 0x4f1c) = 1;
    *(unsigned short*)((char*)this + 0x4f82) = 0;
    *(unsigned short*)((char*)this + 0x4f34) = 7;
    *(unsigned short*)((char*)this + 0x4f36) = 7;
    *(unsigned char*)((char*)this + 0x4eff) = 0x60;
    *(unsigned short*)((char*)this + 0x4f82) = 0;
    *(unsigned char*)((char*)this + 0x4f02) = *(unsigned char*)((char*)this + 0x4f01);
    *(unsigned int*)((char*)this + 0x4f60) = 0;
    *(unsigned int*)((char*)this + 0x4f68) = 0x200001;
    *(unsigned int*)((char*)this + 0x4f6c) = 0;
    *(unsigned int*)((char*)this + 0x4f64) = 0;
    *(unsigned short*)((char*)this + 0x4f22) = 0;
    *(unsigned char*)((char*)this + 0x4f00) = *(unsigned char*)((char*)this + 0x4eff);
    *(unsigned short*)((char*)this + 0x4f80) = 0;
    *(unsigned char*)((char*)this + 0x4f07) = 0;
    *(unsigned short*)((char*)this + 0x4f3c) = 0x200;
    *(unsigned short*)((char*)this + 0x4f3e) = 0;
    *(unsigned short*)((char*)this + 0x4f40) = 0x1c0;
    *(unsigned short*)((char*)this + 0x4f42) = 0;
}
