#include "Editor/Standard/UI/UI_SE_SpawnWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Editor/Standard/StandardEditorData.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineData.h"

void UUI_SE_SpawnWidget::Bind(EStandardEditorClass InClass)
{
	Class = InClass; // 12
	
	const FStandardEditorData& StandardEditorData = FStandardEditorEngineData::GetElementData(Class);
	TB_DisplayName->SetText(FText::FromName(StandardEditorData.DisplayName));
	I_Texture->SetBrushFromTexture(StandardEditorData.Icon.LoadSynchronous());

	B_Event->OnClicked.AddDynamic(this, &UUI_SE_SpawnWidget::B_Event_Click);
	B_Event->OnPressed.AddDynamic(this, &UUI_SE_SpawnWidget::B_Event_Press);
}

void UUI_SE_SpawnWidget::B_Event_Click()
{
	// FStandardEditorEngineCore::OnSpawnMenuElementSelected(Class);
}

void UUI_SE_SpawnWidget::B_Event_Press()
{
	FStandardEditorEngineCore::OnSpawnMenuElementSelected(Class);
}
