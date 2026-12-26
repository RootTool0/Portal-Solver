// This is a fan-made game and is not affiliated with Valve Corporation, GLITCH, or their respective owners. Assets from the Portal series and Murder Drones are used for non-commercial purposes. All rights to original content belong to their respective owners.

#include "Base/UI_Base.h"

#include "Blueprint/WidgetTree.h"
#include "Statics/UserInterfaceStatics.h"

void UUI_Base::NativeConstruct()
{
	Super::NativeConstruct();
	FUserInterfaceStatics::UpdateWidgetTreeColorTheme(WidgetTree);
}
