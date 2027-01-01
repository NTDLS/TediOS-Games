////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _SNAKE_SNAKEFORM_CPP_
#define _SNAKE_SNAKEFORM_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    SnakeForm, see SnakeForm.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "SnakeForm.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static const char * const gBestNames[SPEED_COUNT] = { "best_slow", "best_normal", "best_fast" };	//In the file of the high scores.

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

SnakeForm::SnakeForm(void) : Saved("Snake")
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

void SnakeForm::OnNew(Component *pSender)
{
	for(int iItem = 0; iItem < SPEED_COUNT; iItem++)
	{
		this->pSpeedItems[iItem]->SetChecked(iItem == this->iSpeed);
	}
	this->WallsItem->SetChecked(this->bWalls);
	this->View.NewGame(this->iSpeed, this->bWalls);
}

void SnakeForm::OnPause(Component *pSender)
{
	this->View.Pause();
}

void SnakeForm::OnExit(Component *pSender)
{
	this->Close();
}

void SnakeForm::OnAbout(Component *pSender)
{
	char sVerBlurb[255];
	char sVerTitle[255];

	snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
	snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

	MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
}

//Both settings only change with a new game.
void SnakeForm::SaveSettings(void)
{
	this->Saved.Set("speed", this->iSpeed);
	this->Saved.Set("walls", this->bWalls);
	this->Saved.Save();
	this->OnNew(NULL);
}

void SnakeForm::OnSpeed(Component *pSender)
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

void SnakeForm::OnWalls(Component *pSender)
{
	this->bWalls = !this->bWalls;
	this->SaveSettings();
}

void SnakeForm::OnScore(Component *pSender)
{
	char sText[32];
	snprintf(sText, sizeof(sText), "Score %d", this->View.Score());
	this->Status.SetText(sText);
	snprintf(sText, sizeof(sText), "Length %d", this->View.Length());
	this->Status.SetPanelText(this->LengthPanel, sText);
	snprintf(sText, sizeof(sText), "Best %d", GameMath::Max(this->Saved.Get(gBestNames[this->iSpeed]), this->View.Score()));
	this->Status.SetPanelText(this->BestPanel, sText);
}

void SnakeForm::OnGameOver(Component *pSender)
{
	if(this->View.Score() > this->Saved.Get(gBestNames[this->iSpeed]))
	{
		this->Saved.Set(gBestNames[this->iSpeed], this->View.Score());
		this->Saved.Save();
		this->Status.SetText("A new high score!");
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
