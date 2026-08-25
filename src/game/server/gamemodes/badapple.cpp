/* (c) Mykyta Polishyk. See licence.txt in the root of the distribution for more information. */
/* If you are missing that file, acquire a complete release at teeworlds.com.                */
#include <game/server/bad_apple_data.h>
#include <game/server/gamecontext.h>
#include <game/server/gamemodes/badapple.h>

CGameControllerBadApple::CGameControllerBadApple(class CGameContext *pGameServer)
: IGameController(pGameServer)
{
	m_pGameType = "Bad Apple";

	m_FrameTimer = 0;
	m_VideoFrame = 0;

	// Delay
	m_StartDelayTimer = 50 * 5;

	// Spawning screen
	m_pScreen = new CScreen(&GameServer()->m_World, vec2(2*32, 4*32));
}

void CGameControllerBadApple::Tick()
{
	IGameController::Tick();

    // While delay is not 0 we keeping frame 0
	if(m_StartDelayTimer > 0)
	{
		m_StartDelayTimer--;

        GameServer()->SendBroadcast("Wait 5 seconds", -1);

		if(m_pScreen)
		{
			m_pScreen->m_ShowImage = true;
			m_pScreen->SetFrame(0);
		}
		return;
	}
	if (m_StartDelayTimer == 0){
        GameServer()->SendBroadcast("", -1);
	}

	m_FrameTimer++;

	// Updating video frame
	if(m_FrameTimer >= 2)
	{
		m_FrameTimer = 0;
		m_VideoFrame++;

		// If video is over we start it again
		if(m_VideoFrame >= BAD_APPLE_FRAMES)
		{
			m_VideoFrame = 0;
		}

		// Giving new frame into screen
		if(m_pScreen)
		{
		    m_pScreen->m_ShowImage = false;
			m_pScreen->SetFrame(m_VideoFrame);
		    m_pScreen->m_ShowImage = true;
		}
	}
}
