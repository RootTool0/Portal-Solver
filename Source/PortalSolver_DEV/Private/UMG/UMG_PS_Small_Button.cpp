// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UMG/UMG_PS_Small_Button.h"

#include "PortalSolverMacros.h"
#include "Settings/PortalSolverSettings.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GameCore/PortalSolver.h"
#include "Kismet/GameplayStatics.h"
#include "Statics/LocalizationStatics.h"

UUMG_PS_Small_Button::UUMG_PS_Small_Button()
{
	
}

void UUMG_PS_Small_Button::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	
	if(!OnHovered  .IsAlreadyBound(this, &UUMG_PS_Small_Button::Hovered  )) OnHovered  .AddDynamic(this, &UUMG_PS_Small_Button::Hovered  );
	if(!OnUnhovered.IsAlreadyBound(this, &UUMG_PS_Small_Button::Unhovered)) OnUnhovered.AddDynamic(this, &UUMG_PS_Small_Button::Unhovered);
	if(!OnClicked  .IsAlreadyBound(this, &UUMG_PS_Small_Button::Clicked  )) OnClicked  .AddDynamic(this, &UUMG_PS_Small_Button::Clicked  );
	
	UTextBlock* TextBlock = Cast<UTextBlock>(GetChildAt(0));
	
	bBackButton = TextBlock && TextBlock->GetText().ToString() == L"Menu_Back";
	
	FLocalizationStatics::ReplaceTextInTextBlock(TextBlock);
	if(!TB_Addiotionals.IsEmpty())
		for(UTextBlock* AddiotionalTextBlock : TB_Addiotionals)
			FLocalizationStatics::ReplaceTextInTextBlock(AddiotionalTextBlock);

	SynchronizeButtonProperties();
}

void UUMG_PS_Small_Button::SynchronizeButtonProperties()
{
	UTextBlock* TextBlock = Cast<UTextBlock>(GetChildAt(0));
	UImage*     Image     = Cast<UImage    >(GetChildAt(0));
	
	if(Image    ) CachedChildColor = Image->GetBrush().TintColor.GetSpecifiedColor();
	if(TextBlock) CachedChildColor = TextBlock->GetColorAndOpacity().GetSpecifiedColor();
	
	Update();
}

void UUMG_PS_Small_Button::Hovered()
{
	if(bHovered) return;
	bHovered = true;
	
	UGameplayStatics::PlaySound2D(GetWorld(), GPortalSolver->ButtonHoverSound, FPortalSolverSettings::Volume_Master * FPortalSolverSettings::Volume_UI);
	
	Update();
}

void UUMG_PS_Small_Button::Unhovered()
{
	if(!bHovered) return;
	bHovered = false;

	Update();
}

void UUMG_PS_Small_Button::Clicked()
{
	UGameplayStatics::PlaySound2D(GetWorld(), bBackButton ? GPortalSolver->ButtonBackClickSound : GPortalSolver->ButtonClickSound, FPortalSolverSettings::Volume_Master * FPortalSolverSettings::Volume_UI);
}

void UUMG_PS_Small_Button::Update()
{
	if(UImage*     Image     = Cast<UImage    >(GetChildAt(0))) Image    ->SetBrushTintColor (FSlateColor(CachedChildColor * (bHovered ? UMG_STYLE_COLOR_IMAGE_UNHOVERED : UMG_STYLE_COLOR_IMAGE_HOVERED)));
	if(UTextBlock* TextBlock = Cast<UTextBlock>(GetChildAt(0))) TextBlock->SetColorAndOpacity(FSlateColor(CachedChildColor * (bHovered ? UMG_STYLE_COLOR_TEXT_UNHOVERED  : UMG_STYLE_COLOR_TEXT_HOVERED )));
	if(!TB_Addiotionals.IsEmpty())
		for(UTextBlock* AddiotionalTextBlock : TB_Addiotionals)
			AddiotionalTextBlock->SetColorAndOpacity(FSlateColor(CachedChildColor * (bHovered ? UMG_STYLE_COLOR_TEXT_UNHOVERED : UMG_STYLE_COLOR_TEXT_HOVERED)));
}
