// Common prefix of the OBSE sources: OBSE's base utilities plus the game's script types.
#pragma once
#pragma warning(disable: 4018 4244 4267 4305 4288 4996)

#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <stack>
#include <memory>
#include <algorithm>
#include <format>
#include <ranges>
#include <functional>
#include <array>
#include <deque>
#include <list>
#include <unordered_map>
#include <sstream>
#include <cmath>
#include <windows.h>
#include "OBSE/common/ITypes.h"
#include "OBSE/common/IErrors.h"
#include "OBSE/common/IDebugLog.h"
#include "OBSE/common/ISingleton.h"
#include "OBSE/obse_version.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptCompiler.h"

#define SIZEOF_ARRAY(arrayName, elementType) (sizeof(arrayName) / sizeof(elementType))

// OBSE's run-time half, built into the game
#define OBLIVION 1
#define OBSE_CORE 1
// the editor's compiler half too: OBSE expressions compile in game (console, RunScriptLine, harness)
#define OBSE_COMPILER 1
