////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _CHESS_CHESSFORM_H_
#define _CHESS_CHESSFORM_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    ChessForm: the form of ChessForm.form.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "ChessView.h"
#include "Resources.h"
#include "ChessFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static const uint gComputerSides[] = { SIDE_BLACK, SIDE_WHITE, SIDE_NONE };	//The side that the computer plays, in the order of the menu.

#define SIDE_COUNT		((int)(sizeof(gComputerSides) / sizeof(gComputerSides[0])))

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ChessForm : public ChessFormDesign {
public:
	ChessForm(void);
	int Run(void);

private:
	void OnNew(Component *pSender);
	void OnChanged(Component *pSender);
	void CountGame(const char *sResult);
	void OnMenuOpening(Component *pSender);
	void OnSide(Component *pSender);
	void OnLevel(Component *pSender);
	void OnStatistics(Component *pSender);
	void OnTakeBack(Component *pSender);
	void OnHint(Component *pSender);
	void OnFlip(Component *pSender);
	void OnExit(Component *pSender);
	void OnAbout(Component *pSender);
	void OnHelp(Component *pSender);
	MenuItem *pSideItems[SIDE_COUNT];
	MenuItem *pLevelItems[CHESS_LEVELS];
	int iSide;					//The index in gComputerSides.
	bool bCounted;				//This game is in the statistics.
	AppSettings Saved;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
