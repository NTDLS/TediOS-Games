////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _BLACKJACK_BLACKJACKFORM_H_
#define _BLACKJACK_BLACKJACKFORM_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    BlackjackForm: the form of BlackjackForm.form.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "BlackjackView.h"
#include "Resources.h"
#include "BlackjackFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define BUTTON_COUNT	7

static const int gDecks[] = { 1, 2, 4, 6, 8 };

#define DECK_CHOICES	((int)(sizeof(gDecks) / sizeof(gDecks[0])))

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class BlackjackForm : public BlackjackFormDesign {
public:
	BlackjackForm(void);
	int Run(void);

private:
	void ShowState(const char *sText);
	void ShowTurn(const char *sBefore);
	void OnButton(Component *pSender);
	void OnDealerMoved(Component *pSender);
	void OnOptionsOpening(Component *pSender);
	void OnCoach(Component *pSender);
	void OnCount(Component *pSender);
	void OnDecks(Component *pSender);
	void OnReset(Component *pSender);
	void OnExit(Component *pSender);
	void OnAbout(Component *pSender);
	void OnHelp(Component *pSender);
	BlackjackGame Rules;		//Before the view, which uses it.
	Button *pButtons[BUTTON_COUNT];
	MenuItem *pItems[BUTTON_COUNT];
	MenuItem *pDeckItems[DECK_CHOICES];
	int iSession;
	bool bCoach;
	bool bCount;
	AppSettings Saved;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
