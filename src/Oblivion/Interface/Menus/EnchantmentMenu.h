// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/EnchantmentMenu.h).
#ifndef OBLIVION_ENCHANTMENTMENU_H
#define OBLIVION_ENCHANTMENTMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Misc/XKeyboardRequest.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "Types.h"

class TESEnchantableForm;

class EffectSetting;

class EnchantmentItem;
class EditableTextField;

// Type location src: OR PDB.
// CLASS EnchantmentMenu. Name src: EXE
class EnchantmentMenu : public Menu
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateName();
#ifdef XENON
    // Shows the entered name and stores it on the enchantment.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8230DF60 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ApplyName();
#endif
public:
#ifdef VIBLIVION_OBSE
    EditableTextField* MenuQueEditor(Tile*& tile) override
    {
        tile = pEnchantmentName;
        return pNameTextField;
    }
#endif
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eEnchantmentName = 2,
        eUsesIcon = 3,
        eEnchantmentIcon = 4,
        eEnchantmentGoldCost = 5,
        eKnownEffectList = 6,
        eAddedEffectList = 7,
        eFocus = 8,
        eKnownEffectScroll = 9,
        eKnownEffectMarker = 10,
        eAddedEffectMarker = 11,
        eAddedEffectScroll = 12,
        eEnchantmentGoldCost2 = 13,
        eCreateButton = 14,
        eExitButton = 15,
        eKnownEffectListText = 16,
        eAddedEffectListText = 17,
        eItemRect = 20,
        eSoulGemRect = 22,
        eEnchantmentNameBackground = 24,
        eItemIcon = 25,
        eSoulIcon = 26,
        eKnownListNumberFirst = 1000,
        eAddedListNumberFirst = 3000,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1740 XB1.2.1 0x8230BAE0 PC1.2 0x005A15F0 PC1.1 0x00593C20 PC1.0 0x00593E20 XB1.0 ?.
    static void Close();
    // FUNCTION PC1.2.1 0x005A1390 XB1.2.1 0x8230B568 PC1.2 0x005A1240 PC1.1 0x00593B00 PC1.0 0x00593D00 XB1.0 ?.
    EnchantmentMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1EA0 XB1.2.1 0x8230B700 PC1.2 0x005A1D50 PC1.1 0x005945F0 PC1.0 0x005947F0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005A1680 XB1.2.1 0x8230B760 PC1.2 0x005A1530 PC1.1 0x005944C0 PC1.0 0x005946C0 XB1.0 ?.
    virtual ~EnchantmentMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1B50 XB1.2.1 0x8230C378 PC1.2 0x005A1A00 PC1.1 0x00594180 PC1.0 0x00594380 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1D10 XB1.2.1 0x8230C600 PC1.2 0x005A1BC0 PC1.1 0x00594350 PC1.0 0x00594550 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A20C0 XB1.2.1 0x8230C288 PC1.2 0x005A1F70 PC1.1 0x00594810 PC1.0 0x00594A10 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A14A0 XB1.2.1 0x8230BC68 PC1.2 0x005A1350 PC1.1 0x00593E90 PC1.0 0x00594090 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1990 XB1.2.1 0x8230BFD8 PC1.2 0x005A1840 PC1.1 0x00593FF0 PC1.0 0x005941F0 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3160 XB1.2.1 0x8230BD98 PC1.2 0x005A3010 PC1.1 0x00595880 PC1.0 0x00595A80 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1B70 XB1.2.1 0x8230C3B8 PC1.2 0x005A1A20 PC1.1 0x005941A0 PC1.0 0x005943A0 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A2CD0 XB1.2.1 0x8230D8B0 PC1.2 0x005A2B80 PC1.1 0x005953C0 PC1.0 0x005955C0 XB1.0 ?.
    virtual bool DoKey(SInt32 inputChar);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1600 XB1.2.1 ? PC1.2 0x005A14B0 PC1.1 0x00594440 PC1.0 0x00594640 XB1.0 ?.
    void ReadyTextField();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A2D30 XB1.2.1 0x8230D910 PC1.2 0x005A2BE0 PC1.1 0x00595470 PC1.0 0x00595670 XB1.0 ?.
    void CreateEnchantment();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3020 XB1.2.1 0x8230DC80 PC1.2 0x005A2ED0 PC1.1 0x00595730 PC1.0 0x00595930 XB1.0 ?.
    void SelectKnownEffect(Tile* apTarget);
    // Opens the effect setting menu for a clicked added effect.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1E10 XB1.2.1 0x8230DE38 PC1.2 0x005A1CC0 PC1.1 0x00594580 PC1.0 0x00594780 XB1.0 ?.
    void SelectAddedEffect(Tile* apTile);
