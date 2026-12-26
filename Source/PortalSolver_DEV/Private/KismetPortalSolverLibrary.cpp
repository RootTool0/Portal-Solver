// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "KismetPortalSolverLibrary.h"

#include "Elements/LaserTxElement.h"
#include "Statics/GameJoltStatics.h"

void UKismetPortalSolverLibrary::SetGameJoltTrophie(int32 TrophieID, bool IsAdd)
{
	FGameJoltStatics::SetTrophie(TrophieID, IsAdd);
}

uint8 UKismetPortalSolverLibrary::AndState(const uint8 A, const uint8 B)
{
	return (A != 0) && (B != 0) ? 1 : 0;
}

uint8 UKismetPortalSolverLibrary::OrState(const uint8 A, const uint8 B)
{
	return (A != 0) || (B != 0) ? 1 : 0;
}

uint8 UKismetPortalSolverLibrary::NotState(const uint8 A)
{
	return (A != 0) ? 0 : 1;
}

void UKismetPortalSolverLibrary::SetLaserTxElementRandomColor(ALaserTxElement* LaserTxElement)
{
	// LaserTxElement->LaserColor = static_cast<ELaserColorEditor>(FMath::RandRange(0, static_cast<uint32>(ELaserColorEditor::Black) - 1));
	switch(LaserTxElement->LaserColor)
	{
	case ELaserColorEditor::Red   : LaserTxElement->LaserColor = ELaserColorEditor::Green ; break;
	case ELaserColorEditor::Green : LaserTxElement->LaserColor = ELaserColorEditor::Blue  ; break;
	case ELaserColorEditor::Blue  : LaserTxElement->LaserColor = ELaserColorEditor::Yellow; break;
	case ELaserColorEditor::Yellow: LaserTxElement->LaserColor = ELaserColorEditor::Purple; break;
	case ELaserColorEditor::Purple: LaserTxElement->LaserColor = ELaserColorEditor::Cyan  ; break;
	case ELaserColorEditor::Cyan  : LaserTxElement->LaserColor = ELaserColorEditor::White ; break;
	case ELaserColorEditor::White :
	case ELaserColorEditor::Black : LaserTxElement->LaserColor = ELaserColorEditor::Red   ; break;
	}
	
	LaserTxElement->SynchronizePropertiesAndRegisters(true);
	LaserTxElement->UpdateRegister(0b00000010);
}
