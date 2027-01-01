////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _RACER_RACERFORM_CPP_
#define _RACER_RACERFORM_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    RacerForm, see RacerForm.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "RacerForm.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

RacerForm::RacerForm(void)
{
	this->pSizes[0] = this->Size480Item;
	this->pSizes[1] = this->Size640Item;
	this->pSizes[2] = this->Size960Item;
	this->pSizes[3] = this->Size1280Item;
	this->View.Start();
	this->View.Focus();
}

void RacerForm::OnNew(Component *pSender)
{
	this->View.StartRace();
}

void RacerForm::OnPause(Component *pSender)
{
	this->View.TogglePause();
}

void RacerForm::OnTitle(Component *pSender)
{
	this->View.ShowTitle();
}

void RacerForm::OnExit(Component *pSender)
{
	this->Close();
}

void RacerForm::OnCamera(Component *pSender)
{
	this->View.NextCamera();
}

void RacerForm::OnMirror(Component *pSender)
{
	this->View.ToggleMirror();
}

void RacerForm::OnDetails(Component *pSender)
{
	this->View.ToggleDetails();
}

void RacerForm::OnSize(Component *pSender)
{
	for(int iSize = 0; iSize < VIEW_SIZES; iSize++)
	{
		if(pSender == this->pSizes[iSize])
		{
			this->View.SetPictureSize(iSize);
		}
	}
}

void RacerForm::OnMenu(Component *pSender)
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

void RacerForm::OnAbout(Component *pSender)
{
	char sVerBlurb[255];
	char sVerTitle[255];

	snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
	snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

	MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
}

void RacerForm::OnHelp(Component *pSender)
{
	MessageBox::Show(this, "Up or W: faster\nDown or S: brake, and back when the car stands\nLeft and Right, or A and D: steer\nSpace: hand brake, to slide around a curve\n"
		"R: back on the road\nC: another camera\nM: the mirror\nF: frames per second\nP or Esc: pause\n\nClose behind another car there is less wind: use that to pass it.",
		"Keys", MB_OK, ICON_INFORMATION);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
