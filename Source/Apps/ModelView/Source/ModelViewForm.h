////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef _MODELVIEW_MODELVIEWFORM_H_
#define _MODELVIEW_MODELVIEWFORM_H_
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    ModelViewForm: the form of ModelViewForm.form.
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "Common/STDLib.H"
#include "Common/String.H"
#include "Common/sprintf.H"
#include "Common/Game3D/Game3D.h"
#include "ModelBox.h"
#include "Resources.h"
#include "ModelViewFormDesign.h"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define MAX_MODELS			128		//In one directory, that the arrows go through.

static const uint gColors[] = { RGB(120, 165, 215), RGB(205, 120, 85), RGB(225, 180, 70), RGB(235, 235, 230) };	//In the order of the menu.

#define COLOR_COUNT			((int)(sizeof(gColors) / sizeof(gColors[0])))

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ModelViewForm : public ModelViewFormDesign {
public:
	ModelViewForm(void);
	void Open(const char *sPath);

private:
	static bool IsModel(const SYSFILEINFO *pFile);
	void ReadDirectory(const char *sNewDirectory, const char *sName);
	void AddModel(const char *sName);
	void ShowModel(void);
	void Go(int iStep);
	void OnOpen(Component *pSender);
	void OnPrevious(Component *pSender);
	void OnNext(Component *pSender);
	void OnExit(Component *pSender);
	void OnAbout(Component *pSender);
	void OnTurn(Component *pSender);
	void OnPicture(Component *pSender);
	void OnZoomIn(Component *pSender);
	void OnZoomOut(Component *pSender);
	void OnFront(Component *pSender);
	void OnColor(Component *pSender);
	void OnViewOpening(Component *pSender);
	void OnSecond(Component *pSender);
	MenuItem *pColorItems[COLOR_COUNT];
	int iColor;
	char sDirectory[APPLICATION_MAX_PATH];		//Of the models, with a backslash at the end.
	char sModels[MAX_MODELS + 1][FILE_MAX_NAME];	//One more: AddModel() moves them up.
	int iModels;
	int iModel;									//The current one.
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
