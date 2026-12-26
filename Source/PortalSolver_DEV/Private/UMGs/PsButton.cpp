// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "UMGs/PsButton.h"

#include "GameCore/PortalSolver.h"
#include "Kismet/GameplayStatics.h"
#include "Settings/PortalSolverSettings.h"

UPsButton::UPsButton()
{
	
}

void UPsButton::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	
	if(!OnHovered  .IsAlreadyBound(this, &UPsButton::Hovered))   OnHovered  .AddDynamic(this, &UPsButton::Hovered);
	if(!OnUnhovered.IsAlreadyBound(this, &UPsButton::Unhovered)) OnUnhovered.AddDynamic(this, &UPsButton::Unhovered);
	if(!OnClicked  .IsAlreadyBound(this, &UPsButton::Clicked))   OnClicked  .AddDynamic(this, &UPsButton::Clicked);
}

void UPsButton::Hovered()
{
	if(bHovered) return;
	bHovered = true;
	UGameplayStatics::PlaySound2D(GetWorld(), GPortalSolver->ButtonHoverSound, FPortalSolverSettings::Volume_Master * FPortalSolverSettings::Volume_UI);
}

void UPsButton::Unhovered()
{
	if(!bHovered) return;
	bHovered = false;
}

void UPsButton::Clicked()
{
	UGameplayStatics::PlaySound2D(GetWorld(), GPortalSolver->ButtonClickSound, FPortalSolverSettings::Volume_Master * FPortalSolverSettings::Volume_UI);
}
