#include "Editor/Standard/UI/UI_SE_UnsavedWarning.h"

#include "UMG/UMG_PS_Small_Button.h"


void UUI_SE_UnsavedWarning::NativeConstruct()
{
	Super::NativeConstruct();

	if(B_Back) B_Back->OnClicked.AddDynamic(this, &UUI_SE_UnsavedWarning::Back_Button_Click);    
}
