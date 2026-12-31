#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienMirrorAnomalyActor.generated.h"

/**
 * Gương soi / Vũng nước dị thường (Luật 6):
 * - Nếu bAnomalyActive = true và người chơi nhìn thẳng vào trong >= 3.0s -> Phạt +30% Oán Khí & cạn Stamina!
 */
UCLASS()
class OANKHIEN_API AOanKhienMirrorAnomalyActor : public AActor
{
	GENERATED_BODY()

public:
	AOanKhienMirrorAnomalyActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rule6")
	bool bAnomalyActive = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rule6")
	float MaxDistance = 450.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rule6")
	float ViolationTimeSeconds = 3.0f;

protected:
	virtual void Tick(float DeltaTime) override;

private:
	float CooldownLeft = 0.0f;
};
