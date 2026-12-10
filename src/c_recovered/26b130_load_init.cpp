extern "C" void retail_cam_data_mapping__16classCAMERA_DATAFi(void*, int);

class classCAMERA_DATA;
class classCAMERA_CTRL {
public:
    void load_init(classCAMERA_DATA* pData);
};

void classCAMERA_CTRL::load_init(classCAMERA_DATA* pData)
{
  if (pData == (void *)0x0) {
    *(unsigned int *)this = 0;
    *(unsigned int *)(((char*)this + 4)) = 0;
  }
  else {
    retail_cam_data_mapping__16classCAMERA_DATAFi((void*)(pData), (int)(0));
    *(void **)this = pData;
    *(unsigned int *)(((char*)this + 4)) = *(unsigned int *)(*(int *)this + 8);
    *(unsigned short *)(((char*)this + 0x170)) = 0;
  }
  return;

}
