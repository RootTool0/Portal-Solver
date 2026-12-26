// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Customization_AS.h"

#include "Components/Button.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/CheckBox.h"
#include "Components/EditableTextBox.h"
#include "Components/Image.h"
#include "Components/Slider.h"
#include "Kismet/KismetMathLibrary.h"
#include "Misc/DefaultValueHelper.h"
#include "Settings/AbsoluteSolverSettings.h"
#include "Statics/AbsoluteSolverStatics.h"
#include "Statics/UserInterfaceStatics.h"

void UUI_Customization_AS::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(S_R) S_R->OnValueChanged.AddDynamic(this, &UUI_Customization_AS::S_R_Changed);
	if(S_G) S_G->OnValueChanged.AddDynamic(this, &UUI_Customization_AS::S_G_Changed);
	if(S_B) S_B->OnValueChanged.AddDynamic(this, &UUI_Customization_AS::S_B_Changed);
	if(CB_Black) CB_Black->OnCheckStateChanged.AddDynamic(this, &UUI_Customization_AS::CB_BlackColor_Changed);
	
	if(ETB_R) ETB_R->OnTextCommitted.AddDynamic(this, &UUI_Customization_AS::ETB_R_Commited);
	if(ETB_G) ETB_G->OnTextCommitted.AddDynamic(this, &UUI_Customization_AS::ETB_G_Commited);
	if(ETB_B) ETB_B->OnTextCommitted.AddDynamic(this, &UUI_Customization_AS::ETB_B_Commited);
	if(ETB_HEX) ETB_HEX->OnTextCommitted.AddDynamic(this, &UUI_Customization_AS::ETB_HEX_Commited);
	
	if(B_Reset) B_Reset->OnClicked.AddDynamic(this, &UUI_Customization_AS::B_Reset_Clicked);
	
	CB_Black->SetCheckedState(FAbsoluteSolverSettings::AbsoluteSolver_IsBlack ? ECheckBoxState::Checked : ECheckBoxState::Unchecked);
	I_ColorWheel_Cursor->SetVisibility(ESlateVisibility::HitTestInvisible);
	
	Update();
}

FReply UUI_Customization_AS::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FKey EffectingButton = InMouseEvent.GetEffectingButton();
	if(EffectingButton != EKeys::LeftMouseButton && EffectingButton != EKeys::RightMouseButton) return FReply::Unhandled();
    
	FVector2D Size = I_ColorWheel->GetCachedGeometry().GetLocalSize();
	float Distance = (I_ColorWheel->GetCachedGeometry().AbsoluteToLocal(FSlateApplication::Get().GetCursorPos()) - Size * 0.5f).Size();
	float Radius = FMath::Min(Size.X, Size.Y) * 0.5f - UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH;
	if(Distance > Radius) return FReply::Unhandled();
	
	bIsColorWheelDragging = true;
	FAbsoluteSolverSettings::AbsoluteSolver_Color = GetColorFromColorWheel().ToFColorSRGB();
	Update();
	return FReply::Handled().CaptureMouse(TakeWidget());
}

FReply UUI_Customization_AS::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FKey EffectingButton = InMouseEvent.GetEffectingButton();
	if(EffectingButton != EKeys::LeftMouseButton && EffectingButton != EKeys::RightMouseButton) return FReply::Unhandled();
    
	bIsColorWheelDragging = false;
	return FReply::Handled().ReleaseMouseCapture();
}

FReply UUI_Customization_AS::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if(!bIsColorWheelDragging) return FReply::Unhandled();
	
	FAbsoluteSolverSettings::AbsoluteSolver_Color = GetColorFromColorWheel().ToFColorSRGB();
	Update();
    return FReply::Handled();
}

void UUI_Customization_AS::TB_Commited(const FText& Text, UEditableTextBox* AS_TextBox, float& ColorChannel)
{
	int32 InputValue;
	if(!FDefaultValueHelper::ParseInt(Text.ToString(), InputValue)) return;
	ColorChannel = FMath::Clamp(InputValue, 0, 255) / 255.0;
	
	Update();
}

