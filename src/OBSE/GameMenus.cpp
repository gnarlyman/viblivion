// OBSE's menu and tile helpers (GameMenus.cpp, GameTiles.cpp) over the decomp's interface classes.
#include "OBSE/obse_prefix.h"
#include "OBSE/GameMenus.h"
#include "OBSE/Hooks_Menu.h"
#include "OBSE/GameAPI.h"
#include "OBSE/Utilities.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESScript.h"

#include "OBSE/Access.h"

// Enchanted items listed by the magic menu (MagicMenu.cpp).
class MagicItemAndIndex;
extern NiTList<MagicItemAndIndex*> xScrollList;
struct MagicItemAndIndexView
{
	ItemChange* pItem;
	SInt32 iIndex;
};

// OBSE Visitor::GetNthInfo: stops at the first empty node
template <typename T>
static T GetNthListItem(BSSimpleList<T>* list, UInt32 n)
{
	UInt32 count = 0;
	BSSimpleList<T>* cur = list;
	while (cur && count < n && cur->m_item) {
		++count;
		cur = cur->m_pkNext;
	}
	return (count == n && cur) ? cur->m_item : NULL;
}

// Map markers are named by their marker data, not their base form.
static const char* GetMapMarkerName(TESObjectREFR* marker)
{
	MapMarkerData* data = marker->GetExtra()->GetMapMarkerData();
	const char* name = data ? data->GetLocationName() : NULL;
	return (name && name[0]) ? name : "<no name>";
}

// ---- Menus

Menu* GetMenuByType(UInt32 menuType)
{
	if (menuType >= kMenuType_Message && menuType < kMenuType_Max)
	{
		TileMenu* tileMenu = (TileMenu*)Menu::GetMenuByClass(menuType);
		if (tileMenu)
			return tileMenu->GetMenu();
	}

	return NULL;
}

Tile* GetActiveTile()
{
	InterfaceManager* intfc = InterfaceManager::Instance(false, false);
	if (!intfc)
		return NULL;
	// pOverTileTarget is null under keyboard navigation; pMouseOverTarget then holds the selection
	return intfc->pOverTileTarget ? intfc->pOverTileTarget : intfc->GetMouseOverTarget();
}

Tile* Menu_GetComponentByName(Menu* menu, const char* componentPath)
{
	Tokenizer tokens(componentPath, "\\/");
	std::string tok;
	Tile* component = menu->GetMenuTile();

	while (component && tokens.NextToken(tok) != -1)
		component = Tile_GetChildByName(component, tok.c_str());

	return component;
}

// ---- Tiles

const char* Tile_StrIDToStr(UInt32 id)
{
	const char* str = Tile::TraitToText(id);
	return str ? str : "<unknown>";
}

UInt32 Tile_StrToStrID(const char* str)
{
	return Tile::TextToTrait(str);
}

Menu* Tile_GetContainingMenu(Tile* tile)
{
	return tile->GetMenu();
}

NiTList<Tile::Value*>& Tile_GetValueList(Tile* tile)
{
	return PRIV(tile, Tile_xTraits);
}

Tile::Value* Tile_GetValueByType(Tile* tile, UInt32 valueType)
{
	for (NiTListItem<Tile::Value*>* node = Tile_GetValueList(tile).m_pkHead; node; node = node->m_pkNext)
	{
		if (node->m_element && (UInt32)node->m_element->GetIndex() == valueType)
			return node->m_element;
	}

	return NULL;
}

Tile::Value* Tile_GetValueByName(Tile* tile, char* name)
{
	char* strtokContext = NULL;
	char* childName = strtok_s(name, "\\/", &strtokContext);
	char* nextName = NULL;
	Tile* parentTile = tile;

	while (childName && parentTile)
	{
		nextName = strtok_s(NULL, "\\/", &strtokContext);
		if (!nextName)
			break;

		parentTile = Tile_GetChildByName(parentTile, childName);
		childName = nextName;
	}

	if (childName && !nextName && parentTile)	// childName is now the trait name
		return Tile_GetValueByType(parentTile, Tile_StrToStrID(childName));

	return NULL;
}

