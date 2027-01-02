#include "OanKhienMainMenuWidgetBase.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "OanKhienGallerySaveGame.h"
#include "OanKhienSettingsSubsystem.h"

void UOanKhienMainMenuWidgetBase::RefreshContinueAvailability()
{
	if (Btn_Continue)
	{
		const bool bHasSave = UGameplayStatics::DoesSaveGameExist(TEXT("OanKhienSlot01"), 0);
		Btn_Continue->SetIsEnabled(bHasSave);
	}
}

void UOanKhienMainMenuWidgetBase::StartNewGame(bool bClearPreviousSave)
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UOanKhienSettingsSubsystem* Settings = GI->GetSubsystem<UOanKhienSettingsSubsystem>())
		{
			Settings->bPendingContinueFromSave = false;
		}
	}
	if (bClearPreviousSave && UGameplayStatics::DoesSaveGameExist(TEXT("OanKhienSlot01"), 0))
	{
		UGameplayStatics::DeleteGameInSlot(TEXT("OanKhienSlot01"), 0);
	}
	UGameplayStatics::OpenLevel(this, FirstGameplayLevelName);
}

void UOanKhienMainMenuWidgetBase::ContinueSavedGame()
{
	if (UGameplayStatics::DoesSaveGameExist(TEXT("OanKhienSlot01"), 0))
	{
		if (UGameInstance* GI = GetGameInstance())
		{
			if (UOanKhienSettingsSubsystem* Settings = GI->GetSubsystem<UOanKhienSettingsSubsystem>())
			{
				Settings->bPendingContinueFromSave = true;
			}
		}
		UGameplayStatics::OpenLevel(this, FirstGameplayLevelName);
	}
}

void UOanKhienMainMenuWidgetBase::RecordUnlockedEnding(EOanKhienEnding Ending)
{
	const FString Slot = TEXT("OanKhienGalleryMeta");
	UOanKhienGallerySaveGame* Meta = Cast<UOanKhienGallerySaveGame>(UGameplayStatics::LoadGameFromSlot(Slot, 0));
	if (!Meta)
	{
		Meta = Cast<UOanKhienGallerySaveGame>(UGameplayStatics::CreateSaveGameObject(UOanKhienGallerySaveGame::StaticClass()));
	}
	if (Meta)
	{
		Meta->UnlockedEndings.Add(Ending);
		UGameplayStatics::SaveGameToSlot(Meta, Slot, 0);
	}
}

bool UOanKhienMainMenuWidgetBase::IsEndingUnlocked(EOanKhienEnding Ending)
{
	if (const UOanKhienGallerySaveGame* Meta = Cast<UOanKhienGallerySaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("OanKhienGalleryMeta"), 0)))
	{
		return Meta->UnlockedEndings.Contains(Ending);
	}
	return false;
}
