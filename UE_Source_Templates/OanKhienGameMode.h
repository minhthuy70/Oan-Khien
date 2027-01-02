#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RitualManagerComponent.h"
#include "OanKhienGameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameModeEndingTriggered, EOanKhienEnding, Ending);

/**
 * GameMode chính của Oán Khiên:
 * - Tự động dùng AOanKhienPlayerController & AOanKhienCharacterBase
 * - Tự động tải tiến trình từ OanKhienSlot01 khi người chơi bấm Continue từ Main Menu
 * - Điều phối ghi nhận & kích hoạt màn hình 3 Kết thúc vào Gallery Meta
 */
UCLASS()
class OANKHIEN_API AOanKhienGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOanKhienGameMode();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	FString ActiveSaveSlotName = TEXT("OanKhienSlot01");

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnGameModeEndingTriggered OnGameModeEndingTriggered;

	virtual void RestartPlayer(AController* NewPlayer) override;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Save")
	bool LoadGameProgress(AActor* PlayerActor);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Save")
	bool DoesSaveExist() const;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Flow")
	void RecordAndTriggerEnding(EOanKhienEnding Ending);
};
