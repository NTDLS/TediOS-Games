////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _LIFEGENESIS_LIFEFORM_H_
#define _LIFEGENESIS_LIFEFORM_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    LifeForm: the form of LifeForm.form.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "LifeView.h"
#include "Resources.h"
#include "LifeFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define MAX_PATTERNS	12
#define SPEED_COUNT		3

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class LifeForm : public LifeFormDesign {
public:
	LifeForm(void);

private:
	void OnNew(Component *pSender);
	void OnChanged(Component *pSender);
	void CountGame(uint uState);
	void AddTo(const char *sResult);
	void OnMenuOpening(Component *pSender);
	void OnLevel(Component *pSender);
	void OnRun(Component *pSender);
	void OnStep(Component *pSender);
	void OnSpeed(Component *pSender);
	void OnPattern(Component *pSender);
	void OnRandom(Component *pSender);
	void OnClear(Component *pSender);
	void OnStatistics(Component *pSender);
	void OnHint(Component *pSender);
	void OnExit(Component *pSender);
	void OnAbout(Component *pSender);
	void OnHelp(Component *pSender);
	MenuItem *pLevelItems[LIFE_LEVELS];
	MenuItem *pSpeedItems[SPEED_COUNT];
	MenuItem *pPatternItems[MAX_PATTERNS];
	int iPatterns;
	int iSpeed;
	bool bCounted;				//This game is in the statistics.
	AppSettings Saved;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
