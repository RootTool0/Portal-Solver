// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UMG/UMG_PS_Button.h"

#include "PortalSolverMacros.h"
#include "Settings/PortalSolverSettings.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GameCore/PortalSolver.h"
#include "Kismet/GameplayStatics.h"
#include "Statics/LocalizationStatics.h"

UUMG_PS_Button::UUMG_PS_Button()
{
	
}

void UUMG_PS_Button::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	
	if(!OnClicked.IsAlreadyBound(this, &UUMG_PS_Button::Clicked))
		OnClicked.AddDynamic(this, &UUMG_PS_Button::Clicked);
	
	if(!OnHovered.IsAlreadyBound(this, &UUMG_PS_Button::Hovered))
		OnHovered.AddDynamic(this, &UUMG_PS_Button::Hovered);
	
	if(!OnUnhovered.IsAlreadyBound(this, &UUMG_PS_Button::Unhovered))
		OnUnhovered.AddDynamic(this, &UUMG_PS_Button::Unhovered);
	
	TB_TextBlock = Cast<UTextBlock>(GetChildAt(0));
	SetBackgroundColor(FLinearColor(0, 0, 0, 0));
	
	FLocalizationStatics::ReplaceTextInTextBlock(TB_TextBlock);
}

void UUMG_PS_Button::InitButtonCursorImage(UImage* Image)
{
	I_Cursor = Image;
	I_Cursor->SetBrushFromTexture(GPortalSolver->ButtonCursorTexture);
}

void UUMG_PS_Button::Hovered()
{
	if(bHovered) return;
	bHovered = true;
	
	UGameplayStatics::PlaySound2D(GetWorld(), GPortalSolver->ButtonHoverSound, FPortalSolverSettings::Volume_Master * FPortalSolverSettings::Volume_UI);
	TB_TextBlock->SetColorAndOpacity(FSlateColor(UMG_STYLE_COLOR_BUTTON_HOVERED));
	
	if(I_Cursor == nullptr) return;
	TB_TextBlock->SetRenderTranslation(FVector2D(65, 0));
	I_Cursor->SetVisibility(ESlateVisibility::Visible);
	Cast<UCanvasPanelSlot>(I_Cursor->Slot)->SetPosition(Cast<UCanvasPanelSlot>(Slot)->GetPosition());
}

void UUMG_PS_Button::Unhovered()
{
	if(!bHovered) return;
	bHovered = false;

	TB_TextBlock->SetColorAndOpacity(FSlateColor(UMG_STYLE_COLOR_BUTTON_UNHOVERED));
	
	if(I_Cursor == nullptr) return;
	TB_TextBlock->SetRenderTranslation(FVector2D(0, 0));
	I_Cursor->SetVisibility(ESlateVisibility::Hidden);
}

void UUMG_PS_Button::Clicked()
{
	UGameplayStatics::PlaySound2D(GetWorld(), GPortalSolver->ButtonClickSound, FPortalSolverSettings::Volume_Master * FPortalSolverSettings::Volume_UI);
}
