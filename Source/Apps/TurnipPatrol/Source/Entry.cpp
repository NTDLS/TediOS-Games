////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_ENTRY_CPP_
#define _TURNIPPATROL_ENTRY_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Turnip Patrol: a gnome pushes hay bales around the garden to catch the moles that took its turnips.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "PatrolView.h"
#include "TOSVersion.H"
#include "PatrolFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define START_CHOICES		4
#define SCORE_COUNT			10
#define PLAYER_NAME_SIZE	32

static const int gStartLevels[START_CHOICES] = { 1, 4, 7, 10 };
static const char *gSkillNames[PATROL_SKILLS] = { "Easy", "Normal", "Hard" };

//One line of the high scores.
typedef struct _tag_PatrolScore {
	int iScore;						//0 for a line that is not used.
	int iLevel;
	int iSkill;
	char sName[PLAYER_NAME_SIZE];
} PATROLSCORE;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class PatrolForm : public PatrolFormDesign {
public:
	PatrolForm(void) : Saved("TurnipPatrol")
	{
		this->iSkill = GameMath::Clamp(this->Saved.Get("skill", 1), 0, PATROL_SKILLS - 1);
		this->iStart = GameMath::Clamp(this->Saved.Get("start", 0), 0, START_CHOICES - 1);
		this->bSound = this->Saved.Get("sound", 1) != 0;
		this->pStartItems[0] = this->Level1Item;
		this->pStartItems[1] = this->Level4Item;
		this->pStartItems[2] = this->Level7Item;
		this->pStartItems[3] = this->Level10Item;
		this->pSkillItems[0] = this->EasyItem;
		this->pSkillItems[1] = this->NormalItem;
		this->pSkillItems[2] = this->HardItem;
		this->LoadScores();
		this->View.Changed.Add(this, &PatrolForm::OnChanged);
		this->View.GameOver.Add(this, &PatrolForm::OnGameOver);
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
		for(int iItem = 0; iItem < PATROL_SKILLS; iItem++)
		{
			this->pSkillItems[iItem]->SetChecked(iItem == this->iSkill);
		}
		this->SoundItem->SetChecked(this->bSound);
		this->View.SetSound(this->bSound);
		this->View.NewGame(gStartLevels[this->iStart], this->iSkill);
	}

	void OnChanged(Component *pSender)
	{
		PatrolGame *pGame = this->View.Game();
		char sText[48];
		snprintf(sText, sizeof(sText), "Score %d", pGame->Score());
		this->Status.SetText(sText);
		snprintf(sText, sizeof(sText), "Level %d", pGame->Level());
		this->Status.SetPanelText(this->LevelPanel, sText);
		snprintf(sText, sizeof(sText), "Moles %d", pGame->MolesLeft());
		this->Status.SetPanelText(this->MolePanel, sText);
		snprintf(sText, sizeof(sText), "Lives %d", this->View.Lives());
		this->Status.SetPanelText(this->LivesPanel, sText);
		snprintf(sText, sizeof(sText), "Best %d", GameMath::Max(this->Scores[0].iScore, pGame->Score()));
		this->Status.SetPanelText(this->BestPanel, sText);
	}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//The high scores, in Settings.yaml as "score1: 1200,3,1,Name" and so on.

	void LoadScores(void)
	{
		memset(this->Scores, 0, sizeof(this->Scores));
		for(int iRank = 0; iRank < SCORE_COUNT; iRank++)
		{
			char sKey[APPSETTINGS_NAME_SIZE];
			snprintf(sKey, sizeof(sKey), "score%d", iRank + 1);
			const char *sLine = this->Saved.GetText(sKey);
			PATROLSCORE *pScore = &this->Scores[iRank];
			int iNumbers[3] = { 0, 0, 0 };
			for(int iNumber = 0; iNumber < 3; iNumber++)
			{
				iNumbers[iNumber] = atoi(sLine);
				while(*sLine && *sLine++ != ',')
				{
				}
			}
			pScore->iScore = iNumbers[0];
			pScore->iLevel = iNumbers[1];
			pScore->iSkill = GameMath::Clamp(iNumbers[2], 0, PATROL_SKILLS - 1);
			snprintf(pScore->sName, sizeof(pScore->sName), "%s", sLine);
		}
	}

	void SaveScores(void)
	{
		for(int iRank = 0; iRank < SCORE_COUNT && this->Scores[iRank].iScore > 0; iRank++)
		{
			const PATROLSCORE *pScore = &this->Scores[iRank];
			char sKey[APPSETTINGS_NAME_SIZE];
			char sLine[APPSETTINGS_TEXT_SIZE];
			snprintf(sKey, sizeof(sKey), "score%d", iRank + 1);
			snprintf(sLine, sizeof(sLine), "%d,%d,%d,%s", pScore->iScore, pScore->iLevel, pScore->iSkill, pScore->sName);
			this->Saved.SetText(sKey, sLine);
		}
		this->Saved.Save();
	}

	//Asks for the name when the score is one of the best.
	void OnGameOver(Component *pSender)
	{
		PatrolGame *pGame = this->View.Game();
		const int iScore = pGame->Score();
		const int iLevel = pGame->Level();
		if(iScore <= 0 || iScore <= this->Scores[SCORE_COUNT - 1].iScore)
		{
			return;
		}
		char sName[PLAYER_NAME_SIZE];
		snprintf(sName, sizeof(sName), "%s", this->Saved.GetText("player", "Gnome"));
		if(!InputBox::Show(this, "High score", "Your name for the high scores:", sName, sizeof(sName)) || !*sName)
		{
			snprintf(sName, sizeof(sName), "Gnome");
		}
		int iRank = SCORE_COUNT - 1;
		for(; iRank > 0 && iScore > this->Scores[iRank - 1].iScore; iRank--)
		{
			this->Scores[iRank] = this->Scores[iRank - 1];
		}
		this->Scores[iRank].iScore = iScore;
		this->Scores[iRank].iLevel = iLevel;
		this->Scores[iRank].iSkill = this->iSkill;
		snprintf(this->Scores[iRank].sName, sizeof(this->Scores[iRank].sName), "%s", sName);
		this->Saved.SetText("player", sName);
		this->SaveScores();
		this->OnScores(NULL);
	}

	void OnScores(Component *pSender)
	{
		char sText[1024];
		snprintf(sText, sizeof(sText), "There are none yet.");
		int iLength = 0;
		for(int iRank = 0; iRank < SCORE_COUNT && this->Scores[iRank].iScore > 0; iRank++)
		{
			const PATROLSCORE *pScore = &this->Scores[iRank];
			snprintf(sText + iLength, sizeof(sText) - iLength, "%s%d.  %d  %s  (level %d, %s)", iRank ? "\n" : "", iRank + 1, pScore->iScore,
				pScore->sName, pScore->iLevel, gSkillNames[pScore->iSkill]);
			iLength = strlen(sText);
		}
		MessageBox::Show(this, sText, "High scores");
	}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//The menu.

	//Both start a new game.
	void SaveSettings(void)
	{
		this->Saved.Set("start", this->iStart);
		this->Saved.Set("skill", this->iSkill);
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

	//The game goes on.
	void OnSound(Component *pSender)
	{
		this->bSound = !this->bSound;
		this->SoundItem->SetChecked(this->bSound);
		this->View.SetSound(this->bSound);
		this->Saved.Set("sound", this->bSound);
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
		//The box breaks the lines.
		MessageBox::Show(this, "Moles took your turnips. Push the hay bales, one or a whole row of them, until a mole has no free "
			"cell around it, also not diagonally. It then gives up and leaves a turnip: walk over it to pick it up. A level "
			"is done when all its moles are caught. A mole that reaches you costs a life.\n\n"
			"Stones do not move. Nettles sting. Mud holds you for a moment. Pumpkins roll on and smash what they hit. "
			"Molehills send more moles. A bale flattens nettles, fills mud and plugs a molehill.\n\n"
			"Arrows or W A S D walk and push. A click next to you is a step, farther away you walk there. Space, P or F3 "
			"is a pause, F2 a new game. You get an extra life for every 5000 points.", "How to play");
	}

	MenuItem *pStartItems[START_CHOICES];
	MenuItem *pSkillItems[PATROL_SKILLS];
	int iStart;					//The index in gStartLevels.
	int iSkill;
	bool bSound;
	PATROLSCORE Scores[SCORE_COUNT];	//The best one first.
	AppSettings Saved;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern "C" int ApplicationMain(void)
{
	if(!Application::Initialize())
	{
		return 1; //Not started from Desktop.
	}
	PatrolForm *pMain = new PatrolForm(); //Too large for the stack.
	const int iResult = Application::Run(pMain);
	delete pMain;
	return iResult;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
