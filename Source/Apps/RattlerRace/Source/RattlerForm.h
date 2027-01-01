////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _RATTLERRACE_RATTLERFORM_H_
#define _RATTLERRACE_RATTLERFORM_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    RattlerForm: the form of RattlerForm.form.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game/Game.h"
#include "RattlerView.h"
#include "Resources.h"
#include "RattlerFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define COUNT_CHOICES	4		//0 to 3 balls or snakes.
#define START_CHOICES	3

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class RattlerForm : public RattlerFormDesign {
public:
	RattlerForm(void);

private:
	void OnNew(Component *pSender);
	void OnChanged(Component *pSender);
	void SaveSettings(void);
	static int IndexOf(Component *pSender, MenuItem **ppItems);
	void OnStart(Component *pSender);
	void OnSkill(Component *pSender);
	void OnSnakes(Component *pSender);
	void OnBalls(Component *pSender);
	void OnRelative(Component *pSender);
	void OnPause(Component *pSender);
	void OnExit(Component *pSender);
	void OnAbout(Component *pSender);
	void OnHelp(Component *pSender);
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
#endif
