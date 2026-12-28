////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_PATROLLEVELS_CPP_
#define _TURNIPPATROL_PATROLLEVELS_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    The functions of PatrolLevels.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "PatrolLevels.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define QUARTER_COLUMNS		(PATROL_COLUMNS / 2 + 1)	//With the middle one.
#define QUARTER_ROWS		(PATROL_ROWS / 2 + 1)

//The top left quarter of each garden, the other three are its mirror images. The gnome starts at the bottom right of it.
//	. empty   # stone   o bale   p pumpkin   n nettle   m mud   h molehill
static const char *gGardens[PATROL_LEVELS][QUARTER_ROWS] = {
	{
		"...........",
		"...........",
		"...........",
		"....ooooooo",
		"....ooooooo",
		"....ooooooo",
		"....ooooooo",
		"....ooooooo",
		"....ooooo..",
		"....ooooo.."
	},
	{
		"...........",
		"..........o",
		"..#..oo..oo",
		"....oooo.oo",
		"...ooooo#oo",
		"..ooooooooo",
		"..oo#oooooo",
		"..ooooooo..",
		"...oooooo..",
		"....oo#oo.."
	},
	{
		"n..........",
		"...o.o.o...",
		"..o.o.o.o.o",
		"...ooooooo.",
		"..ooonnoooo",
		"...oooooooo",
		".n.oooo#ooo",
		"..ooooooo..",
		"...ooooo...",
		"n...oooo..."
	},
	{
		"...........",
		".ooooooooo.",
		".o.......o.",
		".o.mm.ooooo",
		".o.mm.ooooo",
		".o....oo#oo",
		".ooooooooo.",
		".oooooooo..",
		".oo#ooo....",
		".ooooooo..."
	},
	{
		"...........",
		"..p.......p",
		"...oooooooo",
		"..oo.p.oooo",
		"..ooooooo.o",
		"..o#oooo#oo",
		"..ooopooooo",
		".poooooo...",
		"..oooooo...",
		"..ooopoo..."
	},
	{
		"...........",
		".####..###.",
		".#ooooooooo",
		".#oooooo#oo",
		"..ooo##oooo",
		"..oo#oooooo",
		".#oo#ooo...",
		".#oooooo...",
		"..oooo#o...",
		"..oooo#o..."
	},
	{
		"...........",
		".h.ooo.ooo.",
		"...oooooooo",
		".ooo#oo#ooo",
		".oooooooooo",
		".oo...ooooo",
		".ooo..oo#..",
		"..ooooooo..",
		".#ooooooo..",
		"..ooooooo.."
	},
	{
		".........n.",
		".nooooooo..",
		"..ommmoooo.",
		"..ooooo.ooo",
		"..oo#nnn#oo",
		"..oooooooo.",
		"..oooooooo.",
		".ooo#oooo..",
		".oooooooo..",
		".m.ooopoo.."
	},
	{
		".h.........",
		"..p.ooo.p..",
		"...ooooooo.",
		".poo#oopooo",
		"..oooooooo#",
		"..oo.nn.ooo",
		".poooooo...",
		"..o#oopo...",
		"..ooooooo..",
		"...ooooop.."
	},
	{
		"...........",
		"..########.",
		"..#ooooooo.",
		"..#opoooooo",
		"..#ooo##ooo",
		"..oooo#mooo",
		"..#oooooo..",
		"..#oo#ooo..",
		"..oooooo...",
		"..#ooooo..."
	},
	{
		"n.........n",
		".ooo.h.ooo.",
		".o#oooooo#o",
		".oooommoooo",
		"...oooooooo",
		"...oo#oo#oo",
		"...oooooo..",
		".ooo#opo...",
		".o#oooooo..",
		".oooooooo.."
	},
	{
		".n..p....n.",
		"n.oooooooo.",
		"..o#o#o#o#o",
		".poooooooop",
		"..o#ommo#oo",
		"..oooooooon",
		"..o#o#o#...",
		".hoooooo...",
		"..o#o#oo...",
		"..ooooopo.."
	}
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void PatrolLevels::Build(int iLevel, byte uCells[PATROL_ROWS][PATROL_COLUMNS])
{
	const char *const *ppRows = gGardens[(iLevel - 1) % PATROL_LEVELS];
	for(int iY = 0; iY < PATROL_ROWS; iY++)
	{
		for(int iX = 0; iX < PATROL_COLUMNS; iX++)
		{
			const int iColumn = (iX < QUARTER_COLUMNS) ? iX : PATROL_COLUMNS - 1 - iX;
			const int iRow = (iY < QUARTER_ROWS) ? iY : PATROL_ROWS - 1 - iY;
			switch(ppRows[iRow][iColumn])
			{
				case '#': uCells[iY][iX] = CELL_STONE; break;
				case 'o': uCells[iY][iX] = CELL_BALE; break;
				case 'p': uCells[iY][iX] = CELL_PUMPKIN; break;
				case 'n': uCells[iY][iX] = CELL_NETTLE; break;
				case 'm': uCells[iY][iX] = CELL_MUD; break;
				case 'h': uCells[iY][iX] = CELL_HILL; break;
				default: uCells[iY][iX] = CELL_EMPTY; break;
			}
		}
	}
}

const char *PatrolLevels::Hint(int iLevel)
{
	switch(iLevel)
	{
		case 1: return "Push the hay bales until a mole has no way out";
		case 2: return "Stones do not move";
		case 3: return "Nettles sting - a bale flattens them";
		case 4: return "Mud holds you for a moment - a bale fills it";
		case 5: return "Pumpkins roll on, and smash what they hit";
		case 7: return "Molehills send more moles - plug them with a bale";
		default: return "";
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
