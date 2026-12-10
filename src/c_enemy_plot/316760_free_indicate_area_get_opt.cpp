class classENEMY_PLOT {
public:
    unsigned char* free_indicate_area_get_opt(int a, int b, int c);
    unsigned char* free_indicate_area_get(int a, int b);
};

unsigned char* classENEMY_PLOT::free_indicate_area_get_opt(int a, int b, int c)
{
unsigned char* p = *(unsigned char **)((char*)this + 0xc);
int i;
int count = *(int *)((char*)this + 8);

    for (i = 0; i < count; i++) {
        if (*(unsigned char *)(p + 1) == a &&
            (*(unsigned char *)(p + 2) == b || b == -1) &&
            *(int *)(p + 0xc) == 0) {
            return p;
        }
        p += 112;
    }
    return 0;
}
