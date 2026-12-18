// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// INIT PC1.2.1 0x00A09FE0 XB1.2.1 ? PC1.2 0x00A05FF0 PC1.1 0x009DD6C0 PC1.0 0x009CC070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD4C XB1.2.1 0x82A85564 PC1.2 0x00BA4C4C PC1.1 0x00B63030 PC1.0 0x00B493B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBillboardNode, NiNode);

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007217C0 XB1.2.1 0x82616650 PC1.2 0x008ED0F0 PC1.1 0x00740590 PC1.0 0x00740720 XB1.0 ?.
bool NiBillboardNode::RotateToCenter(const NiCamera* pkCamera, const NiPoint3& kWorldTranslate, NiPoint3& kCamD, NiPoint3& kCamU, NiPoint3& kCamR)
{
    // set kCamD, kCamU, and kCamR to look directly at kWorldTranslate

    NiPoint3 kAt = pkCamera->GetWorldLocation() - kWorldTranslate;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (kAt.x * kAt.x + kAt.y * kAt.y + kAt.z * kAt.z < 0.001f)
#else
    if (kAt.SqrLength() < 0.001f)
#endif
        return false;

    kAt.Unitize();
    kCamD = -pkCamera->GetWorldDirection();
    kCamU = pkCamera->GetWorldUpVector();
    kCamR = pkCamera->GetWorldRightVector();
    float fDot = kAt.Dot(kCamD);
    if (fDot < 0.999999f) 
    {
        NiMatrix3 kRot;
        {
            NiPoint3 kAxis = kAt.UnitCross(kCamD);
            kRot.MakeRotation(NiACos(fDot), kAxis.x, kAxis.y, kAxis.z);
        }
        kCamD = kAt; // equivalent to kRot * kCamD;
        kCamU = kRot * kCamU;
        kCamR = kRot * kCamR;
    }
    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00721B70 XB1.2.1 0x82616898 PC1.2 0x008ED490 PC1.1 0x00740930 PC1.0 0x00740AC0 XB1.0 ?.
void NiBillboardNode::RotateToCamera(const NiCamera* pkCamera)
{
    // get parent world transforms
    NiNode* pkParent = GetParent();
    NiTransform kParentXform;

    if (pkParent)
    {
        kParentXform = pkParent->GetWorldTransform();
    }
    else
    {
        kParentXform.MakeIdentity();
    }

    // compute billboard's world transforms
    m_kWorld = kParentXform * m_kLocal;

    // additional orienting of billboard based on selected mode
    NiMatrix3 kFaceMat = NiMatrix3::IDENTITY;
    FaceMode eFaceMode = GetMode();
    
    switch (eFaceMode)
    {
        case ALWAYS_FACE_CENTER:
        case ALWAYS_FACE_CAMERA:
        {
            NiPoint3 kCamD, kCamU, kCamR;

            if (eFaceMode == ALWAYS_FACE_CENTER)
            {
                if(!RotateToCenter(pkCamera, m_kWorld.m_Translate, kCamD, 
                    kCamU, kCamR))
                {
                    break;
                }
            }
            else
            {
                // billboard coordinates for world axes of camera
                kCamD = -pkCamera->GetWorldDirection(); 
                kCamU = pkCamera->GetWorldUpVector();
                kCamR = pkCamera->GetWorldRightVector();
            }
            kCamD = kCamD * m_kWorld.m_Rotate;
            kCamU = kCamU * m_kWorld.m_Rotate;
            kCamR = kCamR * m_kWorld.m_Rotate;

            // Rotated model up vector is that vector in the plane
            // orthogonal to the camera direction which minimizes the angle
            // between it and the original model up (0,1,0).
            float fRoot = NiSqrt(kCamR.y*kCamR.y+kCamU.y*kCamU.y);
            if (fRoot > 1e-06f)
            {
                float fInvRoot = 1.0f/fRoot;
                float fCos = kCamU.y*fInvRoot;
                float fSin = -kCamR.y*fInvRoot;
                kFaceMat.SetCol(0, 
                    fCos*kCamR.x+fSin*kCamU.x,
                    fCos*kCamR.y+fSin*kCamU.y,
                    fCos*kCamR.z+fSin*kCamU.z);
                kFaceMat.SetCol(1, 
                    -fSin*kCamR.x+fCos*kCamU.x,
                    -fSin*kCamR.y+fCos*kCamU.y,
                    -fSin*kCamR.z+fCos*kCamU.z);
                kFaceMat.SetCol(2, kCamD);
            }
            else
            {
                kFaceMat.SetCol(0, -kCamR);
                kFaceMat.SetCol(1, -kCamU);
                kFaceMat.SetCol(2, kCamD);
            }
            break;
        }
        case ROTATE_ABOUT_UP:
        {
            // transform the camera location to model space
            NiPoint3 kCamLoc = ((pkCamera->GetWorldLocation() - 
                m_kWorld.m_Translate) * m_kWorld.m_Rotate) / m_kWorld.m_fScale;
            float fLength = NiSqrt(kCamLoc.x*kCamLoc.x+kCamLoc.z*kCamLoc.z);
            if (fLength < 1e-12f) 
                break;

            // unitize NDz
            fLength = 1.0f/fLength;
            kCamLoc.x *= fLength;
            kCamLoc.z *= fLength;

            kFaceMat.SetCol(0, kCamLoc.z, 0.0f, -kCamLoc.x);
            kFaceMat.SetCol(1, 0.0f, 1.0f, 0.0f);
            kFaceMat.SetCol(2, kCamLoc.x, 0.0f, kCamLoc.z);
            break;
        }

        case RIGID_FACE_CAMERA:
        case RIGID_FACE_CENTER:
        {
            NiPoint3 kCamD, kCamU, kCamR;

            if (eFaceMode == RIGID_FACE_CENTER)
            {
                if(!RotateToCenter(pkCamera, m_kWorld.m_Translate, kCamD, 
                    kCamU, kCamR))
                {
                    break;
                }
            }
            else
            {
                // billboard coordinates for world axes of camera
                kCamD = -pkCamera->GetWorldDirection();
                kCamU = pkCamera->GetWorldUpVector();
                kCamR = pkCamera->GetWorldRightVector();
            }
            kCamD = kCamD * m_kWorld.m_Rotate;
            kCamU = kCamU * m_kWorld.m_Rotate;
            kCamR = kCamR * m_kWorld.m_Rotate;

            kFaceMat.SetCol(0, kCamR);
            kFaceMat.SetCol(1, kCamU);
            kFaceMat.SetCol(2, kCamD);
            break;
        }

        case BSROTATE_ABOUT_UP:
        {
            m_kWorld.m_Rotate.SetCol(0, 1.0f, 0.0f, 0.0f);
            m_kWorld.m_Rotate.SetCol(1, 0.0f, 1.0f, 0.0f);
            m_kWorld.m_Rotate.SetCol(2, 0.0f, 0.0f, 1.0f);
            // transform the camera location to model space
            NiPoint3 kCamLoc = ((pkCamera->GetWorldLocation() - 
                m_kWorld.m_Translate) * m_kWorld.m_Rotate) / m_kWorld.m_fScale;
            float fLength = NiSqrt(kCamLoc.x*kCamLoc.x+kCamLoc.y*kCamLoc.y);
            if (fLength < 1e-12f) 
                break;

            fLength = 1.0f/fLength;
            kCamLoc.x *= fLength;
            kCamLoc.y *= fLength;

            kFaceMat.SetCol(0, -kCamLoc.y, kCamLoc.x, 0.0f);
            kFaceMat.SetCol(1, 0.0f, 0.0f, 1.0f);
            kFaceMat.SetCol(2, kCamLoc.x, kCamLoc.y, 0.0f);
            break;
        }

        default:
        {
            assert(0);
        }
    }

    // adjust the billboard before applying its world transform
    m_kWorld.m_Rotate = m_kWorld.m_Rotate * kFaceMat;

    // update all descendants with the new billboard orientation  
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild)
            pkChild->UpdateDownwardPass(m_fSavedTime, GetUpdateControllers());
    }
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00722320 XB1.2.1 0x82616F70 PC1.2 0x008EDC40 PC1.1 0x00741050 PC1.0 0x007411E0 XB1.0 ?.
void NiBillboardNode::OnVisible(NiCullingProcess& kCuller)
{
    RotateToCamera(static_cast<const NiCamera*>(kCuller.GetCamera()));
    NiNode::OnVisible(kCuller);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007219C0 XB1.2.1 0x826164B8 PC1.2 0x008ED2F0 PC1.1 0x00740790 PC1.0 0x00740920 XB1.0 ?.
void NiBillboardNode::UpdateDownwardPass(NiTime fTime, bool bUpdateControllers)
{
    m_uFlags |= 8;
    m_fSavedTime = fTime;
    NiNode::UpdateDownwardPass(fTime, bUpdateControllers);
    UpdateWorldBound();
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007219F0 XB1.2.1 0x82616420 PC1.2 0x008ED320 PC1.1 0x007407C0 PC1.0 0x00740950 XB1.0 ?.
void NiBillboardNode::UpdateSelectedDownwardPass(NiTime fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    m_fSavedTime = fTime;
    NiNode::UpdateSelectedDownwardPass(fTime);

    UpdateWorldBound();
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00721A20 XB1.2.1 0x82616468 PC1.2 0x008ED350 PC1.1 0x007407F0 PC1.0 0x00740980 XB1.0 ?.
void NiBillboardNode::UpdateRigidDownwardPass(NiTime fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    m_fSavedTime = fTime;
    NiNode::UpdateRigidDownwardPass(fTime);

    UpdateWorldBound();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722340 XB1.2.1 0x82616FB8 PC1.2 0x008EDC60 PC1.1 0x00741070 PC1.0 0x00741200 XB1.0 ?.
void NiBillboardNode::UpdateWorldBound()
{
    if (GetChildCount())
    {
        NiPoint3 kDiff = m_kWorldBound.GetCenter() - m_kWorld.m_Translate;
        m_kWorldBound.SetCenterAndRadius(m_kWorld.m_Translate,
            m_kWorldBound.GetRadius() + kDiff.Length());
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007223E0 XB1.2.1 0x82617020 PC1.2 0x008EDD00 PC1.1 0x007410D0 PC1.0 0x00741260 XB1.0 ?.
NiObject* NiBillboardNode::CreateClone(NiCloningProcess& kCloning)
{
    NiBillboardNode* pkNode = new NiBillboardNode;
    assert(pkNode);
    CopyMembers(pkNode, kCloning);
    return pkNode;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBillboardNode::CopyMembers(NiBillboardNode* dest, NiCloningProcess& cloning)
{
    NiNode::CopyMembers(dest, cloning);
    dest->m_uFlags = m_uFlags;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiStream::GetVersion(10,0,1,2) -> 0x0A000102; NiStream::GetVersion(4,2,0,3) -> 0x04020003; +SetUpdateControllers(true);).
// FUNCTION PC1.2.1 0x00722510 XB1.2.1 0x82617120 PC1.2 0x008EDE30 PC1.1 0x007411F0 PC1.0 0x00741380 XB1.0 ?.
void NiBillboardNode::LoadBinary(NiStream& kStream)
{
    NiNode::LoadBinary(kStream);

    if (kStream.GetFileVersion() < 0x0A000102)
    {
        m_uFlags = kStream.GetLastNiAVObjectFlags();

        if (kStream.GetFileVersion() < 0x04020003)
        {
            unsigned short usFlags = m_uFlags;
            m_uFlags <<= 1;
            m_uFlags &= ~0x3fff;
            usFlags &= 0x1fff;
            m_uFlags |= usFlags;
        }

        m_uFlags >>= NiNode::MAX_POS;
        m_uFlags &= ((1 << MAX_POS) - 1);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);
    }

    SetUpdateControllers(true);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007225B0 XB1.2.1 0x826171E0 PC1.2 0x008EDED0 PC1.1 0x00741290 PC1.0 0x00741420 XB1.0 ?.
void NiBillboardNode::SaveBinary(NiStream& kStream)
{
    NiNode::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00721A90 XB1.2.1 0x82616570 PC1.2 0x008ED3B0 PC1.1 0x00740850 PC1.0 0x007409E0 XB1.0 ?.
char* NiBillboardNode::GetViewerString(const char* pcPrefix, FaceMode eMode)
{
    unsigned int uiLen = strlen(pcPrefix) + 22;
    char* pString = NiAlloc(char, uiLen);

    switch (eMode)
    {
    case ALWAYS_FACE_CAMERA:
        NiSprintf(pString, uiLen, "%s = ALWAYS_FACE_CAMERA", pcPrefix);
        break;
    case ROTATE_ABOUT_UP:
        NiSprintf(pString, uiLen, "%s = ROTATE_ABOUT_UP", pcPrefix);
        break;
    case RIGID_FACE_CAMERA:
        NiSprintf(pString, uiLen, "%s = RIGID_FACE_CAMERA", pcPrefix);
        break;
    case ALWAYS_FACE_CENTER:
        NiSprintf(pString, uiLen, "%s = ALWAYS_FACE_CENTER", pcPrefix);
        break;
    case 4:
        NiSprintf(pString, uiLen, "%s = RIGID_FACE_CENTER", pcPrefix);
        break;
    case 5:
        NiSprintf(pString, uiLen, "%s = BSROTATE_ABOUT_UP", pcPrefix);
        break;
    }
    return pString;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721A60 XB1.2.1 0x82616508 PC1.2 0x008ED380 PC1.1 0x00740820 PC1.0 0x007409B0 XB1.0 ?.
bool NiBillboardNode::IsEqual(NiObject* pkObject)
{
    if (!NiNode::IsEqual(pkObject))
        return false;

    NiBillboardNode* pkNode = (NiBillboardNode*) pkObject;

    if (GetMode() != pkNode->GetMode())
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007225F0 XB1.2.1 0x82617240 PC1.2 0x008EDF10 PC1.1 0x007412D0 PC1.0 0x00741460 XB1.0 ?.
void NiBillboardNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiNode::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBillboardNode::ms_RTTI.GetName()));

    pkStrings->Add(GetViewerString("m_eMode",GetMode()));
}

// FUNCTION PC1.2.1 0x00741AE0 XB1.2.1 0x821EEC38 PC1.2 0x004BA100 PC1.1 0x004B10E0 PC1.0 0x007E7100 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722490 XB1.2.1 0x826170A0 PC1.2 0x008EDDB0 PC1.1 0x00741170 PC1.0 0x00741300 XB1.0 ?.
NiObject* NiBillboardNode::CreateObject()
{
    return new NiBillboardNode;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007416F0 XB1.2.1 ? PC1.2 F0x008EF870 PC1.1 F0x007E6E90 PC1.0 F0x007E6CF0 XB1.0 ?.
void NiBillboardNode::LinkObject(NiStream& kStream)
{
    NiNode::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721A50 XB1.2.1 ? PC1.2 F0x0090B120 PC1.1 F0x007E46A0 PC1.0 F0x007E6D00 XB1.0 ?.
bool NiBillboardNode::RegisterStreamables(NiStream& kStream)
{
    return NiNode::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00612820 XB1.2.1 0x823BC5E0 PC1.2 0x006124D0 PC1.1 0x00601C80 PC1.0 0x00601D20 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x007E7120 XB1.0 ?.
