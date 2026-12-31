// 007CBD70: FP1 header; Rotate_007CBD70(float, const float&, float) row order y,x,z; w = v*inv; w += pos; *out = w (shares the temp slot)
#include "cS3DVector3.h"
#include "cS3DVector2.h"

extern const float g_one_B0DC3C_007CBD70;
struct Xf_7CB_007CBD70 {
    void *vt; float r[3][3]; float t[3]; float scale;
    cS3DVector3 R2(float v_x, const float &v_y, float v_z) const
    {
        return cS3DVector3(v_y * r[1][0] + v_x * r[0][0] + r[2][0] * v_z,
                      v_y * r[1][1] + v_x * r[0][1] + r[2][1] * v_z,
                      v_y * r[1][2] + v_x * r[0][2] + r[2][2] * v_z);
    }
    cS3DVector3 Rotate_007CBD70(const cS3DVector3& v) const
    {
        return cS3DVector3(v.y * r[1][0] + v.x * r[0][0] + v.z * r[2][0],
                      v.y * r[1][1] + v.x * r[0][1] + v.z * r[2][1],
                      v.y * r[1][2] + v.x * r[0][2] + v.z * r[2][2]);
    }
};
struct Cam_7CB_007CBD70 { Xf_7CB_007CBD70 *ViewXform(); };
struct CamCtl_7CB_007CBD70 {
    char pad_0xad[0xc]; Cam_7CB_007CBD70 *cam; cS3DVector3 pos;
    void ConvertCameraPlanePointToWorldPoint(const cS3DVector2 &p, cS3DVector3 *out);
};
#pragma code_seg(".text$007CBD70")
void CamCtl_7CB_007CBD70::ConvertCameraPlanePointToWorldPoint(const cS3DVector2 &p, cS3DVector3 *out)
{
    cS3DVector2 q = p;
    Xf_7CB_007CBD70 *xf = cam->ViewXform();
    cS3DVector3 v = xf->R2(q.x, q.y, 0.0f);
    float inv = g_one_B0DC3C_007CBD70 / xf->scale;
    cS3DVector3 w = v * inv;
    w += pos;
    *out = w;
}
#pragma code_seg()
