// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UI/UI_GameJoltProfile.h"

#include "Statics/GameJoltStatics.h"
#include "UI/UI_GameJoltTrophie.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "Settings/PortalSolverSettings.h"
#include "UMG/UMG_PS_Small_Button.h"

FString GenerateBinarySerialFromToken(const FString& Token)
{
	FString ResultString = "000123456";
	for(int i = 0; i < 6; i++) ResultString[i+3] = (static_cast<uint32>(Token[i]) & 0x02) ? '1' : '0';
	ResultString.InsertAt(static_cast<uint32>(Token[0]) % 3, 'X');
	return "S/N: TS-" + ResultString;
}

void UUI_GameJoltProfile::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_LogOut) B_LogOut->OnClicked.AddDynamic(this, &UUI_GameJoltProfile::LogOut_Button_Click);
	if(Back_Button) Back_Button->OnClicked.AddDynamic(this, &UUI_GameJoltProfile::Back_Button_Click);
	
	TSubclassOf<UUserWidget> TrophieWidgetClass = FUserInterfaceStatics::GetWidgetClass(EUserWidget::PS_GameJoltTrophie);
	if(!Trophies.IsEmpty() && WB_TrophiesContainer && TrophieWidgetClass)
	{
		for(FGameJoltTrophie& Trophie : Trophies)
		{
			if (UUI_GameJoltTrophie* SpawnedTrophieWidget = CreateWidget<UUI_GameJoltTrophie>(GetWorld(), TrophieWidgetClass))
			{
				SpawnedTrophieWidget->SetupTrophieData(Trophie.TrophieAvatar, Trophie.TrophieTitle, Trophie.TrophieDescription);
				
				//WB_TrophiesContainer->AddChildToWrapBox(SpawnedTrophieWidget);
				if (UWrapBoxSlot* SpawnedTrophieWidgetSlot = WB_TrophiesContainer->AddChildToWrapBox(SpawnedTrophieWidget))
				{
					SpawnedTrophieWidgetSlot->SetPadding(FMargin(10.0f));
        
					SpawnedTrophieWidgetSlot->SetHorizontalAlignment(HAlign_Center);
					SpawnedTrophieWidgetSlot->SetVerticalAlignment(VAlign_Center);
				}
				FUserInterfaceStatics::UpdateWidgetTreeColorTheme(SpawnedTrophieWidget->WidgetTree);
				SpawnedTrophieWidget->SetDesiredSizeInViewport(FVector2D(250.f, 325.f));
				
				SpawnedTrophieWidget->AddToViewport();
				Trophie.TrophieUI = SpawnedTrophieWidget;
			}
		}
	}
	
	UpdateGameJoltUserData();
	UpdateGameJoltTrophieData();
	
	SetIsFocusable(true);
}

void UUI_GameJoltProfile::UpdateGameJoltUserData()
{
	//FString Nickname; FString Token; FString Description; UTexture2D* AvatarTexture;
	//FGameJoltSubsystem::GetGameJoltUserData(Nickname, Token, Description, AvatarTexture);

	TB_Nickname->SetText(FText::FromString(FGameJoltStatics::Nickname));
	TB_SerialDesignation->SetText(FText::FromString(GenerateBinarySerialFromToken(FPortalSolverSettings::GameJolt_Token)));
	TB_Description->SetText(FText::FromString(FGameJoltStatics::Description));
	I_Avatar->GetDynamicMaterial()->SetTextureParameterValue("Texture", FGameJoltStatics::GetAvatarAsTexture());
}

void UUI_GameJoltProfile::UpdateGameJoltTrophieData()
{
	if(Trophies.IsEmpty()) return;
	
	for(FGameJoltTrophie& Trophie : Trophies)
		if(Trophie.TrophieUI) Trophie.TrophieUI->SetTrophieEnabled(FGameJoltStatics::TrophieIDs.Contains(Trophie.TrophieId));
}
