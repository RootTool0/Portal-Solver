// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/UI_SE_Load_Card.h"

#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineIO.h"
#include "Editor/Standard/UI/UI_SE_Load.h"
#include "Editor/Standard/UI/UI_SE_LoadWidget.h"
#include "GameCore/PortalSolver.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_SE_Load_Card::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(B_Load) B_Load->OnClicked.AddDynamic(this, &UUI_SE_Load_Card::Load_Click);
	if(B_Play) B_Play->OnClicked.AddDynamic(this, &UUI_SE_Load_Card::Play_Click);
}

void UUI_SE_Load_Card::Load_Click()
{
	if(!FStandardEditorEngineIO::Import(true, true)) return;
	FStandardEditorEngineCore::TravelToStandardEditor();
}

void UUI_SE_Load_Card::Play_Click()
{
	if(!FStandardEditorEngineIO::Import(true, true)) return;
	FStandardEditorEngineCore::Build();
}
