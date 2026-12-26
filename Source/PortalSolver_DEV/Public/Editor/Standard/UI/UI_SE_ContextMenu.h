// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_ContextMenu.generated.h"

struct FStandardEditorElement;
struct FStandardEditorStaticFace;
class UVerticalBox;
class UUMG_PS_Small_Button;
class UUI_SE_ContextWidget_Base;
enum class EUserWidget : uint8;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_ContextMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UVerticalBox* VB_Widgets;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UUMG_PS_Small_Button* B_Connect;
	
	UPROPERTY(EditAnywhere, Category = "Context Menu")
	FVector2D ContextWidgetSize = FVector2D(100, 100);
	
	UPROPERTY(EditAnywhere, Category = "Context Menu")
	FMargin ContextWidgetPadding;
	
	UFUNCTION()
	void B_Connect_Clicked();
	
	UUI_SE_ContextWidget_Base* CreateContextWidget(EUserWidget InUserWidget);
	void InitializeFromStaticFace(FStandardEditorStaticFace& InStandardEditorStaticFace);
	
	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
};
