////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _BLACKJACK_BLACKJACKFORM_CPP_
#define _BLACKJACK_BLACKJACKFORM_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    BlackjackForm, see BlackjackForm.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "BlackjackForm.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define BUTTON_DEAL		2		//The index in pButtons and pItems.
#define BUTTON_ACTION	3		//The first of the ACTION_*, in the same order.

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BlackjackForm::BlackjackForm(void) : Saved("Blackjack")
{
	this->View.SetRules(&this->Rules);
	this->iSession = 0;
	this->bCoach = this->Saved.Get("coach", 0) != 0;
	this->bCount = this->Saved.Get("count", 0) != 0;
	this->Rules.SetDecks(this->Saved.Get("decks", 6));
	this->pItems[0] = this->LowerBetItem;
	this->pItems[1] = this->RaiseBetItem;
	this->pItems[2] = this->DealItem;
	this->pItems[3] = this->HitItem;
	this->pItems[4] = this->StayItem;
	this->pItems[5] = this->DoubleItem;
	this->pItems[6] = this->SplitItem;
	this->pDeckItems[0] = this->OneDeckItem;
	this->pDeckItems[1] = this->TwoDecksItem;
	this->pDeckItems[2] = this->FourDecksItem;
	this->pDeckItems[3] = this->SixDecksItem;
	this->pDeckItems[4] = this->EightDecksItem;
	this->View.DealerMoved.Add(this, &BlackjackForm::OnDealerMoved);
	this->pButtons[0] = &this->LowerBetButton;
	this->pButtons[1] = &this->RaiseBetButton;
	this->pButtons[2] = &this->DealButton;
	this->pButtons[3] = &this->HitButton;
	this->pButtons[4] = &this->StayButton;
	this->pButtons[5] = &this->DoubleButton;
	this->pButtons[6] = &this->SplitButton;
	this->View.Focus();
}

int BlackjackForm::Run(void)
{
	if(!this->View.LoadCards())
	{
		char sText[160];
		snprintf(sText, sizeof(sText), "The pictures of the cards:\n%s", this->View.ErrorText());
		MessageBox::Show(NULL, sText, "Blackjack", MB_OK, ICON_ERROR);
		return 1;
	}
	this->View.SetShowCount(this->bCount);
	this->ShowState("Choose your bet, then Deal.");
	return Application::Run(this);
}

//After every change: the buttons that can be used, the numbers and what to do.
void BlackjackForm::ShowState(const char *sText)
{
	const uint uPhase = this->Rules.Phase();
	for(int iButton = 0; iButton < BUTTON_COUNT; iButton++)
	{
		const bool bEnabled = (iButton < BUTTON_ACTION) ? uPhase == PHASE_BET : this->Rules.Can((uint)(iButton - BUTTON_ACTION));
		this->pButtons[iButton]->SetEnabled(bEnabled);
		this->pItems[iButton]->SetEnabled(bEnabled);
	}
	char sNumber[40];
	snprintf(sNumber, sizeof(sNumber), "Bet %d", this->Rules.Bet());
	this->Status.SetPanelText(this->BetPanel, sNumber);
	snprintf(sNumber, sizeof(sNumber), "Session %d", this->iSession);
	this->Status.SetPanelText(this->SessionPanel, sNumber);
	snprintf(sNumber, sizeof(sNumber), "All %d", this->Saved.Get("winnings"));
	this->Status.SetPanelText(this->TotalPanel, sNumber);
	this->Status.SetText(sText);
	this->View.Refresh();
}

//The end of a deal, or what comes next. sBefore is what the coach says about the last decision.
void BlackjackForm::ShowTurn(const char *sBefore)
{
	char sText[120];
	if(this->Rules.Phase() == PHASE_BET)
	{
		const int iWon = this->Rules.Won();
		this->iSession += iWon;
		this->Saved.Set("winnings", this->Saved.Get("winnings") + iWon);
		this->Saved.Save();
		if(iWon)
		{
			snprintf(sText, sizeof(sText), "%sYou %s %d.", sBefore, (iWon > 0) ? "win" : "lose", GameMath::Abs(iWon));
		}
		else{
			snprintf(sText, sizeof(sText), "%sNobody wins.", sBefore);
		}
	}
	else{
		snprintf(sText, sizeof(sText), "%s%s", sBefore, (this->Rules.Phase() == PHASE_DEALER) ? "The dealer plays." : "Your turn.");
	}
	this->ShowState(sText);
}

