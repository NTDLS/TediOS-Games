////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_PATROLGAME_CPP_
#define _TURNIPPATROL_PATROLGAME_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    The functions of PatrolGame.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "PatrolGame.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define POINTS_TRAPPED		50
#define POINTS_TURNIP		100
#define POINTS_SQUASHED		150
#define POINTS_LEVEL		500
#define POINTS_LEFT_TURNIP	50		//For each one that still lies there when the level is done.

#define TRAPPED_TIME		0.5f	//A mole struggles this long, so that it can be seen.
#define SPAWN_TIME			1.5f
#define HILL_TIME			14.0f
#define STUCK_TIME			1.2f
#define ROLL_TIME			0.06f	//For one cell of a rolling pumpkin.
#define SPAWN_DISTANCE		6		//A new mole is at least this far from the gnome.

static const float gSlowSteps[PATROL_SKILLS] = { 1.1f, 0.8f, 0.58f };		//Seconds for one step of a mole in level 1.
static const float gFastSteps[PATROL_SKILLS] = { 0.55f, 0.38f, 0.26f };		//And the fastest.

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

PatrolGame::PatrolGame(void)
{
	this->iScore = 0;
	this->StartLevel(1, 0);
}

void PatrolGame::StartLevel(int iLevel, int iSkill)
{
	this->iLevel = iLevel;
	this->iSkill = iSkill;
	PatrolLevels::Build(iLevel, this->uCells);
	this->iGnomeX = PATROL_COLUMNS / 2;
	this->iGnomeY = PATROL_ROWS / 2;
	this->fStuck = 0.0f;
	this->bCleared = false;
	this->bRolling = false;
	memset(this->Moles, 0, sizeof(this->Moles));
	this->iSupply = GameMath::Min(3 + iLevel, 16);
	this->iAtOnce = GameMath::Min(1 + (iLevel + 2) / 3, PATROL_MAX_MOLES - 2);
	this->fNextSpawn = SPAWN_TIME;
	this->fNextHill = HILL_TIME;
	for(int iMole = 0; iMole < this->iAtOnce && this->iSupply > 0; iMole++)
	{
		if(this->SpawnFarAway())
		{
			this->iSupply--;
		}
	}
}

int PatrolGame::Alive(void) const
{
	int iAlive = 0;
	for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
	{
		iAlive += this->Moles[iMole].bThere ? 1 : 0;
	}
	return iAlive;
}

int PatrolGame::MolesLeft(void) const
{
	return this->iSupply + this->Alive();
}

float PatrolGame::StepTime(void) const
{
	return GameMath::Max(gSlowSteps[this->iSkill] - (this->iLevel - 1) * 0.025f, gFastSteps[this->iSkill]);
}

int PatrolGame::MoleAt(int iX, int iY) const
{
	for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
	{
		if(this->Moles[iMole].bThere && this->Moles[iMole].iX == iX && this->Moles[iMole].iY == iY)
		{
			return iMole;
		}
	}
	return -1;
}

