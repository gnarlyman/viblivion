// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SpellMakingMenu.h).
#ifndef OBLIVION_SPELLMAKINGMENU_H
#define OBLIVION_SPELLMAKINGMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Misc/XKeyboardRequest.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

class EditableTextField;
class SpellItem;

// Type location src: OR PDB.
// CLASS SpellMakingMenu. Name src: EXE
class SpellMakingMenu : public Menu
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateName();
#ifdef XENON
    // Shows the entered name and stores it on the spell.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8235CF70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ApplyName();
#endif
public:
#ifdef VIBLIVION_OBSE
    EditableTextField* MenuQueEditor(Tile*& tile) override
    {
        tile = pSpellNameText;
        return pNameTextField;
    }
#endif
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eSpellName = 2,
        eKnownEffectList = 6,
        eAddedEffectList = 7,
        eFocus = 8,
        eKnownEffectScroll = 9,
        eKnownEffectMarker = 10,
        eAddedEffectScroll = 11,
        eAddedEffectMarker = 12,
        eCreateButton = 14,
        eExitButton = 15,
        eSpellNameText = 20,
        eKnownListNumber = 1000,
        eAddedListNumber = 3000,
    };
    // FUNCTION PC1.2.1 0x005D73C0 XB1.2.1 0x8235B150 PC1.2 0x005D7190 PC1.1 0x005C7C70 PC1.0 0x005C7E00 XB1.0 ?.
    SpellMakingMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7C80 XB1.2.1 0x8235B2C0 PC1.2 0x005D7A50 PC1.1 0x005C84A0 PC1.0 0x005C8630 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005D7610 XB1.2.1 0x8235B320 PC1.2 0x005D73E0 PC1.1 0x005C82D0 PC1.0 0x005C8460 XB1.0 ?.
    virtual ~SpellMakingMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D74B0 XB1.2.1 0x8235B728 PC1.2 0x005D7280 PC1.1 0x005C7DB0 PC1.0 0x005C7F40 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7CA0 XB1.2.1 0x8235B8D0 PC1.2 0x005D7A70 PC1.1 0x005C84C0 PC1.0 0x005C8650 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8130 XB1.2.1 0x8235C228 PC1.2 0x005D7F00 PC1.1 0x005C8980 PC1.0 0x005C8B10 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7910 XB1.2.1 0x8235C2D8 PC1.2 0x005D76E0 PC1.1 0x005C7F10 PC1.0 0x005C80A0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8660 XB1.2.1 0x8235CF10 PC1.2 0x005D8430 PC1.1 0x005C8EC0 PC1.0 0x005C9050 XB1.0 ?.
    virtual bool DoKey(SInt32 inputChar);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7B80 XB1.2.1 0x8235C700 PC1.2 0x005D7950 PC1.1 0x005C8170 PC1.0 0x005C8300 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D76F0 XB1.2.1 0x8235B800 PC1.2 0x005D74C0 PC1.1 0x005C7E90 PC1.0 0x005C8020 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7780 XB1.2.1 0x8235BF90 PC1.2 0x005D7550 PC1.1 0x005C8350 PC1.0 0x005C84E0 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7950 XB1.2.1 0x8235C360 PC1.2 0x005D7720 PC1.1 0x005C7F50 PC1.0 0x005C80E0 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);

private:
    // Resets the menu for a new spell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7590 XB1.2.1 ? PC1.2 0x005D7360 PC1.1 0x005C8260 PC1.0 0x005C83F0 XB1.0 ?.
    void ReadyTextField();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D76A0 XB1.2.1 0x8235B690 PC1.2 0x005D7470 PC1.1 0x005C7D60 PC1.0 0x005C7EF0 XB1.0 ?.
    static void Close();
    // Fills the known-effect list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8180 XB1.2.1 0x8235C8C8 PC1.2 0x005D7F50 PC1.1 0x005C89D0 PC1.0 0x005C8B60 XB1.0 ?.
    void UpdateKnownEffects();
    // Whether the spell already has an effect.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEffectOnAddedList(class EffectSetting* apEffect);
    // Lists the effects of the spell and refreshes its cost.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D8370 XB1.2.1 0x8235CB78 PC1.2 0x005D8140 PC1.1 0x005C8BC0 PC1.0 0x005C8D50 XB1.0 ?.
    void UpdateAddedEffects();

private:
    Tile* pBackground; // 28. Name src: OR PDB
    Tile* pKnownEffectList; // 2C. Name src: OR PDB
    Tile* pAddedEffectList; // 30. Name src: OR PDB
    Tile* pFocus; // 34. Name src: OR PDB
    Tile* pKnownEffectScroll; // 38. Name src: OR PDB
    Tile* pKnownEffectMarker; // 3C. Name src: OR PDB
    Tile* pAddedEffectScroll; // 40. Name src: OR PDB
    Tile* pAddedEffectMarker; // 44. Name src: OR PDB
    Tile* pCreateButton; // 48. Name src: OR PDB
    Tile* pExitButton; // 4C. Name src: OR PDB
    Tile* pSpellNameBackground; // 50. Name src: OR PDB
    Tile* pSpellNameText; // 54. Name src: OR PDB
    BSSimpleList<EffectSetting*>* pPlayerEffectList;   // 58. Name src: OR PDB
    Tile* pLastFocus;               // 5C. Name src: OR PDB
    char cDelayFocusHide;             // 60. Name src: OR PDB
public:
    UInt8 pad61[3];                 // 61. Name src: inferred
private:
    float fScrollOffset;            // 64. Name src: OR PDB
    float fScrollOffset2;            // 68. Name src: OR PDB
    bool benterflag;                    // 6C. Name src: OR PDB
public:
    UInt8 pad6D[3];                 // 6D. Name src: inferred
private:
    EditableTextField* pNameTextField; // 70. Name src: OR PDB
public:
#ifdef XENON
    XKeyboardRequest kKeyboard;     // 74 Xbox only: name entry through the on-screen keyboard. Name src: inferred
#endif
    SpellItem* pSpell;              // 74. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D86C0 XB1.2.1 0x8235B3A0 PC1.2 0x005D8490 PC1.1 0x005C8F20 PC1.0 0x005C90B0 XB1.0 ?.
    static Tile* Create();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D7C80 XB1.2.1 0x8235B2C0 PC1.2 0x005D7A50 PC1.1 0x005C84A0 PC1.0 0x005C8630 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D7600 XB1.2.1 0x8235CFE8 PC1.2 0x005D73D0 PC1.1 0x005C7D50 PC1.0 0x005C7EE0 XB1.0 ?.
inline SInt32 SpellMakingMenu::GetClass()
{
    return 0x411;
}

#endif
