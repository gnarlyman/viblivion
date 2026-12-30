#include "OBSE/obse_prefix.h"
#include "OBSE/ModTable.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameData.h"

ModTable ModTable::s_modTable;

bool ModTable::AliasLess::operator()(const std::string& lhs, const std::string& rhs) const
{
	return _stricmp(lhs.c_str(), rhs.c_str()) < 0;
}

ModTable::ModTable ()
{
	//
}

ModTable& ModTable::Get ()
{
	return s_modTable;
}

bool ModTable::SetAlias (const std::string& name, UInt8 modIndex)
{
	if (0xFF == modIndex 
		|| 0 == modIndex
		|| 0xFF != GetModIndex (name))
		return false;

	m_aliasMap[name] = modIndex;
	return true;
}

bool ModTable::IsModLoaded (const std::string& name)
{
	// loaded, or an alias of a loaded mod
	return 0xFF != GetModIndex (name);
}

UInt8 ModTable::GetModIndex (const std::string& name)
{
	UInt8 index = GetModIndexByName (name.c_str ());
	if (0xFF == index)
	{
		AliasMap::const_iterator iter = m_aliasMap.find (name);
		if (m_aliasMap.end () != iter)
			index = iter->second;
	}

	return index;
}

std::string ModTable::GetAlias (const std::string& actualName)
{
	UInt8 index = GetModIndex (actualName);
	if (0xFF != index)
		return GetNthModName (index);
	else
		return "";
}

