// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menu.h).
#ifndef GAME_MENU_H
#define GAME_MENU_H

#include "BSShared/BSUtilities.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Types.h"

class TileMenu;
class Tile;

// Whether the menu with the given id is open.

// CLASS Menu. Name src: EXE
// A menu XML file with whitespace and comments removed.
// Type location src: FNV PDB.
// CLASS XMLStorage. Name src: OR PDB
class XMLStorage
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    XMLStorage(UInt32 auiSize, char* apData)
    {
        iFileSize = auiSize;
        pXMLData = apData;
    }
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~XMLStorage()
    {
        if (this->pXMLData)
            delete pXMLData;
        pXMLData = 0;
    }

    UInt32 iFileSize;                  // 00. Name src: OR PDB
    char* pXMLData;                    // 04. Name src: OR PDB
};

class Tile;
// Menu tiles indexed by menu class (0x33 slots).

// Type location src: OR PDB.
class Menu
{
    friend class Tile;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMenuThickness(SInt32 a);
    // GLOBAL PC1.2.1 0x00B13970 XB1.2.1 0x82A74D14 PC1.2 0x00B13970 PC1.1 0x00AD4458 PC1.0 0x00ABEE68 XB1.0 ?. Name src: OR PDB
    static NiTArray<Tile*> xMenuList;
    // GLOBAL PC1.2.1 0x00B1395C XB1.2.1 0x82A74D00 PC1.2 0x00B1395C PC1.1 0x00AFAB7C PC1.0 0x00AE162C XB1.0 ?. Name src: OR PDB
    static NiTStringPointerMap<Tile::BuildStorage*> XMLParsedHash;
    // GLOBAL PC1.2.1 0x00B13948 XB1.2.1 0x82A74CEC PC1.2 0x00B13948 PC1.1 0x00AFABA0 PC1.0 0x00AE1650 XB1.0 ?. Name src: OR PDB
    static NiTStringPointerMap<XMLStorage*> XMLHash;
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static Tile* GetMenuByClass(SInt32 aeClass)
    {
        if (Menu::xMenuList.GetSize() > aeClass - 1001)
            return Menu::xMenuList.GetAt(aeClass - 1001);
        return 0;
    }
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetMenuByClass(SInt32 aiClass, Tile* apTile) { Menu::xMenuList.SetAt(aiClass - 1001, apTile); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00584DB0 XB1.2.1 0x822E1698 PC1.2 0x00584D80 PC1.1 0x00577B10 PC1.0 0x00577CE0 XB1.0 ?.
    static void FreeXMLArchive();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FADE_STATE
    {
        FADE_SHOWN = 1,
        FADING_OUT = 2,
        FADE_HIDDEN = 4,
        FADING_IN = 8,
        FADE_ALL = 15,
        FADE_IN_SHOWN = 9,
        FADE_OUT_SHOWN = 3,
        FADE_NOT_HIDDEN = 11,
    };
    // FUNCTION PC1.2.1 0x00584640 XB1.2.1 ? PC1.2 0x00584620 PC1.1 0x00577AE0 PC1.0 0x00577CA0 XB1.0 ?.
    Menu();
    // FUNCTION PC1.2.1 0x00585330 XB1.2.1 0x822E1568 PC1.2 0x00585300 PC1.1 0x00578780 PC1.0 0x00578930 XB1.0 ?.
    virtual ~Menu();                                            // 00
    // Stores a child tile by its id. Name from OBSE.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void AttachTileByID(int aiID,class Tile * apTile) // 01
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoDownClick(SInt32 aiID,class Tile * apTarget) // 02
    {
    }
    // Name from OBSE.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoClick(SInt32 aiID,class Tile * apTarget) // 03
    {
    }
    // Name from OBSE.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoEnter(SInt32 aiID,class Tile * apTarget) // 04
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoLeave(SInt32 aiID,class Tile * apTarget) // 05
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void DoDragEnter(int aiID,class Tile * apDragTarget,class Tile * apTarget) // 06
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void DoDragLeave(int aiID,class Tile * apDragTarget,class Tile * apTarget) // 07
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoStillDown(SInt32 aiID,class Tile * apTarget) // 08
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoStillDragOver(int aiID,Tile* apTarget) // 09
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID,Tile* apTarget) // 0A
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void DoIdle(void) // 0B
    {
    }
    // Name from OBSE.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool DoKey(SInt32 aiKey) { return false; } // 0C
    // Menu id.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetClass(void) { return 0; } // 0D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005853F0 XB1.2.1 0x822E1508 PC1.2 0x005853C0 PC1.1 0x005788B0 PC1.0 0x00578A60 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);       // 0E