//Moles go over mud and past turnips, everything else is in their way.
bool PatrolGame::IsFreeForMole(int iX, int iY) const
{
	if(!Contains(iX, iY))
	{
		return false;
	}
	const uint uCell = this->uCells[iY][iX];
	return (uCell == CELL_EMPTY || uCell == CELL_MUD || uCell == CELL_TURNIP) && this->MoleAt(iX, iY) < 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Moles.

bool PatrolGame::SpawnMole(int iX, int iY)
{
	for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
	{
		PATROLMOLE *pMole = &this->Moles[iMole];
		if(!pMole->bThere)
		{
			pMole->bThere = true;
			pMole->iX = pMole->iFromX = iX;
			pMole->iY = pMole->iFromY = iY;
			//Not all of them step at the same moment.
			pMole->fSinceStep = -this->Dice.Float() * this->StepTime();
			pMole->fTrapped = 0.0f;
			return true;
		}
	}
	return false;
}

//A random empty cell away from the gnome, with room to move.
bool PatrolGame::SpawnFarAway(void)
{
	int iCells[PATROL_ROWS * PATROL_COLUMNS];
	int iCount = 0;
	for(int iY = 0; iY < PATROL_ROWS; iY++)
	{
		for(int iX = 0; iX < PATROL_COLUMNS; iX++)
		{
			if(this->uCells[iY][iX] != CELL_EMPTY || this->MoleAt(iX, iY) >= 0 ||
				GameMath::Max(GameMath::Abs(iX - this->iGnomeX), GameMath::Abs(iY - this->iGnomeY)) < SPAWN_DISTANCE)
			{
				continue;
			}
			bool bRoom = false;
			for(int iAround = 0; iAround < 9 && !bRoom; iAround++)
			{
				bRoom = iAround != 4 && this->IsFreeForMole(iX + iAround % 3 - 1, iY + iAround / 3 - 1);
			}
			if(bRoom)
			{
				iCells[iCount++] = iY * PATROL_COLUMNS + iX;
			}
		}
	}
	if(!iCount)
	{
		return false;
	}
	const int iCell = iCells[this->Dice.Range(0, iCount - 1)];
	return this->SpawnMole(iCell % PATROL_COLUMNS, iCell / PATROL_COLUMNS);
}

//Each molehill that is not plugged sends an extra mole now and then.
void PatrolGame::SpawnFromHill(void)
{
	int iCells[PATROL_ROWS * PATROL_COLUMNS];
	int iCount = 0;
	for(int iY = 0; iY < PATROL_ROWS; iY++)
	{
		for(int iX = 0; iX < PATROL_COLUMNS; iX++)
		{
			if(!this->IsFreeForMole(iX, iY) || GameMath::Max(GameMath::Abs(iX - this->iGnomeX), GameMath::Abs(iY - this->iGnomeY)) < 3)
			{
				continue;
			}
			for(int iAround = 0; iAround < 9; iAround++)
			{
				const int iHillX = iX + iAround % 3 - 1;
				const int iHillY = iY + iAround / 3 - 1;
				if(Contains(iHillX, iHillY) && this->uCells[iHillY][iHillX] == CELL_HILL)
				{
					iCells[iCount++] = iY * PATROL_COLUMNS + iX;
					break;
				}
			}
		}
	}
	if(iCount)
	{
		const int iCell = iCells[this->Dice.Range(0, iCount - 1)];
		this->SpawnMole(iCell % PATROL_COLUMNS, iCell / PATROL_COLUMNS);
	}
}

//The mole is gone and its turnip lies at (iX, iY).
void PatrolGame::Catch(int iMole, int iX, int iY)
{
	this->Moles[iMole].bThere = false;
	this->uCells[iY][iX] = CELL_TURNIP;
}

//Moles that are next to each other can only move if one of them can: they give up together.
uint PatrolGame::CheckTrapped(float fSeconds)
{
	uint uEvents = 0;
	bool bCanMove[PATROL_MAX_MOLES];
	for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
	{
		const PATROLMOLE *pMole = &this->Moles[iMole];
		bCanMove[iMole] = false;
		for(int iAround = 0; iAround < 9 && pMole->bThere; iAround++)
		{
			const int iX = pMole->iX + iAround % 3 - 1;
			const int iY = pMole->iY + iAround / 3 - 1;
			//The cell of the gnome counts: a mole next to it attacks.
			if(iAround != 4 && (this->IsFreeForMole(iX, iY) || (iX == this->iGnomeX && iY == this->iGnomeY)))
			{
				bCanMove[iMole] = true;
			}
		}
	}
	for(int iRound = 1; iRound < PATROL_MAX_MOLES; iRound++)
	{
		for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
		{
			for(int iOther = 0; iOther < PATROL_MAX_MOLES && !bCanMove[iMole]; iOther++)
			{
				const PATROLMOLE *pMole = &this->Moles[iMole];
				const PATROLMOLE *pOther = &this->Moles[iOther];
				bCanMove[iMole] = pOther->bThere && bCanMove[iOther] && GameMath::Abs(pMole->iX - pOther->iX) <= 1 &&
					GameMath::Abs(pMole->iY - pOther->iY) <= 1;
			}
		}
	}
	for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
	{
		PATROLMOLE *pMole = &this->Moles[iMole];
		if(!pMole->bThere)
		{
			continue;
		}
		pMole->fTrapped = bCanMove[iMole] ? 0.0f : pMole->fTrapped + fSeconds;
		if(pMole->fTrapped >= TRAPPED_TIME)
		{
			this->Catch(iMole, pMole->iX, pMole->iY);
			this->iScore += POINTS_TRAPPED;
			uEvents |= PATROL_TRAPPED;
		}
	}
	return uEvents;
}

//The number of steps from (iX, iY) to every cell, -1 where there is no way. Moles go in eight directions, the gnome in four.
void PatrolGame::Distances(int iX, int iY, bool bForGnome, short iSteps[PATROL_ROWS][PATROL_COLUMNS]) const
{
	int iQueue[PATROL_ROWS * PATROL_COLUMNS];
	int iCount = 0;
	memset(iSteps, 0xFF, sizeof(short) * PATROL_ROWS * PATROL_COLUMNS);
	iSteps[iY][iX] = 0;
	iQueue[iCount++] = iY * PATROL_COLUMNS + iX;
	for(int iDone = 0; iDone < iCount; iDone++)
	{
		const int iFromX = iQueue[iDone] % PATROL_COLUMNS;
		const int iFromY = iQueue[iDone] / PATROL_COLUMNS;
		for(int iAround = 0; iAround < 9; iAround++)
		{
			const int iToX = iFromX + iAround % 3 - 1;
			const int iToY = iFromY + iAround / 3 - 1;
			if(iAround == 4 || (bForGnome && !(iAround & 1)) || !Contains(iToX, iToY) || iSteps[iToY][iToX] >= 0)
			{
				continue;
			}
			const uint uCell = this->uCells[iToY][iToX];
			//The gnome does not walk into mud or nettles by itself.
			if(uCell != CELL_EMPTY && uCell != CELL_TURNIP && (bForGnome || uCell != CELL_MUD))
			{
				continue;
			}
			if(bForGnome && this->MoleAt(iToX, iToY) >= 0)
			{
				continue;
			}
			iSteps[iToY][iToX] = iSteps[iFromY][iFromX] + 1;
			iQueue[iCount++] = iToY * PATROL_COLUMNS + iToX;
		}
	}
}

//A mole takes the way to the gnome, but sometimes just wanders, less often in higher levels.
uint PatrolGame::StepMole(int iMole)
{
	PATROLMOLE *pMole = &this->Moles[iMole];
	pMole->iFromX = pMole->iX;
	pMole->iFromY = pMole->iY;
	if(GameMath::Abs(pMole->iX - this->iGnomeX) <= 1 && GameMath::Abs(pMole->iY - this->iGnomeY) <= 1)
	{
		pMole->iX = this->iGnomeX;
		pMole->iY = this->iGnomeY;
		return PATROL_HURT;
	}

	short iSteps[PATROL_ROWS][PATROL_COLUMNS];
	this->Distances(this->iGnomeX, this->iGnomeY, false, iSteps);
	const bool bWander = this->Dice.Chance(GameMath::Clamp(55 - this->iLevel * 4 - this->iSkill * 10, 5, 60));
	int iBest = -1;
	int iBestX = pMole->iX;
	int iBestY = pMole->iY;
	for(int iAround = 0; iAround < 9; iAround++)
	{
		const int iX = pMole->iX + iAround % 3 - 1;
		const int iY = pMole->iY + iAround / 3 - 1;
		if(iAround == 4 || !this->IsFreeForMole(iX, iY))
		{
			continue;
		}
		//A way comes before the direct line, and random numbers decide between equal cells.
		const int iDirect = GameMath::Abs(iX - this->iGnomeX) + GameMath::Abs(iY - this->iGnomeY);
		const int iWorth = bWander ? this->Dice.Range(0, 999) :
			(iSteps[iY][iX] >= 0 ? iSteps[iY][iX] : 1000 + iDirect) * 100 + this->Dice.Range(0, 99);
		if(iBest < 0 || iWorth < iBest)
		{
			iBest = iWorth;
			iBestX = iX;
			iBestY = iY;
		}
	}
	pMole->iX = iBestX;
	pMole->iY = iBestY;
	return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//The gnome.

//Pushes the row of bales and pumpkins next to the gnome. A pumpkin at its far end rolls on.
uint PatrolGame::Push(int iX, int iY)
{
	const int iFirstX = this->iGnomeX + iX;
	const int iFirstY = this->iGnomeY + iY;
	int iLength = 0;
	int iEndX = iFirstX;
	int iEndY = iFirstY;
	while(Contains(iEndX, iEndY) && (this->uCells[iEndY][iEndX] == CELL_BALE || this->uCells[iEndY][iEndX] == CELL_PUMPKIN))
	{
		iLength++;
		iEndX += iX;
		iEndY += iY;
	}
	if(!Contains(iEndX, iEndY) || this->uCells[iEndY][iEndX] == CELL_STONE)
	{
		return 0;
	}
	const uint uLast = this->uCells[iEndY - iY][iEndX - iX];
	const uint uEnd = this->uCells[iEndY][iEndX];
	const int iMole = this->MoleAt(iEndX, iEndY);
	if(iMole >= 0 && uLast != CELL_PUMPKIN)
	{
		return 0; //Bales do not move moles.
	}

	for(int iCell = iLength; iCell > 0; iCell--)
	{
		this->uCells[iFirstY + iY * iCell][iFirstX + iX * iCell] = this->uCells[iFirstY + iY * (iCell - 1)][iFirstX + iX * (iCell - 1)];
	}
	this->uCells[iFirstY][iFirstX] = CELL_EMPTY;
	this->iGnomeX = iFirstX;
	this->iGnomeY = iFirstY;
	this->bRolling = false;

	if(iMole >= 0)
	{
		this->Catch(iMole, iEndX, iEndY);
		this->iScore += POINTS_SQUASHED;
		return PATROL_PUSHED | PATROL_MOVED | PATROL_SQUASHED;
	}
	if(uEnd == CELL_MUD)
	{
		this->uCells[iEndY][iEndX] = CELL_EMPTY; //It sinks, and fills the puddle.
	}
	else if(uLast == CELL_PUMPKIN && uEnd != CELL_HILL)
	{
		this->bRolling = true;
		this->iRollX = iEndX;
		this->iRollY = iEndY;
		this->iRollStepX = iX;
		this->iRollStepY = iY;
		this->fRoll = 0.0f;
	}
	return PATROL_PUSHED | PATROL_MOVED;
}

uint PatrolGame::Move(int iX, int iY)
{
	const int iToX = this->iGnomeX + iX;
	const int iToY = this->iGnomeY + iY;
	if(this->bCleared || this->IsStuck() || !Contains(iToX, iToY) || this->MoleAt(iToX, iToY) >= 0)
	{
		return 0;
	}
	const uint uCell = this->uCells[iToY][iToX];
	if(uCell == CELL_STONE || uCell == CELL_HILL)
	{
		return 0;
	}
	if(uCell == CELL_BALE || uCell == CELL_PUMPKIN)
	{
		return this->Push(iX, iY);
	}
	this->iGnomeX = iToX;
	this->iGnomeY = iToY;
	if(uCell == CELL_NETTLE)
	{
		this->uCells[iToY][iToX] = CELL_EMPTY;
		return PATROL_MOVED | PATROL_HURT;
	}
	if(uCell == CELL_MUD)
	{
		this->fStuck = STUCK_TIME;
	}
	if(uCell == CELL_TURNIP)
	{
		this->uCells[iToY][iToX] = CELL_EMPTY;
		this->iScore += POINTS_TURNIP;
		return PATROL_MOVED | PATROL_COLLECTED;
	}
	return PATROL_MOVED;
}

bool PatrolGame::FindStep(int iToX, int iToY, int *pStepX, int *pStepY) const
{
	if(!Contains(iToX, iToY) || (iToX == this->iGnomeX && iToY == this->iGnomeY))
	{
		return false;
	}
	short iSteps[PATROL_ROWS][PATROL_COLUMNS];
	this->Distances(iToX, iToY, true, iSteps); //From the target: the best neighbour of the gnome is the step.
	const uint uTarget = this->uCells[iToY][iToX];
	if(uTarget != CELL_EMPTY && uTarget != CELL_TURNIP)
	{
		return false;
	}
	int iBest = -1;
	for(int iAround = 1; iAround < 9; iAround += 2)
	{
		const int iX = this->iGnomeX + iAround % 3 - 1;
		const int iY = this->iGnomeY + iAround / 3 - 1;
		if(Contains(iX, iY) && iSteps[iY][iX] >= 0 && (iBest < 0 || iSteps[iY][iX] < iBest))
		{
			iBest = iSteps[iY][iX];
			*pStepX = iX - this->iGnomeX;
			*pStepY = iY - this->iGnomeY;
		}
	}
	return iBest >= 0;
}

void PatrolGame::Respawn(void)
{
	int iBest = -1;
	int iBestX = this->iGnomeX;
	int iBestY = this->iGnomeY;
	for(int iY = 0; iY < PATROL_ROWS; iY++)
	{
		for(int iX = 0; iX < PATROL_COLUMNS; iX++)
		{
			if(this->uCells[iY][iX] != CELL_EMPTY || this->MoleAt(iX, iY) >= 0)
			{
				continue;
			}
			int iNearest = 8; //Farther than this is all as safe.
			for(int iMole = 0; iMole < PATROL_MAX_MOLES; iMole++)
			{
				const PATROLMOLE *pMole = &this->Moles[iMole];
				if(pMole->bThere)
				{
					iNearest = GameMath::Min(iNearest, GameMath::Max(GameMath::Abs(iX - pMole->iX), GameMath::Abs(iY - pMole->iY)));
				}
			}
			//Of equally safe cells, the one nearest to the middle.
			const int iWorth = iNearest * 100 - GameMath::Abs(iX - PATROL_COLUMNS / 2) - GameMath::Abs(iY - PATROL_ROWS / 2);
			if(iWorth > iBest)
			{
				iBest = iWorth;
				iBestX = iX;
				iBestY = iY;
			}
		}
	}
	this->iGnomeX = iBestX;
	this->iGnomeY = iBestY;
	this->fStuck = 0.0f;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//A pumpkin rolls until something is in the way. It smashes on a mole.
uint PatrolGame::Roll(float fSeconds)
{
	uint uEvents = 0;
	this->fRoll += fSeconds;
	while(this->bRolling && this->fRoll >= ROLL_TIME)
	{
		this->fRoll -= ROLL_TIME;
		const int iX = this->iRollX + this->iRollStepX;
		const int iY = this->iRollY + this->iRollStepY;
		const int iMole = Contains(iX, iY) ? this->MoleAt(iX, iY) : -1;
		const uint uCell = Contains(iX, iY) ? this->uCells[iY][iX] : CELL_STONE;
		if(this->uCells[this->iRollY][this->iRollX] != CELL_PUMPKIN || uCell == CELL_STONE || uCell == CELL_BALE || uCell == CELL_PUMPKIN ||
			(iX == this->iGnomeX && iY == this->iGnomeY))
		{
			this->bRolling = false;
			break;
		}
		this->uCells[this->iRollY][this->iRollX] = CELL_EMPTY;
		this->iRollX = iX;
		this->iRollY = iY;
		if(iMole >= 0)
		{
			this->Catch(iMole, iX, iY);
			this->iScore += POINTS_SQUASHED;
			this->bRolling = false;
			uEvents |= PATROL_SQUASHED;
		}
		else if(uCell == CELL_MUD)
		{
			this->uCells[iY][iX] = CELL_EMPTY;
			this->bRolling = false;
		}
		else{
			this->uCells[iY][iX] = CELL_PUMPKIN;
			this->bRolling = uCell != CELL_HILL; //It plugs the molehill.
		}
	}
	return uEvents;
}

uint PatrolGame::Update(float fSeconds)
{
	if(this->bCleared)
	{
		return 0;
	}
	uint uEvents = this->Roll(fSeconds);
	this->fStuck = GameMath::Max(this->fStuck - fSeconds, 0.0f);
	uEvents |= this->CheckTrapped(fSeconds);

	for(int iMole = 0; iMole < PATROL_MAX_MOLES && !(uEvents & PATROL_HURT); iMole++)
	{
		PATROLMOLE *pMole = &this->Moles[iMole];
		if(!pMole->bThere)
		{
			continue;
		}
		pMole->fSinceStep += fSeconds;
		if(pMole->fSinceStep >= this->StepTime())
		{
			pMole->fSinceStep = 0.0f;
			const uint uStep = this->StepMole(iMole);
			uEvents |= uStep;
			if(uStep & PATROL_HURT)
			{
				pMole->iX = pMole->iFromX; //It stays where it attacked from.
				pMole->iY = pMole->iFromY;
			}
		}
	}

	if(this->iSupply > 0 && this->Alive() < this->iAtOnce)
	{
		this->fNextSpawn -= fSeconds;
		if(this->fNextSpawn <= 0.0f && this->SpawnFarAway())
		{
			this->iSupply--;
			this->fNextSpawn = SPAWN_TIME;
		}
	}
	this->fNextHill -= fSeconds;
	if(this->fNextHill <= 0.0f)
	{
		this->fNextHill = HILL_TIME;
		if(this->MolesLeft() > 0 && this->Alive() < this->iAtOnce + 2)
		{
			this->SpawnFromHill();
		}
	}

	if(!this->MolesLeft())
	{
		this->bCleared = true;
		this->bRolling = false;
		this->iScore += POINTS_LEVEL;
		for(int iY = 0; iY < PATROL_ROWS; iY++)
		{
			for(int iX = 0; iX < PATROL_COLUMNS; iX++)
			{
				if(this->uCells[iY][iX] == CELL_TURNIP)
				{
					this->iScore += POINTS_LEFT_TURNIP;
				}
			}
		}
		uEvents |= PATROL_CLEARED;
	}
	return uEvents;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
