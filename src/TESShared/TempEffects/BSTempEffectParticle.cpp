// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffectParticle.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include <math.h>
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/ModelLoader.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityModifier.h"
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicBoltProjectile.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "TESShared/TESObject.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BoltShaderProperty.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/bhkCharacterListenerSpell.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.inl"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESSound.h"

// FUNCTION PC1.2.1 0x00570700 XB1.2.1 ? PC1.2 0x00570620 PC1.1 0x00563AB0 PC1.0 0x00563C50 XB1.0 ?.
BSTempEffectParticle::BSTempEffectParticle()
{
    spParticleObject = 0;
    pFilename = 0;
}

// FUNCTION PC1.2.1 0x005707A0 XB1.2.1 0x822CA898 PC1.2 0x005706C0 PC1.1 0x00563D70 PC1.0 0x00563F10 XB1.0 ?.
BSTempEffectParticle::~BSTempEffectParticle()
{
#ifdef VIBLIVION
    if (pFilename && pModelLoader)
#else
    if (pFilename)
#endif
        pModelLoader->ReleaseModel(this->pFilename, 0, 1);
    if (spParticleObject && ((NiAVObject*)(NiObject*)spParticleObject)->GetParent())
        ((NiAVObject*)(NiObject*)this->spParticleObject)->GetParent()->DetachChild((NiAVObject*)(NiObject*)this->spParticleObject);
    spParticleObject = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005708B0 XB1.2.1 0x822CAB18 PC1.2 0x005707D0 PC1.1 0x00563FC0 PC1.0 0x00564160 XB1.0 ?.
bool BSTempEffectParticle::CheckShouldSave()
{
    return pFilename && spParticleObject ? true : false;
}

// INIT PC1.2.1 0x009FAC40 XB1.2.1 ? PC1.2 0x009FA960 PC1.1 0x009C8740 PC1.0 0x009B8DB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A69C XB1.2.1 0x82AF2F98 PC1.2 0x00B3A69C PC1.1 0x00AFA794 PC1.0 0x00AE12D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTempEffectParticle, BSTempEffect);

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00563FE0 PC1.0 0x00564180 XB1.0 ?.
UInt16 BSTempEffectParticle::GetSaveSize()
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00570CA0 XB1.2.1 0x822CAB40 PC1.2 0x00570BC0 PC1.1 - PC1.0 - XB1.0 -.
UInt32 BSTempEffectParticle::GetSaveSize()
#endif
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt16 isize = 0; // 1.0/1.1 GetSaveSize returns UInt16
#else
    UInt32 isize = 0;
#endif
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += BSTempEffect::GetSaveSize() + 1;
    isize += strlen(pFilename) + 0x22;
    NiTimeController* pCtrl = static_cast<NiObjectNET*>((NiObject*)spParticleObject)->GetControllers();
    if (pCtrl)
    {
        NiControllerManager* pmanager = (NiControllerManager*)pCtrl->DynamicCast(&NiControllerManager::ms_RTTI);
        if (pmanager)
            isize += TESObjectREFR::GetControllerManagerSaveSize(pmanager);
    }
    LOG_SAVE_SIZE(isize, 0x104, "..\\TES Shared\\TempEffects\\BSTempEffectParticle.cpp");
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00570DA0 XB1.2.1 0x822CAC20 PC1.2 0x00570CC0 PC1.1 0x005640D0 PC1.0 0x00564270 XB1.0 ?.
void BSTempEffectParticle::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    BSTempEffect::SaveGame();
    UInt8 cfileNameLength = (UInt8)strlen(pFilename);
    pSaveLoadGame->SaveGameData(&cfileNameLength, 1);
    pSaveLoadGame->SaveGameData((void*)this->pFilename, cfileNameLength);
    NiQuaternion quat;
    quat.FromRotation(((NiAVObject*)(NiObject*)spParticleObject)->GetRotate());
    pSaveLoadGame->SaveGameData(&quat, 0x10);
    NiPoint3 loc = ((NiAVObject*)(NiObject*)this->spParticleObject)->GetTranslate();
    pSaveLoadGame->SaveGameData(&loc, 0xC);
    float fscale = ((NiAVObject*)(NiObject*)spParticleObject)->GetScale();
    pSaveLoadGame->SaveGameData(&fscale, 4);
    UInt16 icontrollerDataSize = 0;
    NiTimeController* pCtrl = static_cast<NiObjectNET*>((NiObject*)spParticleObject)->GetControllers();
    if (pCtrl)
    {
        pCtrl = (NiTimeController*)pCtrl->DynamicCast(&NiControllerManager::ms_RTTI);
        if (pCtrl)
            icontrollerDataSize = TESObjectREFR::GetControllerManagerSaveSize((NiControllerManager*)pCtrl);
    }
    pSaveLoadGame->SaveGameData(&icontrollerDataSize, 2);
    if (icontrollerDataSize)
        TESObjectREFR::SaveControllerManager((NiControllerManager*)pCtrl, -1.0f);
    SAVE_BLOCK_END(0x12B, "..\\TES Shared\\TempEffects\\BSTempEffectParticle.cpp");
}

