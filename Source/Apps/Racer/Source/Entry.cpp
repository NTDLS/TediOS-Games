////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _RACER_ENTRY_CPP_
#define _RACER_ENTRY_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Racer: a race with cars against the computer, on three tracks. Everything in the picture is three-dimensional and drawn by the CPUs, all of
        them at once.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "RacerView.h"
#include "TOSVersion.H"
#include "RacerFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class RacerForm : public RacerFormDesign {
public:
	RacerForm(void)
	{
		this->pSizes[0] = this->Size480Item;
		this->pSizes[1] = this->Size640Item;
		this->pSizes[2] = this->Size960Item;
		this->pSizes[3] = this->Size1280Item;
		this->View.Start();
		this->View.Focus();
	}

private:
	void OnNew(Component *pSender) { this->View.StartRace(); }
	void OnPause(Component *pSender) { this->View.TogglePause(); }
	void OnTitle(Component *pSender) { this->View.ShowTitle(); }
	void OnExit(Component *pSender) { this->Close(); }
	void OnCamera(Component *pSender) { this->View.NextCamera(); }
	void OnMirror(Component *pSender) { this->View.ToggleMirror(); }
	void OnDetails(Component *pSender) { this->View.ToggleDetails(); }

	void OnSize(Component *pSender)
	{
		for(int iSize = 0; iSize < VIEW_SIZES; iSize++)
		{
			if(pSender == this->pSizes[iSize])
			{
				this->View.SetPictureSize(iSize);
			}
		}
	}

	void OnMenu(Component *pSender)
	{
		this->Pause->SetEnabled(this->View.IsPlaying());
		this->Pause->SetChecked(this->View.IsPaused());
		this->Mirror->SetChecked(this->View.HasMirror());
		this->Details->SetChecked(this->View.HasDetails());
		for(int iSize = 0; iSize < VIEW_SIZES; iSize++)
		{
			this->pSizes[iSize]->SetChecked(iSize == this->View.PictureSize());
		}
	}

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
		MessageBox::Show(this, "Up or W: faster\nDown or S: brake, and back when the car stands\nLeft and Right, or A and D: steer\nSpace: hand brake, to slide around a curve\n"
			"R: back on the road\nC: another camera\nM: the mirror\nF: frames per second\nP or Esc: pause\n\nClose behind another car there is less wind: use that to pass it.",
			"Keys", MB_OK, ICON_INFORMATION);
	}

	MenuItem *pSizes[VIEW_SIZES];
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern "C" int ApplicationMain(void)
{
	if(!Application::Initialize())
	{
		return 1; //Not started from Desktop.
	}
	RacerForm *pMain = new RacerForm(); //Too large for the stack.
	const int iResult = Application::Run(pMain);
	delete pMain;
	return iResult;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
