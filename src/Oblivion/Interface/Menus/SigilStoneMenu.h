// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SigilStoneMenu.h).
#ifndef OBLIVION_SIGILSTONEMENU_H
#define OBLIVION_SIGILSTONEMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Misc/XKeyboardRequest.h"
#include "Types.h"

class EffectSetting;

class Tile;
class TESSigilStone;
class EditableTextField;
class ItemChange;

// Type location src: OR PDB.
// CLASS SigilStoneMenu. Name src: EXE
class SigilStoneMenu : public Menu
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82357CB0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateName();
    // Shows a message box with an OK button. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D48A0 XB1.2.1 ? PC1.2 0x005D4670 PC1.1 F0x00595420 PC1.0 F0x00595620 XB1.0 ?.
    void ErrorMessage(BSStringT<char> sMessage);
public:
#ifdef VIBLIVION_OBSE
    EditableTextField* MenuQueEditor(Tile*& tile) override
    {
        tile = pSigilStoneName;
        return pNameTextField;
    }
#endif
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eSigilStoneName = 2,
        eSigilStoneCastIcon = 3,
        eKnownEffectList = 6,
        eAddedEffectList = 7,
        eFocus = 8,
        eKnownEffectScroll = 9,
        eKnownEffectMarker = 10,
        eAddedEffectMarker = 11,
        eAddedEffectScroll = 12,
        eCreateButton = 14,
        eExitButton = 15,
        eItemRect = 20,
        eSigilStoneRect = 22,
        eSigilStoneNameBackground = 24,
        eItemIcon = 25,
        eSoulIcon = 26,
        eKnownListNumberFirst = 1000,
        eAddedListNumberFirst = 3000,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D41E0 XB1.2.1 0x82356520 PC1.2 0x005D3FB0 PC1.1 0x005C4870 PC1.0 0x005C4AC0 XB1.0 ?.
    static void Close();
    // FUNCTION PC1.2.1 0x005D3EB0 XB1.2.1 0x82355E98 PC1.2 0x005D3C80 PC1.1 0x005C47B0 PC1.0 0x005C4A00 XB1.0 ?.
    SigilStoneMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4400 XB1.2.1 0x82356C80 PC1.2 0x005D41D0 PC1.1 0x005C4BC0 PC1.0 0x005C4E10 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D46C0 XB1.2.1 0x82357860 PC1.2 0x005D4490 PC1.1 0x005C5030 PC1.0 0x005C5280 XB1.0 ?.
    virtual bool DoKey(SInt32 inputChar);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D45C0 XB1.2.1 0x82356F08 PC1.2 0x005D4390 PC1.1 0x005C4D90 PC1.0 0x005C4FE0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4130 XB1.2.1 0x82357EC8 PC1.2 0x005D3F00 PC1.1 0x005C4860 PC1.0 0x005C4AB0 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3FB0 XB1.2.1 0x823565E8 PC1.2 0x005D3D80 PC1.1 0x005C4940 PC1.0 0x005C4B90 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4260 XB1.2.1 0x82356850 PC1.2 0x005D4030 PC1.1 0x005C4A50 PC1.0 0x005C4CA0 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5520 XB1.2.1 0x82356B18 PC1.2 0x005D52F0 PC1.1 0x005C59B0 PC1.0 0x005C5C00 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5470 XB1.2.1 0x823566E8 PC1.2 0x005D5240 PC1.1 0x005C5DA0 PC1.0 0x005C5FF0 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4420 XB1.2.1 0x82356CC0 PC1.2 0x005D41F0 PC1.1 0x005C4BE0 PC1.0 0x005C4E30 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
private:
    // Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4880 XB1.2.1 0x82355FE8 PC1.2 0x005D4650 PC1.1 0x005C5140 PC1.0 0x005C5390 XB1.0 ?.
    void ReadyTextField();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4EE0 XB1.2.1 0x823578C0 PC1.2 0x005D4CB0 PC1.1 0x005C5AA0 PC1.0 0x005C5CF0 XB1.0 ?.
    void CreateEnchantedItem();
