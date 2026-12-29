#ifndef _MOUSE_H
#define _MOUSE_H

typedef struct {
        int iPosX, iPosY;
        int iEvent;
		DWORD dwDownTime;
}CMouseInfo;

const int _MOUSE_NONE		=0;

#endif