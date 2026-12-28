////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_PATROLVIEW_CPP_
#define _TURNIPPATROL_PATROLVIEW_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    The functions of PatrolView.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Resources.h"
#include "PatrolView.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define CELL				PATROL_CELL_SIZE

#define COLOR_GRASS			RGB(108, 160, 74)
#define COLOR_GRASS_LIGHT	RGB(116, 170, 80)
#define COLOR_BLADE			RGB(92, 142, 62)
#define COLOR_STRAW			RGB(226, 186, 80)
#define COLOR_STRAW_LIGHT	RGB(246, 214, 118)
#define COLOR_STRAW_DARK	RGB(166, 126, 44)
#define COLOR_TWINE			RGB(122, 62, 38)
#define COLOR_SOIL			RGB(122, 86, 52)
#define COLOR_SOIL_DARK		RGB(78, 52, 32)
#define COLOR_LEAF			RGB(52, 122, 40)
#define COLOR_MOLE			RGB(74, 62, 70)
#define COLOR_MOLE_LIGHT	RGB(108, 94, 104)
#define COLOR_PINK			RGB(236, 144, 158)
#define COLOR_SKIN			RGB(240, 192, 152)
#define COLOR_HAT			RGB(208, 42, 38)
#define COLOR_COAT			RGB(44, 84, 168)

#define EXTRA_LIFE_SCORE	5000
#define DYING_TIME			1.2f
#define DONE_TIME			2.5f
#define WALK_TIME			0.09f		//For one cell, on the way to a click.
#define SLIDE_TIME			0.15f		//A mole is drawn on the way to its cell this long.

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

PatrolView::PatrolView(void)
{
	this->PushSound.LoadMemory(Resources::Push.Data(), Resources::Push.Size());
	this->TrapSound.LoadMemory(Resources::Trap.Data(), Resources::Trap.Size());
	this->TurnipSound.LoadMemory(Resources::Turnip.Data(), Resources::Turnip.Size());
	this->HurtSound.LoadMemory(Resources::Hurt.Data(), Resources::Hurt.Size());
	this->SquashSound.LoadMemory(Resources::Squash.Data(), Resources::Squash.Size());
	this->LevelSound.LoadMemory(Resources::Level.Data(), Resources::Level.Size());
	this->bSound = true;
	this->fTime = 0.0f;
	this->SetResolution(PATROL_VIEW_WIDTH, PATROL_VIEW_HEIGHT);
	this->NewGame(1, 0);
}

void PatrolView::NewGame(int iLevel, int iSkill)
{
	this->iSkill = iSkill;
	this->Rules.ClearScore();
	this->Rules.StartLevel(iLevel, iSkill);
	this->iLives = PATROL_LIVES;
	this->iNextLife = EXTRA_LIFE_SCORE;
	this->uState = PATROL_READY;
	this->fWait = 0.0f;
	this->fWalk = 0.0f;
	this->bWalking = false;
	this->Changed.Raise(this);
}

void PatrolView::Pause(void)
{
	if(this->uState == PATROL_PLAYING || this->uState == PATROL_PAUSED)
	{
		this->uState = (this->uState == PATROL_PLAYING) ? PATROL_PAUSED : PATROL_PLAYING;
		this->Changed.Raise(this);
	}
}

void PatrolView::Go(void)
{
	if(this->uState == PATROL_READY || this->uState == PATROL_PAUSED)
	{
		this->uState = PATROL_PLAYING;
		this->Changed.Raise(this);
	}
}

