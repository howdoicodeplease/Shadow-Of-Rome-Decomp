// Recovered from c_prim.cpp: classPRIM_OT::draw at 0x137850, 144 bytes.
//
// The ring-buffer cursor at 0x4ecd3c is advanced in 16-byte steps; the low
// byte of the aligned cursor is compared with the low byte of 0x4ecd40 to
// decide whether the tag wraps.  Retail uses the alpha address as a symbol
// (`addiu` after `lui`), not a literal (`ori`), so 0x4d3b70 is declared and
// defined with --defsym.  The two globals stay absolute because retail loads
// them with `lui at,0x4f; lw ...,-0x32c4(at)`.

extern "C" void* retail_draw_tag_make__12classPRIM_OTFP5QWORDP5QWORD(void*, void*, void*);
extern "C" void retail_entry__11classMD_SYSFPvPvUi(void*, void*, void*, int);
extern unsigned char DAT_004d3b70;

class classPRIM_OT {
public:
    void draw(unsigned int dspl_lv);
};

void classPRIM_OT::draw(unsigned int dspl_lv)
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  void *pvVar2;

  pvVar2 = (void*)(((*(unsigned int*)0x4ecd3c) + 0xf) & 0xfffffff0);
  pvVar1 = *(void **)0x4ecd40;
  if (0xfffa < (int)(((unsigned int)pvVar1 & 0xff) - ((unsigned int)pvVar2 & 0xff))) {
    pvVar1 = (void*)(((char*)pvVar2 + 0xfffa));
  }
  pvVar1 = retail_draw_tag_make__12classPRIM_OTFP5QWORDP5QWORD((void*)(self), (void*)(pvVar2), (void*)(pvVar1));
  retail_entry__11classMD_SYSFPvPvUi((void*)(&DAT_004d3b70), (void*)(pvVar2), (void*)((void *)(((char*)pvVar1 + -0x10))), (int)(dspl_lv));
  *(void **)0x4ecd3c = pvVar1;
  return;

}