Tile* Tile_GetChildByName(Tile* tile, const char* name)
{
	for (NiTListItem<Tile*>* node = tile->xChildren.m_pkHead; node; node = node->m_pkNext)
	{
		Tile* child = node->m_element;
		if (child)
		{
			const char* childName = child->GetName();
			if (childName && !_stricmp(name, childName))
				return child;
		}
	}

	return NULL;
}

Tile* Tile_GetChildByIDTrait(Tile* tile, UInt32 idToMatch)
{
	for (NiTListItem<Tile*>* node = tile->xChildren.m_pkHead; node; node = node->m_pkNext)
	{
		if (node->m_element)
		{
			Tile* match = Tile_GetChildByIDTrait(node->m_element, idToMatch);
			if (match)
				return match;
		}
	}

	Tile::Value* idVal = Tile_GetValueByType(tile, kTileValue_id);
	if (idVal && idVal->fValue == idToMatch)
		return tile;
	return NULL;
}

bool Tile_GetFloatValue(Tile* tile, UInt32 valueType, float* out)
{
	Tile::Value* val = Tile_GetValueByType(tile, valueType);
	if (val)
	{
		*out = val->fValue;
		return true;
	}

	return false;
}

bool Tile_SetFloatValue(Tile* tile, UInt32 valueType, float newValue)
{
	Tile::Value* val = Tile_GetValueByType(tile, valueType);
	if (val)
	{
		val->fValue = newValue;
		return true;
	}

	return false;
}

bool Tile_GetStringValue(Tile* tile, UInt32 valueType, const char** out)
{
	Tile::Value* val = Tile_GetValueByType(tile, valueType);
	if (val)
	{
		*out = val->xString.m_data;
		return true;
	}

	return false;
}

bool Tile_SetStringValue(Tile* tile, UInt32 valueType, const char* newValue)
{
	Tile::Value* val = Tile_GetValueByType(tile, valueType);
	if (val)
	{
		val->xString.Set(newValue, 0);
		return true;
	}

	return false;
}

void Tile_UpdateFloat(Tile* tile, UInt32 valueType, float newValue)
{
	tile->Set((SInt32)valueType, newValue);
}

void Tile_UpdateString(Tile* tile, UInt32 valueType, const char* newValue)
{
	tile->Set((SInt32)valueType, newValue);
}

std::string Tile_GetQualifiedName(Tile* tile)
{
	std::string qualifiedName;
	float parentClass;
	Tile* parent = tile->GetParent();
	if (parent && !Tile_GetFloatValue(parent, kTileValue_class, &parentClass))	// parent is not a menu
		qualifiedName = Tile_GetQualifiedName(parent) + "\\";

	const char* name = tile->GetName();
	if (name)
		qualifiedName += name;
	return qualifiedName;
}

bool TileValue_IsNum(Tile::Value* val)
{
	return PRIV(val, TileValue_bIsNumber);
}

bool TileValue_IsString(Tile::Value* val)
{
	return !PRIV(val, TileValue_bIsNumber);
}

void TileValue_SetIsNum(Tile::Value* val, bool isNum)
{
	PRIV(val, TileValue_bIsNumber) = isNum;
}

// ---- Message box

MessageMenuCallback MessageMenu_GetCallback(MessageMenu* menu)
{
	return PRIV(menu, MessageMenu_fpResult);
}

Tile* MessageMenu_GetText(MessageMenu* menu)
{
	return PRIV(menu, MessageMenu_pText);
}

bool MessageMenu_IsScriptMessageBox(MessageMenu* menu)
{
	return MessageMenu_GetCallback(menu) == &Script::HandleMessageMenu;
}

UInt32 MessageBox_GetScriptRefID()
{
	return OBSEAccess::Script_m_iButtonOwner();
}

