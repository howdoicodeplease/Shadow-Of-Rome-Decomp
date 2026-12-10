extern "C" void retail_area071_main__FP9classAREA(void*);
extern "C" void retail_area071_init__FP9classAREA(void*);

class classAREA;
void area071_prog(classAREA* pArea, int rno)
{

  if (rno == 0) {
    retail_area071_init__FP9classAREA((void*)(pArea));
  }
  else {
    retail_area071_main__FP9classAREA((void*)(pArea));
  }
  return;

}
