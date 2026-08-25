/* (c) Mykyta Polishyk. See licence.txt in the root of the distribution for more information. */
/* If you are missing that file, acquire a complete release at teeworlds.com.                */
#include <game/generated/protocol.h>
#include <game/server/gamecontext.h>
#include "screen.h"
#include <game/server/bad_apple_data.h>

CScreen::CScreen(CGameWorld *pGameWorld, vec2 StartPos)
: CEntity(pGameWorld, CGameWorld::ENTTYPE_PICKUP)
{
	m_StartPos = StartPos;
	m_CurrentFrame = 0;
	m_ShowImage = true;
	GameWorld()->InsertEntity(this);
}

void CScreen::Snap(int SnappingClient)
{
	if(NetworkClipped(SnappingClient) || m_ShowImage == false)
		return;

	int FakeIDOffset = 0;

    // Sending every piece of screen
	for(int y = 0; y < 24; y++)
	{
		for(int x = 0; x < 32; x++)
		{
			bool IsWhite = BAD_APPLE_DATA[m_CurrentFrame][y][x];

			if(!IsWhite)
				continue;

			int PixelID = m_ID + FakeIDOffset;
			FakeIDOffset++;

			CNetObj_Pickup *pP = static_cast<CNetObj_Pickup *>(Server()->SnapNewItem(NETOBJTYPE_PICKUP, PixelID, sizeof(CNetObj_Pickup)));
			if(!pP)
				return;

			pP->m_X = (int)(m_StartPos.x + x * 32);
			pP->m_Y = (int)(m_StartPos.y + y * 32);
			pP->m_Type = POWERUP_HEALTH;
		}
	}
}
