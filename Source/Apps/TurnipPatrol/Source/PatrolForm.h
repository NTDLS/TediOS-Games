////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _TURNIPPATROL_PATROLFORM_H_
#define _TURNIPPATROL_PATROLFORM_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    PatrolForm: the form of PatrolForm.form.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "PatrolView.h"
#include "Resources.h"
#include "PatrolFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define START_CHOICES		4
#define SCORE_COUNT			10
#define PLAYER_NAME_SIZE	32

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
	PatrolForm(void);

private:
	void OnNew(Component *pSender);
	void OnChanged(Component *pSender);
	void LoadScores(void);
	void SaveScores(void);
	void OnGameOver(Component *pSender);
	void OnScores(Component *pSender);
	void SaveSettings(void);
	static int IndexOf(Component *pSender, MenuItem **ppItems);
	void OnStart(Component *pSender);
	void OnSkill(Component *pSender);
	void OnSound(Component *pSender);
	void OnPause(Component *pSender);
	void OnExit(Component *pSender);
	void OnAbout(Component *pSender);
	void OnHelp(Component *pSender);
	MenuItem *pStartItems[START_CHOICES];
	MenuItem *pSkillItems[PATROL_SKILLS];
	int iStart;					//The index in gStartLevels.
	int iSkill;
	bool bSound;
	PATROLSCORE Scores[SCORE_COUNT];	//The best one first.
	AppSettings Saved;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
