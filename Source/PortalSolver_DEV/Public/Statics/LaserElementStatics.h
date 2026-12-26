// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

enum class ELaserColorEditor : uint8;
enum class ELaserColor : uint32;

class ALaserTxElement;
class ALaserRxElement;  
class ALaserCubeElement;
class ALaserRelayElement;
class ALaserPanelElement;

struct FLaserElementStatics
{
	
public:
	static void Initialize();
	static void Deinitialize();
	static void Tick(UWorld* World, ELevelTick TickType, float DeltaTime);
	
	static void RegisterLaserElement(ALaserTxElement*    Element);
	static void RegisterLaserElement(ALaserRxElement*    Element);
	static void RegisterLaserElement(ALaserCubeElement*  Element);
	static void RegisterLaserElement(ALaserRelayElement* Element);
	static void RegisterLaserElement(ALaserPanelElement* Element);
	
	static FLinearColor ToLinearColor(const ELaserColor& InLaserColor);
	static ELaserColor ToLaserColor(const ELaserColorEditor& InLaserColorEditor);
	static ELaserColorEditor ToLaserColorEditor(const ELaserColor& InLaserColor);

private:
    static inline FDelegateHandle TickHandle;
	
	static inline TArray<TWeakObjectPtr<ALaserTxElement>>    LaserTxElements;
	static inline TArray<TWeakObjectPtr<ALaserRxElement>>    LaserRxElements;
	static inline TArray<TWeakObjectPtr<ALaserCubeElement>>  LaserCubeElements;
	static inline TArray<TWeakObjectPtr<ALaserRelayElement>> LaserRelayElements;
	static inline TArray<TWeakObjectPtr<ALaserPanelElement>> LaserPanelElements;
};
