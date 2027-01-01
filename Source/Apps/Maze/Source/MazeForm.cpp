////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _MAZE_MAZEFORM_CPP_
#define _MAZE_MAZEFORM_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    MazeForm, see MazeForm.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "MazeForm.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define MAX_MAZE_NUMBER		999999

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

MazeForm::MazeForm(void) : Saved("Maze")
{
	this->View.GameOver.Add(this, &MazeForm::OnProgress);
	this->View.LevelDone.Add(this, &MazeForm::OnProgress);
	this->View.Focus();
}

//Displays the first maze. False if the pictures are missing.
bool MazeForm::Start(int iNumber)
{
	if(!this->View.Load())
	{
		char sText[160];
		snprintf(sText, sizeof(sText), "The pictures of the maze:\n%s", this->View.ErrorText());
		MessageBox::Show(NULL, sText, "Maze", MB_OK, ICON_ERROR);
		return false;
	}
	this->StartGame((iNumber > 0) ? iNumber : this->AnyNumber());
	this->View.Start();
	return true;
}

int MazeForm::AnyNumber(void)
{
	return this->Dice.Range(1, MAX_MAZE_NUMBER);
}

void MazeForm::StartGame(int iNumber)
{
	this->iNumber = iNumber;
	this->View.NewGame((uint)iNumber);
	this->ShowBest();
}

void MazeForm::ShowBest(void)
{
	char sText[80];
	snprintf(sText, sizeof(sText), "Maze %d - best score %d, best level %d", this->iNumber, this->Saved.Get("best_score"),
		this->Saved.Get("best_level", 1));
	this->Status.SetText(sText);
}

//After every level and at the end, so that a score is not lost when the form is closed.
void MazeForm::OnProgress(Component *pSender)
{
	MazeWorld *pWorld = this->View.World();
	if(pWorld->Score() > this->Saved.Get("best_score") || pWorld->Level() > this->Saved.Get("best_level", 1))
	{
		this->Saved.Set("best_score", GameMath::Max(pWorld->Score(), this->Saved.Get("best_score")));
		this->Saved.Set("best_level", GameMath::Max(pWorld->Level(), this->Saved.Get("best_level", 1)));
		this->Saved.Save();
		this->ShowBest();
	}
}

void MazeForm::OnSecond(Component *pSender)
{
	char sText[16];
	snprintf(sText, sizeof(sText), "%d fps", this->View.FramesPerSecond());
	this->Status.SetPanelText(this->FramesPanel, sText);
}

void MazeForm::OnNew(Component *pSender)
{
	this->StartGame(this->AnyNumber());
}

void MazeForm::OnAgain(Component *pSender)
{
	this->StartGame(this->iNumber);
}

void MazeForm::OnMap(Component *pSender)
{
	this->View.ToggleMap();
}

void MazeForm::OnOpening(Component *pSender)
{
	this->MapItem->SetChecked(this->View.IsMapShown());
}

void MazeForm::OnExit(Component *pSender)
{
	this->Close();
}

void MazeForm::OnAbout(Component *pSender)
{
	char sVerBlurb[255];
	char sVerTitle[255];

	snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
	snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

	MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
