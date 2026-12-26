// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FPortalSolverEditorModule : public IModuleInterface
{
	
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};

/*
class FPortalSolverEditorModule : public IModuleInterface
{
	
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	static const ISlateStyle& GetStyle() { return *StyleInstance; }

private:
	static TSharedPtr<FSlateStyleSet> StyleInstance;

	void InitializeStyle();
	void ShutdownStyle();
};
*/
