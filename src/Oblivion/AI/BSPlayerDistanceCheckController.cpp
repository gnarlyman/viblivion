// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/BSPlayerDistanceCheckController.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Oblivion/AI/BSPlayerDistanceCheckController.h"
#include "Oblivion/AI/PlayerCharacter.h"

// FUNCTION PC1.2.1 0x0060E0A0 XB1.2.1 0x827C7B10 PC1.2 0x0060DD40 PC1.1 0x005FDA70 PC1.0 0x005FDB80 XB1.0 ?.
BSPlayerDistanceCheckController::BSPlayerDistanceCheckController()
    : fCheckDistance(0.0f), pfnCallback(0)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E0C0 XB1.2.1 ? PC1.2 0x0060DD60 PC1.1 0x005FDAB0 PC1.0 0x005FDBC0 XB1.0 ?.
void BSPlayerDistanceCheckController::SetCheckDistance(float afDist)
{
    fCheckDistance = afDist;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E0D0 XB1.2.1 ? PC1.2 0x0060DD70 PC1.1 0x005FDAC0 PC1.0 F0x005116D0 XB1.0 ?.
void BSPlayerDistanceCheckController::SetCallback(DistanceCallback apfnCallback)
{
    pfnCallback = apfnCallback;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSPlayerDistanceCheckController::CopyMembers(BSPlayerDistanceCheckController* pkDest, NiCloningProcess& kCloning)
{
    pkDest->pfnCallback = pfnCallback;
    pkDest->fCheckDistance = fCheckDistance;
    NiTimeController::CopyMembers(pkDest, kCloning);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060E120 XB1.2.1 0x8239F138 PC1.2 0x0060DDC0 PC1.1 0x005FDB90 PC1.0 0x005FDC90 XB1.0 ?.
NiObject* BSPlayerDistanceCheckController::CreateClone(NiCloningProcess& kCloning)
{
    BSPlayerDistanceCheckController* pkClone =
        new BSPlayerDistanceCheckController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// INIT PC1.2.1 0x009FD3D0 XB1.2.1 ? PC1.2 0x009FD0F0 PC1.1 0x009CFC60 PC1.0 0x009BFD50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B900 XB1.2.1 0x82AF3380 PC1.2 0x00B3B900 PC1.1 0x00AFD764 PC1.0 0x00AE4090 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSPlayerDistanceCheckController, NiTimeController);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E1C0 XB1.2.1 0x8239F070 PC1.2 0x0060DE60 PC1.1 0x005FDAF0 PC1.0 0x005FDBF0 XB1.0 ?.
void BSPlayerDistanceCheckController::Update(NiTime afTime)
{
    if (!(fCheckDistance < 0.0f) && pfnCallback && pPlayer)
    {
        NiAVObject* ptarget = (NiAVObject*)NiObject::DynamicCast(&NiAVObject::ms_RTTI, m_pTarget);
        if (ptarget)
        {
            float* pos = ((float*)&pPlayer->GetLocationOnReference());
            NiPoint3 diff;
            diff.x = pos[0] - ptarget->GetWorldTransform().m_Translate.x;
            diff.y = pos[1] - ptarget->GetWorldTransform().m_Translate.y;
            diff.z = pos[2] - ptarget->GetWorldTransform().m_Translate.z;
            if (diff.Length() < this->fCheckDistance)
                pfnCallback(ptarget);
        }
    }
}