void MessageBox_SetScriptRefID(UInt32 refID)
{
	OBSEAccess::Script_m_iButtonOwner() = refID;
}

void MessageBox_SetButtonPressed(SInt8 button)
{
	OBSEAccess::Script_m_cButtonValue<Script>() = button;
}

// ---- Alchemy

static ItemChange* AlchemyMenu_GetApparatusItem(AlchemyMenu* menu, UInt32 whichAppa)
{
	switch (whichAppa) {
		case 0: return PRIV(menu, AlchemyMenu_pMortor);
		case 1: return PRIV(menu, AlchemyMenu_pAlembic);
		case 2: return PRIV(menu, AlchemyMenu_pCalcinator);
		case 3: return PRIV(menu, AlchemyMenu_pRetort);
		default: return NULL;
	}
}

AlchemyItem* AlchemyMenu_GetPotion(AlchemyMenu* menu)
{
	return PRIV(menu, AlchemyMenu_pNewPotion);
}

TESForm* AlchemyMenu_GetIngredientItem(AlchemyMenu* menu, UInt32 whichIngred)
{
	if (whichIngred < 4 && menu->pIngredientItem[whichIngred])
		return (TESForm*)menu->pIngredientItem[whichIngred]->GetContainerObject();
	return NULL;
}

UInt32 AlchemyMenu_GetIngredientCount(AlchemyMenu* menu, UInt32 whichIngred)
{
	if (whichIngred < 4 && menu->pIngredientItem[whichIngred])
		return menu->pIngredientItem[whichIngred]->GetCount();
	return -1;
}

TESForm* AlchemyMenu_GetApparatus(AlchemyMenu* menu, UInt32 whichAppa)
{
	ItemChange* item = AlchemyMenu_GetApparatusItem(menu, whichAppa);
	return item ? (TESForm*)item->GetContainerObject() : NULL;
}

// ---- Container

UInt32 ContainerMenu_GetFilter(ContainerMenu* menu)
{
	return (UInt8)PRIV(menu, ContainerMenu_iFilterFor);	// OBSE read the low byte
}

Tile* ContainerMenu_GetSelectedItemTile(ContainerMenu* menu)
{
	return PRIV(menu, ContainerMenu_pLastFocus);
}

UInt32 ContainerMenu_GetItemIndex(ContainerMenu* menu)
{
	Tile* selected = ContainerMenu_GetSelectedItemTile(menu);
	if (selected) {
		Tile::Value* idxVal = Tile_GetValueByType(selected, kTileValue_user11);
		if (idxVal)
			return idxVal->fValue;
	}

	return -1;
}

TESForm* ContainerMenu_GetItem(ContainerMenu* menu)
{
	UInt32 idx = ContainerMenu_GetItemIndex(menu);
	if (idx != -1) {
		TESObjectREFR* cont = menu->bContainerShown ? menu->GetContainer() : (TESObjectREFR*)pPlayer;
		if (cont)
			return GetInventoryItemByIndex(cont, idx, (menu->bIsBarter && menu->bContainerShown));
	}

	return NULL;
}

UInt32 ContainerMenu_GetQuantity()
{
	UInt32 quantity = ContainerMenu::iNumberItemschoose;
	return (quantity == -1) ? 1 : quantity;
}

void ContainerMenu_Update()
{
	ContainerMenu::UpdateList();
}

// ---- Magic, spells, book, inventory

UInt32 MagicMenu_GetFilter(MagicMenu* menu)
{
	return PRIV(menu, MagicMenu_iFilterFor);
}

TESForm* MagicMenu_GetMagicItemForIndex(UInt32 idx)
{
	for (NiTListItem<MagicItemAndIndex*>* node = xScrollList.m_pkHead; node && node->m_element; node = node->m_pkNext) {
		MagicItemAndIndexView* entry = (MagicItemAndIndexView*)node->m_element;
		if ((UInt32)entry->iIndex == idx)
			return entry->pItem ? (TESForm*)entry->pItem->GetContainerObject() : NULL;
	}

	return NULL;
}

