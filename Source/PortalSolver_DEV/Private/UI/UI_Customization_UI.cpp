// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_Customization_UI.h"

#include "Components/Button.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/EditableTextBox.h"
#include "Components/Image.h"
#include "Components/Slider.h"
#include "Kismet/KismetMathLibrary.h"
#include "Misc/DefaultValueHelper.h"
#include "Statics/UserInterfaceStatics.h"

void UUI_Customization_UI::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(S_F_R) S_F_R->OnValueChanged.AddDynamic(this, &UUI_Customization_UI::S_F_R_Changed);
	if(S_F_G) S_F_G->OnValueChanged.AddDynamic(this, &UUI_Customization_UI::S_F_G_Changed);
	if(S_F_B) S_F_B->OnValueChanged.AddDynamic(this, &UUI_Customization_UI::S_F_B_Changed);
	if(ETB_F_R) ETB_F_R->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_F_R_Commited);
	if(ETB_F_G) ETB_F_G->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_F_G_Commited);
	if(ETB_F_B) ETB_F_B->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_F_B_Commited);
	if(ETB_F_HEX) ETB_F_HEX->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_F_HEX_Commited);
	
	if(S_B_R) S_B_R->OnValueChanged.AddDynamic(this, &UUI_Customization_UI::S_B_R_Changed);
	if(S_B_G) S_B_G->OnValueChanged.AddDynamic(this, &UUI_Customization_UI::S_B_G_Changed);
	if(S_B_B) S_B_B->OnValueChanged.AddDynamic(this, &UUI_Customization_UI::S_B_B_Changed);
	if(ETB_B_R) ETB_B_R->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_B_R_Commited);
	if(ETB_B_G) ETB_B_G->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_B_G_Commited);
	if(ETB_B_B) ETB_B_B->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_B_B_Commited);
	if(ETB_B_HEX) ETB_B_HEX->OnTextCommitted.AddDynamic(this, &UUI_Customization_UI::ETB_B_HEX_Commited);
	
	if(B_Reset) B_Reset->OnClicked.AddDynamic(this, &UUI_Customization_UI::B_Reset_Clicked);
	
	I_F_ColorWheel_Cursor->SetVisibility(ESlateVisibility::HitTestInvisible);
	I_B_ColorWheel_Cursor->SetVisibility(ESlateVisibility::HitTestInvisible);
	
	Update();
}

FReply UUI_Customization_UI::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FKey EffectingButton = InMouseEvent.GetEffectingButton();
	if(EffectingButton != EKeys::LeftMouseButton && EffectingButton != EKeys::RightMouseButton) return FReply::Unhandled();
	
	{
		FVector2D Size = I_F_ColorWheel->GetCachedGeometry().GetLocalSize();
		float Distance = (I_F_ColorWheel->GetCachedGeometry().AbsoluteToLocal(FSlateApplication::Get().GetCursorPos()) - Size * 0.5f).Size();
		float Radius = FMath::Min(Size.X, Size.Y) * 0.5f - UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH;
		bIsForegroundColorWheelDragging = Distance <= Radius;
	}
	
	{
		FVector2D Size = I_B_ColorWheel->GetCachedGeometry().GetLocalSize();
		float Distance = (I_B_ColorWheel->GetCachedGeometry().AbsoluteToLocal(FSlateApplication::Get().GetCursorPos()) - Size * 0.5f).Size();
		float Radius = FMath::Min(Size.X, Size.Y) * 0.5f - UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH;
		bIsBackgroundColorWheelDragging = Distance <= Radius;
	}
	
	if(bIsForegroundColorWheelDragging)
	{
		FPortalSolverSettings::UI_Foreground_Color = GetColorFromColorWheel(I_F_ColorWheel).ToFColorSRGB();
		FPortalSolverSettings::UI_Foreground_Color.A = 1.f;
		Update();
		return FReply::Handled().CaptureMouse(TakeWidget()).SetUserFocus(TakeWidget());
	}
	
	if(bIsBackgroundColorWheelDragging)
	{
		FPortalSolverSettings::UI_Background_Color = GetColorFromColorWheel(I_B_ColorWheel).ToFColorSRGB();
		FPortalSolverSettings::UI_Background_Color.A = 1.f;
		Update();
		return FReply::Handled().CaptureMouse(TakeWidget()).SetUserFocus(TakeWidget());
	}
	
	return FReply::Unhandled();
}

FReply UUI_Customization_UI::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FKey EffectingButton = InMouseEvent.GetEffectingButton();
	if(EffectingButton != EKeys::LeftMouseButton && EffectingButton != EKeys::RightMouseButton) return FReply::Unhandled();
    
	bIsForegroundColorWheelDragging = false;
	bIsBackgroundColorWheelDragging = false;
	return FReply::Handled().ReleaseMouseCapture();
}

FReply UUI_Customization_UI::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if(bIsForegroundColorWheelDragging)
	{
		FPortalSolverSettings::UI_Foreground_Color = GetColorFromColorWheel(I_F_ColorWheel).ToFColorSRGB();
		FPortalSolverSettings::UI_Foreground_Color.A = 1.f;
		Update();
		return FReply::Handled();
	}
	
	if(bIsBackgroundColorWheelDragging)
	{
		FPortalSolverSettings::UI_Background_Color = GetColorFromColorWheel(I_B_ColorWheel).ToFColorSRGB();
		FPortalSolverSettings::UI_Background_Color.A = 1.f;
		Update();
		return FReply::Handled();
	}
	
    return FReply::Unhandled();
}

void UUI_Customization_UI::TB_Commited(const FText& Text, UEditableTextBox* AS_TextBox, float& Color)
{
	int32 InputValue;
	if(!FDefaultValueHelper::ParseInt(Text.ToString(), InputValue)) return;
	Color = FMath::Clamp(InputValue, 0, 255) / 255.0;
	
	Update();
}

