// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/UI_SE_SpawnWidget.h"

#include "Components/Button.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"

void UUI_SE_SpawnWidget::NativeConstruct()
{
	Super::NativeConstruct();
	B_Event->OnPressed.AddDynamic(this, &UUI_SE_SpawnWidget::B_Event_Press);
}

void UUI_SE_SpawnWidget::B_Event_Press()
{
	FStandardEditorEngineCore::OnSpawnMenuElementSelected(Class);
}
