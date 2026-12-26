// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "FPS_MainMenu.generated.h"

class UUserInterfaceSubsystem;
class UPS_AudioComponent;
class UCameraComponent;

UCLASS()
class PORTALSOLVER_DEV_API AFPS_MainMenu : public APawn
{
	GENERATED_BODY()

public:
	AFPS_MainMenu();
	
	UPROPERTY(EditAnywhere, Category = "FPS Main Menu|General")
	UCameraComponent* CameraComponent;

	UPROPERTY(EditAnywhere, Category = "FPS Main Menu|General")
	UPS_AudioComponent* PS_AU_SnowTheme;  
	
	UPROPERTY(EditAnywhere, Category = "FPS Main Menu|Settings")
	USoundWave* SoundSnowTheme;
	
	UPROPERTY(EditAnywhere, Category = "FPS Main Menu|Settings")
	float SoundSnowThemeVolume = .2f;
	
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UFUNCTION(Exec)
	void SetAvailableLevels(int Level);

	void OnESC();
	void OnMousePressed();
	void OnMouseReleased();
	
private:
	UPROPERTY()
	UUserInterfaceSubsystem* UserInterfaceSubsystem;
};