    // Attaches the menu to its root tile.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00584740 XB1.2.1 0x822E22C0 PC1.2 0x00584730 PC1.1 0x00577800 PC1.0 0x005779C0 XB1.0 ?.
    void StartFadeOut();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00584820 XB1.2.1 0x822E2470 PC1.2 0x00584810 PC1.1 0x005778E0 PC1.0 0x00577AA0 XB1.0 ?.
    void CancelFadeOut();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00584390 XB1.2.1 0x822E2520 PC1.2 0x005842E0 PC1.1 0x00577930 PC1.0 0x00577AF0 XB1.0 ?.
    void StartFadeIn();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00584F10 XB1.2.1 0x822E1AF0 PC1.2 0x00584EE0 PC1.1 0x00577D20 PC1.0 0x00577EF0 XB1.0 ?.
    static class XMLStorage* CompressAndStoreXML(const char* apFilename, const char* apFileData);
    // Frees the cached XML and templates of a file.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00584670 XB1.2.1 0x822E1A30 PC1.2 0x00584660 PC1.1 0x00577C50 PC1.0 0x00577E20 XB1.0 ?.
    static bool RemoveFromXMLArchive(const char* apFilename, Menu* apMenu);
#ifdef XENON
    // Pre-parses the most used menu files from the packed master XML file into XMLParsedHash.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822E1DB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool LoadMasterXML();
#endif
    // Returns the part of a path after its last backslash.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x822E1968 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char* StripFileName(const char* apFilename)
    {
        char* pName = (char*)apFilename;
        char* pSep = (char*)strstr(apFilename, "\\");
        while (pSep)
        {
            pSep++;
            pName = pSep;
            pSep = (char*)strstr(pSep, "\\");
        }
        return pName;
    }
    // Looks up the XML storage for a path by file name, loading and optionally caching it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00585220 XB1.2.1 0x822E19D0 PC1.2 0x00585210 PC1.1 0x00578550 PC1.0 0x00578700 XB1.0 ?.
    static class XMLStorage* GetXML(const char* apFilename, bool abAdd);
    // Shows a checkbox state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059B640 XB1.2.1 ? PC1.2 0x0059B560 PC1.1 0x0058E0E0 PC1.0 0x0058E2E0 XB1.0 ?.
    void SetOnOffText(Tile* tile, bool abChecked);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00584880 XB1.2.1 0x822E26A8 PC1.2 0x00584870 PC1.1 0x005779A0 PC1.0 0x00577B60 XB1.0 ?.
    void SetMenuTile(TileMenu* apMenu);
    // Shows the menu tile again; without abKeepState, also resets the menu.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00585190 XB1.2.1 0x822E2608 PC1.2 0x00585160 PC1.1 0x005785D0 PC1.0 0x00578780 XB1.0 ?.
    void PrepForVisibility(bool abKeepState);
    // Adds a child tile built from a template.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00585410 XB1.2.1 0x822E2888 PC1.2 0x005853E0 PC1.1 0x005788D0 PC1.0 0x00578A80 XB1.0 ?.
#ifdef VIBLIVION_OBSE
    Tile::TileTemplate* FindTemplate(const char* name)
    {
        for (auto entry = &xTemplates; entry; entry = entry->m_pkNext)
            if (entry->m_item && !entry->m_item->xName.CompareI(name))
                return entry->m_item;
        return 0;
    }
#endif
#ifdef VIBLIVION_OBSE
    virtual class EditableTextField* MenuQueEditor(Tile*& tile) { return 0; }
#endif
    Tile* RenderTemplate(Tile* apParent, const char* axName, Tile* apLast);

    // Adds an item owned by the menu.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00584960 XB1.2.1 ? PC1.2 0x00584950 PC1.1 0x00577F90 PC1.0 0x00578160 XB1.0 ?.
    void AddTemplate(Tile::TileTemplate* apTemplate);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TileMenu* GetMenuTile() { return pMenu; }

protected:
    TileMenu* pMenu;                     // 04 root TileMenu. Name src: OR PDB
    BSSimpleList<Tile::TileTemplate*> xTemplates; // 08. Name src: OR PDB
    Tile* pLastTile;                   // 10. Name src: OR PDB
    SInt32 iIsModal;                   // 14. Name src: OR PDB
    SInt32 iMenuThickness;                   // 18. Name src: OR PDB
    bool bForceFadeOut;                    // 1C. Name src: OR PDB
public:
    bool bDeleteTemplates;          // 1D. Name src: OR PDB
    UInt8 pad1E[0x2];               // 1E. Name src: inferred
    SInt32 iClass;                      // 20 menu class. Name src: OR PDB
    Menu::FADE_STATE xFadeState;                   // 24. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00584980 XB1.2.1 0x822E29B0 PC1.2 0x00584970 PC1.1 0x00577FB0 PC1.0 0x00578180 XB1.0 ?.
    static float GetMaxDepth();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetMenuThickness();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIsModal(SInt32 aIsModal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetLastTile();
};

class ItemChange;

// Sort state of an item list: the low 7 bits are the column, the high bit reverses the order.
// Type location src: FNV PDB.
// CLASS MenuSort. Name src: OR PDB
class MenuSort
{
    friend class SpellPurchaseMenu;
    UInt8 ucData;    // 00. Name src: OR PDB

public:
    // Starts on the first column, ascending.
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MenuSort() : ucData(0) {}
    // Name src: OR PDB. Returns signed: OR's unsigned int gives.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    // an unsigned compare against the column id in 2006 DoClick.
    UInt32 GetCol() { return this->ucData & 0x7F; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsAscending() { return !((ucData >> 7) & 1); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAscending() { ucData &= 0x7F; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDescending() { ucData |= 0x80; }

    // Sets the sort column, keeping the direction bit.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00597A40 XB1.2.1 ? PC1.2 0x005979A0 PC1.1 0x0058A5E0 PC1.0 0x0058A7C0 XB1.0 ?.
    void SetCol(UInt32 column);
    // Flips the sort direction.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00597A60 XB1.2.1 ? PC1.2 0x005979C0 PC1.1 0x0058A600 PC1.0 0x0058A7E0 XB1.0 ?.
    void ToggleOrder();
    // Compares two items by the sort column.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00584500 XB1.2.1 0x822E1378 PC1.2 0x005844E0 PC1.1 0x005776D0 PC1.0 0x00577890 XB1.0 ?.
    SInt32 Compare(ItemChange* apItem1, ItemChange* apItem2);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00597A60 XB1.2.1 ? PC1.2 0x005979C0 PC1.1 0x0058A600 PC1.0 0x0058A7E0 XB1.0 ?.
inline void MenuSort::ToggleOrder()
{
    if (IsAscending())
        SetDescending();
    else
        SetAscending();
}

#endif
