#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienSaltBarrierActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;

/**
 * Vạch Muối Hột rải xuống nền (Phím 5 — GDD_05):
 * - Đẩy lùi / làm thực thể Thần Rắn khựng lại 4.0 giây khi bước vào
 * - Tự biến mất sau 30 giây hoặc sau khi chặn thực thể 1 lần
 */
UCLASS()
class OANKHIEN_API AOanKhienSaltBarrierActor : public AActor
{
	GENERATED_BODY()

public:
	AOanKhienSaltBarrierActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> SaltPileMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> RepelTrigger;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Salt")
	float StunDurationSeconds = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Salt")
	float LifeTimeSeconds = 30.0f;

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Salt")
	void OnEntityRepelled();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnBarrierOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	bool bConsumed = false;
};
