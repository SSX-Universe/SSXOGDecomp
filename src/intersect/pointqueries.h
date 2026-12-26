#ifndef INTERSECT_POINTQUERIES_H
#define INTERSECT_POINTQUERIES_H

class cCourseData;
struct t4Vector;
struct tIntersectInfo;
extern "C" int findRailCrossing(cCourseData* table, const t4Vector& position, const t4Vector& direction,
                                tIntersectInfo* info);

#endif /* INTERSECT_POINTQUERIES_H */
