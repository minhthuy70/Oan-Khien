#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "OanKhienSaveGame.generated.h"

/**
 * Lưu toàn bộ tiến trình của Oán Khiên tại các điểm thắp nhang (Checkpoint).
 */
UCLASS()
class OANKHIEN_API UOanKhienSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	int32 CurrentChapter = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	FTransform PlayerTransform;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	float SavedCurse = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	float SavedBattery = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	TMap<FName, int32> InventoryItems;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	TSet<FName> CollectedClues;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	TSet<FName> UnlockedDeductions;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	TSet<FName> OpenedDoorsOrSolvedPuzzles;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	bool bMainAltarIncenseLit = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	int32 BaguaMirrorUsesLeft = 3;
};
