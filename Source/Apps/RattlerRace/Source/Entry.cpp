////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _RATTLERRACE_ENTRY_CPP_
#define _RATTLERRACE_ENTRY_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Rattler Race: a snake that eats its way through 30 rooms, with balls and other snakes if you like.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "RattlerView.h"
#include "TOSVersion.H"
#include "RattlerFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define COUNT_CHOICES	4		//0 to 3 balls or snakes.
#define START_CHOICES	3

static const int gStartRooms[START_CHOICES] = { 1, 11, 21 };

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class RattlerForm : public RattlerFormDesign {
public:
	RattlerForm(void) : Saved("RattlerRace")
	{
		this->iSkill = GameMath::Clamp(this->Saved.Get("skill", 0), 0, RATTLER_SKILLS - 1);
		this->iSnakes = GameMath::Clamp(this->Saved.Get("snakes", 1), 0, COUNT_CHOICES - 1);
		this->iBalls = GameMath::Clamp(this->Saved.Get("balls", 0), 0, COUNT_CHOICES - 1);
		this->iStart = GameMath::Clamp(this->Saved.Get("start", 0), 0, START_CHOICES - 1);
		this->bRelative = this->Saved.Get("relative", 0) != 0;
		this->bCounted = false;
		this->pStartItems[0] = this->Room1Item;
		this->pStartItems[1] = this->Room11Item;
		this->pStartItems[2] = this->Room21Item;
		this->pSkillItems[0] = this->BeginnerItem;
		this->pSkillItems[1] = this->IntermediateItem;
		this->pSkillItems[2] = this->AdvancedItem;
		this->pSkillItems[3] = this->ExpertItem;
		this->pSnakeItems[0] = this->NoSnakesItem;
		this->pSnakeItems[1] = this->OneSnakeItem;
		this->pSnakeItems[2] = this->TwoSnakesItem;
		this->pSnakeItems[3] = this->ThreeSnakesItem;
		this->pBallItems[0] = this->NoBallsItem;
		this->pBallItems[1] = this->OneBallItem;
		this->pBallItems[2] = this->TwoBallsItem;
		this->pBallItems[3] = this->ThreeBallsItem;
		this->View.Changed.Add(this, &RattlerForm::OnChanged);
		this->View.Focus();
		this->OnNew(NULL);
		this->View.Start();
	}

private:
	void OnNew(Component *pSender)
	{
		for(int iItem = 0; iItem < START_CHOICES; iItem++)
		{
			this->pStartItems[iItem]->SetChecked(iItem == this->iStart);
		}
		for(int iItem = 0; iItem < RATTLER_SKILLS; iItem++)
		{
			this->pSkillItems[iItem]->SetChecked(iItem == this->iSkill);
		}
		for(int iItem = 0; iItem < COUNT_CHOICES; iItem++)
		{
			this->pSnakeItems[iItem]->SetChecked(iItem == this->iSnakes);
			this->pBallItems[iItem]->SetChecked(iItem == this->iBalls);
		}
		this->RelativeItem->SetChecked(this->bRelative);
		this->bCounted = false;
		this->View.SetRelative(this->bRelative);
		this->View.NewGame(gStartRooms[this->iStart], this->iSkill, this->iSnakes, this->iBalls);
	}

	void OnChanged(Component *pSender)
	{
		RattlerGame *pGame = this->View.Game();
		char sBest[APPSETTINGS_NAME_SIZE];
		snprintf(sBest, sizeof(sBest), "best_%d", pGame->Skill());
		const int iBest = this->Saved.Get(sBest);
		const bool bOver = this->View.State() == RACE_OVER || this->View.State() == RACE_WON;
		const bool bNew = bOver && !this->bCounted && pGame->Score() > iBest;
		char sText[48];
		snprintf(sText, sizeof(sText), bNew ? "Score %d: the best so far!" : "Score %d", pGame->Score());
		if(!bOver || !this->bCounted)
		{
			this->Status.SetText(sText);
		}
		this->bCounted = bOver;
		if(bNew)
		{
			this->Saved.Set(sBest, pGame->Score());
			this->Saved.Save();
		}
		snprintf(sText, sizeof(sText), pGame->IsOpen() ? "Go out!" : "Apples %d", pGame->ApplesLeft());
		this->Status.SetPanelText(this->ApplePanel, sText);
		snprintf(sText, sizeof(sText), pGame->IsLate() ? "Late %d" : "Time %d", pGame->SecondsLeft());
		this->Status.SetPanelText(this->TimePanel, sText);
		snprintf(sText, sizeof(sText), "Lives %d", this->View.Lives());
		this->Status.SetPanelText(this->LivesPanel, sText);
		snprintf(sText, sizeof(sText), "Best %d", GameMath::Max(iBest, pGame->Score()));
		this->Status.SetPanelText(this->BestPanel, sText);
	}

	//All of these start a new game.
	void SaveSettings(void)
	{
		this->Saved.Set("start", this->iStart);
		this->Saved.Set("skill", this->iSkill);
		this->Saved.Set("snakes", this->iSnakes);
		this->Saved.Set("balls", this->iBalls);
		this->Saved.Save();
		this->OnNew(NULL);
	}

	//Which of the items was chosen.
	static int IndexOf(Component *pSender, MenuItem **ppItems)
	{
		int iItem = 0;
		while(ppItems[iItem] != pSender)
		{
			iItem++;
		}
		return iItem;
	}

	void OnStart(Component *pSender)
	{
		this->iStart = IndexOf(pSender, this->pStartItems);
		this->SaveSettings();
	}

	void OnSkill(Component *pSender)
	{
		this->iSkill = IndexOf(pSender, this->pSkillItems);
		this->SaveSettings();
	}

	void OnSnakes(Component *pSender)
	{
		this->iSnakes = IndexOf(pSender, this->pSnakeItems);
		this->SaveSettings();
	}

	void OnBalls(Component *pSender)
	{
		this->iBalls = IndexOf(pSender, this->pBallItems);
		this->SaveSettings();
	}

	//The game goes on with it.
	void OnRelative(Component *pSender)
	{
		this->bRelative = !this->bRelative;
		this->RelativeItem->SetChecked(this->bRelative);
		this->View.SetRelative(this->bRelative);
		this->Saved.Set("relative", this->bRelative);
		this->Saved.Save();
	}

	void OnPause(Component *pSender) { this->View.Pause(); }
	void OnExit(Component *pSender) { this->Close(); }

	void OnAbout(Component *pSender)
	{
		char sVerBlurb[255];
		char sVerTitle[255];

		snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
		snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

		MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
	}

	void OnHelp(Component *pSender)
	{
		MessageBox::Show(this, "Steer with the arrow keys or W A S D. Eat all apples of the room, then\n"
			"leave through the door at the top. Walls, balls, your own body and the\n"
			"other snakes cost a life, and you have three.\n\n"
			"Be quick: when the time is over, more apples come and you get fewer\n"
			"points. A gold apple is worth more, but makes you longer. Every apple\n"
			"that another snake eats costs you points, and you get some when it has\n"
			"nowhere to go.\n\n"
			"There are 30 rooms. Space or F3 is a pause. With \"Turn left and right\n"
			"only\" in the menu Options, the keys turn the snake as it sees it.", "How to play");
	}

	MenuItem *pStartItems[START_CHOICES];
	MenuItem *pSkillItems[RATTLER_SKILLS];
	MenuItem *pSnakeItems[COUNT_CHOICES];
	MenuItem *pBallItems[COUNT_CHOICES];
	int iStart;					//The index in gStartRooms.
	int iSkill;
	int iSnakes;
	int iBalls;
	bool bRelative;
	bool bCounted;				//The end of this game was looked at.
	AppSettings Saved;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern "C" int ApplicationMain(void)
{
	if(!Application::Initialize())
	{
		return 1; //Not started from Desktop.
	}
	RattlerForm *pMain = new RattlerForm(); //Too large for the stack.
	const int iResult = Application::Run(pMain);
	delete pMain;
	return iResult;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