void UUI_Customization_UI::ETB_HEX_Commited(const FText& Text, FLinearColor& Color)
{
	FString HEX = Text.ToString();
	if(HEX.StartsWith(TEXT("#"))) HEX.RemoveAt(0);

	if(HEX.Len() == 6 || HEX.Len() == 8)
	{
		uint8 R = FCString::Strtoi(*HEX.Mid(0, 2), nullptr, 16);
		uint8 G = FCString::Strtoi(*HEX.Mid(2, 2), nullptr, 16);
		uint8 B = FCString::Strtoi(*HEX.Mid(4, 2), nullptr, 16);
		Color = FColor(R, G, B).ReinterpretAsLinear();
		Color.A = 1.f;
	}
	
	Update();
}

FLinearColor UUI_Customization_UI::GetColorFromColorWheel(UImage* I_ColorWheel) const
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

void UUI_Customization_UI::Update()
{
	FUserInterfaceStatics::UpdateMenusColorTheme();
	
	// UpdateTextBlocks
	{
		ETB_F_R->SetText(FText::AsNumber(int(FPortalSolverSettings::UI_Foreground_Color.R * 255)));
		ETB_F_G->SetText(FText::AsNumber(int(FPortalSolverSettings::UI_Foreground_Color.G * 255)));
		ETB_F_B->SetText(FText::AsNumber(int(FPortalSolverSettings::UI_Foreground_Color.B * 255)));
		
		ETB_B_R->SetText(FText::AsNumber(int(FPortalSolverSettings::UI_Background_Color.R * 255)));
		ETB_B_G->SetText(FText::AsNumber(int(FPortalSolverSettings::UI_Background_Color.G * 255)));
		ETB_B_B->SetText(FText::AsNumber(int(FPortalSolverSettings::UI_Background_Color.B * 255)));
	}
	
	// UpdateColorWheel
	{
		{
			float Hue, Saturation, _, __;
			UKismetMathLibrary::RGBToHSV(FPortalSolverSettings::UI_Foreground_Color, Hue, Saturation, _, __);
			
			UCanvasPanelSlot* ImageSlot = Cast<UCanvasPanelSlot>(I_F_ColorWheel->Slot);
			UCanvasPanelSlot* CursorSlot = Cast<UCanvasPanelSlot>(I_F_ColorWheel_Cursor->Slot);
	
			const FVector2D ImageSize = ImageSlot->GetSize();
			const float MaxRadius = FMath::Min(ImageSize.X, ImageSize.Y) * 0.5f - UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH;
	
			FVector2D NewPosition = ImageSlot->GetPosition() + (ImageSize * 0.5f);
			NewPosition += FVector2D(1.0f, 0.0f).GetRotated(Hue) * MaxRadius * Saturation;
			NewPosition -= (CursorSlot->GetSize() * 0.5f);
			CursorSlot->SetPosition(NewPosition);
		}
		
		{
			float Hue, Saturation, _, __;
			UKismetMathLibrary::RGBToHSV(FPortalSolverSettings::UI_Background_Color, Hue, Saturation, _, __);
			
			UCanvasPanelSlot* ImageSlot = Cast<UCanvasPanelSlot>(I_B_ColorWheel->Slot);
			UCanvasPanelSlot* CursorSlot = Cast<UCanvasPanelSlot>(I_B_ColorWheel_Cursor->Slot);
			
			const FVector2D ImageSize = ImageSlot->GetSize();
			const float MaxRadius = FMath::Min(ImageSize.X, ImageSize.Y) * 0.5f - UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH;
			
			FVector2D NewPosition = ImageSlot->GetPosition() + (ImageSize * 0.5f);
			NewPosition += FVector2D(1.0f, 0.0f).GetRotated(Hue) * MaxRadius * Saturation;
			NewPosition -= (CursorSlot->GetSize() * 0.5f);
			CursorSlot->SetPosition(NewPosition);
		}
	}
	
	// UpdateSliders
	{
		S_F_R->SetValue(FPortalSolverSettings::UI_Foreground_Color.R);
		S_F_G->SetValue(FPortalSolverSettings::UI_Foreground_Color.G);
		S_F_B->SetValue(FPortalSolverSettings::UI_Foreground_Color.B);
		
		S_B_R->SetValue(FPortalSolverSettings::UI_Background_Color.R);
		S_B_G->SetValue(FPortalSolverSettings::UI_Background_Color.G);
		S_B_B->SetValue(FPortalSolverSettings::UI_Background_Color.B);
	}
	
	// UpdateHEX();
	{
		ETB_F_HEX->SetText(
			FText::FromString(FString::Printf(TEXT("#%02X%02X%02X"),
			FMath::Clamp(FMath::RoundToInt(FPortalSolverSettings::UI_Foreground_Color.R * 255.0f), 0, 255),
			FMath::Clamp(FMath::RoundToInt(FPortalSolverSettings::UI_Foreground_Color.G * 255.0f), 0, 255),
			FMath::Clamp(FMath::RoundToInt(FPortalSolverSettings::UI_Foreground_Color.B * 255.0f), 0, 255)
		)));
		
		ETB_B_HEX->SetText(
			FText::FromString(FString::Printf(TEXT("#%02X%02X%02X"),
			FMath::Clamp(FMath::RoundToInt(FPortalSolverSettings::UI_Background_Color.R * 255.0f), 0, 255),
			FMath::Clamp(FMath::RoundToInt(FPortalSolverSettings::UI_Background_Color.G * 255.0f), 0, 255),
			FMath::Clamp(FMath::RoundToInt(FPortalSolverSettings::UI_Background_Color.B * 255.0f), 0, 255)
		)));
	}
}
