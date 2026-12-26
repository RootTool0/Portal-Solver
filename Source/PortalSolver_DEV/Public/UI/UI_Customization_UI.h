// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Settings/PortalSolverSettings.h"
#include "UI_Customization_UI.generated.h"

class UUMG_PS_Small_Button;
class UEditableTextBox;
class UUMG_PS_Button;
class USlider;
class UButton;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Customization_UI : public UUI_Base
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	USlider* S_F_R;

	UPROPERTY(meta = (BindWidget))
	USlider* S_F_G;

	UPROPERTY(meta = (BindWidget))
	USlider* S_F_B;
	
	UPROPERTY(meta = (BindWidget))
	UImage* I_F_ColorWheel;
	
	UPROPERTY(meta = (BindWidget))
	UImage* I_F_ColorWheel_Cursor;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_F_R;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_F_G;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_F_B;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_F_HEX;
	
	UPROPERTY(meta = (BindWidget))
	USlider* S_B_R;

	UPROPERTY(meta = (BindWidget))
	USlider* S_B_G;

	UPROPERTY(meta = (BindWidget))
	USlider* S_B_B;
	
	UPROPERTY(meta = (BindWidget))
	UImage* I_B_ColorWheel;
	
	UPROPERTY(meta = (BindWidget))
	UImage* I_B_ColorWheel_Cursor;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_B_R;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_B_G;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_B_B;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_B_HEX;
	
	UPROPERTY(meta = (BindWidget))
	UButton* B_Reset;
	
	#define UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH 3.3f
	
	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

private:
	bool bIsForegroundColorWheelDragging = false;
	bool bIsBackgroundColorWheelDragging = false;
	
	UFUNCTION() void S_F_R_Changed(float Value) { FPortalSolverSettings::UI_Foreground_Color.R = Value; Update(); }
	UFUNCTION() void S_F_G_Changed(float Value) { FPortalSolverSettings::UI_Foreground_Color.G = Value; Update(); }
	UFUNCTION() void S_F_B_Changed(float Value) { FPortalSolverSettings::UI_Foreground_Color.B = Value; Update(); }
	UFUNCTION() void ETB_F_R_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_F_R, FPortalSolverSettings::UI_Foreground_Color.R); }
	UFUNCTION() void ETB_F_G_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_F_G, FPortalSolverSettings::UI_Foreground_Color.G); }
	UFUNCTION() void ETB_F_B_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_F_B, FPortalSolverSettings::UI_Foreground_Color.B); }
	UFUNCTION() void ETB_F_HEX_Commited(const FText& Text, ETextCommit::Type CommitType) { ETB_HEX_Commited(Text, FPortalSolverSettings::UI_Foreground_Color); }
	
	UFUNCTION() void S_B_R_Changed(float Value) { FPortalSolverSettings::UI_Background_Color.R = Value; Update(); }
	UFUNCTION() void S_B_G_Changed(float Value) { FPortalSolverSettings::UI_Background_Color.G = Value; Update(); }
	UFUNCTION() void S_B_B_Changed(float Value) { FPortalSolverSettings::UI_Background_Color.B = Value; Update(); }
	UFUNCTION() void ETB_B_R_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_B_R, FPortalSolverSettings::UI_Background_Color.R); }
	UFUNCTION() void ETB_B_G_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_B_G, FPortalSolverSettings::UI_Background_Color.G); }
	UFUNCTION() void ETB_B_B_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_B_B, FPortalSolverSettings::UI_Background_Color.B); }
	UFUNCTION() void ETB_B_HEX_Commited(const FText& Text, ETextCommit::Type CommitType) { ETB_HEX_Commited(Text, FPortalSolverSettings::UI_Background_Color); }
	
	UFUNCTION() void B_Reset_Clicked()
	{
		FPortalSolverSettings::UI_Foreground_Color = FLinearColor(1.000000f, 1.000000f, 0.099899f, 1.f);
		FPortalSolverSettings::UI_Background_Color = FLinearColor(0.017000f, 0.010132f, 0.002474f, 1.f);
		Update();
	}
	
	void TB_Commited(const FText& Text, UEditableTextBox* AS_TextBox, float& Color);
	void ETB_HEX_Commited(const FText& Text, FLinearColor& Color);
	FLinearColor GetColorFromColorWheel(UImage* I_ColorWheel) const;
	void Update();
};
