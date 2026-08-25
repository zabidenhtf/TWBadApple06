/* (c) Mykyta Polishyk. See licence.txt in the root of the distribution for more information. */
/* If you are missing that file, acquire a complete release at teeworlds.com.                */
#ifndef GAME_SERVER_GAMEMODES_BAD_APPLE_H
#define GAME_SERVER_GAMEMODES_BAD_APPLE_H

#include <game/server/gamecontroller.h>
#include <game/server/entities/screen.h>

class CGameControllerBadApple : public IGameController
{
public:
	CGameControllerBadApple(class CGameContext *pGameServer);
	virtual void Tick();

private:
    CScreen *m_pScreen; // Screen pointer

    int m_FrameTimer;  // Frame change timer
    int m_VideoFrame;  // Current video frame
    int m_StartDelayTimer;
};

#endif
