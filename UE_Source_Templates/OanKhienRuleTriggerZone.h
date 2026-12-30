#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RuleManagerComponent.h"
#include "OanKhienRuleTriggerZone.generated.h"

class UBoxComponent;

/**
 * Vùng Trigger tự động cho các Quy tắc Tâm linh (Luật 1, 2, 4, 5):
 * - Luật 1: Tiếng trườn mái tôn -> Ân hạn 2s, rồi kiểm tra đèn pin / di chuyển trong 5s
 * - Luật 2: Vạch phấn trắng -> Phạt nếu chưa thắp nhang bàn thờ (bMainAltarIncenseLit == false)
 * - Luật 4: Xác rắn lột -> Dẫm qua tăng +25% Oán Khí + Dấu mùi 45s
 * - Luật 5: Tiếng gọi sau lưng -> Kích hoạt StartWhisperBehindCheck(6s)
 */
UCLASS()
class OANKHIEN_API AOanKhienRuleTriggerZone : public AActor
{
	GENERATED_BODY()

public:
	AOanKhienRuleTriggerZone();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> TriggerBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rule")
	ESpiritualRule RuleType = ESpiritualRule::R1_RoofCrawl;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rule")
	bool bTriggerOnce = true;

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Rule")
	void OnRuleCueStarted();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	bool bHasFired = false;
	bool bMonitoringRoofCrawl = false;
	float RoofGraceRemaining = 0.0f;
	float RoofMonitorRemaining = 0.0f;
	TWeakObjectPtr<class AOanKhienCharacterBase> TargetPlayer;
};
