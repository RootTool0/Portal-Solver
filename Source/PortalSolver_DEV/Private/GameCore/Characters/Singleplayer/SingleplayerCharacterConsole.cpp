// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "GameCore/Characters/Singleplayer/SingleplayerCharacter.h"

#include "Statics/FlashlightStatics.h"
#include "Statics/SolverGunStatics.h"
#include "Statics/UserInterfaceStatics.h"
#include "UI/UI_InGame.h"

void ASingleplayerCharacter::SetSolverGunEnabled(int Enabled) { FSolverGunStatics::SetEnabled(Enabled != 0); }
void ASingleplayerCharacter::SetFlashlightEnabled(int Enabled) { FFlashlightStatics::SetEnabled(Enabled != 0); }
void ASingleplayerCharacter::SetFlashlightState(int State) { FFlashlightStatics::SetState(State != 0); }
void ASingleplayerCharacter::SetCursorVisible(int Visible) { FUserInterfaceStatics::UI_InGame->SetCursorVisible(Visible != 0); }
