#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OanKhienGameMode.generated.h"

/**
 * GameMode chính của Oán Khiên:
 * - Tự động tải tiến trình từ OanKhienSlot01 khi chọn Continue
 * - Điều phối kích hoạt Flashback 1, 2, 3 và màn hình Kết thúc
 */
UCLASS()
class OANKHIEN_API AOanKhienGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOanKhienGameMode();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	FString ActiveSaveSlotName = TEXT("OanKhienSlot01");

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Save")
	bool LoadGameProgress(AActor* PlayerActor);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Save")
	bool DoesSaveExist() const;
};
