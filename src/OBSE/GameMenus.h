// OBSE's game headers mapped onto the decomp's own types.
#include "OBSE/obse_prefix.h"
#pragma once
#include "OBSE/GameForms.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/Menu.h"

class MessageMenu;
class AlchemyMenu;
class ContainerMenu;
class MagicMenu;
class SpellPurchaseMenu;
class BookMenu;
class InventoryMenu;
class QuantityMenu;
class ClassMenu;
class MapMenu;
class SpellItem;
class TESClass;
class TESObjectBOOK;
class Actor;
class AlchemyItem;

// OBSE menu type codes are the game's menu ids
enum {
	kMenuType_None = Interface::eNoMenu,			// for gamemode
	kMenuType_BigFour = Interface::eMainFour,		// F1 - F4 menus

	kMenuType_Message = Interface::eMessageMenu,
	kMenuType_Inventory,
	kMenuType_Stats,
	kMenuType_HUDMain,
	kMenuType_HUDInfo,
	kMenuType_HUDReticle,
	kMenuType_Loading,
	kMenuType_Container,
	kMenuType_Dialog,
	kMenuType_HUDSubtitle,
	kMenuType_Generic,
	kMenuType_SleepWait,
	kMenuType_Pause,
	kMenuType_LockPick,
	kMenuType_Options,
	kMenuType_Quantity,
	kMenuType_Audio,
	kMenuType_Video,
	kMenuType_VideoDisplay,
	kMenuType_Gameplay,
	kMenuType_Controls,
	kMenuType_Magic,
	kMenuType_Map,
	kMenuType_MagicPopup,
	kMenuType_Negotiate,
	kMenuType_Book,
	kMenuType_LevelUp,
	kMenuType_Training,
	kMenuType_BirthSign,
	kMenuType_Class,
	kMenuType_unk407,
	kMenuType_Skills,
	kMenuType_unk409,
	kMenuType_Persuasion,
	kMenuType_Repair,
	kMenuType_RaceSex,
	kMenuType_SpellPurchase,
	kMenuType_Load,
	kMenuType_Save,
	kMenuType_Alchemy,
	kMenuType_Spellmaking,
	kMenuType_Enchantment,
	kMenuType_EffectSetting,
	kMenuType_Main,
	kMenuType_Breath,
	kMenuType_QuickKeys,
	kMenuType_Credits,
	kMenuType_SigilStone,
	kMenuType_Recharge,
	kMenuType_unk41A,
	kMenuType_TextEdit,

	kMenuType_Max
};
static_assert(kMenuType_TextEdit == Interface::eTextEditMenu, "menu ids");

// OBSE trait ids are the game's (Tile::enumTrait). For boolean traits 1 = false, 2 = true.
enum eTileValue {
	kTileValue_visible		= Tile::eVisible,
	kTileValue_class,
	kTileValue_listclip,
	kTileValue_clipwindow,
	kTileValue_stackingtype,
	kTileValue_locus,
	kTileValue_alpha,
	kTileValue_id,
	kTileValue_disablefade,
	kTileValue_listindex,
	kTileValue_depth,
	kTileValue_y,
	kTileValue_x,
	kTileValue_user0,
	kTileValue_user1,
	kTileValue_user2,
	kTileValue_user3,
	kTileValue_user4,
	kTileValue_user5,
	kTileValue_user6,
	kTileValue_user7,
	kTileValue_user8,
	kTileValue_user9,
	kTileValue_user10,
	kTileValue_user11,
	kTileValue_user12,
	kTileValue_user13,
	kTileValue_user14,
	kTileValue_user15,
	kTileValue_user16,
	kTileValue_user17,
	kTileValue_user18,
	kTileValue_user19,
	kTileValue_user20,
	kTileValue_user21,
	kTileValue_user22,
	kTileValue_user23,
	kTileValue_user24,
	kTileValue_user25,
	kTileValue_clips,
	kTileValue_target,
	kTileValue_height,
	kTileValue_width,
	kTileValue_red,
	kTileValue_green,
	kTileValue_blue,
	kTileValue_tile,
	kTileValue_childcount,
	kTileValue_child_count	= kTileValue_childcount,
	kTileValue_justify,
	kTileValue_zoom,
	kTileValue_font,
	kTileValue_wrapwidth,
	kTileValue_wraplimit,
	kTileValue_wraplines,
	kTileValue_pagenum,
	kTileValue_ishtml,
	kTileValue_cropoffsety,
	kTileValue_cropy		= kTileValue_cropoffsety,
	kTileValue_cropoffsetx,
	kTileValue_cropx		= kTileValue_cropoffsetx,
	kTileValue_menufade,
	kTileValue_explorefade,
	kTileValue_mouseover,
	kTileValue_string,
	kTileValue_shiftclicked,
	kTileValue_focusinset,
	kTileValue_clicked,
	kTileValue_clickcountbefore,
	kTileValue_clickcountafter,
	kTileValue_clickedfunc,
	kTileValue_clicksound,
	kTileValue_filename,

