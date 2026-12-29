#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInteractInterface.h"
#include "RuleManagerComponent.h"
#include "OanKhienInspectableClue.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFlashbackEvent, int32, FlashbackNumber);

/**
 * Vật phẩm / Manh mối đặt trong màn chơi:
 * - Tự động thêm vào Inventory hoặc EvidenceBoard
 * - Tự động ghi Quy tắc vào Sổ tay nếu có
 * - Hỗ trợ kích hoạt Flashback 1 (C04) hoặc Flashback 2 (C10)
 */
UCLASS()
class OANKHIEN_API AOanKhienInspectableClue : public AActor, public IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	FName ClueID = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	FName ItemID = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	int32 ItemAmount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	bool bDiscoverRuleOnInteract = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	ESpiritualRule RuleToDiscover = ESpiritualRule::R1_RoofCrawl;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	int32 TriggerFlashbackIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	bool bDestroyAfterCollect = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Pickup")
	FText CustomPrompt = FText::FromString(TEXT("[E] Kiểm tra / Thu thập"));

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnFlashbackEvent OnFlashbackTriggered;

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual FText GetInteractPrompt_Implementation() const override;
};
