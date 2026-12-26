// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Settings/AbsoluteSolverSettings.h"
#include "UI_Customization_AS.generated.h"

class UUMG_PS_Small_Button;
class UEditableTextBox;
class UUMG_PS_Button;
class UCheckBox;
class USlider;
class UButton;
class UImage;

UCLASS()
class PORTALSOLVER_DEV_API UUI_Customization_AS : public UUI_Base
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	USlider* S_R;

	UPROPERTY(meta = (BindWidget))
	USlider* S_G;

	UPROPERTY(meta = (BindWidget))
	USlider* S_B;
	
	UPROPERTY(meta = (BindWidget))
	UCheckBox* CB_Black;
	
	UPROPERTY(meta = (BindWidget))
	UImage* I_ColorWheel;
	
	UPROPERTY(meta = (BindWidget))
	UImage* I_ColorWheel_Cursor;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_R;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_G;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_B;
	
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* ETB_HEX;
	
	UPROPERTY(meta = (BindWidget))
	UButton* B_Reset;
	
	#define UI_CUSTOMIZATION_COLOR_WHEEL_BORDER_WIDTH 3.3f
	
	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

private:
	bool bIsColorWheelDragging = false;
	
	UFUNCTION() void S_R_Changed(float Value) { FAbsoluteSolverSettings::AbsoluteSolver_Color.R = Value; Update(); }
	UFUNCTION() void S_G_Changed(float Value) { FAbsoluteSolverSettings::AbsoluteSolver_Color.G = Value; Update(); }
	UFUNCTION() void S_B_Changed(float Value) { FAbsoluteSolverSettings::AbsoluteSolver_Color.B = Value; Update(); }
	UFUNCTION() void CB_BlackColor_Changed(bool State) { FAbsoluteSolverSettings::AbsoluteSolver_IsBlack = State; Update(); }
	UFUNCTION() void ETB_R_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_R, FAbsoluteSolverSettings::AbsoluteSolver_Color.R); }
	UFUNCTION() void ETB_G_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_G, FAbsoluteSolverSettings::AbsoluteSolver_Color.G); }
	UFUNCTION() void ETB_B_Commited(const FText& Text, ETextCommit::Type CommitType) { TB_Commited(Text, ETB_B, FAbsoluteSolverSettings::AbsoluteSolver_Color.B); }
	UFUNCTION() void ETB_HEX_Commited(const FText& Text, ETextCommit::Type CommitType);
	
	UFUNCTION()
	void B_Reset_Clicked()
	{
		FAbsoluteSolverSettings::AbsoluteSolver_Color = FLinearColor(1.000000f, 0.508149f, 0.000000f);
		FAbsoluteSolverSettings::AbsoluteSolver_IsBlack = false;
		Update();
	}
	
	void TB_Commited(const FText& Text, UEditableTextBox* AS_TextBox, float& ColorChannel);
	FLinearColor GetColorFromColorWheel() const;
	void Update();
};
