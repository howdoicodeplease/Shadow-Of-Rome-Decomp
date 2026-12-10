extern "C" void retail_area022_main__FP9classAREA(void*);
extern "C" void retail_area022_init__FP9classAREA(void*);

class classAREA;
void area022_prog(classAREA* pArea, int rno)
{

  if (rno == 0) {
    retail_area022_init__FP9classAREA((void*)(pArea));
  }
  else {
    retail_area022_main__FP9classAREA((void*)(pArea));
  }
  return;

}
