#ifdef SKIP_ASM
#pragma implementation "menu.h"
#endif

#include "util/menu.h"
#include "math/eamath.h"
#include "input/padcache.h"
#include "render/font.h"
#include "stdio.h"
#include "render/unknown337fe8.h"
#include "realmem.h"

// Draws a text at x, y and measures one (unnamed).

int func_0025BCF8(const char* text); // the length of a text
extern "C" {
int func_0025B630(char* out, const char* format, ...); // libc's sprintf
int func_0023E498(char* out, const char* format, ...); // another sprintf, which cIntMenuItem uses
}

void drawBox(tRect rect, tRGB colour, int);

// This game's graphics objects (unnamed). Tricky reaches its graphics manager through the application
// (D_00337C58->Unknown724) and calls virtuals of cGraphicsMan; here the manager is an object of its own with plain
// member functions, each of which passes the call on to a second object, the draw state.
class cUnknown2913B0 {
public:
    void func_001C5048(int textureId, int context);
    void func_001C5148(int value, int one);
    void func_001C5238(int value, int value2, float f, int one); // where the float sits in the list is a guess
    void func_001C52E8(int layer);

    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int Unknown14; // the draw layer
};
extern cUnknown2913B0 D_002913B0;

class cUnknown295E90 {
public:
    void func_0011ECD8(int textureId, int context); // Tricky's cPS2GraphicsMan::SetTexture
    void func_0011ED18(int layer); // Tricky's func_001E9458
    void func_0011ED28(int value, int value2, float f); // Tricky's func_001E9478
    void func_0011ED48(int value); // Tricky's func_001E9418
    // The copies of the four above that this file holds; nothing calls them.
    void func_00193060(int textureId, int context);
    void func_00193080(int layer);
    void func_00193090(int value, int value2, float f);
    void func_001930A0(int value);
    int getDrawLayer() { return D_002913B0.Unknown14; } // descriptive name; Tricky's func_001E9448

    // Nothing of the layout is known. The object is not in small data, so it is larger than 8 bytes.
    /* 0x00 */ char Unknown00[0x10];
};
extern cUnknown295E90 D_00295E90;

// This game's two memory pools and their free function (Tricky has one pool, D_00345E48), and the free function
// for blocks outside them.
extern "C" {
extern tMemPool D_00298590;
extern tMemPool D_0028AC20;
void func_002108C0(tMemPool* pool, void* block);
int func_0023A998(void* block);
}

// This game's pad cache is an object of its own; Tricky reaches it through the application (D_00337C58->Pads).
extern cPadCache D_00285290;
// The language. Tricky tests the application's Unknown58 against kLanguageJapanese (4) where this game tests 1.
extern int D_00285308[];

extern const char* const D_002B4B38[3]; // "Red", "Green", "Blue"

// Keeps x between low and high (descriptive name). Tricky's bracket() tests x < low and high < x; this game's
// code tests low <= x and x <= high.
inline float clampTo(float low, float x, float high)
{
    return low <= x ? (x <= high ? x : high) : low;
}

