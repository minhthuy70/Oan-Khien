#include "OanKhienLocalizationLibrary.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "OanKhienSettingsSubsystem.h"

static bool IsVietnameseCulture(const UObject* WorldContextObject)
{
	if (UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContextObject))
	{
		if (UOanKhienSettingsSubsystem* Settings = GI->GetSubsystem<UOanKhienSettingsSubsystem>())
		{
			return Settings->CurrentCulture != TEXT("en");
		}
	}
	return true;
}

FText UOanKhienLocalizationLibrary::GetLocalizedDialogue(const UObject* WorldContextObject, UDataTable* DialogueTable, FName LineID)
{
	if (!DialogueTable)
	{
		return FText::GetEmpty();
	}
	if (const FDialogueSubtitleRow* Row = DialogueTable->FindRow<FDialogueSubtitleRow>(LineID, TEXT("GetLocalizedDialogue")))
	{
		return IsVietnameseCulture(WorldContextObject) ? Row->Text_VI : Row->Text_EN;
	}
	return FText::GetEmpty();
}

void UOanKhienLocalizationLibrary::GetLocalizedClue(const UObject* WorldContextObject, UDataTable* ClueTable, FName ClueID, FText& OutTitle, FText& OutDescription)
{
	OutTitle = FText::GetEmpty();
	OutDescription = FText::GetEmpty();
	if (!ClueTable)
	{
		return;
	}
	if (const FClueDataRow* Row = ClueTable->FindRow<FClueDataRow>(ClueID, TEXT("GetLocalizedClue")))
	{
		const bool bVI = IsVietnameseCulture(WorldContextObject);
		OutTitle = bVI ? Row->ClueTitle_VI : Row->ClueTitle_EN;
		OutDescription = bVI ? Row->Description_VI : Row->Description_EN;
	}
}