void PatrolView::Play(const SoundEffect *pSound)
{
	if(this->bSound)
	{
		pSound->Play();
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Playing.

//What a move or the time did: sounds, lives and the next state.
void PatrolView::Happened(uint uEvents)
{
	if(uEvents & PATROL_SQUASHED)
	{
		this->Play(&this->SquashSound);
	}
	else if(uEvents & PATROL_TRAPPED)
	{
		this->Play(&this->TrapSound);
	}
	else if(uEvents & PATROL_COLLECTED)
	{
		this->Play(&this->TurnipSound);
	}
	else if(uEvents & PATROL_PUSHED)
	{
		this->Play(&this->PushSound);
	}

	while(this->Rules.Score() >= this->iNextLife)
	{
		this->iNextLife += EXTRA_LIFE_SCORE;
		this->iLives++;
	}
	if(uEvents & PATROL_HURT)
	{
		this->iLives--;
		this->uState = PATROL_DYING;
		this->fWait = 0.0f;
		this->bWalking = false;
		this->Play(&this->HurtSound);
	}
	else if(uEvents & PATROL_CLEARED)
	{
		this->uState = PATROL_DONE;
		this->fWait = 0.0f;
		this->bWalking = false;
		this->Play(&this->LevelSound);
	}
	if(uEvents & ~(PATROL_MOVED | PATROL_PUSHED))
	{
		this->Changed.Raise(this);
	}
}

void PatrolView::Step(int iX, int iY)
{
	if(this->uState == PATROL_PLAYING)
	{
		this->Happened(this->Rules.Move(iX, iY));
	}
}

//Goes one cell towards the cell that was clicked, when the time for it has come.
void PatrolView::Walk(float fSeconds)
{
	this->fWalk -= fSeconds;
	if(!this->bWalking || this->fWalk > 0.0f || this->Rules.IsStuck())
	{
		return;
	}
	int iX;
	int iY;
	if(!this->Rules.FindStep(this->iWalkX, this->iWalkY, &iX, &iY))
	{
		this->bWalking = false;
		return;
	}
	this->fWalk = WALK_TIME;
	this->Step(iX, iY);
}

bool PatrolView::OnKeyDown(const KEYPRESS *pKey)
{
	if(pKey->uModifiers & (KEYMOD_CTRL | KEYMOD_ALT))
	{
		return GameView::OnKeyDown(pKey);
	}
	int iX = 0;
	int iY = 0;
	switch(pKey->uKey)
	{
		case KEY_ARROWLEFT:
		case KEY_A: iX = -1; break;
		case KEY_ARROWRIGHT:
		case KEY_D: iX = 1; break;
		case KEY_ARROWUP:
		case KEY_W: iY = -1; break;
		case KEY_ARROWDOWN:
		case KEY_S: iY = 1; break;
		case KEY_P: this->Pause(); return true;
		case KEY_SPACE:
			if(this->uState == PATROL_READY)
			{
				this->Go();
			}
			else{
				this->Pause();
			}
			return true;
		default: return GameView::OnKeyDown(pKey);
	}
	this->bWalking = false;
	this->Go();
	this->Step(iX, iY);
	return true;
}

//A click next to the gnome is a step, and pushes. Farther away, it walks there. Where there is no way, it takes one step
//	in that direction, so that the mouse can push from a distance too.
void PatrolView::OnMouseDown(const MOUSEEVENT *pMouse)
{
	GameView::OnMouseDown(pMouse);
	if(!(pMouse->uChanged & MOUSEBUTTON_LEFT))
	{
		return;
	}
	if(this->uState == PATROL_READY || this->uState == PATROL_PAUSED)
	{
		this->Go();
		return;
	}
	const int iX = GameMath::Floor((float)this->ToViewX(pMouse->iX) / CELL);
	const int iY = GameMath::Floor((float)this->ToViewY(pMouse->iY) / CELL);
	const int iFromX = iX - this->Rules.GnomeX();
	const int iFromY = iY - this->Rules.GnomeY();
	if(iX < 0 || iY < 0 || iX >= PATROL_COLUMNS || iY >= PATROL_ROWS || (!iFromX && !iFromY))
	{
		this->bWalking = false;
		return;
	}
	int iStepX;
	int iStepY;
	if(GameMath::Abs(iFromX) + GameMath::Abs(iFromY) > 1 && this->Rules.FindStep(iX, iY, &iStepX, &iStepY))
	{
		this->bWalking = true;
		this->iWalkX = iX;
		this->iWalkY = iY;
		this->fWalk = 0.0f;
		return;
	}
	this->bWalking = false;
	const bool bAcross = GameMath::Abs(iFromX) >= GameMath::Abs(iFromY);
	this->Step(bAcross ? ((iFromX > 0) ? 1 : -1) : 0, bAcross ? 0 : ((iFromY > 0) ? 1 : -1));
}

void PatrolView::OnUpdate(float fSeconds)
{
	this->fTime += fSeconds;
	if(this->uState == PATROL_DYING)
	{
		this->fWait += fSeconds;
		if(this->fWait > DYING_TIME)
		{
			if(this->iLives > 0)
			{
				this->Rules.Respawn();
				this->uState = PATROL_READY;
				this->Changed.Raise(this);
			}
			else{
				this->uState = PATROL_OVER;
				this->Changed.Raise(this);
				this->RenderNow(); //A dialog can be in front of it next.
				this->GameOver.Raise(this);
			}
		}
		return;
	}
	if(this->uState == PATROL_DONE)
	{
		this->fWait += fSeconds;
		if(this->fWait > DONE_TIME)
		{
			this->Rules.StartLevel(this->Rules.Level() + 1, this->iSkill);
			this->uState = PATROL_READY;
			this->Changed.Raise(this);
		}
		return;
	}
	if(this->uState == PATROL_PLAYING && !this->HasKeyboard())
	{
		this->uState = PATROL_PAUSED; //Another form is active.
		this->Changed.Raise(this);
	}
	if(this->uState != PATROL_PLAYING)
	{
		return;
	}
	this->Walk(fSeconds);
	if(this->uState == PATROL_PLAYING)
	{
		this->Happened(this->Rules.Update(fSeconds));
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Drawing. All of these draw at (iX, iY), the top left corner of a cell.

void PatrolView::DrawStone(Painter *pPainter, int iX, int iY)
{
	pPainter->FillRoundRect(Rect(iX + 1, iY + 2, CELL - 2, CELL - 3), 8, RGB(76, 80, 88));
	pPainter->FillRoundRect(Rect(iX + 2, iY + 2, CELL - 5, CELL - 6), 7, RGB(140, 144, 152));
	pPainter->FillRoundRect(Rect(iX + 5, iY + 4, 11, 6), 3, RGB(178, 182, 190));
	pPainter->DrawLine(iX + 15, iY + 13, iX + 19, iY + 19, RGB(96, 100, 108));
}

//Straw with two pieces of twine around it.
void PatrolView::DrawBale(Painter *pPainter, int iX, int iY)
{
	pPainter->FillRoundRect(Rect(iX + 1, iY + 1, CELL - 2, CELL - 2), 5, COLOR_STRAW_DARK);
	pPainter->FillRoundRect(Rect(iX + 2, iY + 2, CELL - 5, CELL - 5), 4, COLOR_STRAW);
	for(int iLine = 0; iLine < 4; iLine++)
	{
		const int iTop = iY + 6 + iLine * 5;
		pPainter->FillRect(iX + 4 + (iLine & 1) * 3, iTop, 5, 1, COLOR_STRAW_LIGHT);
		pPainter->FillRect(iX + 15 + (iLine & 1) * 4, iTop + 2, 5, 1, COLOR_STRAW_DARK);
	}
	pPainter->FillRect(iX + 8, iY + 1, 2, CELL - 3, COLOR_TWINE);
	pPainter->FillRect(iX + 18, iY + 1, 2, CELL - 3, COLOR_TWINE);
}

void PatrolView::DrawPumpkin(Painter *pPainter, int iX, int iY)
{
	pPainter->FillCircle(iX + 10, iY + 16, 9, RGB(196, 96, 16));
	pPainter->FillCircle(iX + 18, iY + 16, 9, RGB(196, 96, 16));
	pPainter->FillCircle(iX + 14, iY + 16, 10, RGB(236, 128, 24));
	pPainter->FillCircle(iX + 10, iY + 12, 2, RGB(255, 178, 84));
	pPainter->FillRect(iX + 14, iY + 8, 1, 17, RGB(196, 96, 16));
	pPainter->FillRect(iX + 13, iY + 2, 3, 6, COLOR_LEAF);
	pPainter->FillTriangle(iX + 15, iY + 5, iX + 22, iY + 3, iX + 19, iY + 8, COLOR_LEAF);
}

void PatrolView::DrawNettle(Painter *pPainter, int iX, int iY)
{
	const uint uDark = RGB(38, 92, 30);
	const uint uLight = RGB(150, 204, 70);
	for(int iLeaf = 0; iLeaf < 3; iLeaf++)
	{
		const int iLeft = iX + 2 + iLeaf * 8;
		const int iTop = iY + ((iLeaf == 1) ? 2 : 8);
		pPainter->FillTriangle(iLeft + 4, iTop, iLeft - 1, iTop + 12, iLeft + 9, iTop + 12, uDark);
		pPainter->FillTriangle(iLeft + 4, iTop + 6, iLeft - 1, iTop + 18, iLeft + 9, iTop + 18, uDark);
		pPainter->DrawLine(iLeft + 4, iTop + 3, iLeft + 4, iY + CELL - 3, uLight);
		pPainter->FillRect(iLeft + 1, iTop + 9, 1, 1, uLight);
		pPainter->FillRect(iLeft + 7, iTop + 14, 1, 1, uLight);
	}
}

void PatrolView::DrawTurnip(Painter *pPainter, int iX, int iY)
{
	pPainter->FillTriangle(iX + 14, iY + 12, iX + 5, iY + 2, iX + 11, iY + 2, COLOR_LEAF);
	pPainter->FillTriangle(iX + 14, iY + 12, iX + 17, iY + 1, iX + 23, iY + 4, COLOR_LEAF);
	pPainter->FillCircle(iX + 14, iY + 17, 8, RGB(244, 240, 232));
	pPainter->FillRoundRect(Rect(iX + 7, iY + 9, 15, 8), 4, RGB(152, 62, 148));
	pPainter->FillTriangle(iX + 11, iY + 23, iX + 17, iY + 23, iX + 14, iY + 27, RGB(244, 240, 232));
	pPainter->FillRect(iX + 10, iY + 17, 2, 2, RGB(255, 255, 255));
}

void PatrolView::DrawCell(Painter *pPainter, int iX, int iY)
{
	const int iLeft = iX * CELL;
	const int iTop = iY * CELL;
	pPainter->FillRect(iLeft, iTop, CELL, CELL, ((iX + iY) & 1) ? COLOR_GRASS_LIGHT : COLOR_GRASS);
	//A few blades of grass, in other places in other cells.
	const int iBlade = (iX * 7 + iY * 13) % 17;
	pPainter->FillRect(iLeft + 3 + iBlade, iTop + 4 + (iBlade * 5) % 19, 1, 4, COLOR_BLADE);
	pPainter->FillRect(iLeft + 5 + iBlade, iTop + 6 + (iBlade * 5) % 19, 1, 3, COLOR_BLADE);

	switch(this->Rules.Cell(iX, iY))
	{
		case CELL_STONE: this->DrawStone(pPainter, iLeft, iTop); break;
		case CELL_BALE: this->DrawBale(pPainter, iLeft, iTop); break;
		case CELL_PUMPKIN: this->DrawPumpkin(pPainter, iLeft, iTop); break;
		case CELL_NETTLE: this->DrawNettle(pPainter, iLeft, iTop); break;
		case CELL_TURNIP: this->DrawTurnip(pPainter, iLeft, iTop); break;
		case CELL_MUD:
			//A puddle of three blots, with bubbles.
			pPainter->FillCircle(iLeft + 9, iTop + 15, 8, COLOR_SOIL_DARK);
			pPainter->FillCircle(iLeft + 18, iTop + 12, 7, COLOR_SOIL_DARK);
			pPainter->FillCircle(iLeft + 17, iTop + 19, 7, COLOR_SOIL_DARK);
			pPainter->FillCircle(iLeft + 11, iTop + 15, 4, COLOR_SOIL);
			pPainter->FillCircle(iLeft + 19, iTop + 17, 3, COLOR_SOIL);
			pPainter->FillRect(iLeft + 17, iTop + 10, 2, 2, RGB(176, 142, 108));
			pPainter->FillRect(iLeft + 8, iTop + 19, 2, 2, RGB(176, 142, 108));
			break;
		case CELL_HILL:
			pPainter->FillTriangle(iLeft + 14, iTop + 2, iLeft, iTop + 25, iLeft + 27, iTop + 25, COLOR_SOIL);
			pPainter->FillRoundRect(Rect(iLeft + 1, iTop + 17, CELL - 2, 10), 4, COLOR_SOIL);
			pPainter->FillCircle(iLeft + 14, iTop + 15, 5, COLOR_SOIL_DARK);
			pPainter->FillCircle(iLeft + 14, iTop + 16, 3, RGB(20, 14, 10));
			break;
	}
}

//Its nose points at the gnome. It shakes when it has nowhere to go.
void PatrolView::DrawMole(Painter *pPainter, const PATROLMOLE *pMole)
{
	const float fPart = GameMath::Clamp(pMole->fSinceStep / SLIDE_TIME, 0.0f, 1.0f);
	const bool bSlide = pMole->fSinceStep >= 0.0f;
	int iX = bSlide ? GameMath::Round(GameMath::Lerp((float)pMole->iFromX, (float)pMole->iX, fPart) * CELL) : pMole->iX * CELL;
	const int iY = bSlide ? GameMath::Round(GameMath::Lerp((float)pMole->iFromY, (float)pMole->iY, fPart) * CELL) : pMole->iY * CELL;
	if(pMole->fTrapped > 0.0f)
	{
		iX += ((int)(this->fTime * 20.0f) & 1) ? 2 : -2;
	}
	const int iLook = (this->Rules.GnomeX() < pMole->iX) ? -1 : 1;

	pPainter->FillCircle(iX + 14, iY + 16, 11, COLOR_MOLE);
	pPainter->FillCircle(iX + 14, iY + 13, 9, COLOR_MOLE);
	pPainter->FillCircle(iX + 14 - iLook * 3, iY + 10, 4, COLOR_MOLE_LIGHT);
	//Paws, then the face.
	pPainter->FillRoundRect(Rect(iX + 1, iY + 20, 8, 6), 2, COLOR_PINK);
	pPainter->FillRoundRect(Rect(iX + 19, iY + 20, 8, 6), 2, COLOR_PINK);
	pPainter->FillCircle(iX + 14 + iLook * 7, iY + 16, 4, COLOR_PINK);
	pPainter->FillRect(iX + 13 + iLook * 8, iY + 14, 2, 2, RGB(255, 210, 216));
	pPainter->FillRect(iX + 9 + iLook * 3, iY + 9, 3, 3, RGB(255, 255, 255));
	pPainter->FillRect(iX + 16 + iLook * 3, iY + 9, 3, 3, RGB(255, 255, 255));
	pPainter->FillRect(iX + 10 + iLook * 3, iY + 10, 2, 2, RGB(0, 0, 0));
	pPainter->FillRect(iX + 17 + iLook * 3, iY + 10, 2, 2, RGB(0, 0, 0));
}

//It sinks into mud, and blinks when a mole got it.
void PatrolView::DrawGnome(Painter *pPainter)
{
	if((this->uState == PATROL_DYING || this->uState == PATROL_OVER) && ((int)(this->fWait * 8.0f) & 1))
	{
		return;
	}
	const int iX = this->Rules.GnomeX() * CELL;
	const int iY = this->Rules.GnomeY() * CELL + (this->Rules.IsStuck() ? 4 : 0);
	//Coat and boots.
	pPainter->FillTriangle(iX + 14, iY + 10, iX + 4, iY + 25, iX + 24, iY + 25, COLOR_COAT);
	if(!this->Rules.IsStuck())
	{
		pPainter->FillRect(iX + 6, iY + 25, 6, 3, COLOR_SOIL_DARK);
		pPainter->FillRect(iX + 16, iY + 25, 6, 3, COLOR_SOIL_DARK);
	}
	//Face, beard and hat.
	pPainter->FillCircle(iX + 14, iY + 12, 6, COLOR_SKIN);
	pPainter->FillTriangle(iX + 7, iY + 14, iX + 21, iY + 14, iX + 14, iY + 23, RGB(245, 245, 245));
	pPainter->FillCircle(iX + 14, iY + 14, 2, RGB(214, 128, 112));
	pPainter->FillRect(iX + 11, iY + 10, 2, 2, RGB(30, 30, 30));
	pPainter->FillRect(iX + 16, iY + 10, 2, 2, RGB(30, 30, 30));
	pPainter->FillTriangle(iX + 17, iY - 3, iX + 6, iY + 9, iX + 22, iY + 9, COLOR_HAT);
	pPainter->FillRect(iX + 6, iY + 8, 17, 2, RGB(150, 24, 24));
}

void PatrolView::OnRender(Painter *pPainter)
{
	for(int iY = 0; iY < PATROL_ROWS; iY++)
	{
		for(int iX = 0; iX < PATROL_COLUMNS; iX++)
		{
			this->DrawCell(pPainter, iX, iY);
		}
	}
	for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
	{
		if(this->Rules.Mole(iMole)->bThere)
		{
			this->DrawMole(pPainter, this->Rules.Mole(iMole));
		}
	}
	this->DrawGnome(pPainter);

	char sTitle[24];
	char sText[96];
	switch(this->uState)
	{
		case PATROL_READY:
		{
			const char *sHint = PatrolLevels::Hint(this->Rules.Level());
			snprintf(sTitle, sizeof(sTitle), "Level %d", this->Rules.Level());
			snprintf(sText, sizeof(sText), "%s%sAn arrow key, Space or a click starts", sHint, *sHint ? " - " : "");
			this->DrawMessage(pPainter, sTitle, sText);
			break;
		}
		case PATROL_PAUSED:
			this->DrawMessage(pPainter, "Pause", "Space, an arrow key or a click goes on");
			break;
		case PATROL_DONE:
			snprintf(sText, sizeof(sText), "All moles of level %d are caught", this->Rules.Level());
			this->DrawMessage(pPainter, "Well done!", sText);
			break;
		case PATROL_OVER:
			snprintf(sText, sizeof(sText), "%d points, level %d - F2 starts a new game", this->Rules.Score(), this->Rules.Level());
			this->DrawMessage(pPainter, "Game over", sText);
			break;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
