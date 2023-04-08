#ifndef HUD_H
#define HUD_H
#include "camera.h"


class Hud : public Camera
{
public:
	Hud();
	void update();
	bool maximize = false;
};

#endif // HUD_H
