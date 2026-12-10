class classWORLD_MAP {
public:
    int mNum;
    int** mpTable;
    int* world_route_area_info_get(int i);
};

int* classWORLD_MAP::world_route_area_info_get(int i)
{
    int* result;
    if (i < 0 || i >= mNum || mpTable == 0) {
        result = 0;
    } else {
        result = mpTable[i];
    }
    return result;
}
