// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MagicPopupMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "Types.h"
#include <windows.h>
#include "Oblivion/AI/Actor.h"
#include "TESShared/MenuGameSettings.h"

// FUNCTION PC1.2.1 0x005B3ED0 XB1.2.1 0x82327318 PC1.2 0x005B3CE0 PC1.1 0x005A5AF0 PC1.0 0x005A5E10 XB1.0 ?.
// FUNCTION PC1.2.1 0x005B3D30 XB1.2.1 ? PC1.2 0x005B3AF0 PC1.1 0x005A57A0 PC1.0 0x005A5AC0 XB1.0 ?.
MagicPopupMenu::MagicPopupMenu()
{
    pBackground = 0;
    for (SInt32 i = 0; i < 8; i++)
        pEffects[i] = 0;
    pRequires = 0;
    eSlideState = MagicPopupMenu::SLIDE_HIDDEN;
    dwLastUpdate = GetTickCount();
    fFullyHiddenX = 0.0f;
    fFullyShownX = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B3EC0 XB1.2.1 0x82329710 PC1.2 0x005B3CD0 PC1.1 0x005A57F0 PC1.0 0x005A5B10 XB1.0 ?.
SInt32 MagicPopupMenu::GetClass()
{
    return 0x400;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B3F00 XB1.2.1 0x82327380 PC1.2 0x005B3D10 PC1.1 0x005A5B10 PC1.0 0x005A5E30 XB1.0 ?.
Tile* MagicPopupMenu::Create()
{
    Menu* old = (Menu*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
    if (old)
        delete old;
    InterfaceManager* mgr = InterfaceManager::Instance(false, true);
    float depth = Tile::GetMaximumDepth();
    Tile* tile = mgr->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Main\\magic_popup_menu.xml");
#ifdef VIBLIVION_OBSE
    if (!tile)
        return 0;
#endif
    Menu* base = tile->GetMenu();
    if (!base)
        return 0;
    if (base->GetClass() == 0x400)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        MagicPopupMenu* menu = dynamic_cast<MagicPopupMenu*>(base);
        if (!menu->IsWellFormedMenu())
        {
            Warning("Magic Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
            tile->Set(Tile::eDepth, depth);
        menu->pRequires->Set(Tile::eString, "");
        menu->pRequires->Set(Tile::eVisible, 1.0f);
        Tile** ppEffect = menu->pEffects;
        SInt32 i = 8;
        do
        {
            Tile* pEffect = *ppEffect;
            ppEffect++;
            pEffect->Set(Tile::eVisible, 1.0f);
        } while (--i);
        base->PrepForVisibility(0);
        return tile;
    }
    if (base->GetMenuTile())
        delete base;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B3D80 XB1.2.1 0x82327680 PC1.2 0x005B3B90 PC1.1 0x005A5810 PC1.0 0x005A5B30 XB1.0 ?.
void MagicPopupMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 1:
        pBackground = apTile;
        break;
    case 0xB:
        pEffects[0] = apTile;
        break;
    case 0xC:
        pEffects[1] = apTile;
        break;
    case 0xD:
        pEffects[2] = apTile;
        break;
    case 0xE:
        pEffects[3] = apTile;
        break;
    case 0xF:
        pEffects[4] = apTile;
        break;
    case 0x10:
        pEffects[5] = apTile;
        break;
    case 0x11:
        pEffects[6] = apTile;
        break;
    case 0x12:
        pEffects[7] = apTile;
        break;
    case 0x15:
        pRequires = apTile;
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B3E50 XB1.2.1 0x823295A8 PC1.2 0x005B3C60 PC1.1 0x005A5A30 PC1.0 0x005A5D50 XB1.0 ?.
void MagicPopupMenu::Hide()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
    if (tile)
    {
        MagicPopupMenu* menu = dynamic_cast<MagicPopupMenu*>(tile->GetMenu());
        if (menu)
            menu->eSlideState = MagicPopupMenu::SLIDING_IN;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B3E90 XB1.2.1 0x82329630 PC1.2 0x005B3CA0 PC1.1 0x005A5A70 PC1.0 0x005A5D90 XB1.0 ?.
void MagicPopupMenu::HideImmediately()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
    if (tile)
    {
        MagicPopupMenu* menu = (MagicPopupMenu*)tile->GetMenu();
        if (menu)
        {
            menu->eSlideState = MagicPopupMenu::SLIDING_IN;
            menu->StartFadeOut();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005A46B0 XB1.2.1 ? PC1.2 0x005B3B40 PC1.1 F0x00596D60 PC1.0 F0x005B2060 XB1.0 ?.
bool MagicPopupMenu::IsWellFormedMenu()
{
    if (!pBackground || !pEffects[0] || !pEffects[1] || !pEffects[2] || !pEffects[3] || !pEffects[4]
        || !pEffects[5] || !pEffects[6] || !pEffects[7] || !pRequires)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B41E0 XB1.2.1 0x82329688 PC1.2 0x005B3FF0 PC1.1 0x005A5AA0 PC1.0 0x005A5DC0 XB1.0 ?.
void MagicPopupMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
    if (tile && tile->GetMenu())
    {
        tile->Set(0x1772, 2.0f);
        tile->GetMenu()->StartFadeOut();
    }
}

// Whether the magic popup may stay shown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B4080 XB1.2.1 0x82327748 PC1.2 0x005B3E90 PC1.1 0x005A58D0 PC1.0 0x005A5BF0 XB1.0 ?.
void MagicPopupMenu::DoIdle()
{
    DWORD dwThisUpdate = GetTickCount();
    if (eSlideState == MagicPopupMenu::SLIDING_OUT)
    {
        if (xFadeState == Menu::FADE_HIDDEN || xFadeState == Menu::FADING_OUT)
            StartFadeIn();
        Tile* menuTile = this->pMenu;
        float fMoveToX = (float)(pBackground->GetFloat(Tile::eX) + menuTile->GetFloat(Tile::eUser2) * (float)(dwThisUpdate - dwLastUpdate));
        if (fMoveToX < fFullyHiddenX)
            fMoveToX = fFullyHiddenX;
        if (!(fMoveToX < fFullyShownX))
        {
            eSlideState = MagicPopupMenu::SLIDE_SHOWN;
            pBackground->Set(Tile::eX, fFullyShownX);
        }
        else
            pBackground->Set(Tile::eX, fMoveToX);
    }
    else if (eSlideState == MagicPopupMenu::SLIDING_IN)
    {
        Tile* menuTile = this->pMenu;
        float fMoveToX = (float)(pBackground->GetFloat(Tile::eX) - menuTile->GetFloat(Tile::eUser2) * (float)(dwThisUpdate - dwLastUpdate));
        if (!(fMoveToX > fFullyHiddenX))
        {
            eSlideState = MagicPopupMenu::SLIDE_HIDDEN;
            StartFadeOut();
            pBackground->Set(Tile::eX, fFullyHiddenX);
        }
        else
            pBackground->Set(Tile::eX, fMoveToX);
    }
    if (!Interface::GetMenuMode())
    {
        eSlideState = MagicPopupMenu::SLIDE_HIDDEN;
        StartFadeOut();
        pBackground->Set(Tile::eX, fFullyHiddenX);
    }
    dwLastUpdate = dwThisUpdate;
}

// Names of the weapon types.
extern SettingT<GameSettingCollection> sArmor;
extern SettingT<GameSettingCollection> sMiscUnknownEffect;
extern SettingT<GameSettingCollection> sMiscConstantEffect;
extern SettingT<GameSettingCollection> sMiscUses;
extern SettingT<GameSettingCollection> sMiscCharge;

// Fills the popup with the effects of a magic item (and the weapon or armor line and charge of an inventory entry).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B4230 XB1.2.1 0x823279A8 PC1.2 0x005B4040 PC1.1 0x005A5C80 PC1.0 0x005A5FA0 XB1.0 ?.
void MagicPopupMenu::Show(MagicItem* apTarget, float afX, float afY, float afBotBuffer, ItemChange* apObject, float afDepth)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
    if (!ptile)
        return;
    MagicPopupMenu* pme = dynamic_cast<MagicPopupMenu*>(ptile->GetMenu());
    if (!pme)
        return;
    pme->eSlideState = MagicPopupMenu::SLIDING_OUT;
    ptile->Set(Tile::eUser0, afY);
    ptile->Set(Tile::eUser1, afBotBuffer);
    ptile->Set(Tile::eUser3, afDepth);
    pme->fFullyShownX = afX;
    pme->fFullyHiddenX = afX - pme->pBackground->GetFloat(Tile::eWidth);
    SInt32 iCount = 0;
    if (apObject)
    {
        if (apObject->GetContainerObject()->GetFormType() == WEAP_ID)
        {
            TESObjectWEAP* pweapon = (TESObjectWEAP*)apObject->GetContainerObject();
            char picon[260];
            sprintf(picon, "%s\\%s", "Icons", "icon_small_damage.dds");
            pme->pEffects[0]->Set(Tile::eVisible, 2);
            pme->pEffects[0]->Set(Tile::eUser1, picon);
            pme->pEffects[0]->Set(Tile::eUser2, 100);
            if (pweapon)
            {
                Setting* pName = psWeaponTypes[(SInt8)pweapon->GetWeaponType()];
                pme->pEffects[0]->Set(Tile::eUser0, pName ? pName->uValue.str : 0);
            }
            iCount = 1;
        }
        else if (apObject->GetContainerObject()->GetFormType() == ARMO_ID)
        {
            char picon[260];
            sprintf(picon, "%s\\%s", "Icons", "icon_small_armor.dds");
            pme->pEffects[0]->Set(Tile::eVisible, 2);
            pme->pEffects[0]->Set(Tile::eUser1, picon);
            pme->pEffects[0]->Set(Tile::eUser2, 100);
            TESObjectARMO* parmor = (TESObjectARMO*)apObject->GetContainerObject();
            if (parmor)
            {
                BSStringT<char> strWeight;
                Setting* pWeight = g_apArmorWeightNames[(UInt8)parmor->GetArmorWeight()];
                strWeight.SPrintF("%s %s", pWeight ? pWeight->uValue.str : 0, sArmor.String());
                pme->pEffects[0]->Set(Tile::eUser0, strWeight.m_data);
            }
            iCount = 1;
        }
    }
    SInt32 imax = 8;
    if (apTarget->GetSpellType() == MagicSystem::WORTCRAFT)
        imax = MagicSystem::GetWortcraftEffectCount(pPlayer->GetBaseActorValue(ActorValue::ALCHEMY));
    BSSimpleList<EffectItem*>* ppoison = static_cast<BSSimpleList<EffectItem*>*>(apTarget);
    while (ppoison && ppoison->m_item)
    {
        if (iCount >= 8)
            break;
        Tile* peffectTile = pme->pEffects[iCount];
        iCount++;
        char picon[260];
        picon[0] = '\0';
        if (iCount <= imax)
        {
            EffectItem* peffect = ppoison->m_item;
            peffectTile->Set(Tile::eUser0, peffect->GetEffectString(apTarget, pPlayer->GetMagicEffectivenessModifier(false, 0.0f)));
            const char* sText = ppoison->m_item->GetEffectSetting()->GetTextureName();
            sprintf(picon, "%s\\%s", "Icons", sText);
        }
        else
        {
            peffectTile->Set(Tile::eUser0, sMiscUnknownEffect.String());
            sprintf(picon, "%s\\Small\\Magic\\unknown_icon00.dds", "Icons");
        }
        peffectTile->Set(Tile::eUser1, picon);
        peffectTile->Set(Tile::eVisible, 2);
        peffectTile->Set(Tile::eUser2, -1);
        BSStringT<char> strtmp;
        strtmp.SPrintF("magicpop_effect_%d_icon", iCount);
        Tile* pchild = peffectTile->GetChildByName(strtmp.m_data);
        if (pchild)
            pchild->SetNeedsUpdate(pchild->GetNeedsUpdate() | 0x10);
        ppoison = ppoison->m_pkNext;
    }
    while (iCount < 8)
    {
        pme->pEffects[iCount]->Set(Tile::eVisible, 1);
        iCount++;
    }
    if (apObject)
    {
        TESEnchantableForm* penchitem = dynamic_cast<TESEnchantableForm*>(apObject->GetContainerObject());
        bool bcanCast = apObject->GetContainerObject()->GetFormType() == AMMO_ID;
        if (penchitem && !bcanCast)
        {
            BSStringT<char> TextString;
            if (penchitem->GetCastingType() == MagicSystem::CONSTANT_EFFECT)
                TextString.SPrintF("%s", sMiscConstantEffect.uValue.str);
            else
            {
                float fcost = ((EffectItemList*)penchitem->GetFormEnchanting())->GetCost(0);
                if (fcost <= 0.0f)
                    fcost = 1.0f;
                TextString.SPrintF("%s: %i/%i %s: %i", sMiscCharge.uValue.str, (SInt32)apObject->GetItemCharge(),
                    (UInt32)penchitem->GetFormEnchantmentAmount(), sMiscUses.uValue.str, (SInt32)(apObject->GetItemCharge() / fcost));
            }
            pme->pRequires->Set(Tile::eString, TextString.m_data);
            pme->pRequires->Set(Tile::eVisible, 2);
            ptile->UpdateChildren(false);
            return;
        }
    }
    if (apTarget->GetSpellType() == MagicSystem::POTION || apTarget->GetSpellType() == MagicSystem::WORTCRAFT)
    {
        pme->pRequires->Set(Tile::eString, "");
        pme->pRequires->Set(Tile::eVisible, 1);
    }
    else
    {
        MagicItem::CannotCastReason xreason;
        if (!pPlayer->CheckCast((MagicItem*)apTarget, 0, &xreason, InterfaceManager::Instance(false, false)->IsMenuInStack(Interface::eSpellPurchaseMenu)))
        {
            if (xreason == MagicItem::NOCAST_SKILLCHECK)
            {
                BSStringT<char> xreason_str = ((EffectItemList*)apTarget)->GetCostliestEffectString();
                pme->pRequires->Set(Tile::eString, xreason_str.m_data);
            }
            else
            {
                BSStringT<char> xreason_str = apTarget->GetCannotCastString((MagicItem::CannotCastReason)xreason);
                pme->pRequires->Set(Tile::eString, xreason_str.m_data);
            }
            pme->pRequires->Set(Tile::eVisible, 2);
        }
        else if (apTarget->GetSpellType() == MagicSystem::SPELL)
        {
            BSStringT<char> strLevel = ((EffectItemList*)apTarget)->GetMagicSchoolString();
            pme->pRequires->Set(Tile::eString, strLevel.m_data);
            pme->pRequires->Set(Tile::eVisible, 2);
        }
        else
        {
            pme->pRequires->Set(Tile::eString, " ");
            pme->pRequires->Set(Tile::eVisible, 1);
        }
    }
    ptile->UpdateChildren(false);
}

extern SettingT<GameSettingCollection> sCurrentSoul;

// Fills the popup for an inventory entry that is no magic item: soul gems, sigil stones, armor and weapons.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B4A10 XB1.2.1 0x82328378 PC1.2 0x005B4820 PC1.1 0x005A6410 PC1.0 0x005A6730 XB1.0 ?.
void MagicPopupMenu::Show(EffectItem* apTarget, float afX, float afY, float afBotBuffer, float afDepth)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
    if (!ptile)
        return;
    MagicPopupMenu* pme = dynamic_cast<MagicPopupMenu*>(ptile->GetMenu());
    if (!pme)
        return;
    pme->eSlideState = MagicPopupMenu::SLIDING_OUT;
    EffectSetting* pTargetSetting = apTarget->GetEffectSetting();
    SInt32 iCount = 0;
    BSSimpleList<ActiveEffect*>* pCurrentNode = pPlayer->GetActiveEffectList();
    if (pCurrentNode)
    {
        Tile** ppEffect = &pme->pEffects[iCount];
        for (; pCurrentNode; pCurrentNode = pCurrentNode->m_pkNext)
        {
            ActiveEffect* pCurrentItem = pCurrentNode->m_item;
            if (!pCurrentItem)
                break;
            if (iCount >= 8)
                break;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            // 1.2 change: script effects only match an active effect with the same name.
            if (pTargetSetting->GetEffectID() == 'FFES' && pCurrentItem->GetEffectItem()->GetEffectSetting()->GetEffectID() == 'FFES')
            {
                int iResult = _stricmp(apTarget->GetEffectName().String(), pCurrentItem->GetEffectItem()->GetEffectName().String());
                if (iResult)
                    continue;
            }
#endif
            if (pTargetSetting != pCurrentItem->GetEffectItem()->GetEffectSetting())
                continue;
            if (((pTargetSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_SKILL)) || (pTargetSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_ATTR)))
                && apTarget->GetActorValueIndex() != pCurrentItem->GetEffectItem()->GetActorValueIndex())
                continue;
            {
                char picon[MAX_PATH];
                sprintf(picon, "%s\\%s", "Icons", pTargetSetting->GetTextureName());
                BSStringT<char> strName(MagicSystem::GetMagicTypeName(pCurrentItem->GetSpellType()));
                strName.operator+=(": ");
                if (pCurrentItem->GetSpell()->GetSpellType() == MagicSystem::ENCHANTMENT)
                {
                    TESFullName* pfullName;
                    if (pCurrentItem->GetEnchantmentSource() && (pfullName = dynamic_cast<TESFullName*>((TESBoundObject*)pCurrentItem->GetEnchantmentSource())) != 0)
                        strName.operator+=(pfullName->GetFullName());
                }
                else
                    strName.operator+=(pCurrentItem->GetSpell()->GetFullName());
                SInt32 imag = MagicMenu::GetPg5Mag(pCurrentItem);
                if (imag >= 0)
                {
                    char cmag[10];
                    sprintf(cmag, " (%d)", imag);
                    strName.operator+=(cmag);
                }
                Tile* peffectTile = *ppEffect;
                peffectTile->Set(Tile::eVisible, 2.0f);
                (*ppEffect)->Set(Tile::eUser1, picon);
                (*ppEffect)->Set(Tile::eUser0, strName.m_data);
                Tile* pDurationTile = *ppEffect;
                pDurationTile->Set(Tile::eUser2, -1.0f);
                BSStringT<char> xstr;
                xstr.SPrintF("magicpop_effect_%d_icon", iCount + 1);
                Tile* pchild = (*ppEffect)->GetChildByName(xstr.m_data);
                if (pchild)
                    pchild->SetNeedsUpdate(pchild->GetNeedsUpdate() | 0x10);
                iCount++;
                ppEffect++;
            }
        }
    }
    while (iCount < 8)
    {
        Tile* pUnused = pme->pEffects[iCount++];
        pUnused->Set(Tile::eVisible, 1.0f);
    }
    ptile->Set(Tile::eUser0, afY);
    ptile->Set(Tile::eUser1, afBotBuffer);
    ptile->Set(Tile::eUser3, afDepth);
    double dWidth = pme->fFullyShownX = afX;
    pme->fFullyHiddenX = dWidth - pme->pBackground->GetFloat(Tile::eWidth);
    pme->pRequires->Set(Tile::eVisible, 1.0f);
    ptile->UpdateChildren(false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B4E10 XB1.2.1 0x823288B8 PC1.2 0x005B4C20 PC1.1 0x005A6770 PC1.0 0x005A6A90 XB1.0 ?.
void MagicPopupMenu::Show(ItemChange* apItem, float afX, float afY, float afBotBuffer, float afDepth)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
    if (!ptile || !apItem)
        return;
    MagicPopupMenu* pme = dynamic_cast<MagicPopupMenu*>(ptile->GetMenu());
    if (!pme)
        return;
    switch (apItem->GetContainerObject()->GetFormType())
    {
    case SLGM_ID:
    {
        char picon[260];
        TESSoulGem* pSoulGem = dynamic_cast<TESSoulGem*>(apItem->GetContainerObject());
        pme->eSlideState = MagicPopupMenu::SLIDING_OUT;
        pme->pEffects[0]->Set(Tile::eVisible, 2.0f);
        for (SInt32 i = 1; i < 8; i++)
            pme->pEffects[i]->Set(Tile::eVisible, 1.0f);
        const char* sText = pSoulGem->GetTextureName();
        sprintf(picon, "%s\\%s", "Icons", sText);
        pme->pEffects[0]->Set(Tile::eUser1, picon);
        pme->pEffects[0]->Set(Tile::eUser2, -1.0f);
        BSStringT<char> strtmp;
        strtmp.SPrintF("magicpop_effect_%d_icon", 1);
        Tile* pchild = pme->pEffects[0]->GetChildByName(strtmp.m_data);
        if (pchild)
            pchild->SetNeedsUpdate(pchild->GetNeedsUpdate() | 0x10);
        ExtraDataList* pExtraDataList = apItem->pExtraObjectList ? apItem->pExtraObjectList->GetItem() : 0;
        ExtraSoul* pSoulExtraData = pExtraDataList ? dynamic_cast<ExtraSoul*>(pExtraDataList->GetExtraData(EXTRA_SOUL)) : 0;
        BSStringT<char> strLevel;
        UInt32 uiLevel = pSoulExtraData ? (UInt32)(SInt8)pSoulExtraData->cSoul : pSoulGem->GetSoul();
        strLevel.SPrintF("%s: %s", sCurrentSoul.String(), TESSoulGem::GetSoulLevelName((SOUL_LEVEL)uiLevel));
        pme->pEffects[0]->Set(Tile::eUser0, strLevel.m_data);
        ptile->Set(Tile::eUser0, afY);
        ptile->Set(Tile::eUser1, afBotBuffer);
        ptile->Set(Tile::eUser3, afDepth);
        pme->fFullyShownX = afX;
        float fcost = (float)((double)afX - pme->pBackground->GetFloat(Tile::eWidth));
        pme->fFullyHiddenX = fcost;
        pme->pBackground->Set(Tile::eX, fcost);
        pme->pRequires->Set(Tile::eVisible, 1.0f);
        break;
    }
    case SGST_ID:
    {
        char picon[260];
        TESSigilStone* pSigilStone = dynamic_cast<TESSigilStone*>(apItem->GetContainerObject());
        pme->eSlideState = MagicPopupMenu::SLIDING_OUT;
        pme->pEffects[0]->Set(Tile::eVisible, 2.0f);
        for (SInt32 i = 1; i < 8; i++)
            pme->pEffects[i]->Set(Tile::eVisible, 1.0f);
        EffectItemList* plist = pSigilStone;
        for (SInt32 i = 0; plist && i < 8; i++)
        {
            Tile* peffectTile = pme->pEffects[i];
            EffectItem* peffect = plist->m_item;
            const char* sText = peffect->GetEffectSetting()->GetTextureName();
            sprintf(picon, "%s\\%s", "Icons", sText);
            peffectTile->Set(Tile::eUser1, picon);
            peffectTile->Set(Tile::eUser2, -1.0f);
            BSStringT<char> strtmp;
            strtmp.SPrintF("magicpop_effect_%d_icon", i + 1);
            Tile* pchild = peffectTile->GetChildByName(strtmp.m_data);
            if (pchild)
                pchild->SetNeedsUpdate(pchild->GetNeedsUpdate() | 0x10);
            peffectTile->Set(Tile::eVisible, 2.0f);
            peffectTile->Set(Tile::eUser0, peffect->GetEffectString(MagicSystem::ENCHANTMENT, 1.0f, peffect->data.iRange == 0, false, peffect->data.iRange == 1).m_data);
            ptile->Set(Tile::eUser0, afY);
        ptile->Set(Tile::eUser1, afBotBuffer);
        ptile->Set(Tile::eUser3, afDepth);
        pme->fFullyShownX = afX;
        float fcost = (float)((double)afX - pme->pBackground->GetFloat(Tile::eWidth));
        pme->fFullyHiddenX = fcost;
        pme->pBackground->Set(Tile::eX, fcost);
        pme->pRequires->Set(Tile::eVisible, 1.0f);
            plist = static_cast<EffectItemList*>(plist->m_pkNext);
        }
        break;
    }
    case ARMO_ID:
    {
        char picon[260];
        TESObjectARMO* parmor = dynamic_cast<TESObjectARMO*>(apItem->GetContainerObject());
        pme->eSlideState = MagicPopupMenu::SLIDING_OUT;
        pme->pEffects[0]->Set(Tile::eVisible, 2.0f);
        for (SInt32 i = 1; i < 8; i++)
            pme->pEffects[i]->Set(Tile::eVisible, 1.0f);
        sprintf(picon, "%s\\%s", "Icons", "icon_small_armor.dds");
        pme->pEffects[0]->Set(Tile::eUser1, picon);
        pme->pEffects[0]->Set(Tile::eUser2, 100.0f);
        BSStringT<char> strWeight;
        Setting* pWeight = g_apArmorWeightNames[(UInt8)parmor->GetArmorWeight()];
        strWeight.SPrintF("%s %s", pWeight ? pWeight->uValue.str : 0, sArmor.String());
        pme->pEffects[0]->Set(Tile::eUser0, strWeight.m_data);
        ptile->Set(Tile::eUser0, afY);
        ptile->Set(Tile::eUser1, afBotBuffer);
        ptile->Set(Tile::eUser3, afDepth);
        pme->fFullyShownX = afX;
        float fcost = (float)((double)afX - pme->pBackground->GetFloat(Tile::eWidth));
        pme->fFullyHiddenX = fcost;
        pme->pBackground->Set(Tile::eX, fcost);
        pme->pRequires->Set(Tile::eVisible, 1.0f);
        break;
    }
    case WEAP_ID:
    {
        char picon[260];
        pme->eSlideState = MagicPopupMenu::SLIDING_OUT;
        pme->pEffects[0]->Set(Tile::eVisible, 2.0f);
        sprintf(picon, "%s\\%s", "Icons", "icon_small_damage.dds");
        pme->pEffects[0]->Set(Tile::eUser1, picon);
        pme->pEffects[0]->Set(Tile::eUser2, 100.0f);
        TESObjectWEAP* pweapon = (TESObjectWEAP*)apItem->GetContainerObject();
        Setting* pName = psWeaponTypes[(SInt8)pweapon->GetWeaponType()];
        pme->pEffects[0]->Set(Tile::eUser0, pName ? pName->uValue.str : 0);
        SInt32 iCount = 1;
        AlchemyItem* ppoison = apItem->GetPoison();
        if (ppoison)
        {
            for (BSSimpleList<EffectItem*>* plist = static_cast<BSSimpleList<EffectItem*>*>(
                     static_cast<EffectItemList*>(static_cast<MagicItem*>(ppoison)));
                 plist && plist->m_item; plist = plist->m_pkNext)
            {
                if (iCount >= 8)
                    break;
                Tile* peffectTile = pme->pEffects[iCount];
                const char* sText = plist->m_item->GetEffectSetting()->GetTextureName();
                sprintf(picon, "%s\\%s", "Icons", sText);
                peffectTile->Set(Tile::eVisible, 2.0f);
                peffectTile->Set(Tile::eUser1, picon);
                AlchemyItem* pItem = apItem->GetPoison();
                BSStringT<char> TextString = plist->m_item->GetEffectString(pItem ? static_cast<MagicItem*>(pItem) : 0, 1.0f);
                peffectTile->Set(Tile::eUser0, TextString.m_data);
                iCount++;
            }
        }
        for (; iCount < 8; iCount++)
            pme->pEffects[iCount]->Set(Tile::eVisible, 1.0f);
        ptile->Set(Tile::eUser0, afY);
        ptile->Set(Tile::eUser1, afBotBuffer);
        ptile->Set(Tile::eUser3, afDepth);
        pme->fFullyShownX = afX;
        float fcost = (float)((double)afX - pme->pBackground->GetFloat(Tile::eWidth));
        pme->fFullyHiddenX = fcost;
        pme->pBackground->Set(Tile::eX, fcost);
        pme->pRequires->Set(Tile::eVisible, 1.0f);
        break;
    }
    }
    ptile->UpdateChildren(false);
}
