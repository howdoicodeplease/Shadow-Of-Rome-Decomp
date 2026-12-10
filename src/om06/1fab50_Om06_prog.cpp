extern unsigned char g_addr_43f300[];

class classOM {
public:
    unsigned char pad[0x14];
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
};

void Om06_prog(classOM* pOm)
{
    if (pOm->a == 0) {
        pOm->a = 1;
        pOm->b = 0;
        pOm->c = 0;
        pOm->d = 0;
        return;
    }
    {
        int idx = pOm->b;
        void (*fn)(classOM*) = ((void (**)(classOM*))g_addr_43f300)[idx];
        fn(pOm);
    }
}
