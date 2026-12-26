// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#pragma once

#include "UMGs/PsMultiLineEditableTextBox.h"

#include "Statics/LocalizationStatics.h"

UPsMultiLineEditableTextBox::UPsMultiLineEditableTextBox()
{
	
}

void UPsMultiLineEditableTextBox::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	
	if(const FString LocalizedHintText = FLocalizationStatics::GetLocalizedString(GetHintText().ToString()); LocalizedHintText != "") 
		SetHintText(FText::FromString(LocalizedHintText));
}
