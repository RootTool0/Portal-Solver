#include "Editor/Standard/UI/UI_SE_LoadWidget.h"

#include "Components/Button.h"
#include "Editor/Standard/UI/UI_SE_Load.h"
#include "Statics/UserInterfaceStatics.h"

void UUI_SE_LoadWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if(B_Event) B_Event->OnClicked.AddDynamic(this, &UUI_SE_LoadWidget::B_Event_Click);
}

void UUI_SE_LoadWidget::B_Event_Click()
{
	FUserInterfaceStatics::GetMenuFromBottom<UUI_SE_Load>(2)->OnLoadWidgetCallback(this, Index);
}