	kTileValue_xdefault		= Tile::eXDefault,
	kTileValue_xup,
	kTileValue_xdown,
	kTileValue_xleft,
	kTileValue_xright,
	kTileValue_xscroll,
	kTileValue_xlist,
	kTileValue_xbuttona,
	kTileValue_xbuttonb,
	kTileValue_xbuttonx,
	kTileValue_xbuttony,
	kTileValue_xbuttonlt,
	kTileValue_xbuttonrt,
	kTileValue_xbuttonlb,
	kTileValue_xbuttonrb,
};
static_assert(kTileValue_user25 == Tile::eUser25 && kTileValue_filename == Tile::eFilename, "trait ids");

typedef void (*MessageMenuCallback)();

// Menus
Menu* GetMenuByType(UInt32 menuType);			// open menu with the given id, else null
Tile* GetActiveTile();							// moused-over tile, else the keyboard-selected one
Tile* Menu_GetComponentByName(Menu* menu, const char* componentPath);	// "a\\b\\c" from the menu's root tile

// OBSE Tile members; traits are searched linearly like OBSE
const char* Tile_StrIDToStr(UInt32 id);			// "<unknown>" for unnamed ids
UInt32 Tile_StrToStrID(const char* str);
Menu* Tile_GetContainingMenu(Tile* tile);
NiTList<Tile::Value*>& Tile_GetValueList(Tile* tile);
Tile::Value* Tile_GetValueByType(Tile* tile, UInt32 valueType);
Tile::Value* Tile_GetValueByName(Tile* tile, char* path);	// "child\\child\\trait"; tokenizes path in place
Tile* Tile_GetChildByName(Tile* tile, const char* name);	// direct children, case-insensitive
Tile* Tile_GetChildByIDTrait(Tile* tile, UInt32 idToMatch);	// depth first, children before self
bool Tile_GetFloatValue(Tile* tile, UInt32 valueType, float* out);
bool Tile_SetFloatValue(Tile* tile, UInt32 valueType, float newValue);
bool Tile_GetStringValue(Tile* tile, UInt32 valueType, const char** out);
bool Tile_SetStringValue(Tile* tile, UInt32 valueType, const char* newValue);
void Tile_UpdateFloat(Tile* tile, UInt32 valueType, float newValue);			// sets and refreshes
void Tile_UpdateString(Tile* tile, UInt32 valueType, const char* newValue);	// sets and refreshes
std::string Tile_GetQualifiedName(Tile* tile);
bool TileValue_IsNum(Tile::Value* val);			// OBSE: bIsNum == 1
bool TileValue_IsString(Tile::Value* val);		// OBSE: bIsNum == 0
void TileValue_SetIsNum(Tile::Value* val, bool isNum);

