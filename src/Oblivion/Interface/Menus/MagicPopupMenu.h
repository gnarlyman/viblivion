// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MagicPopupMenu.h).
#ifndef OBLIVION_MAGICPOPUPMENU_H
#define OBLIVION_MAGICPOPUPMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// CLASS MagicPopupMenu. Name src: EXE
class MagicItem;
class ItemChange;

// Type location src: OR PDB.
class MagicPopupMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eEffect1 = 11,
        eEffect2 = 12,
        eEffect3 = 13,
        eEffect4 = 14,
        eEffect5 = 15,
        eEffect6 = 16,
        eEffect7 = 17,
        eEffect8 = 18,
        eRequires = 21,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SLIDE_STATE
    {
        SLIDE_SHOWN = 0,
        SLIDING_OUT = 1,
        SLIDE_HIDDEN = 2,
        SLIDING_IN = 3,
    };
    // FUNCTION PC1.2.1 0x005B3ED0 XB1.2.1 0x82327318 PC1.2 0x005B3CE0 PC1.1 0x005A5AF0 PC1.0 0x005A5E10 XB1.0 ?.
    MagicPopupMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B3D80 XB1.2.1 0x82327680 PC1.2 0x005B3B90 PC1.1 0x005A5810 PC1.0 0x005A5B30 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B3EC0 XB1.2.1 0x82329710 PC1.2 0x005B3CD0 PC1.1 0x005A57F0 PC1.0 0x005A5B10 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005A5800 PC1.0 0x005A5B20 XB1.0 ?.
    virtual ~MagicPopupMenu() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B4080 XB1.2.1 0x82327748 PC1.2 0x005B3E90 PC1.1 0x005A58D0 PC1.0 0x005A5BF0 XB1.0 ?.
    virtual void DoIdle();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B3E50 XB1.2.1 0x823295A8 PC1.2 0x005B3C60 PC1.1 0x005A5A30 PC1.0 0x005A5D50 XB1.0 ?.
#ifdef VIBLIVION_OBSE
    void RequestVisible(bool show)
    {
        if (show && eSlideState != SLIDE_SHOWN)
            eSlideState = SLIDING_OUT;
        if (!show && eSlideState != SLIDE_HIDDEN)
            eSlideState = SLIDING_IN;
    }
#endif
    static void Hide();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B3E90 XB1.2.1 0x82329630 PC1.2 0x005B3CA0 PC1.1 0x005A5A70 PC1.0 0x005A5D90 XB1.0 ?.
    static void HideImmediately();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B3F00 XB1.2.1 0x82327380 PC1.2 0x005B3D10 PC1.1 0x005A5B10 PC1.0 0x005A5E30 XB1.0 ?.
    static Tile* Create();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B4230 XB1.2.1 0x823279A8 PC1.2 0x005B4040 PC1.1 0x005A5C80 PC1.0 0x005A5FA0 XB1.0 ?.
    static void Show(MagicItem* apTarget, float afX, float afY, float afBotBuffer, ItemChange* apObject, float afDepth);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B4E10 XB1.2.1 0x823288B8 PC1.2 0x005B4C20 PC1.1 0x005A6770 PC1.0 0x005A6A90 XB1.0 ?.
    static void Show(ItemChange* apItem, float afX, float afY, float afBotBuffer, float afDepth);
    // Fills the popup with the player's active effects matching an effect.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B4A10 XB1.2.1 0x82328378 PC1.2 0x005B4820 PC1.1 0x005A6410 PC1.0 0x005A6730 XB1.0 ?.
    static void Show(class EffectItem* apTarget, float afX, float afY, float afBotBuffer, float afDepth);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B41E0 XB1.2.1 0x82329688 PC1.2 0x005B3FF0 PC1.1 0x005A5AA0 PC1.0 0x005A5DC0 XB1.0 ?.
    static void Close();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005A46B0 XB1.2.1 ? PC1.2 0x005B3B40 PC1.1 F0x00596D60 PC1.0 F0x005B2060 XB1.0 ?.
    bool IsWellFormedMenu();

private:
    Tile* pBackground;              // 28. Name src: OR PDB
    Tile* pEffects[8];              // 2C. Name src: OR PDB
    Tile* pRequires;                // 4C. Name src: OR PDB
    float fFullyShownX;             // 50. Name src: OR PDB
    float fFullyHiddenX;            // 54. Name src: OR PDB
    MagicPopupMenu::SLIDE_STATE eSlideState;             // 58. Name src: OR PDB
    UInt32 dwLastUpdate;            // 5C. Name src: OR PDB
};

#endif