SpellItem* MagicMenu_GetNthSpell(MagicMenu* menu, UInt32 n)
{
	return GetNthListItem(&PRIV(menu, MagicMenu_xSpellList), n);
}

Actor* SpellPurchaseMenu_GetMerchant(SpellPurchaseMenu* menu)
{
	return PRIV(menu, SpellPurchaseMenu_pActor);
}

SpellItem* SpellPurchaseMenu_GetNthSpell(SpellPurchaseMenu* menu, UInt32 n)
{
	return GetNthListItem(&PRIV(menu, SpellPurchaseMenu_spellList), n);
}

void SpellPurchaseMenu_Update(SpellPurchaseMenu* menu)
{
	menu->UpdateSpellList();
}

TESObjectBOOK* BookMenu_GetBook(BookMenu* menu)
{
	return PRIV(menu, BookMenu_pScroll);
}

UInt32 InventoryMenu_GetFilter(InventoryMenu* menu)
{
	return (UInt8)PRIV(menu, InventoryMenu_iFilterFor);	// OBSE read the low byte
}

// ---- Quantity, class

UInt32 QuantityMenu_GetMaxQuantity(QuantityMenu* menu)
{
	return PRIV(menu, QuantityMenu_inumber);
}

UInt32 QuantityMenu_GetSourceID(QuantityMenu* menu)
{
	return PRIV(menu, QuantityMenu_iId);
}

Tile* QuantityMenu_GetScrollBar(QuantityMenu* menu)
{
	return PRIV(menu, QuantityMenu_pScrollBar);
}

Tile* QuantityMenu_GetItemTile(QuantityMenu* menu)
{
	return PRIV(menu, QuantityMenu_pTarget);
}

TESClass* ClassMenu_GetSelectedClass(ClassMenu* menu)
{
	return PRIV(menu, ClassMenu_pClass);
}

// ---- Map

BSSimpleList<TESObjectREFR*>* MapMenu_GetMapMarkers(MapMenu* menu)
{
	return PRIV(menu, MapMenu_pMapMarkerList);
}

const char* MapMenu_GetSelectedMarkerName(MapMenu* menu)
{
	const char* name = NULL;
	Tile* worldIconPaper = PRIV(menu, MapMenu_pWorldFocus);
	if (worldIconPaper)
		Tile_GetStringValue(worldIconPaper, kTileValue_string, &name);

	return name ? name : "";
}

// Icon x of a marker on the world map, as the game converts it.
static float MapMenu_GetMarkerIconX(MapMenu* menu, TESObjectREFR* marker)
{
	SInt32 xMin = PRIV(menu, MapMenu_iWorldMapXMin);
	float markerX = marker->GetData()->Location.x;
	markerX -= xMin;
	UInt32 diff = PRIV(menu, MapMenu_iWorldMapXMax) - xMin;
	markerX /= diff;
	markerX *= (SInt32)PRIV(menu, MapMenu_iWorldMapWidth);
	return markerX;
}

TESObjectREFR* MapMenu_GetSelectedMarker(MapMenu* menu)
{
	Tile* activeTile = InterfaceManager::Instance(false, false)->pOverTileTarget;
	if (PRIV(menu, MapMenu_pWorldFocus) && activeTile)
	{
		const char* name = MapMenu_GetSelectedMarkerName(menu);
		if (name && name[0])
		{
			// marker info is only kept by name and icon position
			for (BSSimpleList<TESObjectREFR*>* cur = MapMenu_GetMapMarkers(menu); cur && cur->m_item; cur = cur->m_pkNext)
			{
				if (!strcmp(GetMapMarkerName(cur->m_item), name))
				{
					float markerX = MapMenu_GetMarkerIconX(menu, cur->m_item);
					float iconX = 0;
					Tile_GetFloatValue(activeTile, kTileValue_user1, &iconX);
					if (fabs(iconX - markerX) < 0.001)
						return cur->m_item;
				}
			}
		}
	}

	return NULL;
}

