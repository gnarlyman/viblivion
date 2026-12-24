#include "OBSE/obse_prefix.h"
#include "OBSE/InventoryReference.h"
#include "OBSE/Access.h"
#include "OBSE/Hooks.h"
#include "OBSE/GameObjects.h"
#include "OBSE/GameAPI.h"
#include "OBSE/Settings.h"
#include "TESShared/ExtraDataObjects.h"

std::map<UInt32, InventoryReference*> InventoryReference::s_refmap;
bool InventoryReference::releaseNonDeferred = true;

// ---- inventory helpers

namespace InvUtil
{
	ItemChange* CreateEntry(SInt32 countDelta, TESForm* type)
	{
		return new ItemChange((TESBoundObject*)type, countDelta);
	}

	InventoryChanges* GetChanges(TESObjectREFR* ref)
	{
		return ref ? ref->GetExtra()->GetContainerChanges() : NULL;
	}

	InventoryChanges* GetOrCreateChanges(TESObjectREFR* ref)
	{
		return ref ? InventoryChanges::GetInventoryChanges(ref, NULL) : NULL;
	}

	ItemChange* FindEntry(InventoryChanges* changes, TESForm* type)
	{
		if (!changes)
			return NULL;
		for (EntryList* n = changes->pListofChanges; n; n = n->GetNext()) {
			ItemChange* e = n->GetItem();
			if (e && EntryType(e) == type)
				return e;
		}
		return NULL;
	}

	SInt32 GetCountForExtraDataList(ExtraDataList* list)
	{
		if (!list)
			return 1;
		ExtraCount* xCount = (ExtraCount*)list->GetExtraData(EXTRA_COUNT);
		return xCount ? xCount->iCount : 1;
	}

	bool IsWorn(ExtraDataList* list)
	{
		return list && (list->GetExtraData(EXTRA_WORN) || list->GetExtraData(EXTRA_WORN_LEFT));
	}

	// IR lists hold copies that share the ExtraScript locals of the stack (AddExtraCopy); detach them
	// first, as the game does for its item script ref
	void ClearList(ExtraDataList* list)
	{
		list->RemoveAll(true);
	}

	void AddCount(ExtraDataList* list, SInt32 count)
	{
		list->AddExtra(new ExtraCount((SInt16)count));
	}

	TESContainer* GetBaseContainer(TESObjectREFR* ref)
	{
		return ref ? ref->HasContainer() : NULL;
	}

	BSSimpleList<ContainerObject*>* BaseObjects(TESContainer* cont)
	{
		return cont ? &OBSEAccess::TESContainer_objectList(cont) : NULL;
	}

	template <typename T>
	static void AddHeadT(BSSimpleList<T>*& list, T item)
	{
		if (!list)
			list = new BSSimpleList<T>();
		list->AddHead(item);
	}

	template <typename T>
	static void RemoveT(BSSimpleList<T>* list, T item)
	{
		if (list)
			list->Remove(item);
	}

	void ListAddHead(XList*& list, ExtraDataList* item) { AddHeadT(list, item); }
	void ListRemove(XList* list, ExtraDataList* item) { RemoveT(list, item); }
	void ListAddHead(EntryList*& list, ItemChange* item) { AddHeadT(list, item); }
	void ListRemove(EntryList* list, ItemChange* item) { RemoveT(list, item); }

	void Cleanup(InventoryChanges* changes)
	{
		if (!changes)
			return;
		for (EntryList* n = changes->pListofChanges; n; n = n->GetNext()) {
			ItemChange* e = n->GetItem();
			if (e && e->pExtraObjectList)
				OBSEAccess::ItemChange_GetAmountNonDefaultExtra(e);
		}
	}
}

using namespace InvUtil;

// ---- InventoryReference

void OBSEHooks::InvalidateInventoryRefs(TESObjectREFR* apContainer, TESForm* apItem)
{
	if (InventoryReference::HasData())
		InventoryReference::InvalidateByItemAndContainer(apContainer, apItem);
}

