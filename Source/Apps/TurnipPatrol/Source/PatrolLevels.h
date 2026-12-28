////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_PATROLLEVELS_H_
#define _TURNIPPATROL_PATROLLEVELS_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    PatrolLevels: the gardens. There are 12, after the last one they come again, with more and faster moles.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/Application/API.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define PATROL_COLUMNS		21
#define PATROL_ROWS			19
#define PATROL_LEVELS		12

#define CELL_EMPTY			0
#define CELL_STONE			1		//Cannot be moved.
#define CELL_BALE			2		//Can be pushed, also many in a row.
#define CELL_PUMPKIN		3		//Can be pushed too, and rolls on.
#define CELL_NETTLE			4		//Costs the gnome a life. A bale flattens it.
#define CELL_MUD			5		//Holds the gnome for a moment. A bale fills it.
#define CELL_HILL			6		//Sends more moles until a bale plugs it.
#define CELL_TURNIP			7		//What a caught mole leaves.

namespace PatrolLevels {
	void Build(int iLevel, byte uCells[PATROL_ROWS][PATROL_COLUMNS]);	//iLevel counts from 1.
	const char *Hint(int iLevel);	//About what is new there, "" if nothing is.
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
