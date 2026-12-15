#ifndef NNSG3D_GLBSTATE_INLINE_H_
#define NNSG3D_GLBSTATE_INLINE_H_

#ifdef __cplusplus
extern "C" {
#endif

NNS_G3D_INLINE void NNS_G3dGlbLookAt (const VecFx32 * camPos, const VecFx32 * camUp, const VecFx32 * target)
{
    NNS_G3dGlb.camPos = *camPos;
    NNS_G3dGlb.camUp = *camUp;
    NNS_G3dGlb.camTarget = *target;
    MTX_LookAt(camPos, camUp, target, &NNS_G3dGlb.cameraMtx);
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVCAMERA_UPTODATE |
                         NNS_G3D_GLB_FLAG_BASECAMERA_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVBASECAMERA_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);

}

NNS_G3D_INLINE void NNS_G3dGlbFrustum (fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f)
{
    MTX_Frustum(t,
                b,
                l,
                r,
                n,
                f,
                &NNS_G3dGlb.projMtx);

    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVPROJ_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbFrustumW (fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW)
{
    MTX_FrustumW(t,
                 b,
                 l,
                 r,
                 n,
                 f,
                 scaleW,
                 &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVPROJ_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbPerspective (fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f)
{
    MTX_Perspective(fovySin,
                    fovyCos,
                    aspect,
                    n,
                    f,
                    &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVPROJ_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbPerspectiveW (fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW)
{
    MTX_PerspectiveW(fovySin,
                     fovyCos,
                     aspect,
                     n,
                     f,
                     scaleW,
                     &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVPROJ_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbOrtho (fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f)
{
    MTX_Ortho(t,
              b,
              l,
              r,
              n,
              f,
              &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVPROJ_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbOrthoW (fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW)
{
    MTX_OrthoW(t,
               b,
               l,
               r,
               n,
               f,
               scaleW,
               &NNS_G3dGlb.projMtx);
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVPROJ_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbSetProjectionMtx (const MtxFx44 * m)
{
    NNS_G3D_NULL_ASSERT(m);
    MI_CpuCopyFast(m, &NNS_G3dGlb.projMtx, sizeof(MtxFx44));
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_INVPROJ_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVCAMERAPROJ_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbSetBaseRot (const MtxFx33 * pRot)
{
    NNS_G3D_NULL_ASSERT(pRot);

    MTX_Copy33(pRot, &NNS_G3dGlb.prmBaseRot);
    NNS_G3dGlb.flag &= ~(NNS_G3D_GLB_FLAG_BASECAMERA_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVBASE_UPTODATE |
                         NNS_G3D_GLB_FLAG_INVBASECAMERA_UPTODATE);
}

NNS_G3D_INLINE void NNS_G3dGlbSetViewPort (int x1, int y1, int x2, int y2)
{
    GX_VIEWPORT_ASSERT(x1, y1, x2, y2);

    NNS_G3dGlb.prmViewPort = GX_PACK_VIEWPORT_PARAM(x1, y1, x2, y2);
}

NNS_G3D_INLINE const MtxFx43 * NNS_G3dGlbGetCameraMtx ()
{
    return &NNS_G3dGlb.cameraMtx;
}

NNS_G3D_INLINE const MtxFx44 * NNS_G3dGlbGetProjectionMtx ()
{
    return &NNS_G3dGlb.projMtx;
}

NNS_G3D_INLINE const MtxFx33 * NNS_G3dGlbGetBaseRot ()
{
    return &NNS_G3dGlb.prmBaseRot;
}

NNS_G3D_INLINE const VecFx32 * NNS_G3dGlbGetBaseScale ()
{
    return &NNS_G3dGlb.prmBaseScale;
}

NNS_G3D_INLINE const VecFx32 * NNS_G3dGlbGetBaseTrans ()
{
    return &NNS_G3dGlb.prmBaseTrans;
}

NNS_G3D_INLINE const VecFx32 * NNS_G3dGlbGetCameraPos ()
{
    return &NNS_G3dGlb.camPos;
}

NNS_G3D_INLINE const VecFx32 * NNS_G3dGlbGetCameraUp ()
{
    return &NNS_G3dGlb.camUp;
}

NNS_G3D_INLINE const VecFx32 * NNS_G3dGlbGetCameraTarget ()
{
    return &NNS_G3dGlb.camTarget;
}

NNS_G3D_INLINE void NNS_G3dGlbFlush ()
{
    NNS_G3dGlbFlushP();
}

NNS_G3D_INLINE void NNS_G3dGlbFlushAlt ()
{
    NNS_G3dGlbFlushWVP();
}

NNS_G3D_INLINE const MtxFx43 * NNS_G3dGlbGetInvCameraMtx ()
{
    return NNS_G3dGlbGetInvV();
}

NNS_G3D_INLINE const MtxFx43 * NNS_G3dGlbGetSrtCameraMtx ()
{
    return NNS_G3dGlbGetWV();
}

NNS_G3D_INLINE const MtxFx43 * NNS_G3dGlbGetInvSrtCameraMtx ()
{
    return NNS_G3dGlbGetInvWV();
}

#ifdef __cplusplus
}
#endif

#endif
