// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Base/UI_Base.h"
#include "Components/EditableTextBox.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI_GameJoltLogin.generated.h"

class UUMG_PS_Small_Button;

UCLASS()
class PORTALSOLVER_DEV_API UUI_GameJoltLogin : public UUI_Base
{
	GENERATED_BODY()
	
public:
	// BUTTONS //
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Login Menu|General")
	UUMG_PS_Small_Button* B_Login;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Login Menu|General")
	UUMG_PS_Small_Button* Back_Button;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Login Menu|General")
	UEditableTextBox* ETB_Login;

	UPROPERTY(EditAnywhere, meta = (BindWidget), Category = "GameJolt Login Menu|General")
	UEditableTextBox* ETB_Token;

	UPROPERTY(Transient, EditAnywhere, meta = (BindWidgetAnim), Category = "GameJolt Login Menu|General")
	UWidgetAnimation* Anim_Shake;
	
	UFUNCTION()
	void LoginToGameJolt();
	
	UFUNCTION()
	void OnTextChangedHandler(const FText& InText);

	UFUNCTION()
	void Back_Button_Click() { FUserInterfaceStatics::PopMenu(); };
	
	virtual void NativeConstruct() override;

private:
	static inline TWeakObjectPtr<UUI_GameJoltLogin> WeakThis;
	
	bool bInputUpdated = false;

	FString Get_ETB_Login_Text() const;
};
