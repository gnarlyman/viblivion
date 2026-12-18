// File src: Gamebryo 2.3.0.1 (ToolLibs/ToolPlugins/SceneViewerD3DDLL/NiTreeCtrl.cpp).
#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#ifndef XENON  // the Xbox build has no NiTreeCtrl
#include <commctrl.h>
#endif
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include <hkcollide/shape/List/hkListShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/Creature.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"
#include <windows.h>

void FormHeap_Free(void* apMemory);

#if !defined(XENON) && defined(_WIN32)   // Win32 common-controls viewer; none elsewhere

// FUNCTION PC1.2.1 0x00494F30 XB1.2.1 - PC1.2 0x00494E40 PC1.1 0x0048D9B0 PC1.0 0x0048DD60 XB1.0 -.
NiTreeCtrl::~NiTreeCtrl()
{
    FormHeap_Free(pBuffer);
    SendMessageA(hTree, TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT);
    ImageList_Destroy(hImages);
    DestroyWindow(hTree);
    DestroyWindow(hWindow);
    pLastViewerStringsControllerManager[1] = 0;
    pLastViewerStringsControllerManager[0] = 0;
}

// Tree window command hook: culls, unculls, updates or saves (to c:\<name>.nif) the selected object.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00494F90 XB1.2.1 - PC1.2 0x00494EA0 PC1.1 0x0048D800 PC1.0 0x0048DBB0 XB1.0 -.
int HandleTreeCommand(NiAVObject* apObject, UInt32 auiEvent, UInt32 auiCommand)
{
    int iResult = 0;
    switch (auiEvent)
    {
    case 0:
        iResult = 1;
        break;
    case 1:
        iResult = 1;
        break;
    case 3:
        if (!apObject)
            break;
        if (auiCommand == 0x70)
        {
            apObject->SetAppCulled(true);
            iResult = 1;
        }
        else if (auiCommand == 0x71)
        {
            apObject->SetAppCulled(false);
            iResult = 1;
        }
        else if (auiCommand == 0x72)
        {
            apObject->UpdateProperties();
            apObject->UpdateEffects();
            apObject->Update(0.0f, false);
            iResult = 1;
        }
        else if (auiCommand == 0x7A)
        {
            NiStream kStream;
            kStream.InsertObject(apObject);
            const char* pcName = apObject->GetName();
            if (!pcName)
                pcName = "NullObject";
            char acPath[MAX_PATH];
            strcpy(acPath, "c:\\");
            strcat(acPath, pcName);
            strcat(acPath, ".nif");
            kStream.Save(acPath);
            iResult = 1;
        }
        break;
    }
    return iResult;
}

// Text buffer of the tree items.
// GLOBAL PC1.2.1 0x00B34E98 XB1.2.1 ? PC1.2 0x00B34E98 PC1.1 0x00AEFFE8 PC1.0 0x00AD8FF8 XB1.0 ?. Name src: inferred
char g_acTreeItemText[0x104];

// Expands every item below a tree item whose node has children.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004954F0 XB1.2.1 - PC1.2 0x00495400 PC1.1 0x0048DA10 PC1.0 0x0048DDC0 XB1.0 -.
void ExpandTreeChildren(HWND ahTree, HTREEITEM ahParent, WPARAM auiExpand)
{
    TVITEMEXA kItem;
    memset(&kItem, 0, sizeof(kItem));
    kItem.mask = TVIF_TEXT | TVIF_PARAM | TVIF_STATE;
    kItem.pszText = g_acTreeItemText;
    kItem.cchTextMax = 0x104;
    kItem.hItem = (HTREEITEM)SendMessageA(ahTree, TVM_GETNEXTITEM, TVGN_CHILD, (LPARAM)ahParent);
    while (kItem.hItem)
    {
        if (SendMessageA(ahTree, TVM_GETITEMA, 0, (LPARAM)&kItem) && kItem.lParam)
        {
            NiNode* pNode = ((NiAVObject*)kItem.lParam)->IsNode();
            if (pNode && pNode->GetChildCount())
            {
                SendMessageA(ahTree, TVM_EXPAND, auiExpand, (LPARAM)kItem.hItem);
                ExpandTreeChildren(ahTree, kItem.hItem, auiExpand);
            }
        }
        kItem.hItem = (HTREEITEM)SendMessageA(ahTree, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)kItem.hItem);
    }
}

