// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "GameCore/PortalSolverGameInstance.h"

#include "Editor/Pse/PseStatics.h"
#include "Editor/Standard/Engine/StandardEditorEngineCore.h"
#include "GameCore/PortalSolver.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Settings/AbsoluteSolverSettings.h"
#include "Settings/PortalSolverSettings.h"
#include "Statics/AbsoluteSolverStatics.h"
#include "Statics/CubeElementStatics.h"
#include "Statics/DiscordRichPresenceStatics.h"
#include "Statics/LaserElementStatics.h"
#include "Statics/LocalizationStatics.h"
#include "Statics/GameJoltStatics.h"
#include "Statics/LevelLoaderStatics.h"
#include "Statics/SolverGunStatics.h"

void UPortalSolverGameInstance::Init()
{
	Super::Init();
	
	UKismetSystemLibrary::ExecuteConsoleCommand(this, "r.SetNearClipPlane 0.1");
	UKismetSystemLibrary::ExecuteConsoleCommand(this, "r.Lumen.DiffuseIndirect.SSAO 1");
	UKismetSystemLibrary::ExecuteConsoleCommand(this, "r.Lumen.ScreenProbeGather.ShortRangeAO 0");
	
	// TODO PS: Fix this shit after tests
	int32 MipMapLODBiasInput = UGameUserSettings::GetGameUserSettings()->ScalabilityQuality.TextureQuality;
	float MipMapLODBias;
	switch(MipMapLODBiasInput)
	{
	case 0: MipMapLODBias = 4.f; break;
	case 1: MipMapLODBias = 2.f; break;
	default:
	case 2: MipMapLODBias = 1.f; break;
	case 3: MipMapLODBias = .5f; break;
	case 4: MipMapLODBias = 0.f; break;
	};
	UKismetSystemLibrary::ExecuteConsoleCommand(this, "r.MipMapLODBias " + FString::SanitizeFloat(MipMapLODBias));
	
	// Atoms & Quarks
	if(!GPortalSolver)
	{
		GPortalSolver = NewObject<UPortalSolver>(this);
		GPortalSolver->AddToRoot();
	}
	
	// Low-level
	FUserInterfaceStatics::Initialize();
	FDiscordRichPresenceStatics::Initialize();
	FLevelLoaderStatics::Initialize();
	
	// Settings
	FPortalSolverSettings::Load();
	FAbsoluteSolverSettings::Load();
	FLocalizationStatics::Initialize();
	
	// High-level
	FGameJoltStatics::Initialize();
	FAbsoluteSolverStatics::Initialize(this);
	FLaserElementStatics::Initialize();
	FCubeElementStatics::Initialize();
	FSolverGunStatics::Initialize();
	
	// TODO PSE: Temp
	FPseStatics::Initialize();
	FStandardEditorEngineCore::Initialize();

#if !WITH_EDITOR
	UPortalSolver::LevelType = ELevelType::MainMenu;
	FLevelLoaderStatics::LoadLevelImmediately(ELevelName::MainMenu);
#endif
}

void UPortalSolverGameInstance::Shutdown()
{
	// TODO PSE: Temp
	FStandardEditorEngineCore::Deinitialize();
	FPseStatics::Deinitialize();
	
	// High-level
	FLaserElementStatics::Deinitialize();
	
	// Settings
	FLocalizationStatics::Deinitialize();
	FAbsoluteSolverSettings::Save();
	FPortalSolverSettings::Save();
	
	// Low-level
	FDiscordRichPresenceStatics::Deinitialize();
	
	// Atoms & Quarks
	if(GPortalSolver)
	{
		GPortalSolver->RemoveFromRoot();
		GPortalSolver = nullptr;
	}
	
	Super::Shutdown();
}