InventoryReference::InventoryReference(TESObjectREFR* container, bool bValidate)
	: m_backupList(new ExtraDataList()), m_data(), m_containerRef(container), m_tempRef(new TESObjectREFR()),
	  m_bRemoved(false), m_bDoValidation(bValidate)
{
}

InventoryReference* InventoryReference::CreateInventoryRef(TESObjectREFR* container, InventoryReference::Data data, bool bValidate)
{
	InventoryReference* invRefr = new InventoryReference(container, bValidate);
	invRefr->SetData(data);
	s_refmap[invRefr->m_tempRef->GetFormID()] = invRefr;
	releaseNonDeferred = true;
	return invRefr;
}

InvEntryData* InventoryReference::CreateTempEntry(TESForm* itemForm, SInt32 countDelta, ExtraDataList* xData)
{
	ItemChange* entry = CreateEntry(countDelta, itemForm);
	if (xData)
		ListAddHead(EntryExtend(entry), xData);
	return entry;
}

TESObjectREFR* InventoryReference::CreateInventoryRefEntry(TESObjectREFR* container, TESForm* itemForm, SInt32 countDelta, ExtraDataList* xData)
{
	InvEntryData* entry = CreateTempEntry(itemForm, countDelta, xData);
	InventoryReference* invRef = CreateInventoryRef(container, InventoryReference::Data(itemForm, entry, xData), false);
	return invRef->m_tempRef;
}

InventoryReference::~InventoryReference()
{
	if (m_tempRef)
		Release();
	while (!actions.empty()) {
		delete actions.front();
		actions.pop();
	}
	if (m_tempRef) {
		ClearList(m_tempRef->GetExtra());	// an extra script would be destroyed with the ref
		m_tempRef->SetObjectReference(NULL);
		delete m_tempRef;
		m_tempRef = NULL;
	}
	if (m_containerRef)
		Cleanup(GetChanges(m_containerRef));
	if (m_backupList) {
		ClearList(m_backupList);
		delete m_backupList;
		m_backupList = nullptr;
	}
}

void InventoryReference::Release()
{
	DoDeferredActions();
	if (m_bRemoved)
		return;
	if (IR_WriteAllRef)
		WriteRefDataToContainer();
	m_bRemoved = true;
}

void InventoryReference::DoDeferredActions()
{
	if (releaseNonDeferred && !actions.empty())
		ReleaseNonDeferred(m_containerRef);
	while (!actions.empty()) {
		DeferredAction* action = actions.front();
		if (!action->Execute(this))
			_MESSAGE("[WARNING]: Deferred action failed");
		actions.pop();
		delete action;
	}
}

bool InventoryReference::SetData(Data data)
{
	if (IR_WriteAllRef)
		WriteRefDataToContainer();
	m_bRemoved = false;
	m_tempRef->SetObjectReference((TESBoundObject*)data.type);
	m_data = data;
	ClearList(m_backupList);
	ExtraDataList* xList = m_tempRef->GetExtra();
	ClearList(xList);
	if (!m_data.xData && m_data.type) {
		if (m_data.count > 1)
			AddCount(xList, m_data.count);
	}
	else if (m_data.xData) {
		xList->CopyList(m_data.xData);
		m_backupList->CopyList(m_data.xData);
	}
	return true;
}