void MapMenu_UpdateMarkerName(MapMenu* menu, TESObjectREFR* mapMarker, const char* newName)
{
	// several markers can share a name, so match the icon position too
	if (!mapMarker || !newName || !mapMarker->GetData()->pObjectReference
		|| mapMarker->GetData()->pObjectReference->GetFormID() != 0x10)	// MapMarker static
		return;

	Tile* root = Menu_GetComponentByName(menu, "map_background\\map_page_2\\map_world_layout\\map_world_map_window\\map_world_map");
	if (!root)
		return;

	MapMarkerData* data = mapMarker->GetExtra()->GetMapMarkerData();
	const char* markerFullName = data ? data->GetLocationName() : NULL;
	if (!markerFullName)
		return;

	// tile names have spaces replaced with underscores
	char markerName[0x200];
	UInt32 i;
	for (i = 0; i < sizeof(markerName) - 1 && markerFullName[i]; i++)
		markerName[i] = (markerFullName[i] == ' ') ? '_' : markerFullName[i];
	markerName[i] = 0;

	for (NiTListItem<Tile*>* curNode = root->xChildren.m_pkHead; curNode; curNode = curNode->m_pkNext)
	{
		Tile* elem = curNode->m_element;
		const char* elemName = elem ? elem->GetName() : NULL;
		if (elemName && !_stricmp(elemName, markerName))
		{
			float markerX = MapMenu_GetMarkerIconX(menu, mapMarker);
			float iconX = 0;
			if (Tile_GetFloatValue(elem, kTileValue_user1, &iconX) && fabs(iconX - markerX) < 0.001)
			{
				Tile_SetStringValue(elem, kTileValue_user4, newName);

				// rename the tile so the name can change again without leaving the menu
				char tileName[0x200];
				for (i = 0; i < sizeof(tileName) - 1 && newName[i]; i++)
					tileName[i] = (newName[i] == ' ') ? '_' : newName[i];
				tileName[i] = 0;

				elem->SetName(tileName);
				return;
			}
		}
	}
}

// ---- Inventory

TESForm* GetInventoryItemByIndex(TESObjectREFR* refr, UInt32 itemIndex, bool bGetWares)
{
	// the game returns a fresh copy of the stack
	ItemChange* item = refr->GetInventoryItem((SInt32)itemIndex, bGetWares);
	if (!item)
		return NULL;

	TESForm* form = (TESForm*)item->GetContainerObject();
	delete item;
	return form;
}

// ---- Transactions and sigil stones

static UInt32 s_lastTransactionItemID = 0;
static UInt32 s_lastTransactionQuantity = 0;

// scripts that have been told about the most recent transaction
static std::set<UInt32> s_transactionInformedScripts[2];

struct TransactionInfoIDs
{
	UInt32 buyerID;
	UInt32 sellerID;
	UInt32 itemID;
	UInt32 quantity;
	UInt32 price;
};

static TransactionInfoIDs s_transactionHistoryIDs[2] =
{
	{ 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0 }
};

static TransactionInfo s_transactionHistories[2] =
{
	{ NULL, NULL, NULL, 0, 0 },
	{ NULL, NULL, NULL, 0, 0 }
};

static void DoBuySell(eTransactionType type, ContainerMenu* menu, TESForm* item, TESObjectREFR* seller, UInt32 price)
{
	// GetLastTransactionItem/Quantity
	s_lastTransactionItemID = item ? item->GetFormID() : 0;
	s_lastTransactionQuantity = ContainerMenu_GetQuantity();

	TESObjectREFR* buyer = (type == kPC_Buy) ? (TESObjectREFR*)pPlayer : menu->GetContainer();
	TransactionInfoIDs* info = &s_transactionHistoryIDs[type];
	info->buyerID = buyer ? buyer->GetFormID() : 0;
	info->sellerID = seller ? seller->GetFormID() : 0;
	info->itemID = item ? item->GetFormID() : 0;
	info->price = price;
	info->quantity = ContainerMenu_GetQuantity();

	s_transactionInformedScripts[type].clear();

	PRIV(menu, ContainerMenu_pLastFocus) = NULL;	// OBSE clears the selected item tile
}

