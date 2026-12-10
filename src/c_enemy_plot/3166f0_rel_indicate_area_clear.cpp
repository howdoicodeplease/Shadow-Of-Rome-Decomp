class classCHARACTER;

class classENEMY_PLOT {
public:
    int m0;
    int m4;
    int m8;
    unsigned char* m0c;
    void rel_indicate_area_clear(int a, int b, classCHARACTER* c);
};

void classENEMY_PLOT::rel_indicate_area_clear(int a, int b, classCHARACTER* c)
{
unsigned char* p = m0c;
int i;

    for (i = 0; i < m8; i++) {
        if (*(unsigned char *)(p + 1) == a &&
            (*(unsigned char *)(p + 2) == b || b == -1) &&
            *(int *)(p + 0xc) == (int)c) {
            *(int *)(p + 0xc) = 0;
        }
        p += 112;
    }
}
