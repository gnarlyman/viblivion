// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TextEditMenu.cpp).
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/TextEditMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/BSString.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x00587AC0 XB1.2.1 ? PC1.2 0x00587A90 PC1.1 0x0057AEB0 PC1.0 0x0057B0B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005879C0 XB1.2.1 ? PC1.2 0x00587990 PC1.1 0x0057AE20 PC1.0 0x0057B020 XB1.0 ?.
TextEditMenu::TextEditMenu()
{
    memset(pTiles, 0, sizeof(pTiles));
    TextEditMenu::strText.Free(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TextEditMenu::UpdateText()
{
    pTiles[0]->Set(Tile::eString, textField.GetDisplayText());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DD120 XB1.2.1 ? PC1.2 0x005DCF10 PC1.1 0x005CEC80 PC1.0 0x005CEE00 XB1.0 ?.
void TextEditMenu::DoIdle()
{
    if (textField.EditingText())
    {
        textField.BlinkCursor();
        UpdateText();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DD160 XB1.2.1 ? PC1.2 0x005DCF50 PC1.1 0x005CECC0 PC1.0 0x005CEE40 XB1.0 ?.
bool TextEditMenu::DoKey(SInt32 aiKey)
{
    if (textField.EditingText())
    {
        textField.HandleKey(aiKey);
        UpdateText();
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DD1B0 XB1.2.1 ? PC1.2 0x005DCFA0 PC1.1 0x005CED10 PC1.0 0x005CEE90 XB1.0 ?.
void TextEditMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    switch (GetIndex(aiID))
    {
    case eOKButton:
        TextEditMenu::strText.Set(textField.GetEnteredText(), 0);
        Close();
        break;
    case eCancelButton:
        Close();
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DD0D0 XB1.2.1 ? PC1.2 0x005DCEC0 PC1.1 0x005CEC40 PC1.0 0x005CEDC0 XB1.0 ?.
void TextEditMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eTextEditMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
        }
    }
}



// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DCF20 XB1.2.1 0x823085D0 PC1.2 0x005DCD10 PC1.1 0x005CEAA0 PC1.0 0x005CEC20 XB1.0 ?.
bool TextEditMenu::Create(const char* apTitle, const char* apText)
{
    Menu* old = (Menu*)Tile::GetMenuByClass(Interface::eTextEditMenu);
    if (old)
        delete old;
    float depth;
    Tile* tile;
    {
        InterfaceManager* mgr = InterfaceManager::Instance(false, true);
        depth = Tile::GetMaximumDepth();
        tile = mgr->GetMenusRoot()->ReadFile("Data\\Menus\\Dialog\\TextEditMenu.xml");
    }
#ifdef VIBLIVION_OBSE
    if (!tile)
        return false;
#endif
    Menu* base = tile->GetMenu();
    if (!base)
        return false;
    if (base->GetClass() == 0x41B)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        TextEditMenu* menu = dynamic_cast<TextEditMenu*>(base);
        for (SInt32 i = 0; i < NUM_TILES; i++)
        {
            if (!menu->pTiles[i])
            {
                Warning("Text Edit Menu Creation Failed... Are your menu and art resources up to date?");
                return false;
            }
        }
        if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
            tile->Set(Tile::eDepth, depth);
        tile->Set(Tile::eUser0, apTitle);
        menu->pTiles[eText]->Set(Tile::eString, apText);
        menu->textField.SetMaxSize(menu->pTiles[eText]->GetFloat(Tile::eWrapWidth));
        menu->textField.SetText(menu->pTiles[eText]->GetString(Tile::eString));
        menu->textField.SetEditing(true);
        base->PrepForVisibility(0);
        return true;
    }
    if (base->GetMenuTile())
        delete base;
    return false;
}

// Text of the text edit menu.
// INIT PC1.2.1 0x009FC6F0 XB1.2.1 ? PC1.2 0x009FC410 PC1.1 0x009CE830 PC1.0 0x009BEA80 XB1.0 ?.
// DEST PC1.2.1 0x00A24E70 XB1.2.1 ? PC1.2 0x00A24B90 PC1.1 0x009F9A90 PC1.0 0x009E8410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B738 XB1.2.1 ? PC1.2 0x00B3B738 PC1.1 0x00AFD0FC PC1.0 0x00AE3AFC XB1.0 ?. Name src: OR PDB
BSStringT<char> TextEditMenu::strText;