// IR operates on the container directly; edits made through the temp ref are mirrored back.
bool InventoryReference::WriteRefDataToContainer()
{
	if (m_bRemoved)
		return true;
	if (!m_containerRef || !m_data.type || !Validate())
		return false;
	ExtraDataList* xTemp = m_tempRef->GetExtra();
	if (m_data.xData) {
		if (m_backupList->CompareList(xTemp)) {
			ClearList(m_data.xData);
			m_data.xData->CopyList(xTemp);
		}
		else {
			ExtraScript* pDstScript = (ExtraScript*)m_data.xData->GetExtraData(EXTRA_SCRIPT);
			ExtraScript* pSrcScript = (ExtraScript*)xTemp->GetExtraData(EXTRA_SCRIPT);
			if (pDstScript && pSrcScript && pDstScript->pScriptVars && pSrcScript->pScriptVars) {
				pDstScript->pScriptVars->m_cFlags = pSrcScript->pScriptVars->m_cFlags;
				BSSimpleList<SCRIPT_LOCAL*>* pSrcNode = pSrcScript->pScriptVars->m_pLocalList;
				BSSimpleList<SCRIPT_LOCAL*>* pDstNode = pDstScript->pScriptVars->m_pLocalList;
				while (pSrcNode && !pSrcNode->IsEmpty() && pDstNode && !pDstNode->IsEmpty()) {
					if (pSrcNode->m_item && pDstNode->m_item && pSrcNode->m_item->uiID == pDstNode->m_item->uiID)
						pDstNode->m_item->fValue = pSrcNode->m_item->fValue;
					pSrcNode = pSrcNode->m_pkNext;
					pDstNode = pDstNode->m_pkNext;
				}
			}
		}
	}
	else if (m_data.entry) {
		// count comes from the IR itself; only write a stack when other extras were added
		BSExtraData* xCount = xTemp->GetExtraData(EXTRA_COUNT);
		if (xCount)
			xTemp->RemoveExtra(xCount, false);
		if (xTemp->ItemsInList()) {
			if (xCount)
				xTemp->AddExtra(xCount);
			ExtraDataList* extra = new ExtraDataList();
			extra->CopyList(xTemp);
			ListAddHead(EntryExtend(m_data.entry), extra);
		}
		else if (xCount) {
			delete xCount;
		}
	}
	return true;
}

SInt32 InventoryReference::GetCount()
{
	ExtraCount* xCount = (ExtraCount*)m_tempRef->GetExtra()->GetExtraData(EXTRA_COUNT);
	SInt32 count = xCount ? xCount->iCount : 1;
	if (count < 0)
		_MESSAGE("Warning: InventoryReference::GetCount() found an object with a negative count (%d)", count);
	return count;
}

// Commands like RemoveItem can invalidate the Data pointers; when asked, check they still exist.
bool InventoryReference::Validate()
{
	if (!m_bDoValidation)
		return true;
	if (m_bRemoved)
		return false;
	InventoryChanges* changes = GetChanges(m_containerRef);
	if (changes && m_data.entry) {
		for (EntryList* n = changes->pListofChanges; n; n = n->GetNext()) {
			if (n->GetItem() != m_data.entry)
				continue;
			for (XList* x = EntryExtend(m_data.entry); x; x = x->GetNext())
				if (x->GetItem() && x->GetItem() == m_data.xData)
					return true;
		}
	}
	return false;
}

InventoryReference* InventoryReference::GetForRefID(UInt32 refID)
{
	auto found = s_refmap.find(refID);
	if (found != s_refmap.end() && found->second->Validate())
		return found->second;
	return NULL;
}

void InventoryReference::InvalidateByItemAndContainer(TESObjectREFR* cont, TESForm* item)
{
	for (auto& it : s_refmap) {
		InventoryReference* ir = it.second;
		if (ir->m_containerRef == cont && ir->m_data.type == item)
			ir->SetRemoved();
	}
}

void InventoryReference::Clean()
{
	for (auto iter = s_refmap.begin(); iter != s_refmap.end();) {
		InventoryReference* ir = iter->second;
		iter = s_refmap.erase(iter);
		delete ir;
	}
	releaseNonDeferred = true;
}

// Writes back refs without deferred actions before a deferred action can invalidate them.
void InventoryReference::ReleaseNonDeferred(TESObjectREFR* cont)
{
	for (auto& it : s_refmap) {
		InventoryReference* ir = it.second;
		if (ir->actions.empty() && ir->m_containerRef == cont)
			ir->Release();
	}
	releaseNonDeferred = false;
}

