////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _MODELVIEW_MODELVIEWFORM_CPP_
#define _MODELVIEW_MODELVIEWFORM_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    ModelViewForm, see ModelViewForm.h.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "ModelViewForm.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define READ_AT_ONCE		16		//Files of a directory.
#define ZOOM_STEP			1.15f

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

ModelViewForm::ModelViewForm(void)
{
	this->sDirectory[0] = '\0';
	this->iModels = 0;
	this->iModel = 0;
	this->iColor = 0;
	this->pColorItems[0] = this->BlueItem;
	this->pColorItems[1] = this->ClayItem;
	this->pColorItems[2] = this->GoldItem;
	this->pColorItems[3] = this->WhiteItem;
	this->View.Focus();
	this->View.Start();
}

//Displays this file, or the first one of those that come with it.
void ModelViewForm::Open(const char *sPath)
{
	char sFull[APPLICATION_MAX_PATH];
	if(sPath[0] && FullPath(sPath, sFull))
	{
		const int iSlash = LastIndexOf(sFull, '\\');
		char sName[APPLICATION_MAX_PATH];
		strcpy(sName, sFull + iSlash + 1);
		sFull[iSlash + 1] = '\0';
		this->ReadDirectory(sFull, sName);
	}
	else{
		AppSettings::GetPath("ModelView", "", sFull);
		this->ReadDirectory(sFull, NULL);
	}
	this->ShowModel();
}

bool ModelViewForm::IsModel(const SYSFILEINFO *pFile)
{
	const int iDot = LastIndexOf(pFile->sName, '.');
	return !(pFile->uAttributes & FILEATTRIB_DIRECTORY) && iDot >= 0 && strcmpi(pFile->sName + iDot, ".obj") == 0;
}

//The models of a directory by name, with sName as the current one even if it does not end in .obj. sNewDirectory ends in a
//	backslash.
void ModelViewForm::ReadDirectory(const char *sNewDirectory, const char *sName)
{
	strcpy(this->sDirectory, sNewDirectory);
	this->iModels = 0;
	this->iModel = 0;
	if(sName)
	{
		this->AddModel(sName);
	}

	char sRead[APPLICATION_MAX_PATH];
	strcpy(sRead, sNewDirectory);
	const int iLength = strlen(sRead);
	if(iLength > 3)
	{
		sRead[iLength - 1] = '\0'; //"C:\\" keeps its backslash.
	}
	SYSFILEINFO *pFiles = new SYSFILEINFO[READ_AT_ONCE];
	uint uPosition = 0;
	uint uRead;
	while((uRead = FileSystem::ReadDirectory(sRead, &uPosition, pFiles, READ_AT_ONCE)) != 0 && uRead != FILE_ERROR)
	{
		for(uint uFile = 0; uFile < uRead; uFile++)
		{
			if(IsModel(&pFiles[uFile]))
			{
				this->AddModel(pFiles[uFile].sName);
			}
		}
	}
	delete [] pFiles;
	for(int iItem = 0; sName && iItem < this->iModels; iItem++)
	{
		if(strcmpi(this->sModels[iItem], sName) == 0)
		{
			this->iModel = iItem;
		}
	}
}

//In its place by name. Nothing if it is there already.
void ModelViewForm::AddModel(const char *sName)
{
	int iPlace = 0;
	while(iPlace < this->iModels && strcmpi(this->sModels[iPlace], sName) < 0)
	{
		iPlace++;
	}
	if(this->iModels == MAX_MODELS || strlen(sName) >= FILE_MAX_NAME || (iPlace < this->iModels && strcmpi(this->sModels[iPlace], sName) == 0))
	{
		return;
	}
	memmove(this->sModels[iPlace + 1], this->sModels[iPlace], (this->iModels - iPlace) * sizeof(this->sModels[0]));
	strcpy(this->sModels[iPlace], sName);
	this->iModels++;
}

void ModelViewForm::ShowModel(void)
{
	char sText[APPLICATION_MAX_PATH + FILE_MAX_NAME];
	if(!this->iModels)
	{
		this->Status.SetText("Ctrl+O opens a model");
		return;
	}
	snprintf(sText, sizeof(sText), "%s%s", this->sDirectory, this->sModels[this->iModel]);
	if(strlen(sText) < APPLICATION_MAX_PATH)
	{
		this->View.Load(sText);
	}
	this->Status.SetText(sText);
	snprintf(sText, sizeof(sText), "%s - ModelView", this->sModels[this->iModel]);
	this->SetText(sText);
	snprintf(sText, sizeof(sText), "%d of %d", this->iModel + 1, this->iModels);
	this->Status.SetPanelText(this->PlacePanel, sText);
	snprintf(sText, sizeof(sText), "%d triangles", this->View.Shape()->TriangleCount());
	this->Status.SetPanelText(this->TrianglesPanel, sText);
}

//iStep is 1 or -1. The first one comes after the last.
void ModelViewForm::Go(int iStep)
{
	if(this->iModels)
	{
		this->iModel = (this->iModel + iStep + this->iModels) % this->iModels;
		this->ShowModel();
	}
}

void ModelViewForm::OnOpen(Component *pSender)
{
	OpenFileDialog Dialog;
	Dialog.SetExtensions(".obj;*");
	Dialog.SetDirectory(this->sDirectory);
	if(Dialog.ShowDialog(this) == DIALOG_OK)
	{
		this->Open(Dialog.FileName());
	}
}

void ModelViewForm::OnPrevious(Component *pSender)
{
	this->Go(-1);
}

void ModelViewForm::OnNext(Component *pSender)
{
	this->Go(1);
}

void ModelViewForm::OnExit(Component *pSender)
{
	this->Close();
}

void ModelViewForm::OnAbout(Component *pSender)
{
	char sVerBlurb[255];
	char sVerTitle[255];

	snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
	snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

	MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
}

void ModelViewForm::OnTurn(Component *pSender)
{
	this->View.bTurning = !this->View.bTurning;
}

void ModelViewForm::OnPicture(Component *pSender)
{
	this->View.bPicture = !this->View.bPicture;
}

void ModelViewForm::OnZoomIn(Component *pSender)
{
	this->View.Zoom(ZOOM_STEP);
}

void ModelViewForm::OnZoomOut(Component *pSender)
{
	this->View.Zoom(1.0f / ZOOM_STEP);
}

void ModelViewForm::OnFront(Component *pSender)
{
	this->View.Restart();
}

void ModelViewForm::OnColor(Component *pSender)
{
	for(int iItem = 0; iItem < COLOR_COUNT; iItem++)
	{
		if(pSender == this->pColorItems[iItem])
		{
			this->iColor = iItem;
			this->View.SetColor(gColors[iItem]);
			this->View.bPicture = false; //Else the color would not be seen.
		}
	}
}

void ModelViewForm::OnViewOpening(Component *pSender)
{
	this->TurnItem->SetChecked(this->View.bTurning);
	this->PictureItem->SetChecked(this->View.bPicture && this->View.HasPicture());
	this->PictureItem->SetEnabled(this->View.HasPicture());
	for(int iItem = 0; iItem < COLOR_COUNT; iItem++)
	{
		this->pColorItems[iItem]->SetChecked(iItem == this->iColor);
	}
}

void ModelViewForm::OnSecond(Component *pSender)
{
	char sText[16];
	snprintf(sText, sizeof(sText), "%d fps", this->View.FramesPerSecond());
	this->Status.SetPanelText(this->FramesPanel, sText);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
