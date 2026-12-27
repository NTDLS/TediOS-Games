////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _DEMO3D_CPP_
#define _DEMO3D_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Demo3D: displays what the Game3D library can do, and how fast. W, A, S and D walk, the mouse looks around after a click
        in the picture, and Esc gives it back.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/sprintf.H"
#include "Common/Game3D/Game3D.h"
#include "TOSVersion.H"
#include "MainFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MainForm : public MainFormDesign {
public:
	MainForm(void)
	{
		this->bOneCpu = false;
		this->bNoLimit = false;
		this->View.Focus();
		this->View.Start();
	}

private:
	void OnOpening(Component *pSender)
	{
		this->Turning->SetChecked(this->View.bTurning);
		this->OneCpu->SetChecked(this->bOneCpu);
		this->NoLimit->SetChecked(this->bNoLimit);
	}

	void OnTurning(Component *pSender) { this->View.bTurning = !this->View.bTurning; }
	void OnRestart(Component *pSender) { this->View.Restart(); }

	void OnOneCpu(Component *pSender)
	{
		this->bOneCpu = !this->bOneCpu;
		this->View.Scene.Workers()->SetThreads(this->bOneCpu ? 1 : 0);
	}

	void OnNoLimit(Component *pSender)
	{
		this->bNoLimit = !this->bNoLimit;
		this->View.SetFrameRate(this->bNoLimit ? 0 : 60);
	}

	void OnAbout(Component *pSender)
	{
		char sVerBlurb[255];
		char sVerTitle[255];

		snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
		snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

		MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
	}

	void OnSecond(Component *pSender)
	{
		char sText[32];
		snprintf(sText, sizeof(sText), "%d fps", this->View.FramesPerSecond());
		this->Status.SetPanelText(this->FramesPanel, sText);
		snprintf(sText, sizeof(sText), "%d triangles", this->View.Scene.TriangleCount());
		this->Status.SetPanelText(this->TrianglesPanel, sText);
	}

	bool bOneCpu;
	bool bNoLimit;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern "C" int ApplicationMain(void)
{
	MainForm Main;
	return Application::Run(&Main);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