void UUI_Customization_AS::ETB_HEX_Commited(const FText& Text, ETextCommit::Type CommitType)
{
	FString InputText = Text.ToString();
	
	FString CleanHex = InputText;
	if (CleanHex.StartsWith(TEXT("#"))) CleanHex.RemoveAt(0);

	if (CleanHex.Len() == 6 || CleanHex.Len() == 8)
	{
		uint8 R = FCString::Strtoi(*CleanHex.Mid(0, 2), nullptr, 16);
		uint8 G = FCString::Strtoi(*CleanHex.Mid(2, 2), nullptr, 16);
		uint8 B = FCString::Strtoi(*CleanHex.Mid(4, 2), nullptr, 16);
		FColor Color = FColor(R, G, B);
		FAbsoluteSolverSettings::AbsoluteSolver_Color = Color.ReinterpretAsLinear();
	}
	
	Update();
}

FLinearColor UUI_Customization_AS::GetColorFromColorWheel() const
{
	FVector2D LocalPos = I_ColorWheel->GetCachedGeometry().AbsoluteToLocal(FSlateApplication::Get().GetCursorPos());
	FVector2D Size = I_ColorWheel->GetCachedGeometry().GetLocalSize();
	
	FVector2D Dir = LocalPos - Size * 0.5f;
	float Distance = Dir.Size();
	float Radius = FMath::Min(Size.X, Size.Y) * 0.5f - UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH;
	Distance = FMath::Min(Distance, Radius);
	// if(Distance > Radius) return false;
	
	float Saturation = FMath::Clamp(Distance / Radius, 0.0f, 1.0f);
	float Hue = FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X));
	if (Hue < 0) Hue += 360.0f;
	
	return FLinearColor(Hue, Saturation, 1.0f).HSVToLinearRGB();
}

void UUI_Customization_AS::Update()
{
	FUserInterfaceStatics::UpdateMenusColorTheme();
	FAbsoluteSolverStatics::Update();
	
	// UpdateTextBlocks
	{
		ETB_R->SetText(FText::AsNumber(int(FAbsoluteSolverSettings::AbsoluteSolver_Color.R * 255)));
		ETB_G->SetText(FText::AsNumber(int(FAbsoluteSolverSettings::AbsoluteSolver_Color.G * 255)));
		ETB_B->SetText(FText::AsNumber(int(FAbsoluteSolverSettings::AbsoluteSolver_Color.B * 255)));
	}
	
	// UpdateColorWheel
	{
		float Hue, Saturation, _, __;
		UKismetMathLibrary::RGBToHSV(FAbsoluteSolverSettings::AbsoluteSolver_Color, Hue, Saturation, _, __);
		
		UCanvasPanelSlot* ImageSlot = Cast<UCanvasPanelSlot>(I_ColorWheel->Slot);
		UCanvasPanelSlot* CursorSlot = Cast<UCanvasPanelSlot>(I_ColorWheel_Cursor->Slot);
	
		const FVector2D ImageSize = ImageSlot->GetSize();
		const float MaxRadius = FMath::Min(ImageSize.X, ImageSize.Y) * 0.5f - UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH;
	
		FVector2D NewPosition = ImageSlot->GetPosition() + (ImageSize * 0.5f);
		NewPosition += FVector2D(1.0f, 0.0f).GetRotated(Hue) * MaxRadius * Saturation;
		NewPosition -= (CursorSlot->GetSize() * 0.5f);
		CursorSlot->SetPosition(NewPosition);
	}
	
	// UpdateSliders
	{
		S_R->SetValue(FAbsoluteSolverSettings::AbsoluteSolver_Color.R);
		S_G->SetValue(FAbsoluteSolverSettings::AbsoluteSolver_Color.G);
		S_B->SetValue(FAbsoluteSolverSettings::AbsoluteSolver_Color.B);
	}
	
	// UpdateHEX();
	{
		ETB_HEX->SetText(
			FText::FromString(FString::Printf(TEXT("#%02X%02X%02X"),
			FMath::Clamp(FMath::RoundToInt(FAbsoluteSolverSettings::AbsoluteSolver_Color.R * 255.0f), 0, 255),
			FMath::Clamp(FMath::RoundToInt(FAbsoluteSolverSettings::AbsoluteSolver_Color.G * 255.0f), 0, 255),
			FMath::Clamp(FMath::RoundToInt(FAbsoluteSolverSettings::AbsoluteSolver_Color.B * 255.0f), 0, 255)
		)));
	}
}