#include "TESShared/BSTimer.h"
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00570FF0 XB1.2.1 0x822CAE58 PC1.2 0x00570F10 PC1.1 0x00564320 PC1.0 0x005644C0 XB1.0 ?.
bool BSTempEffectParticle::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(0x134, "..\\TES Shared\\TempEffects\\BSTempEffectParticle.cpp");
    bool bvalid = BSTempEffect::LoadGame();
    UInt8 cfileNameLength;
    pSaveLoadGame->LoadGameData(&cfileNameLength, 1);
    char pfileName[0x104];
    memset(pfileName, 0, sizeof(pfileName));
    pSaveLoadGame->LoadGameData(pfileName, cfileNameLength);
    NiQuaternion quat;
    pSaveLoadGame->LoadGameData(&quat, 0x10);
    NiMatrix3 rot;
    quat.ToRotation(rot);
    NiPoint3 loc;
    pSaveLoadGame->LoadGameData(&loc, 0xC);
    float fscale;
    pSaveLoadGame->LoadGameData(&fscale, 4);
    UInt16 icontrollerDataSize;
    pSaveLoadGame->LoadGameData(&icontrollerDataSize, 2);
    bool bConsumed = false;
    if (bvalid)
    {
        NiNode* pnode = pModelLoader->LoadFile(pfileName, false, NiBSLODNode::LOD_MULT_NONE, 1);
        if (pnode)
        {
            spParticleObject = (NiAVObject*)pnode->Clone();
            if (this->spParticleObject)
            {
                pFilename = pModelLoader->FindModel(pfileName)->GetFileName();
                ((NiAVObject*)(NiObject*)spParticleObject)->SetTranslate(loc);
                ((NiAVObject*)(NiObject*)spParticleObject)->SetRotate(rot);
                ((NiAVObject*)(NiObject*)spParticleObject)->SetScale(fscale);
                SInt32 quad = pCell->GetQuadForPoint(&loc);
                NiNode* pparentnode = (NiNode*)this->pCell->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
                pparentnode->AttachChild(((NiAVObject*)(NiObject*)spParticleObject), true);
                ((NiAVObject*)(NiObject*)spParticleObject)->UpdateProperties();
                ((NiAVObject*)(NiObject*)spParticleObject)->Update((float)appTimer.GetTime() / 1000.0f, true);
                NiTimeController::StartAnimations(((NiAVObject*)(NiObject*)spParticleObject));
                if (icontrollerDataSize)
                {
                    NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, ((NiAVObject*)(NiObject*)spParticleObject)->GetControllers());
                    if (pmanager)
                    {
                        TESObjectREFR::LoadControllerManager(pmanager, ((NiAVObject*)(NiObject*)spParticleObject), -1.0f);
                        bConsumed = true;
                    }
                    else
                        bvalid = false;
                }
            }
            else
            {
                bvalid = false;
            }
        }
        else
        {
            bvalid = false;
        }
    }
    if (!bConsumed && icontrollerDataSize)
        pSaveLoadGame->AdvanceBuffer(icontrollerDataSize);
    LOAD_BLOCK_END_NORETURN(0x17A, "..\\TES Shared\\TempEffects\\BSTempEffectParticle.cpp");
    return bvalid;
}


// Args src: OR PDB.
// FUNCTION PC1.2.1 0x005713F0 XB1.2.1 0x822CA6A8 PC1.2 0x00571310 PC1.1 0x00564770 PC1.0 0x00564910 XB1.0 ?.
BSTempEffectParticle::BSTempEffectParticle(TESObjectCELL* apCell, float afLifetime, NiNode* apSceneParent, const char* apParticleFilename,
    NiPoint3 apVector, NiPoint3 apPosition, float afScale, bool bUseCache)
    : BSTempEffect(apCell, afLifetime)
{
    pFilename = 0;
    fLifetime = 0.0f;
    spParticleObject = 0;
    NiNode* pmodel = pModelLoader->LoadFile(apParticleFilename, false, NiBSLODNode::LOD_MULT_NONE, 1);
    this->pFilename = apParticleFilename;
    if (bUseCache)
    {
        if (tes)
            this->spParticleObject = (NiAVObject*)tes->GetUnusedCachedParticleObject(pmodel);
        else
            spParticleObject = 0;
    }
    else
        spParticleObject = (NiAVObject*)pmodel->Clone();
#define BSTEP_OBJECT ((NiAVObject*)(NiObject*)spParticleObject)
    if (spParticleObject)
    {
        this->fLifetime = GetControllerLifetime(BSTEP_OBJECT);
        NiPoint3 kFlat;
        kFlat.y = apVector.y;
        kFlat.x = apVector.x;
        kFlat.z = 0.0f;
        float fLength = kFlat.Length();
        float fPitch = atan2(apVector.z, fLength);
        NiMatrix3 particleRot;
        particleRot.FromEulerAnglesZYX(atan2(apVector.x, apVector.y), 0.0f, -fPitch);
        BSTEP_OBJECT->SetTranslate(apPosition);
        BSTEP_OBJECT->SetRotate(particleRot);
        BSTEP_OBJECT->SetScale(afScale);
        apSceneParent->AttachChild(BSTEP_OBJECT, true);
        BSTEP_OBJECT->UpdateProperties();
        BSTEP_OBJECT->Update(fCellAppTime, true);
        ResetGravity(BSTEP_OBJECT);
        NiTimeController::StartAnimations(BSTEP_OBJECT);
    }
#undef BSTEP_OBJECT
}

