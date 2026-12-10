// Recovered from c_event.cpp: ev_camera_sub at 0x2a7b80, 504 bytes.
// event camera f-curve evaluation

// Recovered from c_event.cpp: classEVENT::ev_camera_sub at 0x2a7b80, 504 bytes.
// classEVENT::ev_camera_sub: evaluates one event camera f-curve at the cut's
// current frame. The keys before and after the frame are found; between
// them the value is held (type 1), interpolated linearly (type 2) or along
// a cubic Bezier through the keys' tangents (type 3). Outside the keys the
// nearest key's value is used.

#ifndef RECOVERED_EV_CAMERA_SUB_CPP
#define RECOVERED_EV_CAMERA_SUB_CPP

struct _FCURVEKEY_DATA {
    unsigned short frame;              // +0x0
    unsigned short type;               // +0x2
    float value;                       // +0x4
    unsigned char _pad_8[8];
    float in;                          // +0x10
    float out;                         // +0x14
};

struct _EVCAM_DATA {
    unsigned char _pad_0[4];
    float value;                       // +0x4
    unsigned int ofs;                  // +0x8
    unsigned int num;                  // +0xc
};

class classEVENT {
public:
    unsigned char _pad_0[678];
    unsigned short mCut_frame_cnt; // +0x2a6
    void ev_camera_sub(_EVCAM_DATA * mpEvcam, unsigned char * pFcvTop);
};

void classEVENT::ev_camera_sub(_EVCAM_DATA * mpEvcam, unsigned char * pFcvTop)
{
    _FCURVEKEY_DATA *pFcv;
    _FCURVEKEY_DATA *pFcvPrev;
    _FCURVEKEY_DATA *pFcvNext;
    float t;
    float p0;
    float p3;
    unsigned short now_frame;
    unsigned int i;

    if (mpEvcam->num == 0) {
        mpEvcam->value = 0.0f;
        return;
    }
    pFcv = (_FCURVEKEY_DATA *)(pFcvTop + mpEvcam->ofs);
    now_frame = mCut_frame_cnt;
    pFcvNext = 0;
    pFcvPrev = 0;
    for (i = 0; i < mpEvcam->num; i++, pFcv++) {
        if (pFcv->frame == now_frame) {
            pFcvPrev = pFcv;
            break;
        }
        if (pFcv->frame < now_frame) {
            pFcvPrev = pFcv;
        } else if (now_frame < pFcv->frame) {
            pFcvNext = pFcv;
            break;
        }
    }
    if (pFcvPrev != 0 && pFcvNext != 0) {
        switch (pFcvPrev->type) {
        case 1:
            mpEvcam->value = pFcvPrev->value;
            break;
        case 2:
            t = (float)(now_frame - pFcvPrev->frame) / (float)(pFcvNext->frame - pFcvPrev->frame);
            mpEvcam->value = pFcvPrev->value + t * (pFcvNext->value - pFcvPrev->value);
            break;
        case 3:
            t = (float)(now_frame - pFcvPrev->frame) / (float)(pFcvNext->frame - pFcvPrev->frame);
            p0 = pFcvPrev->value;
            p3 = pFcvNext->value;
            mpEvcam->value = (pFcvNext->in + p3) * ((1.0f - t) * (3.0f * (t * t)))
                           + (p0 * ((1.0f - t) * ((1.0f - t) * (1.0f - t)))
                              + (pFcvPrev->out + p0) * (3.0f * t * ((1.0f - t) * (1.0f - t))))
                           + p3 * (t * (t * t));
            break;
        }
    } else if (pFcvPrev == 0) {
        mpEvcam->value = pFcvNext->value;
    } else if (pFcvNext == 0) {
        mpEvcam->value = pFcvPrev->value;
    }
}

#endif
