#pragma once

#include "Base/BaseElement.h"
#include "GameCore/PortalSolver.h"
#include "NagatoAndNode.generated.h"

UCLASS()
class PORTALSOLVER_DEV_API UNagatoAndNode : public UObject
{
    GENERATED_BODY()
    
public:
    static UNagatoAndNode* Create() { return NewObject<UNagatoAndNode>(GPortalSolver->GetWorld()); }
    
    void SetStateA(int8 InState) { StateA = InState; Execute(); }
    void SetStateB(int8 InState) { StateB = InState; Execute(); }
    
    FElementChanged OnElementChanged;

private:
    int8 StateA = 0;
    int8 StateB = 0;
    
    void Execute() { OnElementChanged.Broadcast((StateA != 0) && (StateB != 0) ? 1 : 0); }
};
