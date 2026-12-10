class classRESOURCE {
public:
    void resource_set(int, unsigned char, char*);
    void palselect_data_load(int type);
};

void classRESOURCE::palselect_data_load(int type)
{
    switch (type) {
    case 0:
        resource_set(296, 2, 0);
        break;
    case 1:
    default:
        resource_set(295, 2, 0);
        break;
    case 2:
        resource_set(571, 2, 0);
        break;
    }
}
