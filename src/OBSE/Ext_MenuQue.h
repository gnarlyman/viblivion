#pragma once
#ifdef VIBLIVION_OBSE
#include "Types.h"

class Tile;
class Menu;
class Font;
class Actor;
class TESGlobal;
class TESSkill;
class TESAIForm;
class EditableTextField;

namespace OBSEHooks
{
    // Native providers own token validation (including both token flags) and actor values.
    // The provider supplies live forms after data load and clears them before unloading.
    struct SkillProvider
    {
        bool (*isToken)(TESGlobal* token);
        bool (*occupied)(UInt8 code);
        SInt32 (*level)(Actor* actor, UInt32 form, bool base);
        void (*setLevel)(Actor* actor, UInt32 form, SInt32 value);
    };
    UInt8 MenuQueRegisterSkill(const SkillProvider& provider, TESGlobal* token, UInt32 category,
                               TESSkill* skill, const char* name, UInt8 nativeCode = 0xFF);
    void MenuQueClearSkills();
    TESSkill* MenuQueSkill(int code);
    TESSkill* MenuQueStoredSkill(UInt8 raw);
    TESSkill* MenuQueTrainingSkill(TESAIForm* trainer);
    int MenuQueSkillLevel(TESSkill* skill, bool base);
    const char* MenuQueSkillName(TESSkill* skill);
    bool MenuQueAdvanceSkill(TESSkill* skill);
    void MenuQueExtraRows(Menu* menu, Tile* page, Tile* pane, int start);
    bool MenuQueEnabled();
    bool MenuQuePauseFade(UInt8 mode);
    bool MenuQueFixTextureCase();
    bool MenuQueExtendKeys();
    bool MenuQuePatchStats();
    const char* MenuQueRankText();
    float MenuQueDuration(float seconds);
    int MenuQueGetActiveEffectLimit(int original);
    void MenuQueLoadFonts(Font** slots);
    void MenuQueRegisterFontEntities();
    void MenuQueLoadStrings(Tile* root);
    void MenuQueOnTileDestroyed(Tile* tile);
    void MenuQueGenericClick(Menu* menu, SInt32& id);
    enum MenuQueWidgetId : int
    {
        kMenuQueWidgetScroll = -1001,
        kMenuQueWidgetFocusBox = -1002,
        kMenuQueWidgetTextEdit = -1003,
        kMenuQueWidgetDragRect = -1004,
        kMenuQueWidgetDragHorizontal = -1005,
        kMenuQueWidgetDragVertical = -1006,
    };
    inline bool IsMenuQueWidgetId(int id)
    {
        return id <= kMenuQueWidgetScroll && id >= kMenuQueWidgetDragVertical;
    }
    void MenuQueWidget(Tile* tile, int kind);
    void MenuQueOpen(Menu* menu);
    void MenuQueClose(Menu* menu);
    void MenuQueReload(Menu* menu);
    bool MenuQueMouseover(Menu* menu, Tile* tile, int id);
    bool MenuQueClick(Menu* menu, Tile* tile, int id);
    bool MenuQueScroll(Menu* menu, int delta);
    bool MenuQueDrag(Tile* tile);
    bool MenuQueInput(UInt32 key);
    void MenuQueFrame();
    void MenuQueEditDisplay(EditableTextField* field, const char* text);
    Tile* MenuQueActive(Tile* source, const char* name);
}
#endif
