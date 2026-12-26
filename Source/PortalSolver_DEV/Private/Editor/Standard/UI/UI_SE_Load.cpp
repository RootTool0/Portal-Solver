// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Editor/Standard/UI/UI_SE_Load.h"

#include "Components/EditableText.h"
#include "Components/EditableTextBox.h"
#include "Components/Image.h"
#include "Components/MultiLineEditableTextBox.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Editor/Standard/StandardEditorStructures.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "Editor/Standard/Engine/StandardEditorEngineIO.h"
#include "Editor/Standard/UI/UI_SE_LoadWidget.h"
#include "Editor/Standard/UI/UI_SE_Load_Card.h"
#include "Statics/UserInterfaceStatics.h"

void UUI_SE_Load::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(SB_List)
	{
		FStandardEditorEngineIO::GetFileNames(FileNames);
		
		for(int32 i = 0; i < FileNames.Num(); ++i)
		{
			FStandardEditorEngineCore::FileName = FileNames[i];
			if(!FStandardEditorEngineIO::Import(true, false)) continue;
			
			UUI_SE_LoadWidget* LoadWidget = CreateWidget<UUI_SE_LoadWidget>(this, FUserInterfaceStatics::GetWidgetClass(EUserWidget::SE_LoadWidget));
			LoadWidget->I_Thumbnail->SetBrushFromTexture(FStandardEditorEngineCore::Header.GetThumbnail());
			LoadWidget->TB_Name->SetText(FText::FromString(FStandardEditorEngineCore::Header.Name));
			LoadWidget->TB_Author->SetText(FText::FromString(FStandardEditorEngineCore::Header.Author));
			LoadWidget->Header = FStandardEditorEngineCore::Header;
			LoadWidget->Index = i;
			
			LoadWidget->SetDesiredSizeInViewport(LoadWidgetSize);
			LoadWidget->SetPadding(LoadWidgetPadding);
			
			if(UScrollBoxSlot* HeaderWidgetSlot = Cast<UScrollBoxSlot>(SB_List->AddChild(LoadWidget)))
			{
				HeaderWidgetSlot->SetPadding(FMargin(10.0f));
				HeaderWidgetSlot->SetHorizontalAlignment(HAlign_Fill);
			}
			FUserInterfaceStatics::UpdateWidgetTreeColorTheme(LoadWidget->WidgetTree);
			
			LoadWidget->AddToViewport();
		}
	}
}

void UUI_SE_Load::OnLoadWidgetCallback(const UUI_SE_LoadWidget* InLoadWidget, int32 InIndex)
{
	FStandardEditorEngineCore::FileName = FileNames[InIndex];
	
	if(!FUserInterfaceStatics::IsValidIndexFromBottom(3)) FUserInterfaceStatics::PushMenu(EUserMenu::SE_Load_Card, false);
	const UUI_SE_Load_Card* LoadCard = FUserInterfaceStatics::GetMenuFromBottom<UUI_SE_Load_Card>(3);
	const FStandardEditorHeader& Header = InLoadWidget->Header;
	
	LoadCard->ET_FileName->SetText(FText::FromString("\"" + FileNames[InIndex] + ".psm\""));
	LoadCard->MLETB_Name->SetText(FText::FromString(Header.Name));
	LoadCard->ETB_Author->SetText(FText::FromString(Header.Author));
	LoadCard->MLETB_Description->SetText(FText::FromString(Header.Description));
	LoadCard->I_Thumbnail->SetBrushFromTexture(Header.GetThumbnail());
}
