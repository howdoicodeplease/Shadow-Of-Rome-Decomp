extern "C" int FUN_001a70c0(void *);

extern "C" void Efc08_Entry(void *p)
{
    switch (*(unsigned char *)((char *)p + 3)) {
    case 0:
        FUN_001a70c0(p);
        break;
    default:
        break;
    }
}
