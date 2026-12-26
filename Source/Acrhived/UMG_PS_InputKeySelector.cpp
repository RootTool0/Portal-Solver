// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "UMG/UMG_PS_InputKeySelector.h"

#include "PortalSolverUtilities.h"
#include "Settings/PortalSolverSettings.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"

void UUMG_PS_InputKeySelector::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	
	if(!OnKeySelected.IsAlreadyBound(this, &UUMG_PS_InputKeySelector::PS_IKS_Selected))
		OnKeySelected.AddDynamic(this, &UUMG_PS_InputKeySelector::PS_IKS_Selected);
}

void UUMG_PS_InputKeySelector::InitKeySelector(UTextBlock* TextBlock, TArray<UUMG_PS_InputKeySelector*> KeySelectors)
{
	TB_Binded = TextBlock;
	AllKeySelectors = KeySelectors;
	// SavedSelectedKey = FPortalSolverSettings::KeyTypeToKey(static_cast<EKeyType>(KeyType));
	SetLocalizedSelectedKey(SavedSelectedKey);
}

void UUMG_PS_InputKeySelector::PS_IKS_Selected(FInputChord InputChord)
{
	if(AllKeySelectors.IsEmpty()) return;

	FKey InputChordKey = InputChord.Key;
	if(InputChordKey == EKeys::Invalid) return;
	
	for (UUMG_PS_InputKeySelector* KeySelector : AllKeySelectors)
		if (KeySelector && KeySelector != this && KeySelector->SavedSelectedKey == InputChordKey)
			KeySelector->SetLocalizedSelectedKey(EKeys::Invalid);
	
	SetLocalizedSelectedKey(InputChordKey);
}

void UUMG_PS_InputKeySelector::SetLocalizedSelectedKey(const FKey Key)
{
	SavedSelectedKey = Key;
	SetSelectedKey(EKeys::Invalid);
	SetNoKeySpecifiedText(FText::FromString(FPortalSolverUtilities::FormatKey(Key)));
}

void UUMG_PS_InputKeySelector::SetKeyVisible(bool Visible)
{
	SetVisibility(Visible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	if(TB_Binded) TB_Binded->SetVisibility(Visible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
};

void UUMG_PS_InputKeySelector::AppendKeyToConfig()
{
	// FPortalSolverSettings::KeyTypeToKey(static_cast<EKeyType>(KeyType)) = SavedSelectedKey;
}
