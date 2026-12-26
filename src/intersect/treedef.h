#ifndef INTERSECT_TREEDEF_H
#define INTERSECT_TREEDEF_H

struct t3Vector;
struct t4Vector;
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param);
extern const t4Vector gSphTreeAlignAxis[8];

#endif /* INTERSECT_TREEDEF_H */
