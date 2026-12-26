// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "Editor/Standard/StandardEditorStructures.h"

struct FStandardEditorElement;
class AStandardEditorElementActor;
enum class EPortalSolverClass : uint8;
class UWidgetComponent;
enum class EStandardEditorAxis : uint8;
struct FUserInterfaceStatics;
struct FStandardEditorHeader;
struct FStandardEditorMap;

class AStandardEditorEngineCamera;
struct FStandardEditorStaticWorld;
struct FStandardEditorEngineIO;

enum class EStandardEditorSelectionMode
{
	None,
	SelectIncerementOrDecrement, ChangingSizeIncerementOrDecrement, DoIncerementOrDecrement,
	SpawnElement, MoveElement, ConnectElement,
	SelectChangeElement, ChangeElement,
	ContextMenuElement, ContextMenuStatic
};

enum class EMouseButton : uint8 { Left, Right, Middle };

struct FStandardEditorEngineCore
{
	
public:
	static void TravelToMainMenu();
	static void TravelToStandardEditor();
	static void TravelBack();
	
	static void Initialize();
	static void Deinitialize();
	
	static void InitializeToWorld();

#pragma region StandardEditorEngineWorld
	static inline TWeakObjectPtr<AActor> Actor;
	static inline TWeakObjectPtr<UWidgetComponent> WidgetComponent;
	
	static void OnCollisionErrorCallback(const FStandardEditorLocation& Location, EStandardEditorAxis Axis);
#pragma endregion
	
#pragma region StandardEditorEngineCamera
	static inline TWeakObjectPtr<AStandardEditorEngineCamera> StandardEditorEngineCamera;
	static inline bool bShift = false;
	
	static FVector2D GetMousePosition();
	static void OnMouseMove();
	static void OnMouseButton(EMouseButton MouseButton, bool bPressed);
	
	static void Increment();
	static void Decrement();
	static void Delete();
#pragma endregion
	
#pragma region StandardEditorEngineUI
	static inline FVector2D CachedPressedMousePosition;
	
	static void OnStaticContextMenuValueChanged(EPortalSolverMaterial InMaterial);
	static void OnElementContextMenuValueChanged();
	static void OnContextMenuConnect();
	static void OnSpawnMenuElementSelected(EPortalSolverClass InClass);
	static void OnElementSelectMagicNumberChanged(uint8 InMagicNumber);
#pragma endregion
	
#pragma region External
	static void Build();
	static void ResolveSave(bool bSave);
#pragma endregion
	
	static inline FString FileName;
	static inline FStandardEditorHeader Header;
	static inline FStandardEditorMap Map;
	static inline bool bMapChanged = false;

private:
	struct FStandardEditorSelected
	{
		EPortalSolverClass Class = EPortalSolverClass::Count;
		FStandardEditorLocation Location = FStandardEditorLocation(0);
		EStandardEditorAxis Axis = EStandardEditorAxis::PositiveX;
		
		FStandardEditorLocation Size = FStandardEditorLocation(0);
		// bool bSizeIsVolume = false;
		
		AStandardEditorElementActor* ElementActor = nullptr;
		FStandardEditorElement* Element = nullptr;
		FStandardEditorGUID GUID = -1;
	};
	
#pragma region Update
	static void OnWorldChanged() { SetMapChanged(true); UpdateConnections(); }
	static void UpdateConnections();
#pragma endregion
	
#pragma region Mouse
	static void OnLeftMouseButtonPress();
	static void OnLeftMouseButtonRelease();
	static void OnRightMouseButtonPress();
	static void OnRightMouseButtonRelease();
	static void OnMiddleMouseButtonPress();
	static void OnMiddleMouseButtonRelease();
#pragma endregion
	
#pragma region Other
	static void SetCursorVisible(bool bVisible);
	static void SetMapChanged(bool bNewMapChanged);
	static void UpdateWidgetComponentTransform();
	static bool IsMouseMoved();
#pragma endregion
	
	static inline EStandardEditorSelectionMode SelectionMode = EStandardEditorSelectionMode::None;
	static inline FStandardEditorSelected Selected = FStandardEditorSelected();
	static inline FVector IncrementOrDecrementStartLocation = FVector::ZeroVector;
	
	static inline bool bOnlyPlayGameMode = false;
};
