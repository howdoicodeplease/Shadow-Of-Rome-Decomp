class classOM;

void om5d_die(classOM* om)
{
    *(unsigned char *)((char *)om + 0x14) = 2;
    *(unsigned char *)((char *)om + 0x15) = 0;
    *(unsigned char *)((char *)om + 0x16) = 0;
    *(unsigned char *)((char *)om + 0x17) = 0;
}
