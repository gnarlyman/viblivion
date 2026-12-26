// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TextEditMenu.h).
#ifndef OBLIVION_TEXTEDITMENU_H
#define OBLIVION_TEXTEDITMENU_H

#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS TextEditMenu. Name src: EXE
class TextEditMenu : public Menu
{
    friend class ClassMenu;
    // GLOBAL PC1.2.1 0x00B3B738 XB1.2.1 ? PC1.2 0x00B3B738 PC1.1 0x00AFD0FC PC1.0 0x00AE3AFC XB1.0 ?. Name src: OR PDB
    static BSStringT<char> strText;
public:
#ifdef VIBLIVION_OBSE
    EditableTextField* MenuQueEditor(Tile*& tile) override
    {
        tile = pTiles[0];
        return &textField;
    }
#endif
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TileIndex
    {
        eText = 0,
        eOKButton = 1,
        eCancelButton = 2,
        NUM_TILES = 3,
    };
    // FUNCTION PC1.2.1 0x00587AC0 XB1.2.1 ? PC1.2 0x00587A90 PC1.1 0x0057AEB0 PC1.0 0x0057B0B0 XB1.0 ?.
    TextEditMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00587AE0 XB1.2.1 ? PC1.2 0x00587AB0 PC1.1 0x0057AF30 PC1.0 0x0057B130 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00587AB0 XB1.2.1 ? PC1.2 0x00587A80 PC1.1 0x0057AEA0 PC1.0 0x0057B0A0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x00587A50 XB1.2.1 ? PC1.2 0x00587A20 PC1.1 0x0057AED0 PC1.0 0x0057B0D0 XB1.0 ?.
    virtual ~TextEditMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD120 XB1.2.1 ? PC1.2 0x005DCF10 PC1.1 0x005CEC80 PC1.0 0x005CEE00 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD160 XB1.2.1 ? PC1.2 0x005DCF50 PC1.1 0x005CECC0 PC1.0 0x005CEE40 XB1.0 ?.
    virtual bool DoKey(SInt32 inputChar);
    // Button index of a tile id, or the button count when out of range.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TileIndex GetIndex(SInt32 aiID) { return (aiID > 0 && aiID <= 3) ? (TileIndex)(aiID - 1) : NUM_TILES; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateText();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD1B0 XB1.2.1 ? PC1.2 0x005DCFA0 PC1.1 0x005CED10 PC1.0 0x005CEE90 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);

    // Closes the text edit menu.
    // Fades the menu out.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD0D0 XB1.2.1 ? PC1.2 0x005DCEC0 PC1.1 0x005CEC40 PC1.0 0x005CEDC0 XB1.0 ?.
    static void Close();
    // Opens the text edit menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DCF20 XB1.2.1 0x823085D0 PC1.2 0x005DCD10 PC1.1 0x005CEAA0 PC1.0 0x005CEC20 XB1.0 ?.
    static bool Create(const char* apTitle, const char* apText);

private:
    Tile* pTiles[0x3];            // 28 by id - 1. Name src: OR PDB
    EditableTextField textField;    // 34. Name src: OR PDB
};

// FUNCTION PC1.2.1 0x00587A50 XB1.2.1 ? PC1.2 0x00587A20 PC1.1 0x0057AED0 PC1.0 0x0057B0D0 XB1.0 ?.
inline TextEditMenu::~TextEditMenu()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00587AE0 XB1.2.1 ? PC1.2 0x00587AB0 PC1.1 0x0057AF30 PC1.0 0x0057B130 XB1.0 ?.
inline void TextEditMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID > 0 && aiID <= 3)
        pTiles[aiID - 1] = apTile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00587AB0 XB1.2.1 ? PC1.2 0x00587A80 PC1.1 0x0057AEA0 PC1.0 0x0057B0A0 XB1.0 ?.
inline SInt32 TextEditMenu::GetClass()
{
    return 0x41B;
}

#endif
