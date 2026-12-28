////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_PATROLGAME_H_
#define _TURNIPPATROL_PATROLGAME_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    PatrolGame: the rules. A gnome pushes rows of hay bales around the garden to hem in the moles that chase it. A mole with no
        free cell around it, also not diagonally, gives up and leaves the turnip that it stole. A level is done when all of
        its moles are caught.
    Time only passes in Update(), and the gnome moves with Move(). Both return what happened, as PATROL_* bits:

            PatrolGame Rules;
            Rules.StartLevel(1, 0);
            uint uEvents = Rules.Move(1, 0) | Rules.Update(fSeconds);
            if(uEvents & PATROL_HURT) Rules.Respawn();
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/Game/GameMath.h"
#include "PatrolLevels.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define PATROL_MAX_MOLES	8		//In the garden at the same time.
#define PATROL_SKILLS		3

//What Move() and Update() did.
#define PATROL_PUSHED		0x01
#define PATROL_TRAPPED		0x02	//A mole gave up.
#define PATROL_COLLECTED	0x04	//A turnip.
#define PATROL_HURT			0x08	//The gnome lost a life: call Respawn().
#define PATROL_CLEARED		0x10	//All moles of the level are caught.
#define PATROL_SQUASHED		0x20	//A pumpkin hit a mole.
#define PATROL_MOVED		0x40	//The gnome is somewhere else.

typedef struct _tag_PatrolMole {
	int iX;
	int iY;
	int iFromX;						//Where it was before the last step, for drawing.
	int iFromY;
	float fSinceStep;				//Seconds.
	float fTrapped;					//Seconds without a free cell around it.
	bool bThere;
} PATROLMOLE;

class PatrolGame {
public:
	PatrolGame(void);

	void StartLevel(int iLevel, int iSkill);	//iLevel counts from 1 and has no end, iSkill is 0 to 2.
	uint Move(int iX, int iY);					//One step of the gnome, like (1, 0). It pushes what is in the way.
	uint Update(float fSeconds);
	void Respawn(void);							//Puts the gnome as far from the moles as possible.

	//The first step of the shortest way to a cell that needs no pushing. False if there is none.
	bool FindStep(int iToX, int iToY, int *pStepX, int *pStepY) const;

	int Level(void) const { return this->iLevel; }
	int Score(void) const { return this->iScore; }
	void ClearScore(void) { this->iScore = 0; }
	int MolesLeft(void) const;					//Those in the garden and those that still come.
	uint Cell(int iX, int iY) const { return this->uCells[iY][iX]; }	//CELL_*
	int GnomeX(void) const { return this->iGnomeX; }
	int GnomeY(void) const { return this->iGnomeY; }
	bool IsStuck(void) const { return this->fStuck > 0.0f; }	//In the mud.
	const PATROLMOLE *Mole(int iMole) const { return &this->Moles[iMole]; }	//PATROL_MAX_MOLES, check bThere.

private:
	static bool Contains(int iX, int iY) { return iX >= 0 && iY >= 0 && iX < PATROL_COLUMNS && iY < PATROL_ROWS; }
	int MoleAt(int iX, int iY) const;			//-1 if there is none.
	bool IsFreeForMole(int iX, int iY) const;
	int Alive(void) const;
	float StepTime(void) const;
	bool SpawnMole(int iX, int iY);
	bool SpawnFarAway(void);
	void SpawnFromHill(void);
	void Catch(int iMole, int iX, int iY);
	uint CheckTrapped(float fSeconds);
	uint StepMole(int iMole);
	void Distances(int iX, int iY, bool bForGnome, short iSteps[PATROL_ROWS][PATROL_COLUMNS]) const;
	uint Push(int iX, int iY);
	uint Roll(float fSeconds);

	byte uCells[PATROL_ROWS][PATROL_COLUMNS];
	PATROLMOLE Moles[PATROL_MAX_MOLES];
	int iLevel;
	int iSkill;
	int iScore;
	int iSupply;						//Moles that have not come yet.
	int iAtOnce;
	float fNextSpawn;
	float fNextHill;
	int iGnomeX;
	int iGnomeY;
	float fStuck;						//Seconds that the gnome still needs to get out of the mud.
	bool bCleared;

	bool bRolling;						//A pumpkin.
	int iRollX;
	int iRollY;
	int iRollStepX;
	int iRollStepY;
	float fRoll;

	Random Dice;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
