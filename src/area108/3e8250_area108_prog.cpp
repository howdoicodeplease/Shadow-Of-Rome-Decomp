extern "C" void retail_area108_main__FP9classAREA(void*);
extern "C" int retail_area108_init__FP9classAREA(int);

class classAREA;
void area108_prog(classAREA* pArea, int rno)
{

  if (rno == 0) {
    retail_area108_init__FP9classAREA((int)(pArea));
  }
  else {
    retail_area108_main__FP9classAREA((void*)(pArea));
  }
  return;

}
