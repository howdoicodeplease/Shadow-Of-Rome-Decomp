class classCTRL;

void ctrl2d00_move_main(classCTRL* self)
{
    switch (*(unsigned char *)0x53e30f) { case 2:
    if (*(unsigned short *)0x53e326 == 1) {
        *(unsigned char *)0x4e74a5 = 1;
    }
    break; }
}

