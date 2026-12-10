// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Types.h"
#ifdef TES4_OBSE
#include "OBSE/Hooks.h"
#endif
// Declarations of code that stayed in its original file.

class XMLStorage;

// FUNCTION PC1.2.1 0x005900F0 XB1.2.1 0x822F0F58 PC1.2 0x00590050 PC1.1 0x005830F0 PC1.0 0x00582FE0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00591B70 XB1.2.1 0x822F2F50 PC1.2 0x00591AD0 PC1.1 0x00584AD0 PC1.0 0x00584C90 XB1.0 ?.
TileMenu::~TileMenu()
{
    if (pMenu)
    {
        Menu::SetMenuByClass(pMenu->GetClass(), 0);
        pMenu->SetMenuTile(0);
        if (pMenu)
            delete pMenu;
    }
    if (!bReleased)
        Release();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00591C20 XB1.2.1 0x822F3058 PC1.2 0x00591B80 PC1.1 0x00584B70 PC1.0 0x00584D30 XB1.0 ?.
NiNode* TileMenu::MakeNode()
{
    NiNode* pnode = TileRect::MakeNode();
    NiMaterialProperty* pmaterial = (NiMaterialProperty*)pnode->GetProperty(NiProperty::MATERIAL);
    if (pmaterial)
        pmaterial->SetAlpha(0.0f);
    return pnode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00591C50 XB1.2.1 0x822F30B8 PC1.2 0x00591BB0 PC1.1 0x00584BA0 PC1.0 0x00584D60 XB1.0 ?.
Tile* TileMenu::PostParse(SInt32 aiTrait, float afValue, const char* axString)
{
    if (aiTrait == 0xFA2)
    {
        pMenu = MenuManager::Instance(true)->CreateMenuByClass((SInt32)afValue);
        if (!pMenu)
            MenuConsole::Instance(true)->PrintLine("ERROR: Cant find menu class!");
        else
        {
            pMenu->SetMenuTile(this);
            Menu* menu = pMenu;
            menu->iClass = menu->GetClass();
            if (GetFloat(Tile::eStackingType) == 102.0f || GetFloat(Tile::eStackingType) == 103.0f)
            {
                menu = pMenu;
                menu->SetIsModal(menu->GetClass());
                Set(Tile::eDepth, Menu::GetMaxDepth());
            }
            Menu::SetMenuByClass((SInt32)afValue, this);
#ifdef TES4_OBSE
            OBSEHooks::MenuChanged((UInt32)menu->iClass, true);
#endif
            return this;
        }
    }
    return 0;
}

#if OBLIVION_VERSION >= OBLIVION_1_1_425
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00591B40 XB1.2.1 0x822F3268 PC1.2 0x00591AA0 PC1.1 0x00584AA0 PC1.0 - XB1.0 -.
void TileMenu::ForceTextureRelease()
{
    if (pMenu->GetClass() != 0x3EC && pMenu->GetClass() != 0x3EF)
        Tile::ForceTextureRelease();
}
#endif

// FUNCTION PC1.2.1 0x00584C50 XB1.2.1 ? PC1.2 0x00584C40 PC1.1 0x005782A0 PC1.0 0x005784C0 XB1.0 ?.
template NiTPointerMap<char const *,Tile::BuildStorage *>::~NiTPointerMap();

// FUNCTION PC1.2.1 0x00584D70 XB1.2.1 0x822E3360 PC1.2 0x00584D40 PC1.1 0x00578480 PC1.0 0x005786A0 XB1.0 ?.
template class NiTPointerMap<char const *,Tile::BuildStorage *>;

// FUNCTION PC1.2.1 0x00584CC0 XB1.2.1 0x822E37F8 PC1.2 0x00584CB0 PC1.1 0x00578310 PC1.0 0x00578530 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,Tile::BuildStorage *>, Tile::BuildStorage * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < this->m_uiHashSize; i++)
        {
            NiTMapItem<const char*, Tile::BuildStorage * >* pkItem = this->m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, Tile::BuildStorage * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00584D90 XB1.2.1 0x822E3198 PC1.2 0x00584D60 PC1.1 0x005784A0 PC1.0 0x005786C0 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *,Tile::BuildStorage *>,Tile::BuildStorage *>;

// FUNCTION PC1.2.1 0x00584B90 XB1.2.1 ? PC1.2 0x00584B80 PC1.1 0x00578160 PC1.0 0x00578380 XB1.0 ?.
template <>
NiTPointerMap<char const *, XMLStorage * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x00584C00 XB1.2.1 0x822E38C8 PC1.2 0x00584BF0 PC1.1 0x005781D0 PC1.0 0x005783F0 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,XMLStorage *>, XMLStorage * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < this->m_uiHashSize; i++)
        {
            NiTMapItem<const char*, XMLStorage * >* pkItem = this->m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, XMLStorage * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x00584D50 XB1.2.1 0x822E33C0 PC1.2 0x00584D20 PC1.1 0x00578400 PC1.0 0x00578620 XB1.0 ?.
template class NiTPointerMap<char const *, XMLStorage * >;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00590130 XB1.2.1 ? PC1.2 0x00590090 PC1.1 0x00583130 PC1.0 0x00583020 XB1.0 ?.
Tile* TileMenu::BuildTile(Tile* apParent)
{
    return new TileMenu;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Menu::SetIsModal(SInt32 aIsModal)
{
    iIsModal = aIsModal;
}