public:
    // Checks that all tiles were attached.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A17B0 XB1.2.1 ? PC1.2 0x005A1660 PC1.1 0x00593C80 PC1.0 0x00593E80 XB1.0 ?.
    bool IsWellFormedMenu();
    // Refreshes the chosen item and soul gem.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A2160 XB1.2.1 0x8230C7C8 PC1.2 0x005A2010 PC1.1 0x005948A0 PC1.0 0x00594AA0 XB1.0 ?.
    void UpdateKnownEffects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A2520 XB1.2.1 0x8230CD68 PC1.2 0x005A23D0 PC1.1 0x00594C40 PC1.0 0x00594E40 XB1.0 ?.
    void UpdateAddedEffects();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ScrollToTopOfAddedEffects();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005D48A0 XB1.2.1 0x8230DF08 PC1.2 F0x005D4670 PC1.1 0x00595420 PC1.0 0x00595620 XB1.0 ?.
    void ErrorMessage(BSStringT<char> sMessage);

public:
    EnchantmentItem* pEnchantment;  // 28. Name src: OR PDB
    ItemChange* pSoulGem;                   // 2C. Name src: OR PDB
    ItemChange* pItemEnchant;                   // 30. Name src: OR PDB
    TESEnchantableForm* pEnchantableItem;                   // 34. Name src: OR PDB
    SInt32 iEnchantGoldCost;                   // 38. Name src: OR PDB
private:
    Tile* pEnchantmentName;                  // 3C. Name src: OR PDB
    Tile* pEnchantmentNameBackground;                  // 40. Name src: OR PDB
    Tile* pUsesIcon;                  // 44. Name src: OR PDB
    Tile* pEnchantmentGoldCost;                  // 48. Name src: OR PDB
    Tile* pEnchantmentGoldCost2;                  // 4C. Name src: OR PDB
    Tile* pEnchantmentIcon;                  // 50. Name src: OR PDB
    Tile* pKnownEffectList;                  // 54. Name src: OR PDB
    Tile* pAddedEffectList;                  // 58. Name src: OR PDB
    Tile* pFocus;                  // 5C. Name src: OR PDB
    Tile* pKnownEffectScroll;                  // 60. Name src: OR PDB
    Tile* pKnownEffectMarker;                  // 64. Name src: OR PDB
    Tile* pAddedEffectScroll;                  // 68. Name src: OR PDB
    Tile* pAddedEffectMarker;                  // 6C. Name src: OR PDB
    Tile* pCreateButton;                  // 70. Name src: OR PDB
    Tile* pExitButton;                  // 74. Name src: OR PDB
    Tile* pKnownEffectListText;                  // 78. Name src: OR PDB
    Tile* pAddedEffectListText;                  // 7C. Name src: OR PDB
    Tile* pItemRect;                  // 80. Name src: OR PDB
    Tile* pSoulGemRect;                  // 84. Name src: OR PDB
    Tile* pSoulIcon;                  // 88. Name src: OR PDB
    Tile* pItemIcon;                  // 8C. Name src: OR PDB
    BSSimpleList<EffectSetting*>* pPlayerEffectList; // 90. Name src: OR PDB
    Tile* pLastFocus;               // 94. Name src: OR PDB
    EditableTextField* pNameTextField; // 98. Name src: OR PDB
    bool bFirstNameEdit;                    // 9C. Name src: OR PDB
    bool bExceededMax;                    // 9D. Name src: OR PDB
public:
    UInt8 pad9E[0x2];                   // 9E. Name src: inferred
#ifdef XENON
    XKeyboardRequest kKeyboard;     // A0 Xbox only: name entry through the on-screen keyboard. Name src: inferred
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A1EC0 XB1.2.1 0x8230B808 PC1.2 0x005A1D70 PC1.1 0x00594610 PC1.0 0x00594810 XB1.0 ?.
    static Tile* Create();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A1EA0 XB1.2.1 0x8230B700 PC1.2 0x005A1D50 PC1.1 0x005945F0 PC1.0 0x005947F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005A1670 XB1.2.1 0x8230DFD8 PC1.2 0x005A1520 PC1.1 0x00593C10 PC1.0 0x00593E10 XB1.0 ?.
inline SInt32 EnchantmentMenu::GetClass()
{
    return 0x412;
}

#endif
