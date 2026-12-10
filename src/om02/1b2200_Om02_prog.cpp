extern unsigned char g_addr_437500[];

class classOM {
public:
    unsigned char pad[0x14];
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
};

void Om02_prog(classOM* pOm)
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
        void (*fn)(classOM*) = ((void (**)(classOM*))g_addr_437500)[idx];
        fn(pOm);
    }
}
