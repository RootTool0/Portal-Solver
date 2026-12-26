// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Standard/StandardEditorStructures.h"
#include "Subsystems/GameInstanceSubsystem.h"

enum class EStandardEditorClass : uint8;
enum class EStandardEditorAxis : uint8;
struct FStandardEditorCoreLocation;
class FUserInterfaceStatics;
struct FStandardEditorCoreElement;
struct FStandardEditorCoreHeader;
struct FStandardEditorCoreMap;

struct FStandardEditorEngineGenerator;
struct FStandardEditorEngineData;
class AStandardEditorEngineCamera;
struct FStandardEditorStaticWorld;
struct FStandardEditorEngineIO;

enum class EStandardEditorSelectionMode
{
	None,
	
	Face,
	Element,
	
	ContextMenu,
	
	SpawnElement,
	ConnectTo
};

struct FStandardEditorEngineCore
{
	
public:
	// static FStandardEditorEngineCore* GetOrCreate(const UObject* WorldContextObject);
	// static void Destroy(const UObject* WorldContextObject);
	static void TravelToLevel();
	static void BackToMainMenu();
	
	static void Initialize();
	
#pragma region StandardEditorEngineWorld
	static inline TWeakObjectPtr<AActor> WorldActor;
	
	static void OnCollisionErrorCallback(const FStandardEditorCoreLocation& Location, EStandardEditorAxis Axis);
#pragma endregion
	
#pragma region StandardEditorEngineCamera
	static inline TWeakObjectPtr<AStandardEditorEngineCamera> StandardEditorEngineCamera;
	
	static void OnMouseMove(FVector2D MouseOffset);
	static void OnMouseButton(bool bLeft, bool bPressed);
	
	static void Increment();
	static void Decrement();
	static void Delete();
	
	static void Test();
#pragma endregion
	
#pragma region StandardEditorEngineUI
	static void OnContextMenuElementChanged();
	static void OnContextMenuConnectTo();
	
	static void OnSpawnMenuElementSelected(EStandardEditorClass Class);
#pragma endregion
	
#pragma region External
	static void Build(bool bCheckErrors);
	static void Save();
#pragma endregion
	
	static inline FString FileName;
	static inline FStandardEditorCoreHeader Header;
	static inline FStandardEditorCoreMap Map;
	static inline bool bMapChanged = false;

private:
	static void DestroyOnce() { Map.Cleanup(); }
	
	static void OnWorldChanged();
	static void TestOnWorldChanged();
	static void UpdateConnections();
	
#pragma region Mouse
	static void OnLeftMouseButton_Press();
	static void OnLeftMouseButton_Release();
	static void OnRightMouseButton_Press();
	static void OnRightMouseButton_Release();
#pragma endregion

	static void SetCursorVisible(bool bVisible);
	static void SetMapChanged(bool bNewMapChanged);

	static inline bool bMouseMoved = false;
	static inline EStandardEditorSelectionMode SelectionMode = EStandardEditorSelectionMode::None;
	static inline FStandardEditorCoreLocation SelectedLocation;
	static inline EStandardEditorAxis SelectedAxis;
	static inline EStandardEditorClass SelectedClass;
	static inline FStandardEditorCoreElement* SelectedElement;
	static inline FStandardEditorCoreGUID SelectedGUID;
};