void OBSEHooks::PlayerSold(ContainerMenu* apMenu, TESForm* apItem, UInt32 auiPrice)
{
	DoBuySell(kPC_Sell, apMenu, apItem, pPlayer, auiPrice);
}

void OBSEHooks::PlayerBought(ContainerMenu* apMenu, TESForm* apItem, TESObjectREFR* apMerchant, UInt32 auiPrice)
{
	DoBuySell(kPC_Buy, apMenu, apItem, apMerchant, auiPrice);
}

bool GetLastTransactionInfo(TESForm** form, UInt32* quantity)
{
	if (form)
		*form = s_lastTransactionItemID ? LookupFormByID(s_lastTransactionItemID) : NULL;
	if (quantity)
		*quantity = s_lastTransactionQuantity;
	return true;
}

const TransactionInfo* GetLastTransactionInfo(eTransactionType type, UInt32 callingScriptRefID)
{
	const TransactionInfo* info = NULL;
	std::set<UInt32>& informedScripts = s_transactionInformedScripts[type];
	if (!callingScriptRefID || !informedScripts.contains(callingScriptRefID)) {
		TransactionInfoIDs* ids = &s_transactionHistoryIDs[type];
		if (ids->quantity) {
			TransactionInfo* resolved = &s_transactionHistories[type];
			resolved->buyer = ids->buyerID ? dynamic_cast<TESObjectREFR*>(LookupFormByID(ids->buyerID)) : NULL;
			resolved->seller = ids->sellerID ? dynamic_cast<TESObjectREFR*>(LookupFormByID(ids->sellerID)) : NULL;
			resolved->item = ids->itemID ? LookupFormByID(ids->itemID) : NULL;
			resolved->price = ids->price;
			resolved->quantity = ids->quantity;
			info = resolved;
			if (callingScriptRefID)
				informedScripts.insert(callingScriptRefID);
		}
	}

	return info;
}

static UInt32 s_lastUsedSigilStoneID = 0;
static UInt32 s_lastEnchantedSigilStoneItemID = 0;
static UInt32 s_lastCreatedSigilStoneItemID = 0;

void OBSEHooks::SigilStoneEnchant(TESForm* sigilStone, TESForm* oldItem, TESForm* createdItem)
{
	s_lastUsedSigilStoneID = sigilStone ? sigilStone->GetFormID() : 0;
	s_lastEnchantedSigilStoneItemID = oldItem ? oldItem->GetFormID() : 0;
	s_lastCreatedSigilStoneItemID = createdItem ? createdItem->GetFormID() : 0;
}

bool GetLastSigilStoneInfo(TESForm** outStone, TESForm** outOldItem, TESForm** outCreatedItem)
{
	TESForm* stone = s_lastUsedSigilStoneID ? LookupFormByID(s_lastUsedSigilStoneID) : NULL;
	if (!stone)
		return false;

	*outStone = stone;
	*outOldItem = s_lastEnchantedSigilStoneItemID ? LookupFormByID(s_lastEnchantedSigilStoneItemID) : NULL;
	*outCreatedItem = s_lastCreatedSigilStoneItemID ? LookupFormByID(s_lastCreatedSigilStoneItemID) : NULL;
	return true;
}

void ResetMenuCaches()
{
	s_lastTransactionItemID = 0;
	s_lastTransactionQuantity = 0;
	s_transactionInformedScripts[0].clear();
	s_transactionInformedScripts[1].clear();
	memset(s_transactionHistoryIDs, 0, sizeof(s_transactionHistoryIDs));
	memset(s_transactionHistories, 0, sizeof(s_transactionHistories));
	s_lastUsedSigilStoneID = 0;
	s_lastEnchantedSigilStoneItemID = 0;
	s_lastCreatedSigilStoneItemID = 0;
}
