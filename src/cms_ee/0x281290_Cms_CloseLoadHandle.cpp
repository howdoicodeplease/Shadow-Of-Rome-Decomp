extern int DAT_004b1d00 __attribute__((section(".sdata")));
extern int DAT_00525dd0[];
class CMS_HANDLE {
public:
    char pad0[2];
    signed char state;
};
class CMS_BGM_STREAM {
public:
    int pad0;
    CMS_HANDLE* handle;
};

int Cms_CloseLoadHandle(CMS_BGM_STREAM* pStr)
{
  int r = 0;
  CMS_HANDLE* h = pStr->handle;
  if (h->state == 3) {
    pStr->handle = 0;
    h->state = 0;
    DAT_00525dd0[DAT_004b1d00] = (int)h;
    DAT_004b1d00 = DAT_004b1d00 + 1;
    r = 1;
  }
  return r;
}
