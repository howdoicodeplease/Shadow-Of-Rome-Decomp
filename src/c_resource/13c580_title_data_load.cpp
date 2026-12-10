extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern int DAT_00427d60[];

class classRESOURCE {
public:
    void resource_set(int, unsigned char, char*);
    void title_data_load();
};

void classRESOURCE::title_data_load()
{
    unsigned char v;
    if (DAT_0055140f == 0) {
        v = DAT_00551404;
    }
    else {
        v = 0;
    }
    resource_set(DAT_00427d60[v], 2, 0);
}
