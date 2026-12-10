extern short DAT_004be348[];
extern short DAT_004be34a[];
extern short DAT_004be34c[];
extern short DAT_004be34e[];
extern "C" int retail_get_parts_no__15classMODEL_BASEFUi(void*, unsigned int);
extern "C" int retail_parts_disp_off__15classMODEL_BASEFi(void*, int);

struct MODEL_BASE {
    unsigned char pad[1];
};

class classPLAYER {
public:
    unsigned char pad0[0x50];
    MODEL_BASE model;
};

void Pl00_init(classPLAYER* pPl)
{
  *(short *)(((char*)pPl + 0x380)) =
       DAT_004be34a[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(short *)(((char*)pPl + 0x382)) =
       DAT_004be348[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(short *)(((char*)pPl + 0x384)) =
       DAT_004be34e[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(short *)(((char*)pPl + 0x388)) =
       DAT_004be34c[*(unsigned char *)(((char*)pPl + 0x6c2)) * 68];
  *(unsigned int *)(((char*)pPl + 0x300)) = 0x43390000;
  *(unsigned short *)(((char*)pPl + 0x304)) = 80;
  *(unsigned short *)(((char*)pPl + 0x5e4)) = 1000;
  *(short *)(((char*)pPl + 0x5e8)) = -1;
  *(unsigned short *)(((char*)pPl + 0x386)) = 0;
  *(unsigned long *)(((char*)pPl + 0x448)) = 0x1001;
  if (*(unsigned char *)(((char*)pPl + 2)) == 1) {
    int r = retail_get_parts_no__15classMODEL_BASEFUi((void*)(&pPl->model), 0xe634b6e8);
    retail_parts_disp_off__15classMODEL_BASEFi((void*)(&pPl->model), r);
  }
  return;

}
