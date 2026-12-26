// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_GameJoltLogin.h"

#include "Statics/GameJoltStatics.h"
#include "Statics/LocalizationStatics.h"
#include "UI/UI_MainMenu.h"
#include "UMG/UMG_PS_Small_Button.h"

void UUI_GameJoltLogin::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_GameJoltLogin::Back_Button_Click);
	if(B_Login) B_Login->OnClicked.AddDynamic(this, &UUI_GameJoltLogin::LoginToGameJolt);
	if(ETB_Login) ETB_Login->OnTextChanged.AddDynamic(this, &UUI_GameJoltLogin::OnTextChangedHandler);
	
	SetIsFocusable(true);
	
	ETB_Login->SetHintText(FLocalizationStatics::GetLocalizedText(ETB_Login->GetHintText()));
	ETB_Token->SetHintText(FLocalizationStatics::GetLocalizedText(ETB_Token->GetHintText()));
}

void UUI_GameJoltLogin::LoginToGameJolt()
{
	FString Username = Get_ETB_Login_Text();
	FString Token = ETB_Token->GetText().ToString();
	
	if(Username == "" || Token == "")
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, L"[UUI_GameJoltLogin] No Username or Token!");
		if(!IsPlayingAnimation()) PlayAnimation(Anim_Shake);
	}
	else
	{
		WeakThis = this;
		FGameJoltStatics::TryLogin(Username, Token,
			[](bool bSuccess)
			{
				if(WeakThis.IsValid()) bSuccess ? FUserInterfaceStatics::PopMenu() : (void)WeakThis->PlayAnimation(WeakThis->Anim_Shake);
			});
	}
}

void UUI_GameJoltLogin::OnTextChangedHandler(const FText& InText)
{
	if (bInputUpdated) return;

	FString Input = InText.ToString();

	while (Input.StartsWith("@")) Input.RemoveAt(0);
	if (!Input.IsEmpty()) Input = "@" + Input;

	bInputUpdated = true;
	ETB_Login->SetText(FText::FromString(Input));
	bInputUpdated = false;
}

FString UUI_GameJoltLogin::Get_ETB_Login_Text() const
{
	FString Text = ETB_Login->GetText().ToString();

	if (Text.StartsWith("@")) Text.RemoveAt(0);
	
	return Text;
}
