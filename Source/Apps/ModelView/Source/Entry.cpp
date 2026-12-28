////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _MODELVIEW_ENTRY_CPP_
#define _MODELVIEW_ENTRY_CPP_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    ModelView: displays 3D models from OBJ files. The arrows go to the other models of the directory.

        MODELVIEW         Starts with the models that are next to it.
        MODELVIEW <file>  Displays this one. The path can be relative.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/String.H"
#include "Common/sprintf.H"
#include "Common/Game3D/Game3D.h"
#include "ModelBox.h"
#include "TOSVersion.H"
#include "ModelViewFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define MAX_MODELS			128		//In one directory, that the arrows go through.
#define READ_AT_ONCE		16		//Files of a directory.
#define ZOOM_STEP			1.15f

static const uint gColors[] = { RGB(120, 165, 215), RGB(205, 120, 85), RGB(225, 180, 70), RGB(235, 235, 230) };	//In the order of the menu.
#define COLOR_COUNT			((int)(sizeof(gColors) / sizeof(gColors[0])))

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ModelViewForm : public ModelViewFormDesign {
public:
	ModelViewForm(void)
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
	void Open(const char *sPath)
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

private:
	static bool IsModel(const SYSFILEINFO *pFile)
	{
		const int iDot = LastIndexOf(pFile->sName, '.');
		return !(pFile->uAttributes & FILEATTRIB_DIRECTORY) && iDot >= 0 && strcmpi(pFile->sName + iDot, ".obj") == 0;
	}

	//The models of a directory by name, with sName as the current one even if it does not end in .obj. sNewDirectory ends in a
	//	backslash.
	void ReadDirectory(const char *sNewDirectory, const char *sName)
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
	void AddModel(const char *sName)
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

	void ShowModel(void)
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
	void Go(int iStep)
	{
		if(this->iModels)
		{
			this->iModel = (this->iModel + iStep + this->iModels) % this->iModels;
			this->ShowModel();
		}
	}

	void OnOpen(Component *pSender)
	{
		OpenFileDialog Dialog;
		Dialog.SetExtensions(".obj;*");
		Dialog.SetDirectory(this->sDirectory);
		if(Dialog.ShowDialog(this) == DIALOG_OK)
		{
			this->Open(Dialog.FileName());
		}
	}

	void OnPrevious(Component *pSender) { this->Go(-1); }
	void OnNext(Component *pSender) { this->Go(1); }
	void OnExit(Component *pSender) { this->Close(); }

	void OnAbout(Component *pSender)
	{
		char sVerBlurb[255];
		char sVerTitle[255];

		snprintf(sVerBlurb, sizeof(sVerBlurb), "%s v%s by %s\n\n%s", TOS_APP_NAME, TOS_APP_VERSION, TOS_APP_COMPANY, TOS_APP_DESCRIPTION);
		snprintf(sVerTitle, sizeof(sVerTitle), "About %s", TOS_APP_NAME);

		MessageBox::Show(this, sVerBlurb, sVerTitle, MB_OK, ICON_INFORMATION);
	}

	void OnTurn(Component *pSender) { this->View.bTurning = !this->View.bTurning; }
	void OnPicture(Component *pSender) { this->View.bPicture = !this->View.bPicture; }
	void OnZoomIn(Component *pSender) { this->View.Zoom(ZOOM_STEP); }
	void OnZoomOut(Component *pSender) { this->View.Zoom(1.0f / ZOOM_STEP); }
	void OnFront(Component *pSender) { this->View.Restart(); }

	void OnColor(Component *pSender)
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

	void OnViewOpening(Component *pSender)
	{
		this->TurnItem->SetChecked(this->View.bTurning);
		this->PictureItem->SetChecked(this->View.bPicture && this->View.HasPicture());
		this->PictureItem->SetEnabled(this->View.HasPicture());
		for(int iItem = 0; iItem < COLOR_COUNT; iItem++)
		{
			this->pColorItems[iItem]->SetChecked(iItem == this->iColor);
		}
	}

	void OnSecond(Component *pSender)
	{
		char sText[16];
		snprintf(sText, sizeof(sText), "%d fps", this->View.FramesPerSecond());
		this->Status.SetPanelText(this->FramesPanel, sText);
	}

	MenuItem *pColorItems[COLOR_COUNT];
	int iColor;

	char sDirectory[APPLICATION_MAX_PATH];		//Of the models, with a backslash at the end.
	char sModels[MAX_MODELS + 1][FILE_MAX_NAME];	//One more: AddModel() moves them up.
	int iModels;
	int iModel;									//The current one.
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern "C" int ApplicationMain(void)
{
	//The name of the file, which can be between quotes.
	char sFile[APPLICATION_MAX_PATH];
	(void)GetFileArgument(sFile); //Opening it fails if it is too long.

	if(!Application::Initialize())
	{
		return 1; //Not started from Desktop.
	}
	ModelViewForm *pMain = new ModelViewForm(); //Too large for the stack.
	pMain->Open(sFile);
	const int iResult = Application::Run(pMain);
	delete pMain;
	return iResult;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
