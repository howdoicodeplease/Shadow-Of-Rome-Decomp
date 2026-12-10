class classENEMY_PLOT {
public:
    int m0;
    int m4;
    int m8;
    unsigned char* m0c;
    void indicate_area_manage();
};

void classENEMY_PLOT::indicate_area_manage()
{
unsigned char* p = m0c;
int i;

    for (i = 0; i < m8; i++) {
        unsigned char* q = *(unsigned char **)(p + 0xc);
        if (q != 0 && ((*(unsigned char *)q & 8) != 0 ||
                       *(short *)(q + 0x382) < 0)) {
            *(unsigned char **)(p + 0xc) = 0;
        }
        p += 112;
    }
}
