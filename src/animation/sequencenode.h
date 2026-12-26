#ifndef ANIMATION_SEQUENCENODE_H
#define ANIMATION_SEQUENCENODE_H

// A sequence or a list of them as a link of the ring they make (descriptive names): the functions at the end of
// animation/animblend, which are called on the object itself. The list ends in a sentinel held by its owner.
struct tSequenceNode {
    void resetNode(tSequenceNode* node);
    void removeNode(tSequenceNode* node);
    void removeAll();
    void func_001EAAE0();
    void func_001EAAE8();
    void insertBefore(tSequenceNode* node);
    void initList();
    tSequenceNode* getNode(int index);
    int getCount();
    void setPrev(tSequenceNode* node);
    void setNext(tSequenceNode* node);
    tSequenceNode* getPrev();
    tSequenceNode* getNext();
    void unlink();
    void linkBefore(tSequenceNode* node);
    char Unknown00[0x28];
    int IsPlaying;
    int Unknown2C;
    tSequenceNode* Next; // 0x30
    tSequenceNode* Prev; // 0x34
    char Unknown38[0x19C];
    char Sentinel[0x38]; // 0x1D4
    tSequenceNode* end() { return reinterpret_cast<tSequenceNode*>(Sentinel); }
};

#endif /* ANIMATION_SEQUENCENODE_H */