void BlackjackForm::OnButton(Component *pSender)
{
	int iButton = 0;
	while(pSender != this->pButtons[iButton] && pSender != this->pItems[iButton])
	{
		iButton++;
	}
	if(iButton < BUTTON_DEAL)
	{
		this->Rules.ChangeBet(iButton ? BLACKJACK_BET_STEP : -BLACKJACK_BET_STEP);
		this->ShowState("Choose your bet, then Deal.");
	}
	else if(iButton == BUTTON_DEAL)
	{
		this->Rules.Deal();
		this->ShowTurn(this->Rules.WasShuffled() ? "The cards were shuffled. " : "");
	}
	else{
		static const char *gBook[] = { "hit", "stay", "double", "split" };
		const uint uAction = (uint)(iButton - BUTTON_ACTION);
		const uint uAdvice = this->Rules.Advice();
		char sCoach[64];
		sCoach[0] = '\0';
		if(this->bCoach && uAction != uAdvice)
		{
			snprintf(sCoach, sizeof(sCoach), "Better: %s. ", gBook[uAdvice]);
		}
		else if(this->bCoach)
		{
			strcpy(sCoach, "Right! ");
		}
		this->Rules.Do(uAction);
		this->ShowTurn(sCoach);
	}
}

void BlackjackForm::OnDealerMoved(Component *pSender)
{
	if(this->Rules.Phase() == PHASE_BET)
	{
		this->ShowTurn("");
	}
}

void BlackjackForm::OnOptionsOpening(Component *pSender)
{
	this->CoachItem->SetChecked(this->bCoach);
	this->CountItem->SetChecked(this->bCount);
	for(int iItem = 0; iItem < DECK_CHOICES; iItem++)
	{
		this->pDeckItems[iItem]->SetChecked(gDecks[iItem] == this->Rules.Decks());
		this->pDeckItems[iItem]->SetEnabled(this->Rules.Phase() == PHASE_BET);
	}
}

void BlackjackForm::OnCoach(Component *pSender)
{
	this->bCoach = !this->bCoach;
	this->Saved.Set("coach", this->bCoach);
	this->Saved.Save();
}

void BlackjackForm::OnCount(Component *pSender)
{
	this->bCount = !this->bCount;
	this->Saved.Set("count", this->bCount);
	this->Saved.Save();
	this->View.SetShowCount(this->bCount);
}

void BlackjackForm::OnDecks(Component *pSender)
{
	for(int iItem = 0; iItem < DECK_CHOICES; iItem++)
	{
		if(pSender == this->pDeckItems[iItem])
		{
			this->Rules.SetDecks(gDecks[iItem]);
			this->Saved.Set("decks", gDecks[iItem]);
			this->Saved.Save();
			this->ShowState("New cards are in the shoe.");
		}
	}
}

void BlackjackForm::OnReset(Component *pSender)
{
	this->iSession = 0;
	this->Saved.Set("winnings", 0);
	this->Saved.Save();
	this->ShowState("The winnings are 0 again.");
}

void BlackjackForm::OnExit(Component *pSender)
{
	this->Close();
}

void BlackjackForm::OnAbout(Component *pSender)
{
	char sVerBlurb[255];
	char sVerTitle[255];

	snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
	snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

	MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
}

void BlackjackForm::OnHelp(Component *pSender)
{
	MessageBox::Show(this, "Get closer to 21 than the dealer, without going over it. Jacks, queens\n"
		"and kings are 10, and an ace is 1 or 11.\n\n"
		"Hit takes a card and Stay ends your hand. Double doubles the bet for\n"
		"exactly one more card. Split makes two hands of two equal cards.\n\n"
		"The dealer takes cards up to 16. An ace with a 10 is a blackjack, and\n"
		"pays 3 to 2. Equal hands win nothing.\n\n"
		"In the menu Options, the coach says after each decision if it was the\n"
		"best one. The count goes up with low cards and down with high ones:\n"
		"when it is high, the cards that are left are good for you.", "How to play");
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