// Gathers the distinct gravity objects of every gravity modifier below a node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005708F0 XB1.2.1 0x822CA428 PC1.2 0x00570810 PC1.1 0x00563B40 PC1.0 0x00563CE0 XB1.0 ?.
void BSTempEffectParticle::ResetGravityRecursive(NiAVObject* apObject, NiTArray<NiAVObject*>& iArray, UInt32& aiCount)
{
    if (!apObject)
        return;
    NiParticleSystem* psys = NiDynamicCast(NiParticleSystem, apObject);
    if (psys)
    {
        for (UInt32 i = 0; i < psys->GetModifierCount(); i++)
        {
            NiPSysModifier* pModifier = psys->GetModifierAt(i);
            if (!pModifier)
                continue;
            NiPSysGravityModifier* pgrav = pModifier->IsKindOf(&NiPSysGravityModifier::ms_RTTI) ? (NiPSysGravityModifier*)pModifier : 0;
            if (!pgrav)
                continue;
            UInt32 uiCount = aiCount;
            bool badd = true;
            for (SInt32 c = uiCount - 1; badd && c >= 0; c--)
            {
                if (iArray.m_pBase[c] == pgrav->GetGravityObj())
                    badd = false;
            }
            if (badd)
            {
                NiAVObject* pGravityObj = pgrav->GetGravityObj();
                iArray.SetAt(uiCount, pGravityObj);
                aiCount++;
            }
        }
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
            ResetGravityRecursive(pnode->GetAt(i), iArray, aiCount);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00570B40 XB1.2.1 0x822CA988 PC1.2 0x00570A60 PC1.1 0x00563E60 PC1.0 0x00564000 XB1.0 ?.
float BSTempEffectParticle::GetControllerLifetime(NiAVObject* apAVObject)
{
    float freturn = -1.0f;
    for (NiTimeController* ptimecontroller = apAVObject->GetControllers(); ptimecontroller; ptimecontroller = ptimecontroller->GetNext())
    {
        freturn = freturn > ptimecontroller->GetEndKeyTime() - ptimecontroller->GetBeginKeyTime() ? freturn : ptimecontroller->GetEndKeyTime() - ptimecontroller->GetBeginKeyTime();
    }
    NiNode* apnode = apAVObject->IsNode();
    if (apnode)
    {
        int iCount = apnode->GetChildCount();
        for (int i = 0; i < iCount; i++)
        {
            NiAVObject* pchild = apnode->GetAt(i);
            if (pchild && !(freturn > GetControllerLifetime(pchild)))
                freturn = GetControllerLifetime(pchild);
        }
    }
    return freturn;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00570C00 XB1.2.1 0x822CAA68 PC1.2 0x00570B20 PC1.1 0x00563F30 PC1.0 0x005640D0 XB1.0 ?.
void BSTempEffectParticle::PlaySequence(const char* apcSequenceName)
{
    NiTimeController* pObject = ((NiAVObject*)(NiObject*)spParticleObject)->GetControllers();
    if (!pObject)
        return;
    NiControllerManager* pmanager = pObject->IsKindOf(&NiControllerManager::ms_RTTI) ? (NiControllerManager*)pObject : 0;
    NiControllerSequence* pSequence;
    if (pmanager && pmanager->m_kStringMap.GetAt(apcSequenceName, pSequence) && pSequence)
    {
        pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
        float flifetime = pSequence->GetEndKeyTime();
        if (flifetime > fLifetime)
            this->fLifetime = flifetime;
    }
}

// Re-expresses every gravity object's local rotation through its parent's world rotation.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00570A30 XB1.2.1 0x822CA5D0 PC1.2 0x00570950 PC1.1 0x00563C80 PC1.0 0x00563E20 XB1.0 ?.
void BSTempEffectParticle::ResetGravity(NiAVObject* apObject)
{
    NiTArray<NiAVObject*> kObjects(10, 1);
    UInt32 icount = 0;
    ResetGravityRecursive(apObject, kObjects, icount);
    for (UInt32 i = 0; i < kObjects.GetSize(); i++)
    {
        NiAVObject* pObject = kObjects.m_pBase[i];
        if (pObject)
        {
            NiMatrix3 kInverse = pObject->GetParent()->m_kWorld.m_Rotate.Inverse();
            pObject->SetRotate(kInverse * pObject->m_kLocal.m_Rotate);
        }
    }
}
