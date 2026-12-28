////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_PATROLVIEW_H_
#define _TURNIPPATROL_PATROLVIEW_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    PatrolView: the garden on the screen, with the keys, the mouse and the lives.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/Game/Game.h"
#include "Common/Sound/SoundEffect.h"
#include "PatrolGame.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define PATROL_CELL_SIZE		28
#define PATROL_VIEW_WIDTH		(PATROL_COLUMNS * PATROL_CELL_SIZE)
#define PATROL_VIEW_HEIGHT		(PATROL_ROWS * PATROL_CELL_SIZE)

#define PATROL_READY			0		//Waits for a key or a click, at the start of a level or a life.
#define PATROL_PLAYING			1
#define PATROL_PAUSED			2
#define PATROL_DYING			3		//A moment, then PATROL_READY or PATROL_OVER.
#define PATROL_DONE				4		//The level. A moment, then the next one.
#define PATROL_OVER				5

#define PATROL_LIVES			3

class PatrolView : public GameView {
public:
	PatrolView(void);

	void NewGame(int iLevel, int iSkill);
	void Pause(void);						//And on again.
	void SetSound(bool bSound) { this->bSound = bSound; }

	uint State(void) { return this->uState; }	//PATROL_*
	PatrolGame *Game(void) { return &this->Rules; }
	int Lives(void) { return this->iLives; }	//Left, with this one.

	EventHandler Changed;					//The score, the moles, the lives or the state.
	EventHandler GameOver;					//Once, when the last life is gone.

protected:
	virtual void OnUpdate(float fSeconds);
	virtual void OnRender(Painter *pPainter);
	virtual bool OnKeyDown(const KEYPRESS *pKey);
	virtual void OnMouseDown(const MOUSEEVENT *pMouse);

private:
	void Go(void);
	void Step(int iX, int iY);
	void Walk(float fSeconds);
	void Happened(uint uEvents);
	void Play(const SoundEffect *pSound);
	void DrawCell(Painter *pPainter, int iX, int iY);
	void DrawBale(Painter *pPainter, int iX, int iY);
	void DrawStone(Painter *pPainter, int iX, int iY);
	void DrawPumpkin(Painter *pPainter, int iX, int iY);
	void DrawNettle(Painter *pPainter, int iX, int iY);
	void DrawTurnip(Painter *pPainter, int iX, int iY);
	void DrawMole(Painter *pPainter, const PATROLMOLE *pMole);
	void DrawGnome(Painter *pPainter);

	PatrolGame Rules;
	SoundEffect PushSound;
	SoundEffect TrapSound;
	SoundEffect TurnipSound;
	SoundEffect HurtSound;
	SoundEffect SquashSound;
	SoundEffect LevelSound;
	uint uState;
	int iSkill;
	int iLives;
	int iNextLife;							//The score that gives one more.
	bool bSound;
	float fTime;
	float fWait;							//Seconds in PATROL_DYING or PATROL_DONE.

	bool bWalking;							//To a cell that was clicked.
	int iWalkX;
	int iWalkY;
	float fWalk;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
