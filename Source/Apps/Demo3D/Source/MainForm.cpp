////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _DEMO3D_MAINFORM_CPP_
#define _DEMO3D_MAINFORM_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    MainForm, see MainForm.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "MainForm.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

MainForm::MainForm(void)
{
	this->bOneCpu = false;
	this->bNoLimit = false;
	this->View.Focus();
	this->View.Start();
}

void MainForm::OnOpening(Component *pSender)
{
	this->Turning->SetChecked(this->View.bTurning);
	this->OneCpu->SetChecked(this->bOneCpu);
	this->NoLimit->SetChecked(this->bNoLimit);
}

void MainForm::OnTurning(Component *pSender)
{
	this->View.bTurning = !this->View.bTurning;
}

void MainForm::OnRestart(Component *pSender)
{
	this->View.Restart();
}

void MainForm::OnOneCpu(Component *pSender)
{
	this->bOneCpu = !this->bOneCpu;
	this->View.Scene.Workers()->SetThreads(this->bOneCpu ? 1 : 0);
}

void MainForm::OnNoLimit(Component *pSender)
{
	this->bNoLimit = !this->bNoLimit;
	this->View.SetFrameRate(this->bNoLimit ? 0 : 60);
}

void MainForm::OnAbout(Component *pSender)
{
	char sVerBlurb[255];
	char sVerTitle[255];

	snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
	snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

	MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
}

void MainForm::OnSecond(Component *pSender)
{
	char sText[32];
	snprintf(sText, sizeof(sText), "%d fps", this->View.FramesPerSecond());
	this->Status.SetPanelText(this->FramesPanel, sText);
	snprintf(sText, sizeof(sText), "%d triangles", this->View.Scene.TriangleCount());
	this->Status.SetPanelText(this->TrianglesPanel, sText);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
