#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienHidingCabinet.generated.h"

class UStaticMeshComponent;
class UCameraComponent;
class AOanKhienCharacterBase;

/**
 * Tủ gỗ ẩn nấp (Ngày 25): Chui vào tủ, chuyển Camera nhìn qua khe tủ 2cm, hỗ trợ Nín thở tối đa 12s.
 */
UCLASS()
class OANKHIEN_API AOanKhienHidingCabinet : public AActor, public IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	AOanKhienHidingCabinet();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> CabinetBody;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> PeekCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Hiding")
	float MaxHoldBreathSeconds = 12.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Hiding")
	bool bOccupied = false;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Hiding")
	void SetPlayerHoldingBreath(bool bHold);

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual FText GetInteractPrompt_Implementation() const override;

protected:
	virtual void Tick(float DeltaTime) override;

private:
	TWeakObjectPtr<AOanKhienCharacterBase> Occupant;
	float BreathRemaining = 12.0f;
	void ExitCabinet();
};
