// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

class ICubeElementInterface;

struct FCubeElementStatics
{

public:
	#define CUBE_ELEMENT_STATICS_DESTROY_MAX_VELOCITY 1000
	#define CUBE_ELEMENT_STATICS_DESTROY_SECONDS 3
	
	#define CUBE_ELEMENT_STATICS_HIT_SOFT_VELOCITY 200
	#define CUBE_ELEMENT_STATICS_HIT_HARD_VELOCITY 350
	
	static void Initialize();
	
	static void BindInterface(const TScriptInterface<ICubeElementInterface>& InCubeInterface);
	static void ActorHit(const TScriptInterface<ICubeElementInterface>& InCubeInterface);
	static void Destroy(const TScriptInterface<ICubeElementInterface>& InCubeInterface);
	
	static UPrimitiveComponent* GetRootComponent(const TScriptInterface<ICubeElementInterface>& InGrabbedInterface);
};
