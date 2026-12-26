// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_SE_HUD_ContextMenu.generated.h"

class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_SE_HUD_ContextMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_New;
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_Open;
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_Save;
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_SaveAs;
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_Build;
	UPROPERTY(meta = (BindWidget))
	UUMG_PS_Small_Button* B_Quit;
	
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void New_Click() {}
	UFUNCTION()
	void Open_Click() {}
	UFUNCTION()
	void Save_Click() {}
	UFUNCTION()
	void SaveAs_Click() {}
	UFUNCTION()
	void Build_Click() {}
	UFUNCTION()
	void Quit_Click() {}
};
