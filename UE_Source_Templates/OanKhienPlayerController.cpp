#include "OanKhienPlayerController.h"
#include "Blueprint/UserWidget.h"

void AOanKhienPlayerController::SetUIOnlyMode(bool bOpenUI, UUserWidget* WidgetToFocus, bool bPauseWorld)
{
	bIsUIOpen = bOpenUI;
	SetShowMouseCursor(bOpenUI);
	SetPause(bOpenUI && bPauseWorld);

	if (bOpenUI)
	{
		FInputModeGameAndUI Mode;
		if (WidgetToFocus)
		{
			Mode.SetWidgetToFocus(WidgetToFocus->TakeWidget());
		}
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(Mode);
	}
	else
	{
		FInputModeGameOnly Mode;
		SetInputMode(Mode);
	}
}