void* FormHeap_Allocate(size_t size);

// Window class name "NiTreeCtrl".
// GLOBAL PC1.2.1 0x00B06B80 XB1.2.1 ? PC1.2 0x00B06B80 PC1.1 0x00AC863C PC1.0 0x00AB303C XB1.0 ?. Name src: inferred
char g_acTreeCtrlClassName[] = "NiTreeCtrl";

// Name src: inferred.
// FUNCTION PC1.2.1 0x00495120 XB1.2.1 - PC1.2 0x00495030 PC1.1 0x0048DFF0 PC1.0 0x0048E3A0 XB1.0 -.
void NiTreeCtrl::AddObjectItem(HTREEITEM ahParent, NiObject* apObject)
{
    if (!apObject)
        return;
    NiViewerStringsArray* pStrings = new NiViewerStringsArray(128, 128);
    TVINSERTSTRUCTA kInsert;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apObject;
    kInsert.hParent = ahParent;
    apObject->GetViewerStrings(pStrings);
    for (UInt32 i = 0; i < pStrings->m_usSize; i++)
    {
        kInsert.item.pszText = pStrings->m_pBase[i];
        kInsert.item.iImage = 6;
        kInsert.item.iSelectedImage = 6;
        SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    }
    pStrings->RemoveAll();
    delete pStrings;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00495270 XB1.2.1 - PC1.2 0x00495180 PC1.1 0x0048E120 PC1.0 0x0048E4D0 XB1.0 -.
void NiTreeCtrl::AddSequenceItem(HTREEITEM ahParent, NiControllerSequence* apSequence)
{
    if (!apSequence)
        return;
    NiViewerStringsArray* pStrings = new NiViewerStringsArray(128, 128);
    TVINSERTSTRUCTA kInsert;
    char acText[256];
    const char* pcState = 0;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apSequence;
    switch (apSequence->GetState())
    {
    case NiControllerSequence::INACTIVE:
        pcState = "INACTIVE";
        break;
    case NiControllerSequence::ANIMATING:
        pcState = "ANIMATING";
        break;
    case NiControllerSequence::EASEIN:
        pcState = "EASEIN";
        break;
    case NiControllerSequence::EASEOUT:
        pcState = "EASEOUT";
        break;
    case NiControllerSequence::TRANSSOURCE:
        pcState = "TRANSSOURCE";
        break;
    case NiControllerSequence::TRANSDEST:
        pcState = "TRANSDEST";
        break;
    case NiControllerSequence::MORPHSOURCE:
        pcState = "MORPHSOURCE";
        break;
    }
    double fOffset = NiTimeToDouble(apSequence->GetOffset());
    if (fOffset < 0.0)
        fOffset = 0.0;
    sprintf(acText, "%s: %s, Offset: %.2f, Count: %d", apSequence->GetName(), pcState, fOffset, apSequence->GetArraySize());
    kInsert.item.pszText = acText;
    kInsert.hParent = ahParent;
    kInsert.item.iImage = 5;
    kInsert.item.iSelectedImage = 5;
    kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    apSequence->GetViewerStrings(pStrings);
    for (UInt32 i = 0; i < pStrings->m_usSize; i++)
    {
        kInsert.item.pszText = pStrings->m_pBase[i];
        kInsert.item.iImage = 6;
        kInsert.item.iSelectedImage = 6;
        SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    }
    pStrings->RemoveAll();
    delete pStrings;
}

// Command hook of the tree window (HandleTreeCommand once the window is opened): object, event, key, key flags.
typedef int (__cdecl* DebugTreeHookFunc)(void* apObject, UInt32 auiEvent, UInt32 auiKey, UInt32 auiFlags);
// Defined in TESShared/TESScriptFunctions.cpp.
// GLOBAL PC1.2.1 0x00B34F9C XB1.2.1 ? PC1.2 0x00B34F9C PC1.1 0x00AF00EC PC1.0 0x00AD90FC XB1.0 ?. Name src: inferred
void* g_pDebugTreeHook;
// Window procedure of the tree window.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
inline int TryDebugTreeHook(void* object, UInt32 event, UInt32 key, UInt32 flags) { if (g_pDebugTreeHook) return ((DebugTreeHookFunc)g_pDebugTreeHook)(object, event, key, flags); return 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 0x004955B0 XB1.2.1 - PC1.2 0x004954C0 PC1.1 0x0048DAD0 PC1.0 0x0048DE80 XB1.0 -.
LRESULT CALLBACK TreeWndProc(HWND ahWnd, UINT auiMsg, WPARAM awParam, LPARAM alParam)
{
    TVITEMEXA kItem;
    TVITEMA kKeyItem;
    switch (auiMsg)
    {
    case WM_SIZE:
        {
            HWND hChild = GetWindow(ahWnd, GW_CHILD);
            if (hChild)
            {
                SetWindowPos(hChild, 0, 0, 0, LOWORD(alParam), HIWORD(alParam), SWP_NOMOVE);
                ShowWindow(hChild, SW_SHOWNORMAL);
            }
        }
        break;
    case WM_ACTIVATE:
        if (LOWORD(awParam) == WA_ACTIVE || LOWORD(awParam) == WA_CLICKACTIVE)
            ShowCursor(TRUE);
        break;
    case WM_NOTIFY:
        {
            NMHDR* pHeader = (NMHDR*)alParam;
            switch (pHeader->code)
            {
            case NM_RCLICK:
                {

                    memset(&kItem, 0, sizeof(kItem));
                    kItem.mask = TVIF_HANDLE | TVIF_PARAM;
                    kItem.hItem = (HTREEITEM)SendMessageA(pHeader->hwndFrom, TVM_GETNEXTITEM, TVGN_DROPHILITE, (LPARAM)kItem.hItem);
                    if (g_pDebugTreeHook)
                        ((DebugTreeHookFunc)g_pDebugTreeHook)((void*)kItem.lParam, 2, 0, 0);
                    if (!kItem.hItem)
                        kItem.hItem = (HTREEITEM)SendMessageA(pHeader->hwndFrom, TVM_GETNEXTITEM, TVGN_CARET, (LPARAM)kItem.hItem);
                    kItem.mask = TVIF_TEXT | TVIF_PARAM | TVIF_STATE;
                    kItem.pszText = g_acTreeItemText;
                    kItem.cchTextMax = 0x104;
                    if (!kItem.hItem)
                        break;
                    if (!SendMessageA(pHeader->hwndFrom, TVM_GETITEMA, 0, (LPARAM)&kItem))
                        break;
                    SendMessageA(pHeader->hwndFrom, TVM_SELECTITEM, TVGN_CARET, (LPARAM)kItem.hItem);
                    if (kItem.state & TVIS_EXPANDED)
                    {
                        ExpandTreeChildren(pHeader->hwndFrom, kItem.hItem, TVE_COLLAPSE);
                        SendMessageA(pHeader->hwndFrom, TVM_EXPAND, TVE_COLLAPSE, (LPARAM)kItem.hItem);
                        return 1;
                    }
                    ExpandTreeChildren(pHeader->hwndFrom, kItem.hItem, TVE_EXPAND);
                    SendMessageA(pHeader->hwndFrom, TVM_EXPAND, TVE_EXPAND, (LPARAM)kItem.hItem);
                    return 1;
                }
            case TVN_SELCHANGEDA:
                {
                    NMTREEVIEWA* pView = (NMTREEVIEWA*)alParam;
                    if (g_pDebugTreeHook)
                    {
                        ((DebugTreeHookFunc)g_pDebugTreeHook)((void*)pView->itemOld.lParam, 1, 0, 0);
                        if (g_pDebugTreeHook)
                            ((DebugTreeHookFunc)g_pDebugTreeHook)((void*)pView->itemNew.lParam, 0, 0, 0);
                    }
                    return 1;
                }
            case TVN_KEYDOWN:
                {
                    NMTVKEYDOWN* pKey = (NMTVKEYDOWN*)alParam;

                    memset(&kItem, 0, sizeof(kItem));
                    kKeyItem.hItem = (HTREEITEM)SendMessageA(pHeader->hwndFrom, TVM_GETNEXTITEM, TVGN_CARET, 0);
                    if (!kKeyItem.hItem)
                        break;
                    kKeyItem.mask = TVIF_PARAM;
                    SendMessageA(pHeader->hwndFrom, TVM_GETITEMA, 0, (LPARAM)&kKeyItem);
                    if (TryDebugTreeHook((void*)kKeyItem.lParam, 3, pKey->wVKey, pKey->flags))
                        return 1;
                }
                break;
            }
        }
        break;
    }
    return DefWindowProcA(ahWnd, auiMsg, awParam, alParam);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00495840 XB1.2.1 - PC1.2 0x00495750 PC1.1 0x0048DD60 PC1.0 0x0048E110 XB1.0 -.
void NiTreeCtrl::AddParticleSystem(HTREEITEM ahParent, NiAVObject* apObject)
{
    NiParticleSystem* pSystem = 0;
    if (apObject)
        pSystem = apObject->IsKindOf(&NiParticleSystem::ms_RTTI) ? (NiParticleSystem*)apObject : 0;
    if (!pSystem)
        return;
    NiViewerStringsArray* pStrings = new NiViewerStringsArray(128, 128);
    TVINSERTSTRUCTA kInsert;
    char acName[64];
    kInsert.item.iImage = 5;
    kInsert.item.iSelectedImage = 5;
    kInsert.hParent = ahParent;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apObject;
    kInsert.item.pszText = "Modifiers";
    HTREEITEM hModifiers = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    for (UInt32 i = 0; i < pSystem->GetModifierCount(); i++)
    {
        NiPSysModifier* pModifier = pSystem->GetModifierAt(i);
        if (!pModifier)
            continue;
        strncpy(acName, pModifier->GetRTTI()->GetName(), 63);
        kInsert.item.pszText = acName;
        kInsert.hParent = hModifiers;
        acName[63] = 0;
        kInsert.item.iImage = 0;
        kInsert.item.iSelectedImage = 0;
        kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
        pModifier->GetViewerStrings(pStrings);
        for (UInt32 j = 0; j < pStrings->m_usSize; j++)
        {
            kInsert.item.pszText = pStrings->m_pBase[j];
            kInsert.item.iImage = 6;
            kInsert.item.iSelectedImage = 6;
            SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
        }
        pStrings->RemoveAll();
    }
    if (pStrings)
        delete pStrings;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00495E30 XB1.2.1 - PC1.2 0x00495D40 PC1.1 0x0048E490 PC1.0 0x0048E810 XB1.0 -.
void NiTreeCtrl::AddWorldObject(HTREEITEM ahParent, NiObject* apObject)
{
    if (!apObject)
        return;
    NiViewerStringsArray* pStrings = new NiViewerStringsArray(128, 128);
    TVINSERTSTRUCTA kInsert;
    char acName[64];
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apObject;
    strncpy(acName, apObject->GetRTTI()->GetName(), 63);
    kInsert.item.pszText = acName;
    acName[63] = 0;
    kInsert.item.iImage = 0;
    kInsert.item.iSelectedImage = 0;
    kInsert.hParent = ahParent;
    kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    ahParent = kInsert.hParent;
    apObject->GetViewerStrings(pStrings);
    for (UInt32 i = 0; i < pStrings->m_usSize; i++)
    {
        kInsert.item.pszText = pStrings->m_pBase[i];
        kInsert.item.iImage = 6;
        kInsert.item.iSelectedImage = 6;
        SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    }
    pStrings->RemoveAll();
    bhkWorldObject* pWorldObject = apObject->IsKindOf(&bhkWorldObject::ms_RTTI) ? (bhkWorldObject*)apObject : 0;
    if (pWorldObject)
    {
        hkWorldObject* pHavok = (hkWorldObject*)pWorldObject->phkObject;
        const hkCollidable* pCollidable;
        const hkShape* pShape;
        AddWorldObject(ahParent, (pHavok && (pCollidable = pHavok->getCollidable()) != 0 && (pShape = pCollidable->getShape()) != 0) ? (NiObject*)(uintptr_t)((hkShape*)pShape)->getUserData() : 0);
        bhkRigidBody* pBody = apObject->IsKindOf(&bhkRigidBody::ms_RTTI) ? (bhkRigidBody*)apObject : 0;
        if (pBody && pBody->GetActConCount())
        {
            for (NiTSimpleList<NiPointer<bhkSerializable> >* pNode = &pBody->ActionConstraint; pNode && pNode->GetItem(); pNode = pNode->m_pkNext)
                AddWorldObject(ahParent, pNode->GetItem());
        }
    }
    else
    {
        bhkShape* pShape = apObject->IsKindOf(&bhkShape::ms_RTTI) ? (bhkShape*)apObject : 0;
        if (pShape)
        {
            bhkTransformShape* pTransform = NiDynamicCast(bhkTransformShape, pShape);
            if (pTransform)
            {
                hkTransformShape* pHavok = (hkTransformShape*)pTransform->phkObject;
                const hkShape* pChild = pHavok ? pHavok->m_childShape : 0;
                AddWorldObject(ahParent, pChild ? (NiObject*)(uintptr_t)((hkShape*)pChild)->getUserData() : 0);
            }
            else
            {
                bhkListShape* pList = NiDynamicCast(bhkListShape, pShape);
                hkListShape* pListShape;
                if (pList && (pListShape = (hkListShape*)pList->phkObject) != 0)
                {
                    UInt32 uiCount = pListShape->getNumChildShapes();
                    if (uiCount)
                    {
                        for (UInt32 i = 0; i < uiCount; i++)
                        {
                            hkListShape* pHavok = (hkListShape*)pList->phkObject;
                            const hkShape* pChild = pHavok ? pHavok->m_childInfo[i].m_shape : 0;
                            AddWorldObject(ahParent, pChild ? (NiObject*)(uintptr_t)((hkShape*)pChild)->getUserData() : 0);
                        }
                    }
                }
            }
        }
        else
        {
            bhkBinaryAction* pAction = NiDynamicCast(bhkBinaryAction, apObject);
            if (pAction)
            {
                AddWorldObject(ahParent, (NiObject*)pAction->GetRigidBody('B'));
            }
            else
            {
                bhkConstraint* pConstraint = NiDynamicCast(bhkConstraint, apObject);
                if (pConstraint)
                {
                    hkEntity* pEntity = pConstraint->GethkEntityB();
                    AddWorldObject(ahParent, pEntity ? (NiObject*)pEntity->getUserData() : 0);
                }
            }
        }
    }
    delete pStrings;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004962A0 XB1.2.1 - PC1.2 0x004961B0 PC1.1 0x0048EB20 PC1.0 0x0048EEA0 XB1.0 -.
void NiTreeCtrl::AddCollisionObject(HTREEITEM ahParent, NiObject* apObject)
{
    if (!apObject)
        return;
    bhkNiCollisionObject* pCollision = apObject->IsKindOf(&bhkNiCollisionObject::ms_RTTI) ? (bhkNiCollisionObject*)apObject : 0;
    if (!pCollision)
        return;
    NiViewerStringsArray* pStrings = new NiViewerStringsArray(128, 128);
    TVINSERTSTRUCTA kInsert;
    char acName[64];
    kInsert.item.iImage = 5;
    kInsert.item.iSelectedImage = 5;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apObject;
    kInsert.item.pszText = "Havok";
    kInsert.hParent = ahParent;
    HTREEITEM hHavok = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    strncpy(acName, pCollision->GetRTTI()->GetName(), 63);
    kInsert.item.pszText = acName;
    acName[63] = 0;
    kInsert.item.iImage = 0;
    kInsert.item.iSelectedImage = 0;
    kInsert.hParent = hHavok;
    kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    ahParent = kInsert.hParent;
    apObject->GetViewerStrings(pStrings);
    for (UInt32 i = 0; i < pStrings->m_usSize; i++)
    {
        kInsert.item.pszText = pStrings->m_pBase[i];
        kInsert.item.iImage = 6;
        kInsert.item.iSelectedImage = 6;
        SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    }
    pStrings->RemoveAll();
    AddWorldObject(ahParent, (NiObject*)pCollision->spWorldObject);
    delete pStrings;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00495AF0 XB1.2.1 - PC1.2 0x00495A00 PC1.1 0x0048E8F0 PC1.0 0x0048EC70 XB1.0 -.
void NiTreeCtrl::AddControllerManager(HTREEITEM ahParent, NiControllerManager* apManager)
{
    if (!apManager)
        return;
    TVINSERTSTRUCTA kInsert;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apManager;
    if (apManager->GetObjectPalette())
    {
        kInsert.item.pszText = "Object Palette";
        kInsert.item.iImage = 5;
        kInsert.item.iSelectedImage = 5;
        kInsert.hParent = ahParent;
        HTREEITEM hItem = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
        AddObjectItem(hItem, (NiObject*)apManager->GetObjectPalette());
    }
    kInsert.item.pszText = "Active Sequences";
    kInsert.item.iImage = 5;
    kInsert.item.iSelectedImage = 5;
    kInsert.hParent = ahParent;
    HTREEITEM hActive = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    UInt32 i;
    for (i = 0; i < apManager->m_kSequenceArray.GetSize(); i++)
    {
        NiControllerSequence* pSequence = apManager->m_kSequenceArray.GetAt(i);
        if (pSequence && pSequence->GetState() != NiControllerSequence::INACTIVE)
            AddSequenceItem(hActive, pSequence);
    }
    kInsert.item.pszText = "Inactive Sequences";
    HTREEITEM hInactive = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    for (i = 0; i < apManager->m_kSequenceArray.GetSize(); i++)
    {
        NiControllerSequence* pSequence = apManager->m_kSequenceArray.GetAt(i);
        if (pSequence && pSequence->GetState() == NiControllerSequence::INACTIVE)
            AddSequenceItem(hInactive, pSequence);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00495C10 XB1.2.1 - PC1.2 0x00495B20 PC1.1 0x0048EA10 PC1.0 0x0048ED90 XB1.0 -.
void NiTreeCtrl::AddMultiTargetController(HTREEITEM ahParent, NiMultiTargetTransformController* apController)
{
    if (!apController)
        return;
    TVINSERTSTRUCTA kInsert;
    char acText[256];
    kInsert.item.iImage = 5;
    kInsert.item.iSelectedImage = 5;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apController;
    kInsert.item.pszText = "NiBlendTransformInterps";
    kInsert.hParent = ahParent;
    kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    for (UInt16 i = 0; i < apController->m_usNumInterps; i++)
    {
        NiAVObject* pTarget = apController->m_ppkTargets[i];
        if (!pTarget)
            continue;
        NiBlendInterpolator* pInterp = &apController->m_pkBlendInterps[i];
        if (!pInterp)
            continue;
        kInsert.item.lParam = (LPARAM)pInterp;
        sprintf(acText, "Interp: %d, Target:%s", i, pTarget->GetName());
        kInsert.item.pszText = acText;
        HTREEITEM hItem = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
        AddObjectItem(hItem, pInterp);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00495D10 XB1.2.1 - PC1.2 0x00495C20 PC1.1 0x0048E370 PC1.0 0x0048E6F0 XB1.0 -.
void NiTreeCtrl::CreateWindows(int aiX, int aiY, int aiWidth, int aiHeight)
{
    INITCOMMONCONTROLSEX kControls;
    kControls.dwSize = sizeof(kControls);
    kControls.dwICC = ICC_TREEVIEW_CLASSES;
    InitCommonControlsEx(&kControls);
    WNDCLASSA kClass;
    kClass.style = CS_HREDRAW | CS_VREDRAW;
    kClass.lpfnWndProc = TreeWndProc;
    kClass.cbClsExtra = 0;
    kClass.cbWndExtra = 0;
    kClass.hInstance = hInstance;
    kClass.hIcon = LoadIconA(0, IDI_APPLICATION);
    kClass.hCursor = LoadCursorA(0, IDC_ARROW);
    kClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    kClass.lpszClassName = g_acTreeCtrlClassName;
    kClass.lpszMenuName = 0;
    RegisterClassA(&kClass);
    hWindow = CreateWindowExA(0, g_acTreeCtrlClassName, pBuffer, 0xCE0200, aiX, aiY, aiWidth, aiHeight, 0, 0, hInstance, 0);
    RECT kRect;
    GetClientRect(hWindow, &kRect);
    hTree = CreateWindowExA(0, "SysTreeView32", "", 0x50010007, 0, 0, kRect.right - kRect.left + 1, kRect.bottom - kRect.top + 1, hWindow, 0, hInstance, 0);
}

// Defined in TESShared/TESObjectREFR.cpp.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004964F0 XB1.2.1 - PC1.2 0x00496400 PC1.1 0x0048ED40 PC1.0 0x0048F0C0 XB1.0 -.
void NiTreeCtrl::AddObject(HTREEITEM ahParent, NiAVObject* apObject)
{
    TVINSERTSTRUCTA kInsert;
    char acText[260];
    kInsert.hParent = ahParent;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.item.lParam = (LPARAM)apObject;
    sprintf(acText, "%s \"%s\" (%.0f,%.0f,%.0f)", apObject->GetRTTI()->GetName(), apObject->GetName(),
        apObject->m_kLocal.m_Translate.x, apObject->m_kLocal.m_Translate.y, apObject->m_kLocal.m_Translate.z);
    if (apObject->GetScale() != 1.0f)
    {
        char acScale[260];
        sprintf(acScale, " Scale %.1f", apObject->GetScale());
        strcat(acText, acScale);
    }
    if (apObject->GetAppCulled())
        strcat(acText, " Culled");
    kInsert.item.pszText = acText;
    int iImage;
    if (apObject->IsNode())
        iImage = 3;
    else if (apObject->IsKindOf(&NiCamera::ms_RTTI))
        iImage = 1;
    else if (apObject->IsKindOf(&NiLight::ms_RTTI))
        iImage = 2;
    else
        iImage = 4;
    kInsert.item.iImage = iImage;
    kInsert.item.iSelectedImage = iImage;
    kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    kInsert.item.lParam = 0;
    kInsert.item.pszText = "Attributes";
    kInsert.item.iImage = 5;
    kInsert.item.iSelectedImage = 5;
    HTREEITEM hItem = kInsert.hParent;
    kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    NiViewerStringsArray* pStrings = new NiViewerStringsArray(128, 128);
    apObject->GetViewerStrings(pStrings);
    UInt32 i;
    for (i = 0; i < pStrings->m_usSize; i++)
    {
        kInsert.item.pszText = pStrings->m_pBase[i];
        kInsert.item.iImage = 6;
        kInsert.item.iSelectedImage = 6;
        SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    }
    pStrings->RemoveAll();
    NiTimeController* pController = apObject->GetControllers();
    if (pController)
    {
        kInsert.item.iImage = 5;
        kInsert.item.iSelectedImage = 5;
        kInsert.hParent = hItem;
        kInsert.item.pszText = "Controllers";
        HTREEITEM hControllers = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
        do
        {
            char acName[64];
            strncpy(acName, pController->GetRTTI()->GetName(), 63);
            kInsert.item.pszText = acName;
            kInsert.item.iImage = 6;
            kInsert.item.iSelectedImage = 6;
            kInsert.hParent = hControllers;
            acName[63] = 0;
            kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
            pController->GetViewerStrings(pStrings);
            for (i = 0; i < pStrings->m_usSize; i++)
            {
                kInsert.item.pszText = pStrings->m_pBase[i];
                kInsert.item.iImage = 6;
                kInsert.item.iSelectedImage = 6;
                SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
            }
            pStrings->RemoveAll();
            NiControllerManager* pManager = pController->IsKindOf(&NiControllerManager::ms_RTTI) ? (NiControllerManager*)pController : 0;
            if (pManager)
            {
                NiControllerManager* pPrevious = pLastViewerStringsControllerManager[0];
                if (!pPrevious)
                {
                    TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(apObject);
                    Animation* pAnimation;
                    if (pRef && pRef->IsActor() && ((Actor*)pRef)->GetHorse() && (pAnimation = ((Actor*)pRef)->GetHorse()->GetAnimation()) != 0)
                        pPrevious = pAnimation->spManager.m_pObject;
                    else
                        pPrevious = pLastViewerStringsControllerManager[0];
                }
                pLastViewerStringsControllerManager[1] = pPrevious;
                pLastViewerStringsControllerManager[0] = pManager;
                AddControllerManager(kInsert.hParent, pManager);
            }
            else
            {
                NiMultiTargetTransformController* pMultiTarget = pController->IsKindOf(&NiMultiTargetTransformController::ms_RTTI) ? (NiMultiTargetTransformController*)pController : 0;
                if (pMultiTarget)
                    AddMultiTargetController(kInsert.hParent, pMultiTarget);
            }
            pController = pController->GetNext();
        } while (pController);
    }
    AddParticleSystem(hItem, apObject);
    if (apObject->GetPropertyList().GetSize())
    {
        kInsert.item.iImage = 5;
        kInsert.item.iSelectedImage = 5;
        kInsert.hParent = hItem;
        kInsert.item.pszText = "Properties";
        HTREEITEM hProperties = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
        NiTListIterator kPos = apObject->GetPropertyList().GetHeadPos();
        while (kPos)
        {
            NiProperty* pProperty = apObject->GetPropertyList().GetNext(kPos);
            char acName[64];
            strncpy(acName, pProperty->GetRTTI()->GetName(), 63);
            kInsert.item.pszText = acName;
            kInsert.item.iImage = 6;
            kInsert.item.iSelectedImage = 6;
            kInsert.hParent = hProperties;
            acName[63] = 0;
            kInsert.hParent = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
            pProperty->GetViewerStrings(pStrings);
            for (i = 0; i < pStrings->m_usSize; i++)
            {
                kInsert.item.pszText = pStrings->m_pBase[i];
                kInsert.item.iImage = 6;
                kInsert.item.iSelectedImage = 6;
                SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
            }
            pStrings->RemoveAll();
        }
    }
    if (apObject->GetCollisionObject())
        AddCollisionObject(hItem, apObject->GetCollisionObject());
    delete pStrings;
    if (apObject->IsNode())
    {
        NiNode* pNode = (NiNode*)apObject;
        for (i = 0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if (pChild)
                AddObject(hItem, pChild);
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00496C00 XB1.2.1 - PC1.2 0x00496B10 PC1.1 0x0048F410 PC1.0 0x0048F790 XB1.0 -.
void NiTreeCtrl::SetRoot(NiAVObject* apRoot, const char* apText)
{
    SendMessageA(hTree, TVM_SETIMAGELIST, 0, (LPARAM)hImages);
    TVINSERTSTRUCTA kInsert;
    kInsert.hInsertAfter = TVI_LAST;
    kInsert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE;
    kInsert.hParent = TVI_ROOT;
    if (apText)
        kInsert.item.pszText = (char*)apText;
    else
        kInsert.item.pszText = pBuffer;
    kInsert.item.iImage = 0;
    kInsert.item.iSelectedImage = 0;
    kInsert.item.lParam = (LPARAM)apRoot;
    hRoot = (HTREEITEM)SendMessageA(hTree, TVM_INSERTITEMA, 0, (LPARAM)&kInsert);
    AddObject(hRoot, apRoot);
    ShowWindow(hWindow, SW_SHOWDEFAULT);
    UpdateWindow(hWindow);
}

// FUNCTION PC1.2.1 0x00496CB0 XB1.2.1 - PC1.2 0x00496BC0 PC1.1 0x0048F4C0 PC1.0 0x0048F840 XB1.0 -.
NiTreeCtrl::NiTreeCtrl(HINSTANCE ahInstance, UInt32 auiParentWindow, NiAVObject* apRoot, const char* apTitle, int aiX, int aiY, int aiWidth, int aiHeight)
{
    hInstance = ahInstance;
    uiParentWindow = auiParentWindow;
    pRoot = apRoot;
    pBuffer = (char*)FormHeap_Allocate(strlen(apTitle) + 1);
    strcpy(pBuffer, apTitle);
    CreateWindows(aiX, aiY, aiWidth, aiHeight);
    hImages = ImageList_LoadImageA(hInstance, MAKEINTRESOURCEA(0xB4), 16, 1, CLR_DEFAULT, IMAGE_BITMAP, 0);
    SetRoot(apRoot, 0);
}
#elif !defined(XENON)
// No viewer off Windows: the debug commands that open it do nothing.
NiTreeCtrl::NiTreeCtrl(HINSTANCE__*, UInt32, NiAVObject*, const char*, int, int, int, int) {}
NiTreeCtrl::~NiTreeCtrl() {}
void NiTreeCtrl::SetRoot(NiAVObject*, const char*) {}
int HandleTreeCommand(NiAVObject*, UInt32, UInt32) { return 0; }
void* g_pDebugTreeHook;
#endif // XENON