// Message box
MessageMenuCallback MessageMenu_GetCallback(MessageMenu* menu);
Tile* MessageMenu_GetText(MessageMenu* menu);
bool MessageMenu_IsScriptMessageBox(MessageMenu* menu);
UInt32 MessageBox_GetScriptRefID();				// form id of the script or ref that opened the box
void MessageBox_SetScriptRefID(UInt32 refID);
void MessageBox_SetButtonPressed(SInt8 button);	// -1: none yet

// Alchemy
AlchemyItem* AlchemyMenu_GetPotion(AlchemyMenu* menu);
TESForm* AlchemyMenu_GetIngredientItem(AlchemyMenu* menu, UInt32 whichIngred);
UInt32 AlchemyMenu_GetIngredientCount(AlchemyMenu* menu, UInt32 whichIngred);	// -1 if empty
TESForm* AlchemyMenu_GetApparatus(AlchemyMenu* menu, UInt32 whichAppa);

// Container
UInt32 ContainerMenu_GetFilter(ContainerMenu* menu);
Tile* ContainerMenu_GetSelectedItemTile(ContainerMenu* menu);
UInt32 ContainerMenu_GetItemIndex(ContainerMenu* menu);
TESForm* ContainerMenu_GetItem(ContainerMenu* menu);
UInt32 ContainerMenu_GetQuantity();
void ContainerMenu_Update();

// Magic, spells, book, inventory
UInt32 MagicMenu_GetFilter(MagicMenu* menu);
TESForm* MagicMenu_GetMagicItemForIndex(UInt32 idx);
SpellItem* MagicMenu_GetNthSpell(MagicMenu* menu, UInt32 n);	// OBSE Visitor::GetNthInfo semantics
Actor* SpellPurchaseMenu_GetMerchant(SpellPurchaseMenu* menu);
SpellItem* SpellPurchaseMenu_GetNthSpell(SpellPurchaseMenu* menu, UInt32 n);
void SpellPurchaseMenu_Update(SpellPurchaseMenu* menu);
TESObjectBOOK* BookMenu_GetBook(BookMenu* menu);
UInt32 InventoryMenu_GetFilter(InventoryMenu* menu);

// Quantity, class
UInt32 QuantityMenu_GetMaxQuantity(QuantityMenu* menu);
UInt32 QuantityMenu_GetSourceID(QuantityMenu* menu);	// 0x33 when opened from the container menu
Tile* QuantityMenu_GetScrollBar(QuantityMenu* menu);	// user7 holds the selected quantity
Tile* QuantityMenu_GetItemTile(QuantityMenu* menu);
TESClass* ClassMenu_GetSelectedClass(ClassMenu* menu);

// Map
BSSimpleList<TESObjectREFR*>* MapMenu_GetMapMarkers(MapMenu* menu);
const char* MapMenu_GetSelectedMarkerName(MapMenu* menu);
TESObjectREFR* MapMenu_GetSelectedMarker(MapMenu* menu);
void MapMenu_UpdateMarkerName(MapMenu* menu, TESObjectREFR* mapMarker, const char* newName);

// Inventory of a ref by list index (OBSE TESObjectREFR::GetInventoryItem)
TESForm* GetInventoryItemByIndex(TESObjectREFR* refr, UInt32 itemIndex, bool bGetWares);

// Transaction and sigil stone tracking (OBSE Hooks_Gameplay)
struct TransactionInfo {
	TESObjectREFR	* buyer;
	TESObjectREFR	* seller;
	TESForm			* item;
	UInt32			quantity;
	UInt32			price;
};

enum eTransactionType {
	kPC_Buy,
	kPC_Sell
};

bool GetLastTransactionInfo(TESForm** form, UInt32* quantity);
const TransactionInfo* GetLastTransactionInfo(eTransactionType type, UInt32 callingScriptRefID = 0);
bool GetLastSigilStoneInfo(TESForm** outStone, TESForm** outOldItem, TESForm** outCreatedItem);
void ResetMenuCaches();

