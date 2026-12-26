#ifndef AI_TRICKINFO_H
#define AI_TRICKINFO_H

#pragma interface

// Shows how a trick is done: its buttons and directions; at 0x514 in cLessonMan (RTTI names). Both classes have size
// 0x28. From SSX Tricky, as are the functions' and members' descriptive names: only their places in the vtable are known here.
class cFont;
class cInput;

class cTrickInfo {
public:
    cTrickInfo()
    {
        Font = 0;
        Unknown04 = 0;
    }
    virtual ~cTrickInfo();
    virtual void func_001550E8();
    virtual void setTrick(cInput* input, int rider, int trick); // sets which trick is shown and measures its width
    virtual void drawIcon(float* x, int index, float y); // draws the picture of a button and moves x on
    virtual float getWidth(cInput* input);
    virtual void draw(cInput* input, float x, float y); // draws the trick, centred on x

    /* 0x00 */ cFont* Font; // descriptive name
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Rider;
    /* 0x0C */ int Trick;
    /* 0x10 */ float Width;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ float Scale;
    /* 0x24 */ // vtable pointer
};

class cGameTrickInfo : public cTrickInfo {
public:
    cGameTrickInfo();
    virtual ~cGameTrickInfo();
    virtual void drawIcon(float* x, int index, float y); // draws the picture of a button and moves x on
    virtual float getWidth(cInput* input);
    virtual void draw(cInput* input, float x, float y); // draws the trick, centred on x
};

#endif /* AI_TRICKINFO_H */
