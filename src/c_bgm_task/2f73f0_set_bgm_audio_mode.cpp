#ifndef RECOVERED_C_BGM_TASK_SET_BGM_AUDIO_MODE_CPP
#define RECOVERED_C_BGM_TASK_SET_BGM_AUDIO_MODE_CPP

// Recovered from c_bgm_task.cpp: classBGM_TASK::set_bgm_audio_mode at
// 0x2f73f0, 104 bytes.  Selects audio mode 0x1000, or 0x8000 when mode is 0,
// and applies it to the four CMS_BGM_STREAM handles at +8.
//
// The zero test must be written `if (!mode)`: `if (mode == 0)` makes MWCC
// zero-extend the unsigned short parameter with andi and shifts the prologue.

class CMS_BGM_STREAM;

extern "C" void Cms_SetAudioMode__FP14CMS_BGM_STREAMUs(
    CMS_BGM_STREAM *, unsigned short);

class classBGM_TASK {
public:
    char pad0[8];
    CMS_BGM_STREAM *mpStream[4];

    void set_bgm_audio_mode(unsigned short mode);
};

void classBGM_TASK::set_bgm_audio_mode(unsigned short mode)
{
    unsigned short str_no;
    unsigned short audio;

    audio = 0x1000;
    if (!mode)
        audio = 0x8000;
    for (str_no = 0; str_no < 4; str_no++)
        Cms_SetAudioMode__FP14CMS_BGM_STREAMUs(mpStream[str_no], audio);
}

#endif
