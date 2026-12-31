#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Engine/DataTable.h"
#include "OanKhienLocalizationLibrary.generated.h"

USTRUCT(BlueprintType)
struct FDialogueSubtitleRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName LineID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString Speaker;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Chapter = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString TriggerContext;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Text_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Text_EN;
};

USTRUCT(BlueprintType)
struct FClueDataRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ClueID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText ClueTitle_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText ClueTitle_EN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString ClueType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Chapter = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 BoardColumn = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description_EN;
};

USTRUCT(BlueprintType)
struct FRuleDataRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName RuleID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText RuleName_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText RuleName_EN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Chapter = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText WarningCue_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText WarningCue_EN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText JournalText_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText JournalText_EN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float PenaltyCurse = 25.0f;
};

/**
 * Thư viện hàm tiện ích Blueprint: tự lấy văn bản Tiếng Việt hoặc Tiếng Anh từ DataTables theo Settings hiện tại.
 */
UCLASS()
class OANKHIEN_API UOanKhienLocalizationLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "OanKhien|Localization", meta = (WorldContext = "WorldContextObject"))
	static FText GetLocalizedDialogue(const UObject* WorldContextObject, UDataTable* DialogueTable, FName LineID);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Localization", meta = (WorldContext = "WorldContextObject"))
	static void GetLocalizedClue(const UObject* WorldContextObject, UDataTable* ClueTable, FName ClueID, FText& OutTitle, FText& OutDescription);
};
