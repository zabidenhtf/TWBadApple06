/* (c) Mykyta Polishyk. See licence.txt in the root of the distribution for more information. */
/* If you are missing that file, acquire a complete release at teeworlds.com.                */
#ifndef GAME_SERVER_ENTITIES_SCREEN_H
#define GAME_SERVER_ENTITIES_SCREEN_H

#include <game/server/entity.h>

class CScreen : public CEntity
{
public:
	CScreen(CGameWorld *pGameWorld, vec2 StartPos);

    // Helper function
	void SetFrame(int Frame) { m_CurrentFrame = Frame; }

	virtual void Snap(int SnappingClient);
    bool m_ShowImage;

private:
	int m_CurrentFrame;
	vec2 m_StartPos;
};

#endif
