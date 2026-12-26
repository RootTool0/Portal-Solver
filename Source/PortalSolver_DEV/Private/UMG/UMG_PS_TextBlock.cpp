// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UMG/UMG_PS_TextBlock.h"

#include "Statics/LocalizationStatics.h"

UUMG_PS_TextBlock::UUMG_PS_TextBlock()
{
	
}

void UUMG_PS_TextBlock::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	
	FLocalizationStatics::ReplaceTextInTextBlock(this);
}