bool InventoryReference::RemoveFromContainer()
{
	if (!m_containerRef || !m_tempRef || !Validate())
		return false;
	if (m_data.xData && IsWorn(m_data.xData)) {
		actions.push(new DeferredAction(Action_Remove, m_data, nullptr, GetCountForExtraDataList(m_data.xData)));
		return true;
	}
	if (m_data.entry && EntryExtend(m_data.entry) && m_data.xData) {
		SInt32 count = GetCountForExtraDataList(m_data.xData);
		ListRemove(EntryExtend(m_data.entry), m_data.xData);
		ClearList(m_data.xData);
		delete m_data.xData;
		SetEntryCount(m_data.entry, EntryCount(m_data.entry) - count);
	}
	if (m_data.entry) {
		if (m_data.count > 0 && !m_data.xData)
			SetEntryCount(m_data.entry, EntryCount(m_data.entry) - m_data.count);
		if (EntryCount(m_data.entry) <= 0 && !m_data.fromBaseContainer) {
			InventoryChanges* changes = GetOrCreateChanges(m_containerRef);
			if (changes) {
				ListRemove(changes->pListofChanges, m_data.entry);
				delete m_data.entry;
			}
		}
	}
	else if (m_data.count > 0) {
		actions.push(new DeferredAction(Action_Remove, m_data, nullptr, m_data.count));
		return true;
	}
	InvalidateByItemAndContainer(m_containerRef, m_data.type);
	SetRemoved();
	return true;
}

static void MoveToDestContainerXData(InventoryReference::Data& data, InventoryChanges* from, InventoryChanges* dest)
{
	ItemChange* destEntry = FindEntry(dest, data.type);
	SInt32 count = GetCountForExtraDataList(data.xData);
	ListRemove(EntryExtend(data.entry), data.xData);
	SetEntryCount(data.entry, EntryCount(data.entry) - count);
	if (!destEntry) {
		destEntry = CreateEntry(count, data.type);
		ListAddHead(dest->pListofChanges, destEntry);
	}
	else {
		SetEntryCount(destEntry, EntryCount(destEntry) + count);
	}
	ListAddHead(EntryExtend(destEntry), data.xData);
	if (EntryCount(data.entry) <= 0 && !data.fromBaseContainer)
		ListRemove(from->pListofChanges, data.entry);
	Cleanup(dest);
}

static void MoveToDestContainerEntry(InventoryReference::Data& data, InventoryChanges* from, InventoryChanges* dest)
{
	if (data.count <= 0 || from == dest)
		return;
	SetEntryCount(data.entry, EntryCount(data.entry) - data.count);
	if (EntryCount(data.entry) <= 0 && !data.fromBaseContainer) {
		ListRemove(from->pListofChanges, data.entry);
		delete data.entry;
	}
	ItemChange* destEntry = FindEntry(dest, data.type);
	if (!destEntry) {
		destEntry = CreateEntry(data.count, data.type);
		ListAddHead(dest->pListofChanges, destEntry);
	}
	else {
		SetEntryCount(destEntry, EntryCount(destEntry) + data.count);
		if (EntryExtend(destEntry) && data.xData && data.count > 1)
			ListAddHead(EntryExtend(destEntry), data.xData);
	}
	Cleanup(dest);
}

