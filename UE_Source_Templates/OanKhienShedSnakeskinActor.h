#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienShedSnakeskinActor.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

/**
 * Xác rắn lột chắn lối đi Chương 2 (Luật 4 + Lễ Tẩy Uế):
 * - Đi thẳng qua vùng Trigger -> Phạt +25% Oán Khí + gắn Dấu mùi (bScentMarked = true 45s)
 * - Bấm E khi đứng gần & có Muối hột (ITM_Salt) -> Rắc muối tiêu hủy an toàn không bị phạt!
 */
UCLASS()
class OANKHIEN_API AOanKhienShedSnakeskinActor : public AActor, public IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	AOanKhienShedSnakeskinActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> SkinMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> StepTrigger;

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Rule4")
	void OnDissolvedBySalt();

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual FText GetInteractPrompt_Implementation() const override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnStepOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	bool bStepCooldown = false;
	FTimerHandle StepCooldownHandle;
	void ResetStepCooldown() { bStepCooldown = false; }
};