public:
    // Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4BE0 XB1.2.1 0x82357458 PC1.2 0x005D49B0 PC1.1 0x005C5410 PC1.0 0x005C5660 XB1.0 ?.
    void UpdateItemsList();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4700 XB1.2.1 ? PC1.2 0x005D44D0 PC1.1 0x005C4EF0 PC1.0 0x005C5140 XB1.0 ?.
    bool StoneHasTouchEnchantment();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4760 XB1.2.1 ? PC1.2 0x005D4530 PC1.1 0x005C4F40 PC1.0 0x005C5190 XB1.0 ?.
    bool StoneHasSelfEnchantment();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D47B0 XB1.2.1 0x82357D08 PC1.2 0x005D4580 PC1.1 0x005C5070 PC1.0 0x005C52C0 XB1.0 ?.
    void UpdateCharge();
    // Whether all the tiles of the menu were found.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3F70 XB1.2.1 ? PC1.2 0x005D3D40 PC1.1 0x005C48F0 PC1.0 0x005C4B40 XB1.0 ?.
    bool IsWellFormedMenu();
    // Fills the effect lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D4900 XB1.2.1 0x823570D8 PC1.2 0x005D46D0 PC1.1 0x005C5160 PC1.0 0x005C53B0 XB1.0 ?.
    void UpdateKnownEffects();
    // FUNCTION PC1.2.1 0x005D4140 XB1.2.1 0x82356048 PC1.2 0x005D3F10 PC1.1 0x005C4F90 PC1.0 0x005C51E0 XB1.0 ?.
    virtual ~SigilStoneMenu();

    TESSigilStone* pSigilStone;           // 28. Name src: OR PDB
    ItemChange* pItemEnchant;        // 2C. Name src: OR PDB
private:
    Tile* pSigilStoneName;                  // 30. Name src: OR PDB
    Tile* pSigilStoneIcon;                  // 34. Name src: OR PDB
    Tile* pKnownEffectList;                  // 38. Name src: OR PDB
    Tile* pAddedEffectList;                  // 3C. Name src: OR PDB
    Tile* pFocus;                  // 40. Name src: OR PDB
    Tile* pKnownEffectScroll;                  // 44. Name src: OR PDB
    Tile* pKnownEffectMarker;                  // 48. Name src: OR PDB
    Tile* pAddedEffectScroll;                  // 4C. Name src: OR PDB
    Tile* pAddedEffectMarker;                  // 50. Name src: OR PDB
    Tile* pCreateButton;                  // 54. Name src: OR PDB
    Tile* pExitButton;                  // 58. Name src: OR PDB
    Tile* pItemRect;                  // 5C. Name src: OR PDB
    Tile* pSigilStoneRect;                  // 60. Name src: OR PDB
    Tile* pSoulIcon;                  // 64. Name src: OR PDB
    Tile* pItemIcon;                  // 68. Name src: OR PDB
    BSSimpleList<EffectSetting*>* pPlayerEffectList;                   // 6C. Name src: OR PDB
    Tile* pLastFocus;                   // 70. Name src: OR PDB
    EditableTextField* pNameTextField; // 74. Name src: OR PDB
    bool bFirstNameEdit;                    // 78. Name src: OR PDB
public:
    UInt8 pad79[0x3];               // 79. Name src: inferred
#ifdef XENON
    XKeyboardRequest kKeyboard;     // 7C Xbox only: name entry through the on-screen keyboard. Name src: inferred
#endif
private:
    SInt32 iCharge;                   // 7C. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5200 XB1.2.1 0x823560E0 PC1.2 0x005D4FD0 PC1.1 0x005C5730 PC1.0 0x005C5980 XB1.0 ?.
    static Tile* Create(TESSigilStone* pSigil);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D4130 XB1.2.1 0x82357EC8 PC1.2 0x005D3F00 PC1.1 0x005C4860 PC1.0 0x005C4AB0 XB1.0 ?.
inline SInt32 SigilStoneMenu::GetClass()
{
    return 0x418;
}

#endif
