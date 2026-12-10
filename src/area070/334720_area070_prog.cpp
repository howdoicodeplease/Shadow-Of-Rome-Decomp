extern "C" void retail_area070_main__FP9classAREA(void*);
extern "C" void retail_area070_init__FP9classAREA(void*);

class classAREA;
void area070_prog(classAREA* pArea, int rno)
{

  if (rno == 0) {
    retail_area070_init__FP9classAREA((void*)(pArea));
  }
  else {
    retail_area070_main__FP9classAREA((void*)(pArea));
  }
  return;

}
