// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "CoreMinimal.h"
#include "Components/TextBlock.h"
#include "UMG_PS_TextBlock.generated.h"

// Я сожалею, что прошлый я, дал такое тупое имя этому классу... Но ничего не исправить - слишком много зависимости на один квадратный байт
UCLASS(Blueprintable, BlueprintType)
class PORTALSOLVER_DEV_API UUMG_PS_TextBlock : public UTextBlock
{
	GENERATED_BODY()
	
public:
	UUMG_PS_TextBlock();

	virtual void SynchronizeProperties() override;

};
