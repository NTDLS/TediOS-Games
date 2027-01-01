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
#include "Resources.h"
#include "ModelViewForm.h"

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
