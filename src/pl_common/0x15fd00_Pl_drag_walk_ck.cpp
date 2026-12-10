class classPLAYER;

unsigned int Pl_drag_walk_ck(classPLAYER* p)
{
    return *(float *)(((char*)p + 0x6b0)) > 2.0f;
}
