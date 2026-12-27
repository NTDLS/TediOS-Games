////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _SNAKE_ENTRY_CPP_
#define _SNAKE_ENTRY_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Snake: an example of a game that draws all the time, see GameView. SnakeGame has the rules, and SnakeView the drawing.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "SnakeView.h"
#include "TOSVersion.H"
#include "SnakeFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define SPEED_COUNT		3

static const char * const gBestNames[SPEED_COUNT] = { "best_slow", "best_normal", "best_fast" };	//In the file of the high scores.

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class SnakeForm : public SnakeFormDesign {
public:
	SnakeForm(void) : Saved("Snake")
	{
		this->iSpeed = GameMath::Clamp(this->Saved.Get("speed", 1), 0, SPEED_COUNT - 1);
		this->bWalls = this->Saved.Get("walls", 1) != 0;
		this->pSpeedItems[0] = this->SlowItem;
		this->pSpeedItems[1] = this->NormalItem;
		this->pSpeedItems[2] = this->FastItem;
		this->View.ScoreChanged.Add(this, &SnakeForm::OnScore);
		this->View.GameOver.Add(this, &SnakeForm::OnGameOver);
		this->View.Focus();
		this->OnNew(NULL);
		this->View.Start();
	}

private:
	void OnNew(Component *pSender)
	{
		for(int iItem = 0; iItem < SPEED_COUNT; iItem++)
		{
			this->pSpeedItems[iItem]->SetChecked(iItem == this->iSpeed);
		}
		this->WallsItem->SetChecked(this->bWalls);
		this->View.NewGame(this->iSpeed, this->bWalls);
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


	//Both settings only change with a new game.
	void SaveSettings(void)
	{
		this->Saved.Set("speed", this->iSpeed);
		this->Saved.Set("walls", this->bWalls);
		this->Saved.Save();
		this->OnNew(NULL);
	}

	void OnSpeed(Component *pSender)
	{
		for(int iItem = 0; iItem < SPEED_COUNT; iItem++)
		{
			if(pSender == this->pSpeedItems[iItem])
			{
				this->iSpeed = iItem;
			}
		}
		this->SaveSettings();
	}

	void OnWalls(Component *pSender)
	{
		this->bWalls = !this->bWalls;
		this->SaveSettings();
	}

	void OnScore(Component *pSender)
	{
		char sText[32];
		snprintf(sText, sizeof(sText), "Score %d", this->View.Score());
		this->Status.SetText(sText);
		snprintf(sText, sizeof(sText), "Length %d", this->View.Length());
		this->Status.SetPanelText(this->LengthPanel, sText);
		snprintf(sText, sizeof(sText), "Best %d", GameMath::Max(this->Saved.Get(gBestNames[this->iSpeed]), this->View.Score()));
		this->Status.SetPanelText(this->BestPanel, sText);
	}

	void OnGameOver(Component *pSender)
	{
		if(this->View.Score() > this->Saved.Get(gBestNames[this->iSpeed]))
		{
			this->Saved.Set(gBestNames[this->iSpeed], this->View.Score());
			this->Saved.Save();
			this->Status.SetText("A new high score!");
		}
	}

	MenuItem *pSpeedItems[SPEED_COUNT];
	int iSpeed;
	bool bWalls;
	AppSettings Saved;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern "C" int ApplicationMain(void)
{
	if(!Application::Initialize())
	{
		return 1; //Not started from Desktop.
	}
	SnakeForm *pMain = new SnakeForm(); //Too large for the stack.
	const int iResult = Application::Run(pMain);
	delete pMain;
	return iResult;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
