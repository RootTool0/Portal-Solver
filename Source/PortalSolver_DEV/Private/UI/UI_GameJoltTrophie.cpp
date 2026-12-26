// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.


#include "UI/UI_GameJoltTrophie.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Statics/LocalizationStatics.h"

void UUI_GameJoltTrophie::SetupTrophieData(UTexture* Texture, FString Title, FString Description)
{
	if(Texture)
		if(UMaterialInstanceDynamic* DM_I_Avatar = I_Avatar->GetDynamicMaterial())
			DM_I_Avatar->SetTextureParameterValue("Texture", Texture);

	TB_Title      ->SetText(FLocalizationStatics::GetLocalizedText(Title));
	TB_Description->SetText(FLocalizationStatics::GetLocalizedText(Description));


	SetTrophieEnabled(false);
}

void UUI_GameJoltTrophie::SetTrophieEnabled(bool Enabled)
{
	if(UMaterialInstanceDynamic* DM_I_Avatar = I_Avatar->GetDynamicMaterial())
		DM_I_Avatar->SetScalarParameterValue("BlackWhiteFilter", Enabled ? 0 : 1);
	
	TB_Title->SetColorAndOpacity(Enabled ? FColor::White : ColorWhenDeactivated);
	TB_Description->SetColorAndOpacity(Enabled ? FColor::White : ColorWhenDeactivated);
}