bool InventoryReference::MoveToContainer(TESObjectREFR* dest)
{
	if (!dest || !GetBaseContainer(dest))
		return false;
	InventoryChanges* destCont = GetOrCreateChanges(dest);
	if (!destCont)
		return false;
	InventoryChanges* xChanges = GetOrCreateChanges(m_containerRef);
	if (!m_containerRef || !m_tempRef || !Validate())
		return false;
	if (m_data.xData && IsWorn(m_data.xData)) {
		actions.push(new DeferredAction(Action_Remove, m_data, dest, GetCountForExtraDataList(m_data.xData)));
		return true;
	}
	else if (m_data.entry && EntryExtend(m_data.entry) && m_data.xData) {
		ClearList(m_data.xData);
		m_data.xData->CopyList(m_tempRef->GetExtra());	// take the temp ref's edits along
		MoveToDestContainerXData(m_data, xChanges, destCont);
	}
	else if (m_data.entry) {
		MoveToDestContainerEntry(m_data, xChanges, destCont);
		InvalidateByItemAndContainer(m_containerRef, m_data.type);
	}
	else if (m_data.count > 0) {
		actions.push(new DeferredAction(Action_Remove, m_data, dest, m_data.count));
		return true;
	}
	SetRemoved();
	return true;
}

bool InventoryReference::CopyToContainer(TESObjectREFR* dest)
{
	if (!dest || !GetBaseContainer(dest))
		return false;
	InventoryChanges* destCont = GetOrCreateChanges(dest);
	if (!destCont)
		return false;
	ItemChange* destEntry = FindEntry(destCont, m_data.type);
	bool valid = m_containerRef ? Validate() : true;
	if (!m_tempRef || !valid)
		return false;
	BSExtraData* xCount = nullptr;
	SInt32 count = 0;
	if (m_data.xData) {
		xCount = m_data.xData->GetExtraData(EXTRA_COUNT);
		count = GetCountForExtraDataList(m_data.xData);
	}
	else {
		count = m_data.count;
	}
	if (!destEntry) {
		destEntry = CreateEntry(count, m_data.type);
		ListAddHead(destCont->pListofChanges, destEntry);
	}
	else {
		SetEntryCount(destEntry, EntryCount(destEntry) + count);
	}
	ExtraDataList* newData = new ExtraDataList();
	newData->CopyList(m_tempRef->GetExtra());
	newData->RemoveExtra(EXTRA_WORN);
	newData->RemoveExtra(EXTRA_WORN_LEFT);
	ListAddHead(EntryExtend(destEntry), newData);
	if (count > 1 && !xCount) {
		ExtraDataList* countData = new ExtraDataList();
		AddCount(countData, count);
		ListAddHead(EntryExtend(destEntry), countData);
	}
	Cleanup(destCont);
	return true;
}

bool InventoryReference::SetEquipped(bool bEquipped)
{
	if (!m_data.xData && !bEquipped)
		return false;		// no extra data: can't be equipped
	if (m_data.xData && IsWorn(m_data.xData) == bEquipped)
		return false;
	SInt32 count = 1;
	if (m_data.xData) {
		// the equip is deferred and invalidates the IR, so copy the edits now
		ClearList(m_data.xData);
		m_data.xData->CopyList(m_tempRef->GetExtra());
		count = GetCountForExtraDataList(m_data.xData);
	}
	else {
		count = m_data.count;
	}
	actions.push(new DeferredAction(Action_Equip, m_data, nullptr, count));
	return true;
}

bool InventoryReference::DeferredAction::Execute(InventoryReference* iref)
{
	TESObjectREFR* cont = iref->GetContainer();
	if (!cont)
		return false;
	switch (type) {
		case Action_Equip: {
			if (!cont->IsActor())
				return false;
			Actor* actor = (Actor*)cont;
			if (data.xData && IsWorn(data.xData))
				actor->UnEquipObject((TESBoundObject*)data.type, count, data.xData, false, false, false);
			else
				actor->EquipObject((TESBoundObject*)data.type, count, data.xData, false, false);
			iref->SetRemoved();
			InvalidateByItemAndContainer(cont, data.type);	// other IRs of the stack may be stale now
			return true;
		}
		case Action_Remove: {
			cont->RemoveItem((TESBoundObject*)data.type, data.xData, count, false, false, dest, nullptr, nullptr, true, false);
			iref->SetRemoved();
			InvalidateByItemAndContainer(cont, data.type);
			return true;
		}
		default:
			return false;
	}
}