// The height of a line in the menu's font (descriptive name). Unlike getFont(), the retail code reads the font
// straight through the menu and then tests the font pointer.
inline int fontHeight(cMenuItem* item)
{
    cFont* font = item->Menu->MenuSys->Font;
    ASSERT(font);
    return font->MaxCharHeight;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
// Descriptive name: the width of a text in the menu system's font.
#define TEXT_WIDTH(text) getFont()->textExtent(text, 0, 1.0f)

// The width of a text, 0 without one (the SSX 3 decomp's helper).
inline int textWidthOrZero(cMenuItem* item, const char* text)
{
    int width;
    if (text) {
        width = item->getFont()->textExtent(text, 0, 1.0f);
    } else {
        width = 0;
    }
    return width;
}

INCLUDE_ASM("util/menu", __9cMenuItemi);


INCLUDE_ASM("util/menu", _$_9cMenuItem);
#ifdef SKIP_ASM
cMenuItem::~cMenuItem()
{
}

cMenuItem::cMenuItem(int id) : ID(id), Flags(1)
{
}
#endif

INCLUDE_ASM("util/menu", input__9cMenuItem);
#ifdef SKIP_ASM
tMIR cMenuItem::input()
{
    switch (getKey()) {
    case kMenuKeyBack:
        return MIR_PopMenu;
    case kMenuKeyCancel:
        return MIR_ExitMenu;
    case kMenuKeyUp:
        return MIR_PrevItem;
    case kMenuKeyDown:
        return MIR_NextItem;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::canHaveFocus()
{
    return isActive() && !isLocked();
}
#endif

void cMenuItem::gainFocus(tMIGainFocus whence)
{
}

void cMenuItem::loseFocus()
{
}

INCLUDE_ASM("util/menu", isActive__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::isActive()
{
    return Flags & 1;
}
#endif

INCLUDE_ASM("util/menu", activate__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::activate(int active)
{
    if (active) {
        Flags |= 1;
    } else {
        Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("util/menu", isLocked__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::isLocked()
{
    return Flags & 8;
}
#endif

INCLUDE_ASM("util/menu", lock__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::lock(int locked)
{
    if (locked) {
        Flags |= 8;
    } else {
        Flags &= ~8;
    }
}
#endif

INCLUDE_ASM("util/menu", getKey__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::getKey()
{
    return Menu->MenuSys->getKey();
}
#endif

INCLUDE_ASM("util/menu", func_0018DD80__9cMenuItemi);
#ifdef SKIP_ASM
bool cMenuItem::func_0018DD80(int key)
{
    return Menu->MenuSys->func_0018E9A0(key);
}
#endif

INCLUDE_ASM("util/menu", func_0018DDA0__9cMenuItemi);
#ifdef SKIP_ASM
int cMenuItem::func_0018DDA0(int mask)
{
    return Menu->MenuSys->func_0018E9E0(mask);
}
#endif

INCLUDE_ASM("util/menu", __5cMenu);
#ifdef SKIP_ASM
cMenu::cMenu()
{
    NumItems = 0;
    FocusItem = 0;
    TopItem = 0;
    MenuSys = 0;
}
#endif

INCLUDE_ASM("util/menu", _$_5cMenu);
#ifdef SKIP_ASM
cMenu::~cMenu()
{
}
#endif

INCLUDE_ASM("util/menu", checkFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::checkFocus()
{
    ASSERT(NumItems > 0 && FocusItem >= 0 && FocusItem < NumItems);
    if (!Items[FocusItem]->canHaveFocus()) {
        nextFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", nextFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::nextFocus()
{
    ASSERT(NumItems);
    int old = FocusItem;
    for (;;) {
        FocusItem = (FocusItem + 1) % NumItems;
        if (FocusItem == old) {
            ASSERT(Items[old]->canHaveFocus());
            return;
        }
        if (Items[FocusItem]->canHaveFocus()) {
            break;
        }
    }
    Items[old]->loseFocus();
    Items[FocusItem]->gainFocus(MIGF_FromAbove);
}
#endif

INCLUDE_ASM("util/menu", prevFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::prevFocus()
{
    ASSERT(NumItems);
    int old = FocusItem;
    do {
        FocusItem = (FocusItem + NumItems - 1) % NumItems;
        if (FocusItem == old) {
            ASSERT(Items[old]->canHaveFocus());
            return;
        }
    } while (!Items[FocusItem]->canHaveFocus());
    Items[old]->loseFocus();
    Items[FocusItem]->gainFocus(MIGF_FromBelow);
}
#endif

INCLUDE_ASM("util/menu", input__5cMenu);
#ifdef SKIP_ASM
tMIR cMenu::input()
{
    ASSERT(NumItems);
    checkFocus();
    tMIR result = Items[FocusItem]->input();
    switch (result) {
    case MIR_NextItem:
        nextFocus();
        return MIR_Null;
    case MIR_PrevItem:
        prevFocus();
        return MIR_Null;
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", onCommand__5cMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cMenu::onCommand(cMenuItem* item, int command)
{
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/menu", onChange__5cMenuP9cMenuItem);
#ifdef SKIP_ASM
void cMenu::onChange(cMenuItem* item)
{
}
#endif

INCLUDE_ASM("util/menu", render__5cMenu);
#ifdef SKIP_ASM
// Draws the items centred on the screen. A list that doesn't fit scrolls so that the focused item stays
// visible, with an arrow at each end that has more items.
void cMenu::render()
{
    ASSERT(NumItems);
    tRect area;
    tRect rects[64];

    area.X = area.Y = area.W = area.H = 0;
    for (int i = 0; i < NumItems; i++) {
        if (Items[i]->isActive()) {
            rects[i] = Items[i]->preRender();
            area.H += rects[i].H;
            if (area.W < rects[i].W) {
                area.W = rects[i].W;
            }
        } else {
            rects[i].W = rects[i].H = 0;
        }
    }

    area.X = (640 - area.W) / 2;
    if (area.H > 420) {
        if (FocusItem < TopItem) {
            TopItem = FocusItem;
        }
        int visible = 0;
        for (int i = TopItem; i <= FocusItem; i++) {
            visible += rects[i].H;
        }
        while (TopItem < FocusItem && visible > 420) {
            visible -= rects[TopItem].H;
            TopItem++;
        }
        area.Y = 30;
    } else {
        TopItem = 0;
        area.Y = (480 - area.H) / 2;
    }

    preRender();
    int item;
    for (item = TopItem; item < NumItems; item++) {
        if (Items[item]->isActive()) {
            if (item != FocusItem && area.Y + rects[item].H > 450) {
                break;
            }
            rects[item].X = area.X;
            rects[item].Y = area.Y;
            rects[item].W = area.W;
            area.Y += rects[item].H;
            Items[item]->render(rects[item]);
        }
    }

    if (TopItem != 0) {
        renderUpArrow(tRect(309, 8, 22, 15));
    }
    if (item != NumItems) {
        renderDownArrow(tRect(309, 457, 22, 15));
    }
    postRender();
}
#endif

INCLUDE_ASM("util/menu", addItem__5cMenuP9cMenuItemi);
#ifdef SKIP_ASM
void cMenu::addItem(cMenuItem* p, int pos)
{
    p->Menu = this;
    if (pos < 0) {
        pos = NumItems;
    }
    ASSERT(pos <= NumItems);
    for (int i = NumItems; i > pos; i--) {
        Items[i] = Items[i - 1];
    }
    Items[pos] = p;
    if (MenuSys && FocusItem >= pos && NumItems) {
        FocusItem++;
    }
    NumItems++;
}
#endif

INCLUDE_ASM("util/menu", remItem__5cMenui);
#ifdef SKIP_ASM
void cMenu::remItem(int index)
{
    ASSERT(index >= 0 && index < NumItems);
    for (int i = index; i < NumItems - 1; i++) {
        Items[i] = Items[i + 1];
    }
    NumItems--;

    if (index < FocusItem) {
        FocusItem--;
    }
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }
    if (index == FocusItem) {
        checkFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", remAllItems__5cMenu);
#ifdef SKIP_ASM
void cMenu::remAllItems()
{
    FocusItem = 0;
    NumItems = 0;
}
#endif

INCLUDE_ASM("util/menu", setFocus__5cMenui);
#ifdef SKIP_ASM
void cMenu::setFocus(int item)
{
    if (item < 0) {
        item += NumItems;
    }
    ASSERT(item >= 0 && item < NumItems);
    if (item != FocusItem) {
        Items[FocusItem]->loseFocus();
        FocusItem = item;
        Items[item]->gainFocus(MIGF_FromOutside);
        checkFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", getFocus__5cMenu);
#ifdef SKIP_ASM
int cMenu::getFocus()
{
    checkFocus();
    return FocusItem;
}
#endif

INCLUDE_ASM("util/menu", getFocusItem__5cMenu);
#ifdef SKIP_ASM
cMenuItem* cMenu::getFocusItem()
{
    return Items[getFocus()];
}
#endif

INCLUDE_ASM("util/menu", onGainFocus__5cMenuP8cMenuSys);
#ifdef SKIP_ASM
void cMenu::onGainFocus(cMenuSys* menuSys)
{
    ASSERT(FocusItem < NumItems);
    MenuSys = menuSys;
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }
    Items[FocusItem]->gainFocus(MIGF_FromOutside);
    checkFocus();
}
#endif

INCLUDE_ASM("util/menu", onLoseFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::onLoseFocus()
{
    Items[FocusItem]->loseFocus();
    ASSERT(MenuSys);
    MenuSys = 0;
}
#endif

INCLUDE_ASM("util/menu", __8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::cMenuSys()
{
    MenuDepth = 0;
    init();
}
#endif

INCLUDE_ASM("util/menu", _$_8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::~cMenuSys()
{
}
#endif

INCLUDE_ASM("util/menu", init__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::init()
{
    Key = kMenuKeyNull;
    Font = 0;
    Active = 0;
    MenuDepth = 0;
}
#endif

INCLUDE_ASM("util/menu", isActive__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::isActive()
{
    return (MenuDepth != 0) & (Active != 0);
}
#endif

INCLUDE_ASM("util/menu", activate__8cMenuSysi);
#ifdef SKIP_ASM
void cMenuSys::activate(int active)
{
    Active = active;
}
#endif

INCLUDE_ASM("util/menu", input__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::input()
{
    int key = D_00285290.func_00182690(0);
    Key = static_cast<tMenuKeys>(key);
    if (D_00285308[0] == 1) {
        if (key == kMenuKeySelect || key == 100) {
            Key = kMenuKeyBack;
        }
        if (Key == 99) {
            Key = kMenuKeySelect;
        }
    } else {
        if (key == 100) {
            Key = kMenuKeySelect;
        }
        if (Key == 98) {
            Key = kMenuKeyBack;
        }
    }
    if (MenuDepth != 0) {
        switch (MenuStack[MenuDepth - 1]->input()) {
        case 1:
            popMenu();
            break;
        case 2:
            while (MenuDepth != 0) {
                popMenu();
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("util/menu", getKey__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::getKey()
{
    return Key;
}
#endif

INCLUDE_ASM("util/menu", func_0018E9A0__8cMenuSysi);
#ifdef SKIP_ASM
bool cMenuSys::func_0018E9A0(int key)
{
    return D_00285290.GetPad(ActivePad)->Unknown28 == key;
}
#endif

INCLUDE_ASM("util/menu", func_0018E9E0__8cMenuSysi);
#ifdef SKIP_ASM
int cMenuSys::func_0018E9E0(int mask)
{
    return D_00285290.GetPad(ActivePad)->Unknown0C & mask;
}
#endif

INCLUDE_ASM("util/menu", setActivePad__8cMenuSysi);
#ifdef SKIP_ASM
void cMenuSys::setActivePad(int pad)
{
    ActivePad = pad;
}
#endif

INCLUDE_ASM("util/menu", func_0018EA20__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::func_0018EA20()
{
    return ActivePad;
}
#endif

INCLUDE_ASM("util/menu", render__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::render()
{
    ASSERT(MenuDepth);
    MenuStack[MenuDepth - 1]->render();
}
#endif

INCLUDE_ASM("util/menu", pushMenu__8cMenuSysP5cMenu);
#ifdef SKIP_ASM
void cMenuSys::pushMenu(cMenu* menu)
{
    if (MenuDepth != 0) {
        MenuStack[MenuDepth - 1]->onLoseFocus();
    }
    ASSERT(MenuDepth < 10);
    MenuStack[MenuDepth++] = menu;
    menu->onGainFocus(this);
    activate(1);
}
#endif

INCLUDE_ASM("util/menu", popMenu__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::popMenu()
{
    ASSERT(MenuDepth);
    MenuDepth--;
    MenuStack[MenuDepth]->onLoseFocus();
    if (MenuDepth != 0) {
        MenuStack[MenuDepth - 1]->onGainFocus(this);
    }
    if (MenuDepth == 0) {
        activate(0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cBoolMenuItemiPbPCcT3T3);
#ifdef SKIP_ASM
cBoolMenuItem::cBoolMenuItem(int id, bool* flag, const char* cap, const char* on, const char* off) : cMenuItem(id)
{
    Caption = cap;
    OnText = on;
    OffText = off;
    Flag = flag;
}
#endif

INCLUDE_ASM("util/menu", input__13cBoolMenuItem);
#ifdef SKIP_ASM
// Left/right (when there are on/off texts) or enter toggles the flag.
tMIR cBoolMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (isLocked() || ret != MIR_Null) {
        return ret;
    }

    if ((OnText && OffText && (getKey() == kMenuKeyLeft || getKey() == kMenuKeyRight)) || getKey() == kMenuKeySelect) {
        *Flag = !*Flag;
        Menu->onChange(this);
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cBoolMenuItem);
#ifdef SKIP_ASM
// With on/off texts the item is as wide as the wider of the two; otherwise it is just the caption.
tRect cBoolMenuItem::preRender()
{
    if (OnText && OffText) {
        tRect on;
        tRect off;
        on = textPreRender(Caption, 0, OnText);
        off = textPreRender(Caption, 0, OffText);
        return on.W > off.W ? on : off;
    }
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__13cBoolMenuItemG5tRect);
#ifdef SKIP_ASM
void cBoolMenuItem::render(tRect rect)
{
    if (OnText && OffText) {
        textRender(rect, Caption, 0, *Flag ? OnText : OffText);
    } else {
        textRender(rect, 0, Caption, 0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItem);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem() : cMenuItem(-1)
{
    Caption = 0;
    Enum = 0;
    NumTags = 0;
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItemi);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Enum = 0;
    NumTags = 0;
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItemiPiPCciPC11tCFMEnumTag);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem(int id, int* value, const char* caption, int numTags, const tCFMEnumTag* tags)
    : cMenuItem(id)
{
    Caption = caption;
    Enum = value;
    NumTags = numTags;
    Tags = tags;
}
#endif

INCLUDE_ASM("util/menu", setEnumTagsNullTerm__13cEnumMenuItemPC11tCFMEnumTag);
#ifdef SKIP_ASM
// Uses a tag list that ends with a null Text, counting the entries.
void cEnumMenuItem::setEnumTagsNullTerm(const tCFMEnumTag* tags)
{
    Tags = tags;
    NumTags = 0;
    while (tags[NumTags].Text) {
        NumTags++;
    }
}
#endif

INCLUDE_ASM("util/menu", input__13cEnumMenuItem);
#ifdef SKIP_ASM
// Enter runs the menu command; left/up and right/down cycle through the tags. A value that is not in the list
// jumps to the first or last tag.
tMIR cEnumMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (isLocked() || ret != MIR_Null) {
        return ret;
    }

    if (getKey() == kMenuKeySelect) {
        ret = Menu->onCommand(this, 0);
    } else {
        int i = 0;
        while (true) {
            if (i == NumTags) {
                if (getKey() == kMenuKeyLeft || getKey() == kMenuKeyUp) {
                    *Enum = Tags[0].Value;
                    Menu->onChange(this);
                } else if (getKey() == kMenuKeyRight || getKey() == kMenuKeyDown) {
                    *Enum = Tags[NumTags - 1].Value;
                    Menu->onChange(this);
                }
                break;
            } else if (*Enum == Tags[i].Value) {
                if (getKey() == kMenuKeyLeft || getKey() == kMenuKeyUp) {
                    *Enum = Tags[(i + NumTags - 1) % NumTags].Value;
                    Menu->onChange(this);
                } else if (getKey() == kMenuKeyRight || getKey() == kMenuKeyDown) {
                    *Enum = Tags[(i + 1) % NumTags].Value;
                    Menu->onChange(this);
                }
                break;
            }
            i++;
        }
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cEnumMenuItem);
#ifdef SKIP_ASM
// As wide as the widest tag text (or the invalid-value text).
tRect cEnumMenuItem::preRender()
{
    tRect widest;
    widest = textPreRender(Caption, 0, "-- Invalid --");

    for (int i = 0; i < NumTags; i++) {
        tRect rect = textPreRender(Caption, 0, Tags[i].Text);
        if (rect.W > widest.W) {
            widest = rect;
        }
    }
    return widest;
}
#endif

INCLUDE_ASM("util/menu", render__13cEnumMenuItemG5tRect);
#ifdef SKIP_ASM
// Shows the caption and the text of the tag matching the current value.
void cEnumMenuItem::render(tRect rect)
{
    int i = 0;
    for (;;) {
        if (i == NumTags) {
            textRender(rect, Caption, 0, "-- Invalid --");
            break;
        }
        if (*Enum == Tags[i].Value) {
            textRender(rect, Caption, 0, Tags[i].Text);
            return;
        }
        i++;
    }
}
#endif

INCLUDE_ASM("util/menu", __12cSubMenuItemP5cMenuPCc);
#ifdef SKIP_ASM
cSubMenuItem::cSubMenuItem(cMenu* sub, const char* caption) : cMenuItem(-1)
{
    Caption = caption;
    Sub = sub;
}
#endif

INCLUDE_ASM("util/menu", input__12cSubMenuItem);
#ifdef SKIP_ASM
tMIR cSubMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (!isLocked() && result == MIR_Null && getKey() == kMenuKeySelect) {
        Menu->MenuSys->pushMenu(Sub);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cSubMenuItem);
#ifdef SKIP_ASM
tRect cSubMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__12cSubMenuItemG5tRect);
#ifdef SKIP_ASM
void cSubMenuItem::render(tRect rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __12cPopMenuItemPCc);
#ifdef SKIP_ASM
cPopMenuItem::cPopMenuItem(const char* cap) : cMenuItem(-1)
{
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", input__12cPopMenuItem);
#ifdef SKIP_ASM
tMIR cPopMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (!isLocked() && ret == MIR_Null && getKey() == kMenuKeySelect) {
        Menu->MenuSys->popMenu();
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cPopMenuItem);
#ifdef SKIP_ASM
tRect cPopMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__12cPopMenuItemG5tRect);
#ifdef SKIP_ASM
void cPopMenuItem::render(tRect rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItem);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem() : cMenuItem(-1)
{
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItemi);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Arg = 0;
    Data = 0;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItemiPCci);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem(int id, const char* cap, int arg) : cMenuItem(id)
{
    Caption = cap;
    Arg = arg;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", init__16cCommandMenuItemPCci);
#ifdef SKIP_ASM
void cCommandMenuItem::init(const char* caption, int arg)
{
    Caption = caption;
    Arg = arg;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", input__16cCommandMenuItem);
#ifdef SKIP_ASM
tMIR cCommandMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (!isLocked() && ret == MIR_Null && getKey() == kMenuKeySelect) {
        ret = Menu->onCommand(this, Arg);
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__16cCommandMenuItem);
#ifdef SKIP_ASM
tRect cCommandMenuItem::preRender()
{
    if (State) {
        return textPreRender(Caption, 0, State);
    }
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__16cCommandMenuItemG5tRect);
#ifdef SKIP_ASM
void cCommandMenuItem::render(tRect rect)
{
    if (State) {
        textRender(rect, Caption, 0, State);
    } else {
        textRender(rect, 0, Caption, 0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cNullMenuItemPCc);
#ifdef SKIP_ASM
cNullMenuItem::cNullMenuItem(const char* cap) : cMenuItem(-1)
{
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__13cNullMenuItem);
#ifdef SKIP_ASM
int cNullMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cNullMenuItem);
#ifdef SKIP_ASM
tRect cNullMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__13cNullMenuItemG5tRect);
#ifdef SKIP_ASM
void cNullMenuItem::render(tRect rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __14cSpaceMenuItemi);
#ifdef SKIP_ASM
cSpaceMenuItem::cSpaceMenuItem(int space) : cMenuItem(-1)
{
    Space = space;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__14cSpaceMenuItem);
#ifdef SKIP_ASM
int cSpaceMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cSpaceMenuItem);
#ifdef SKIP_ASM
tRect cSpaceMenuItem::preRender()
{
    tRect t;
    t.X = t.Y = t.W = 0;
    t.H = Space;
    return t;
}
#endif

INCLUDE_ASM("util/menu", render__14cSpaceMenuItemG5tRect);
#ifdef SKIP_ASM
void cSpaceMenuItem::render(tRect rect)
{
}
#endif

INCLUDE_ASM("util/menu", __12cIntMenuItemi);
#ifdef SKIP_ASM
cIntMenuItem::cIntMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Value = 0;
    Min = 0;
    Max = 0;
    AccelDir = 0;
    AccelCount = 0;
    Mirror = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", __12cIntMenuItemiPiiiPCc);
#ifdef SKIP_ASM
cIntMenuItem::cIntMenuItem(int id, int* value, int mini, int maxi, const char* cap) : cMenuItem(id)
{
    Caption = cap;
    Value = value;
    Min = mini;
    Max = maxi;
    AccelDir = 0;
    AccelCount = 0;
    Mirror = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", setMinMax__12cIntMenuItemii);
#ifdef SKIP_ASM
// Changes the range and clamps the current value into it.
void cIntMenuItem::setMinMax(int min, int max)
{
    Min = min;
    Max = max;

    if (Value) {
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
    }
}
#endif

INCLUDE_ASM("util/menu", input__12cIntMenuItem);
#ifdef SKIP_ASM
// Left/right on the d-pad changes the value; holding it accelerates. The fractional part is kept between
// frames in Fraction.
tMIR cIntMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    int dir;
    if (func_0018DDA0(8)) {
        dir = -1;
    } else {
        dir = func_0018DDA0(4) != 0;
    }

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        Fraction = 1.0f;
        AccelDir = dir;
    }

    if (dir != 0) {
        float delta = 0.1f;
        delta *= AccelCount * AccelCount / 288;
        float f = Fraction + delta;
        int step = static_cast<int>(f);
        *Value += dir * step;
        Fraction = f - static_cast<float>(step);
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
        if (Mirror) {
            *Mirror = *Value;
        }
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cIntMenuItem);
#ifdef SKIP_ASM
tRect cIntMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-99999999");
}
#endif

INCLUDE_ASM("util/menu", render__12cIntMenuItemG5tRect);
#ifdef SKIP_ASM
void cIntMenuItem::render(tRect rect)
{
    char text[100];

    func_0023E498(text, "%d", *Value);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __14cFloatMenuItemiPfffPCc);
#ifdef SKIP_ASM
cFloatMenuItem::cFloatMenuItem(int id, float* value, float minf, float maxf, const char* cap) : cMenuItem(id)
{
    Caption = cap;
    Value = value;
    Min = minf;
    Max = maxf;
    ValueScale = 1.0f;
    AccelDir = 0.0f;
    AccelCount = 0.0f;
    Mirror = 0;
    ValueOffset = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", input__14cFloatMenuItem);
#ifdef SKIP_ASM
// Left/right on the d-pad changes the value by a fraction of the Min..Max range, accelerating while held.
tMIR cFloatMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float dir = func_0018DDA0(8) ? -1.0f : func_0018DDA0(4) ? 1.0f : 0.0f;

    if (dir == AccelDir) {
        AccelCount = AccelCount + 1.0f;
    } else {
        AccelCount = 0.0f;
        AccelDir = dir;
    }

    if (dir != 0.0f) {
        float accel = AccelCount * AccelCount * 50.0f / 60.0f * 50.0f / 60.0f / 200.0f;
        float step = 0.00005f;
        if (!(accel < 1.0f)) {
            step = accel * step;
        }
        *Value += dir * (Max - Min) * step;
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
        if (Mirror) {
            *Mirror = *Value;
        }
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cFloatMenuItem);
#ifdef SKIP_ASM
tRect cFloatMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-9999999999.999");
}
#endif

INCLUDE_ASM("util/menu", render__14cFloatMenuItemG5tRect);
#ifdef SKIP_ASM
void cFloatMenuItem::render(tRect rect)
{
    char text[100];

    func_0025B630(text, "%.4f", *Value * ValueScale + ValueOffset);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __14cAngleMenuItemiPfffPCc);
#ifdef SKIP_ASM
cAngleMenuItem::cAngleMenuItem(int id, float* value, float min, float max, const char* caption) : cMenuItem(id)
{
    Caption = caption;
    Value = value;
    Min = min;
    Max = max;
    ValueScale = 1.0f;
    AccelDir = 0.0f;
    AccelCount = 0.0f;
    Mirror = 0;
    ValueOffset = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", input__14cAngleMenuItem);
#ifdef SKIP_ASM
// Left/right on the d-pad changes the value by a fraction of the Min..Max range, accelerating while held.
tMIR cAngleMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float dir = func_0018DDA0(8) ? -1.0f : func_0018DDA0(4) ? 1.0f : 0.0f;

    if (dir == AccelDir) {
        AccelCount = AccelCount + 1.0f;
    } else {
        AccelCount = 0.0f;
        AccelDir = dir;
    }

    if (dir != 0.0f) {
        float accel = AccelCount * AccelCount * 50.0f / 60.0f * 50.0f / 60.0f / 200.0f;
        float step = 0.00005f;
        if (!(accel < 1.0f)) {
            step = accel * step;
        }
        *Value += dir * (Max - Min) * step;
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
        if (Mirror) {
            *Mirror = *Value;
        }
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cAngleMenuItem);
#ifdef SKIP_ASM
tRect cAngleMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-9999999999.999");
}
#endif

INCLUDE_ASM("util/menu", render__14cAngleMenuItemG5tRect);
#ifdef SKIP_ASM
// Shows the angle in degrees.
void cAngleMenuItem::render(tRect rect)
{
    char text[100];

    func_0025B630(text, "%3.2f", *Value * (180.0f / EA::Math::kPi));
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __15cStringMenuItemi);
#ifdef SKIP_ASM
cStringMenuItem::cStringMenuItem(int id) : cMenuItem(id)
{
}
#endif

INCLUDE_ASM("util/menu", __15cStringMenuItemiPCcPci);
#ifdef SKIP_ASM
cStringMenuItem::cStringMenuItem(int id, const char* caption, char* text, int size) : cMenuItem(id)
{
    init(caption, text, size);
}
#endif

INCLUDE_ASM("util/menu", init__15cStringMenuItemPCcPci);
#ifdef SKIP_ASM
void cStringMenuItem::init(const char* caption, char* text, int size)
{
    Caption = caption;
    Text = text;
    Size = size;
    Unknown1C = 0;
}
#endif

INCLUDE_ASM("util/menu", input__15cStringMenuItem);
#ifdef SKIP_ASM
// Whether the item accepts the character (the SSX 3 decomp's cTextMenuItem_validChar is this test).
inline bool isValidChar(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

// Descriptive name: the next valid character in the direction step.
inline char stepChar(char c, int step)
{
    do {
        c += step;
    } while (!isValidChar(c));
    return c;
}

// 96.2%, see doc/problematic_functions.md
// Left and right move the cursor (right also adds a character at the end); four other keys step the character
// under it, insert one and delete one.
tMIR cStringMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    switch (getKey()) {
    case kMenuKeyLeft:
        if (Unknown1C != 0) {
            Unknown1C--;
        }
        break;
    case kMenuKeyRight: {
        int length = func_0025BCF8(Text);
        if (Unknown1C < length - 1) {
            Unknown1C++;
        } else if (length < Size - 1) {
            Unknown1C = length;
            Text[length] = stepChar(0, 1);
            Text[length + 1] = 0;
            Menu->onChange(this);
        }
        break;
    }
    case 0x63:
        Text[Unknown1C] = stepChar(Text[Unknown1C], 1);
        Menu->onChange(this);
        break;
    case kMenuKeySelect:
        Text[Unknown1C] = stepChar(Text[Unknown1C], -1);
        Menu->onChange(this);
        break;
    case 0x61: {
        int length = func_0025BCF8(Text);
        if (length < Size - 1) {
            Text[length + 1] = 0;
            while (Unknown1C < length--) {
                Text[length + 1] = Text[length];
            }
            Text[Unknown1C] = stepChar(0, 1);
            Menu->onChange(this);
        }
        break;
    }
    case 0x41: {
        int i = Unknown1C;
        while ((Text[i] = Text[i + 1]) != 0) {
            i++;
        }
        if (Unknown1C >= i) {
            Unknown1C = i - 1;
        }
        Menu->onChange(this);
        break;
    }
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", __14cColorMenuItemP4tRGBi);
#ifdef SKIP_ASM
cColorMenuItem::cColorMenuItem(tRGB* color, int adjust) : cMenuItem(-1)
{
    Color = color;
    Adjust = adjust;
}
#endif

INCLUDE_ASM("util/menu", input__14cColorMenuItem);
#ifdef SKIP_ASM
// Left/right on the pad changes the selected channel (clamped to 0..1), accelerating while held.
tMIR cColorMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    int dir = func_0018DDA0(8) ? -1 : (func_0018DDA0(4) != 0);

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        AccelDir = dir;
    }

    if (dir != 0) {
        int accel = AccelCount * AccelCount / 288;
        float step = 0.1f / 256.0f;
        step *= (accel > 0 ? accel : 1);
        ASSERT(Adjust >= 0 && Adjust < 3);
        float value = (*Color)[Adjust];
        value += static_cast<float>(dir) * step;
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        (*Color)[Adjust] = value;
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", onCommand__19cExpandMenuItemMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cExpandMenuItemMenu::onCommand(cMenuItem* item, int command)
{
    return Item->onCommand(item, command);
}
#endif

INCLUDE_ASM("util/menu", onChange__19cExpandMenuItemMenuP9cMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItemMenu::onChange(cMenuItem* item)
{
    Item->onChange(item);
}
#endif

INCLUDE_ASM("util/menu", __15cExpandMenuItem);
#ifdef SKIP_ASM
cExpandMenuItem::cExpandMenuItem() : cMenuItem(-1), Title(0)
{
    ExpandMenu.Item = this;
}
#endif

INCLUDE_ASM("util/menu", __15cExpandMenuItemiP9cMenuItem);
#ifdef SKIP_ASM
cExpandMenuItem::cExpandMenuItem(int id, cMenuItem* title) : cMenuItem(id), Title(title)
{
    ExpandMenu.Item = this;
    if (Title) {
        addItem(Title, -1);
    }
}
#endif

INCLUDE_ASM("util/menu", addItem__15cExpandMenuItemP9cMenuItemi);
#ifdef SKIP_ASM
void cExpandMenuItem::addItem(cMenuItem* p, int pos)
{
    ExpandMenu.addItem(p, pos);
}
#endif

INCLUDE_ASM("util/menu", remItem__15cExpandMenuItemi);
#ifdef SKIP_ASM
void cExpandMenuItem::remItem(int index)
{
    ASSERT(ExpandMenu.Items[index] != Title);
    ExpandMenu.remItem(index);
}
#endif

INCLUDE_ASM("util/menu", remAllItems__15cExpandMenuItem);
#ifdef SKIP_ASM
// Removes the children, keeping the title line.
void cExpandMenuItem::remAllItems()
{
    ExpandMenu.remAllItems();
    if (Title) {
        addItem(Title, -1);
    }
}
#endif

INCLUDE_ASM("util/menu", setTitle__15cExpandMenuItemP9cMenuItem);
#ifdef SKIP_ASM
// Replaces the title line.
void cExpandMenuItem::setTitle(cMenuItem* title)
{
    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i] == Title) {
            ExpandMenu.remItem(i);
            break;
        }
    }
    Title = title;
    addItem(title, 0);
}
#endif

INCLUDE_ASM("util/menu", input__15cExpandMenuItem);
#ifdef SKIP_ASM
// Passes input to the focused item of the expanded list. Moving past either end of the list hands the
// move back to the parent menu (the focus inside the list stays where it was).
tMIR cExpandMenuItem::input()
{
    ASSERT(ExpandMenu.NumItems);
    ExpandMenu.checkFocus();
    int oldFocus = ExpandMenu.FocusItem;
    tMIR mir = ExpandMenu.Items[oldFocus]->input();

    if (isLocked()) {
        return mir;
    }

    switch (mir) {
    case MIR_NextItem:
        ExpandMenu.nextFocus();
        if (oldFocus < ExpandMenu.FocusItem) {
            return MIR_Null;
        }
        ExpandMenu.setFocus(oldFocus);
        return MIR_NextItem;

    case MIR_PrevItem:
        ExpandMenu.prevFocus();
        if (ExpandMenu.FocusItem < oldFocus) {
            return MIR_Null;
        }
        ExpandMenu.setFocus(oldFocus);
        return MIR_PrevItem;
    }
    return mir;
}
#endif

INCLUDE_ASM("util/menu", onCommand__15cExpandMenuItemP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cExpandMenuItem::onCommand(cMenuItem* item, int command)
{
    return Menu->onCommand(item, command);
}
#endif

INCLUDE_ASM("util/menu", onChange__15cExpandMenuItemP9cMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItem::onChange(cMenuItem* item)
{
    Menu->onChange(item);
}
#endif

INCLUDE_ASM("util/menu", preRender__15cExpandMenuItem);
#ifdef SKIP_ASM
// Measures the child items: the height adds up all of them while this item has the focus and only the title
// otherwise; the width is the widest, with the other children indented by 20.
tRect cExpandMenuItem::preRender()
{
    ASSERT(ExpandMenu.NumItems);
    tRect total;
    total.X = total.Y = total.W = total.H = 0;
    ExpandMenu.MenuSys = Menu->MenuSys;

    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i]->isActive()) {
            ItemRect[i] = ExpandMenu.Items[i]->preRender();
            if (this == Menu->getFocusItem() || ExpandMenu.Items[i] == Title) {
                total.H += ItemRect[i].H;
            }
            int width = ItemRect[i].W + 20;
            if (ExpandMenu.Items[i] == Title) {
                width = ItemRect[i].W;
            }
            if (total.W < width) {
                total.W = width;
            }
        } else {
            tRect none;
            none.X = 0;
            none.Y = 0;
            none.W = 0;
            none.H = 0;
            ItemRect[i] = none;
        }
    }
    return total;
}
#endif

INCLUDE_ASM("util/menu", render__15cExpandMenuItemG5tRect);
#ifdef SKIP_ASM
// Stacks the lines of the list: the title always, and all of them (indented) while the item has the focus.
void cExpandMenuItem::render(tRect rect)
{
    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i]->isActive()) {
            if (this == Menu->getFocusItem() || ExpandMenu.Items[i] == Title) {
                int indent = ExpandMenu.Items[i] == Title ? 0 : 20;
                ItemRect[i].X = rect.X + indent;
                ItemRect[i].Y = rect.Y;
                ItemRect[i].W = rect.W - indent;
                ExpandMenu.Items[i]->render(ItemRect[i]);
                rect.Y += ItemRect[i].H;
            }
        }
    }
}
#endif

INCLUDE_ASM("util/menu", gainFocus__15cExpandMenuItem12tMIGainFocus);
#ifdef SKIP_ASM
// Entering from above focuses the first item of the list, from below the last.
void cExpandMenuItem::gainFocus(tMIGainFocus whence)
{
    cMenuItem::gainFocus(whence);

    switch (whence) {
    case MIGF_FromAbove:
        ExpandMenu.setFocus(0);
        break;
    case MIGF_FromBelow:
        ExpandMenu.setFocus(-1);
        break;
    }
    ExpandMenu.onGainFocus(Menu->MenuSys);
}
#endif

INCLUDE_ASM("util/menu", loseFocus__15cExpandMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItem::loseFocus()
{
    cMenuItem::loseFocus();
    ExpandMenu.onLoseFocus();
}
#endif

INCLUDE_ASM("util/menu", __17cRGBTitleMenuItemPCcP4tRGB);
#ifdef SKIP_ASM
cRGBTitleMenuItem::cRGBTitleMenuItem(const char* cap, tRGB* c) : cMenuItem(-1)
{
    Color = c;
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__17cRGBTitleMenuItem);
#ifdef SKIP_ASM
int cRGBTitleMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", __12cRGBMenuItemiPCcP4tRGB);
#ifdef SKIP_ASM
cRGBMenuItem::cRGBMenuItem(int id, const char* caption, tRGB* color)
    : cExpandMenuItem(id, &Title), Color(color), Red(color, 0), Green(color, 1), Blue(color, 2),
      Title(caption, color)
{
    Unknown5AC = 0;
    addItem(&Red, -1);
    addItem(&Green, -1);
    addItem(&Blue, -1);
}
#endif

INCLUDE_ASM("util/menu", input__12cRGBMenuItem);
#ifdef SKIP_ASM
tMIR cRGBMenuItem::input()
{
    tMIR result = cExpandMenuItem::input();

    if (isLocked()) {
        return result;
    }
    if (Unknown5AC) {
        *Unknown5AC = *Color;
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", __10cErrorMenu);
#ifdef SKIP_ASM
cErrorMenu::cErrorMenu() : Error(0), Space(10), Ok(0)
{
    addItem(&Error, -1);
    addItem(&Space, -1);
    addItem(&Ok, -1);
}
#endif

INCLUDE_ASM("util/menu", __10cErrorMenuPCcT1);
#ifdef SKIP_ASM
cErrorMenu::cErrorMenu(const char* error, const char* ok) : Error(error), Space(30), Ok(ok)
{
    addItem(&Error, -1);
    addItem(&Space, -1);
    addItem(&Ok, -1);
}
#endif

INCLUDE_ASM("util/menu", preRender__5cMenu);
#ifdef SKIP_ASM
void cMenu::preRender()
{
    Unknown000 = D_00295E90.getDrawLayer();
    D_00295E90.func_0011ED18(0xC);
    D_00295E90.func_0011ED28(2, 2, 0.08f);
}
#endif

INCLUDE_ASM("util/menu", postRender__5cMenu);
#ifdef SKIP_ASM
void cMenu::postRender()
{
    D_00295E90.func_0011ED18(Unknown000);
    D_00295E90.func_0011ED28(1, 2, 0.08f);
}
#endif

INCLUDE_ASM("util/menu", drawBox__FG5tRectG4tRGBi);
#ifdef SKIP_ASM
// 98.5%: one instruction sits two places early (the address of the light colour, addiu a1,sp,0x10, before the last
// store of that colour instead of after it); everything else is the same.
// Fills the box and draws its edges, lighter at the top and left and darker at the bottom and right.
void drawBox(tRect rect, tRGB colour, int)
{
    D_00295E90.func_0011ED18(0xB);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(3);
    D_0028AD30.func_00193040(colour, 0.5f);
    D_0028AD30.func_00193018(rect);
    tRGB light(clampTo(0.0f, colour.R * 1.4f, 1.0f), clampTo(0.0f, colour.G * 1.4f, 1.0f),
               clampTo(0.0f, colour.B * 1.4f, 1.0f));
    D_0028AD30.func_00193040(light, 0.5f);
    D_0028AD30.func_0019FE18(rect.X + 0.5f, rect.Y + 0.5f, rect.X + rect.W - 0.5f, rect.Y + 0.5f);
    D_0028AD30.func_0019FE18(rect.X + 0.5f, rect.Y + 0.5f, rect.X + 0.5f, rect.Y + rect.H - 0.5f);
    tRGB dark(colour.R * 0.7f, colour.G * 0.7f, colour.B * 0.7f);
    D_0028AD30.func_00193040(dark, 0.5f);
    D_0028AD30.func_0019FE18(rect.X + 0.5f, rect.Y + rect.H - 0.5f, rect.X + rect.W - 0.5f, rect.Y + rect.H - 0.5f);
    D_0028AD30.func_0019FE18(rect.X + rect.W - 0.5f, rect.Y + 0.5f, rect.X + rect.W - 0.5f, rect.Y + rect.H - 0.5f);
    D_00295E90.func_0011ED18(0xC);
}
#endif

#ifdef SKIP_ASM
// The menu system instance and the menu's six colours, built by the unit's static initialiser.
cMenuSys D_0028ABE0;
static const tRGB D_002CC240 = tRGB(0.0f, 0.0f, 0.7699f);      // the box of the other items
static const tRGB D_002CC230 = tRGB(0.0f, 1.0f, 0.0f);         // the box of the focused item
static const tRGB D_002CC220 = tRGB(0.6273f, 0.6258f, 1.0f);   // the box of a locked item
static const tRGB D_002CC210 = tRGB(1.0f, 1.0f, 0.0f);         // the text of the other items
static const tRGB D_002CC200 = tRGB(0.0f, 0.0f, 0.0f);         // the text of the focused item
static const tRGB D_002CC1F0 = tRGB(0.0f, 0.0f, 0.0199f);      // the text of a locked item
#endif

INCLUDE_ASM("util/menu", renderUpArrow__5cMenuRC5tRect);
#ifdef SKIP_ASM
void cMenu::renderUpArrow(const tRect& rect)
{
    drawBox(rect, D_002CC230, 1);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(0);
    D_0028AD30.func_00168720(D_002CC210);
    D_0028AD30.func_0019FE18(rect.X + 4.0f, rect.Y + rect.H - 4.0f, rect.X + rect.W * 0.5f, rect.Y + 4.0f);
    D_0028AD30.func_0019FE18(rect.X + rect.W * 0.5f, rect.Y + 4.0f, rect.X + rect.W - 4.0f, rect.Y + rect.H - 4.0f);
    D_0028AD30.func_0019FE18(rect.X + 4.0f, rect.Y + rect.H - 5.0f, rect.X + rect.W * 0.5f, rect.Y + 3.0f);
    D_0028AD30.func_0019FE18(rect.X + rect.W * 0.5f, rect.Y + 3.0f, rect.X + rect.W - 4.0f, rect.Y + rect.H - 5.0f);
}
#endif

INCLUDE_ASM("util/menu", renderDownArrow__5cMenuRC5tRect);
#ifdef SKIP_ASM
void cMenu::renderDownArrow(const tRect& rect)
{
    drawBox(rect, D_002CC230, 1);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(0);
    D_0028AD30.func_00168720(D_002CC210);
    D_0028AD30.func_0019FE18(rect.X + 4.0f, rect.Y + 4.0f, rect.X + rect.W * 0.5f, rect.Y + rect.H - 4.0f);
    D_0028AD30.func_0019FE18(rect.X + rect.W * 0.5f, rect.Y + rect.H - 4.0f, rect.X + rect.W - 4.0f, rect.Y + 4.0f);
    D_0028AD30.func_0019FE18(rect.X + 4.0f, rect.Y + 5.0f, rect.X + rect.W * 0.5f, rect.Y + rect.H - 3.0f);
    D_0028AD30.func_0019FE18(rect.X + rect.W * 0.5f, rect.Y + rect.H - 3.0f, rect.X + rect.W - 4.0f, rect.Y + 5.0f);
}
#endif

INCLUDE_ASM("util/menu", textPreRender__9cMenuItemPCcT1T1);
#ifdef SKIP_ASM
tRect cMenuItem::textPreRender(const char* caption, const char* value, const char* widest)
{
    tRect rect;

    rect.X = rect.Y = 0;
    if (caption && value && widest) {
        rect.W = TEXT_WIDTH(value) + MAX(TEXT_WIDTH(caption), TEXT_WIDTH(widest)) * 2 + 0x28;
        rect.H = fontHeight(this);
    } else {
        int width = textWidthOrZero(this, caption);
        if (value) {
            width += TEXT_WIDTH(value);
        }
        if (widest) {
            width += TEXT_WIDTH(widest);
        }
        rect.W = width;
        rect.H = fontHeight(this);
        if ((caption && (value || widest)) || (value && widest)) {
            rect.W += 0x14;
        }
    }
    rect.H += 4;
    rect.W = (rect.W >? 200) + 0x14;
    return rect;
}
#endif

INCLUDE_ASM("util/menu", textRender__9cMenuItemG5tRectPCcT2T2G4tRGBT5);
#ifdef SKIP_ASM
void cMenuItem::textRender(tRect rect, const char* caption, const char* value, const char* widest, tRGB boxColour,
                           tRGB textColour)
{
    drawBox(rect, boxColour, 1);
    D_0028AD30.func_00168720(textColour);
    if (caption) {
        getFont()->text(rect.X + 10, rect.Y + 1, caption);
    }
    if (value) {
        int width = TEXT_WIDTH(value);
        getFont()->text(rect.X + (rect.W - width) / 2, rect.Y + 1, value);
    }
    if (widest) {
        int width = TEXT_WIDTH(widest);
        getFont()->text(rect.X + (rect.W - width) - 10, rect.Y + 1, widest);
    }
}
#endif

INCLUDE_ASM("util/menu", textRender__9cMenuItemG5tRectPCcT2T2);
#ifdef SKIP_ASM
void cMenuItem::textRender(tRect rect, const char* caption, const char* value, const char* widest)
{
    bool focused = this == Menu->getFocusItem();

    if (isLocked()) {
        textRender(rect, caption, value, widest, D_002CC220, D_002CC1F0);
    } else {
        textRender(rect, caption, value, widest, focused ? D_002CC230 : D_002CC240, focused ? D_002CC200 : D_002CC210);
    }
}
#endif

INCLUDE_ASM("util/menu", preRender__15cStringMenuItem);
#ifdef SKIP_ASM
tRect cStringMenuItem::preRender()
{
    tRect rect;

    rect.X = rect.Y = 0;
    rect.W = TEXT_WIDTH(Caption) + 0x14;
    rect.W += TEXT_WIDTH("BoogldyDoBoogldyDi");
    rect.H = fontHeight(this);
    rect.H += 4;
    rect.W = (rect.W >? 200) + 0x14;
    return rect;
}
#endif

INCLUDE_ASM("util/menu", render__15cStringMenuItemG5tRect);
#ifdef SKIP_ASM
// The caption, the text at the right edge and, in the focused item, a cursor under the current character.
void cStringMenuItem::render(tRect rect)
{
    bool focused = this == Menu->getFocusItem();

    drawBox(rect, focused ? D_002CC230 : D_002CC240, 1);
    tRGB textColour = focused ? D_002CC200 : D_002CC210;
    D_0028AD30.func_00168720(textColour);
    getFont()->text(rect.X + 10, rect.Y + 1, Caption);
    int width = TEXT_WIDTH(Text);
    getFont()->text(rect.X + (rect.W - width) - 10, rect.Y + 1, Text);

    char saved = Text[Unknown1C];
    Text[Unknown1C] = 0;
    int left = TEXT_WIDTH(Text);
    Text[Unknown1C] = saved;
    saved = Text[Unknown1C + 1];
    Text[Unknown1C + 1] = 0;
    int right = left + 2 >? TEXT_WIDTH(Text);
    Text[Unknown1C + 1] = saved;
    if (focused) {
        D_0028AD30.func_0019FE18(static_cast<float>(rect.X) + (rect.W - width + left) - 10.0f, rect.Y + 5.0f,
                                 static_cast<float>(rect.X) + (rect.W - width + right) - 10.0f, rect.Y + 5.0f);
        D_0028AD30.func_0019FE18(static_cast<float>(rect.X) + (rect.W - width + left) - 10.0f, rect.Y + 6.0f,
                                 static_cast<float>(rect.X) + (rect.W - width + right) - 10.0f, rect.Y + 6.0f);
    }
}
#endif

INCLUDE_ASM("util/menu", preRender__14cColorMenuItem);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
tRect cColorMenuItem::preRender()
{
    tRect rect;

    rect.X = rect.Y = 0;
    rect.H = fontHeight(this) + 4;
    rect.W = MAX(MAX(TEXT_WIDTH(D_002B4B38[0]), TEXT_WIDTH(D_002B4B38[1])), TEXT_WIDTH(D_002B4B38[2]));
    rect.W = rect.W + TEXT_WIDTH("999") + 0xF2;
    return rect;
}
#endif

INCLUDE_ASM("util/menu", render__14cColorMenuItemG5tRect);
#ifdef SKIP_ASM
// The channel's name and value, then a bar that runs through the channel's range with a marker at the value.
// 99.5%: the two registers that walk from the item to its font (Menu, MenuSys) are swapped at the second
// getFont(); everything else is the same.
void cColorMenuItem::render(tRect rect)
{
    drawBox(rect, this == Menu->getFocusItem() ? D_002CC230 : D_002CC240, 1);
    int barX = rect.X + rect.W - 0xC0;
    int valueX = barX - 0x14;
    tRGB textColour = this == Menu->getFocusItem() ? D_002CC200 : D_002CC210;
    D_0028AD30.func_00168720(textColour);
    getFont()->text(rect.X + 10, rect.Y + 1, D_002B4B38[Adjust]);
    char text[16];
    func_0023E498(text, "%d", static_cast<int>((*Color)[Adjust] * 255.99f));
    cFont* font = getFont();
    ASSERT(font);
    font->text(valueX - font->textExtent(text, 0, 1.0f), rect.Y + 1, text);

    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(0);
    tRect bar(barX, rect.Y + rect.H - 13, 0xB6, 11);
    tRGB from = *Color;
    tRGB to = *Color;
    from[Adjust] = 0.0f;
    to[Adjust] = 1.0f;
    tARGB left(1.0f, from.R, from.G, from.B);
    tARGB right(1.0f, to.R, to.G, to.B);
    D_0028AD30.func_0019F868(bar.X, bar.Y, bar.W, bar.H, left, right, right, left);
    float marker = static_cast<int>(bar.X + bar.W * (*Color)[Adjust]);
    D_0028AD30.func_0019FE18(marker, bar.Y - 2.0f, marker - 5.0f, bar.Y - 7.0f);
    D_0028AD30.func_0019FE18(marker, bar.Y - 2.0f, marker + 5.0f, bar.Y - 7.0f);
}
#endif

INCLUDE_ASM("util/menu", preRender__17cRGBTitleMenuItem);
#ifdef SKIP_ASM
// The caption plus room for the colour swatch: 53 wider and at least 27 high.
tRect cRGBTitleMenuItem::preRender()
{
    tRect r = textPreRender(Caption, 0, 0);
    r.W += 54;
    r.H = r.H >? 27;
    return r;
}
#endif

INCLUDE_ASM("util/menu", render__17cRGBTitleMenuItemG5tRect);
#ifdef SKIP_ASM
// The caption and a swatch of the colour at the right edge.
void cRGBTitleMenuItem::render(tRect rect)
{
    textRender(rect, Caption, 0, 0);
    D_0028AD30.func_00168720(*Color);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(0);
    D_0028AD30.func_00193018(tRect(rect.X + rect.W - 0x21, rect.Y + 4, 0x17, 0x17));
}
#endif

INCLUDE_ASM("util/menu", _GLOBAL_$D$_$_9cMenuItem);


INCLUDE_ASM("util/menu", _GLOBAL_$I$_$_9cMenuItem);


INCLUDE_ASM("util/menu", func_00193018__14cUnknown337FE8RC5tRect);


INCLUDE_ASM("util/menu", func_00193040__14cUnknown337FE8G4tRGBf);


INCLUDE_ASM("util/menu", func_00193050__14cUnknown337FE8RC4tRGB);
#ifdef SKIP_ASM
// A copy of the function that sets the colour from a tRGB; nothing calls it.
void cUnknown337FE8::func_00193050(const tRGB& colour)
{
    func_00168A48(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("util/menu", func_00193060__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_00193060(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("util/menu", func_00193080__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00193080(int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("util/menu", func_00193090__14cUnknown295E90iif);
#ifdef SKIP_ASM
void cUnknown295E90::func_00193090(int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("util/menu", func_001930A0__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001930A0(int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("util/menu", _$_10cErrorMenu);


INCLUDE_ASM("util/menu", setCaption__12cRGBMenuItemPCc);


INCLUDE_ASM("util/menu", _$_12cRGBMenuItem);


INCLUDE_ASM("util/menu", setCaption__17cRGBTitleMenuItemPCc);


INCLUDE_ASM("util/menu", _$_17cRGBTitleMenuItem);


INCLUDE_ASM("util/menu", _$_15cExpandMenuItem);


INCLUDE_ASM("util/menu", _$_19cExpandMenuItemMenu);

INCLUDE_ASM("util/menu", _$_14cColorMenuItem);

INCLUDE_ASM("util/menu", _$_15cStringMenuItem);

INCLUDE_ASM("util/menu", setValueScale__14cAngleMenuItemff);

INCLUDE_ASM("util/menu", setCaption__14cAngleMenuItemPCc);

INCLUDE_ASM("util/menu", setMinMax__14cAngleMenuItemff);

INCLUDE_ASM("util/menu", setValue__14cAngleMenuItemPf);

INCLUDE_ASM("util/menu", _$_14cAngleMenuItem);

INCLUDE_ASM("util/menu", setValueScale__14cFloatMenuItemff);

INCLUDE_ASM("util/menu", setCaption__14cFloatMenuItemPCc);

INCLUDE_ASM("util/menu", setMinMax__14cFloatMenuItemff);

INCLUDE_ASM("util/menu", setValue__14cFloatMenuItemPf);

INCLUDE_ASM("util/menu", _$_14cFloatMenuItem);

INCLUDE_ASM("util/menu", setCaption__12cIntMenuItemPCc);

INCLUDE_ASM("util/menu", setValue__12cIntMenuItemPi);

INCLUDE_ASM("util/menu", _$_12cIntMenuItem);

INCLUDE_ASM("util/menu", _$_14cSpaceMenuItem);

INCLUDE_ASM("util/menu", setStateText__13cNullMenuItemPCc);

INCLUDE_ASM("util/menu", setCaption__13cNullMenuItemPCc);

INCLUDE_ASM("util/menu", _$_13cNullMenuItem);

INCLUDE_ASM("util/menu", setCaption__16cCommandMenuItemPCc);

INCLUDE_ASM("util/menu", setStateText__16cCommandMenuItemPCc);

INCLUDE_ASM("util/menu", _$_16cCommandMenuItem);

INCLUDE_ASM("util/menu", setCaption__12cPopMenuItemPCc);

INCLUDE_ASM("util/menu", _$_12cPopMenuItem);

INCLUDE_ASM("util/menu", setMenu__12cSubMenuItemP5cMenu);

INCLUDE_ASM("util/menu", _$_12cSubMenuItem);

INCLUDE_ASM("util/menu", setCaption__13cEnumMenuItemPCc);

INCLUDE_ASM("util/menu", setEnum__13cEnumMenuItemPi);

INCLUDE_ASM("util/menu", setEnumTags__13cEnumMenuItemiPC11tCFMEnumTag);

INCLUDE_ASM("util/menu", _$_13cEnumMenuItem);

INCLUDE_ASM("util/menu", setCaption__13cBoolMenuItemPCc);

INCLUDE_ASM("util/menu", setValue__13cBoolMenuItemPb);

INCLUDE_ASM("util/menu", _$_13cBoolMenuItem);

INCLUDE_ASM("util/menu", getFont__9cMenuItem);

INCLUDE_ASM("util/menu", getFont__5cMenu);

INCLUDE_ASM("util/menu", getID__9cMenuItem);

INCLUDE_ASM("util/menu", setID__9cMenuItemi);

INCLUDE_ASM("util/menu", func_00193330__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more: the block goes back to the pool it lies in.
void func_00193330(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        func_0023A998(block);
    }
}
#endif

INCLUDE_ASM("util/menu", func_00193398__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00193398(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

INCLUDE_ASM("util/menu", func_001933D8__14cUnknown337FE8fff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001933D8(float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = 1.0f;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif
