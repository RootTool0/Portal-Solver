// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "PortalSolverEditorModule.h"

#define LOCTEXT_NAMESPACE "FPortalSolverEditorModule"

void FPortalSolverEditorModule::StartupModule()
{
	UE_LOG(LogTemp, Log, TEXT("PortalSolverEditor: Module Start"));
}

void FPortalSolverEditorModule::ShutdownModule()
{
	UE_LOG(LogTemp, Log, TEXT("PortalSolverEditor: Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FPortalSolverEditorModule, PortalSolverEditor)

/*
#include "PortalSolverEditorModule.h"
#include "IPlacementModeModule.h"
#include "Styling/SlateStyleRegistry.h"
#include "Misc/Paths.h"

TSharedPtr<FSlateStyleSet> FPortalSolverEditorModule::StyleInstance = nullptr;

void FPortalSolverEditorModule::StartupModule()
{
	InitializeStyle();

	IPlacementModeModule* PlacementModeModule = FModuleManager::GetModulePtr<IPlacementModeModule>("PlacementMode");
	if (PlacementModeModule)
	{
		int32 SortOrder = 0;
		FPlacementCategoryInfo Category = FPlacementCategoryInfo(
				FText::FromString("PortalSolverEditor"),
				FSlateIcon(FAppStyle::GetAppStyleSetName(), "PortalSolver.Icon"),
				FName("Portal Solver"),
				TEXT("PMPortalSolver"),
				10
			);
		
		PlacementModeModule->RegisterPlacementCategory(Category);
		
		/*
		UActorFactory* ActorFactory = NewObject<UActorFactory>();
		ActorFactory->NewActorClass = ALaserCubeElement::StaticClass();
		
		TScriptInterface<IAssetFactoryInterface> AssetFactoryInterface(ActorFactory);
		FAssetData EmptyAssetData;
		
		PlacementModeModule->RegisterPlaceableItem(
			Category.DisplayName,
			MakeShared<FPlaceableItem>(
				AssetFactoryInterface,
				EmptyAssetData,
				FName("PortalSolver.Icon"),     // Thumbnail
				FName("PortalSolver.Icon"),     // Icon
				TOptional<FLinearColor>(),      // Цвет (по умолчанию)
				SortOrder += 10,                // Сортировка
				FText::FromString("Test Actor") // Отображаемое имя
			)
		);#1#
	}
}

void FPortalSolverEditorModule::ShutdownModule()
{
	ShutdownStyle();
}

void FPortalSolverEditorModule::InitializeStyle()
{
	if (StyleInstance.IsValid())
	{
		return;
	}

	StyleInstance = MakeShareable(new FSlateStyleSet("PortalSolverStyle"));

	// Путь к ресурсам относительно папки проекта
	FString IconPath = FPaths::Combine(FPaths::ProjectDir(), TEXT("Source/PortalSolverEditor/Resources"));
	StyleInstance->SetContentRoot(IconPath);

	// Регистрация иконки с размером 40x40 (можно менять под свои нужды)
	StyleInstance->Set("PortalSolver.Icon", new FSlateImageBrush(
		StyleInstance->RootToContentDir(TEXT("PortalSolverIcon.png")),
		FVector2D(40.f, 40.f)
	));

	FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
}

void FPortalSolverEditorModule::ShutdownStyle()
{
	if (StyleInstance.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
		StyleInstance.Reset();
	}
}

IMPLEMENT_MODULE(FPortalSolverEditorModule, PortalSolverEditor)
*/
