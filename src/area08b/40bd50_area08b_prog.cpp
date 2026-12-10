extern "C" int retail_area08b_main__FP9classAREA(int);
extern "C" void retail_area08b_init__FP9classAREA(void*);

class classAREA;
void area08b_prog(classAREA* pArea, int rno)
{

  if (rno == 0) {
    retail_area08b_init__FP9classAREA((void*)(pArea));
  }
  else {
    retail_area08b_main__FP9classAREA((int)(pArea));
  }
  return;

}
