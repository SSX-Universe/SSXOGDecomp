#ifndef OBJECT_INSTANCEID_H
#define OBJECT_INSTANCEID_H

// A world instance as the scripts and the course data name it (descriptive name): a section and an index in that
// section's instances, resolved with findCourseInstance. Copied whole, unaligned. Size 0x4.
struct tInstanceId {
    /* 0x0 */ unsigned short Section;
    /* 0x2 */ unsigned short Index;
};

#endif /* OBJECT_INSTANCEID_H */
