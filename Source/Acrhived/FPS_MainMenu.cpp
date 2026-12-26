// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "FPS_MainMenu.h"

#include "Subsystems/GameJoltSubsystem.h"
#include "Settings/PortalSolverSettings.h"
#include "PS_AudioComponent.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Camera/CameraComponent.h"
#include "Subsystems/UserInterfaceSubsystem.h"

AFPS_MainMenu::AFPS_MainMenu()
{
	PrimaryActorTick.bCanEverTick = false;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	SetRootComponent(CameraComponent);

	PS_AU_SnowTheme = CreateDefaultSubobject<UPS_AudioComponent>(TEXT("PS_AU_SnowTheme"));
}

void AFPS_MainMenu::BeginPlay()
{
	Super::BeginPlay();

	PS_AU_SnowTheme->SetAudioType(EnumPSAudioComponentType::PSAUT_SFX);
	PS_AU_SnowTheme->SetAudioCoeff(SoundSnowThemeVolume);
	SetActorEnableCollision(false);
	
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->SetShowMouseCursor(true);
		PC->SetIgnoreMoveInput(true);
		PC->SetIgnoreLookInput(true);
	}
	
	UserInterfaceSubsystem = UUserInterfaceSubsystem::Get(this);
	UserInterfaceSubsystem->InitUserInterface(true, GetWorld());

	if(GetWorld()->URL.HasOption(L"End"))
	{
		UGameJoltSubsystem::Get(this)->SetTrophie("274483", true);
		UserInterfaceSubsystem->ShowStartMenu(EUIType::UIT_End_Title);
	}
	else
	{
		int ChoicedLanguage = 0;
		if(UPortalSolverSettings* PortalSolverSettings = UPortalSolverSettings::Get()) ChoicedLanguage = PortalSolverSettings->Choiced_Language;
		UserInterfaceSubsystem->ShowStartMenu(ChoicedLanguage == 0 ? EUIType::UIT_Language_Disclaimer : EUIType::UIT_MainMenu);
	}
	
	if(PS_AU_SnowTheme && SoundSnowTheme) PS_AU_SnowTheme->PlaySound2D(SoundSnowTheme, false, true);
}

void AFPS_MainMenu::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAction("Action_ESC", IE_Pressed, this, &AFPS_MainMenu::OnESC);
	PlayerInputComponent->BindAction("Action_Customization_Hold", IE_Pressed, this, &AFPS_MainMenu::OnMousePressed);
	PlayerInputComponent->BindAction("Action_Customization_Hold", IE_Released, this, &AFPS_MainMenu::OnMouseReleased);
}

void AFPS_MainMenu::OnESC()
{
	UserInterfaceSubsystem->OnESCPressed.Broadcast();
}

void AFPS_MainMenu::OnMousePressed()
{
	UserInterfaceSubsystem->bMouseStartHold = true;
	UserInterfaceSubsystem->MouseStartHoldPosition = UWidgetLayoutLibrary::GetMousePositionOnViewport(this);
}

void AFPS_MainMenu::OnMouseReleased()
{
	UserInterfaceSubsystem->bMouseStartHold = false;
}

void AFPS_MainMenu::SetAvailableLevels(int Level)
{
	if(UPortalSolverSettings* PortalSolverSettings = UPortalSolverSettings::Get())
	{
		PortalSolverSettings->Choiced_Language = Level;
		PortalSolverSettings->Save();
	}
}
	