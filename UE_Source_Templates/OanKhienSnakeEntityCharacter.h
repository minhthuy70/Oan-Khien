#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OanKhienSnakeEntityCharacter.generated.h"

class USphereComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerCaught);

/**
 * Thực thể Thần Rắn / Quốc Thành (Ngày 116-126):
 * - Gắn AIControllerClass = ASnakeEntityAIController
 * - Tự điều chỉnh tốc độ chạy theo PatrolSpeed (160) vs ChaseSpeed (475)
 * - Bắt người chơi khi chạm CatchSphere (nếu không ở trạng thái Stunned)
 */
UCLASS()
class OANKHIEN_API AOanKhienSnakeEntityCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AOanKhienSnakeEntityCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> CatchSphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|AI")
	float PatrolSpeed = 165.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|AI")
	float ChaseSpeed = 475.0f;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnPlayerCaught OnPlayerCaught;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnCatchOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
