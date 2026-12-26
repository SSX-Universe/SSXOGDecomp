#ifndef RENDER_GRAPHICSINIT_H
#define RENDER_GRAPHICSINIT_H

class cGraphicsMan;
struct t4Vector;
extern "C" void initGraphics(cGraphicsMan* graphics);
extern "C" void purgeGraphics(cGraphicsMan* graphics);
void setViewFromAngles(cGraphicsMan* graphics, const t4Vector& position, float pitch, float yaw, float roll);

#endif /* RENDER_GRAPHICSINIT_H */
