#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienSnakeStatueActor.generated.h"

class UStaticMeshComponent;

/**
 * Tượng Thần Rắn tại Chính điện Chương 3 (hiện thực hóa Luật 7):
 * - Gắn SM_TuongThanRan_Base và SM_TuongThanRan_Head (từ Blender Script)
 * - Khi đèn pin rọi trúng đầu tượng -> Đầu xoay từ từ nhìn thẳng người chơi & mắt lóe đỏ
 * - Rọi liên tục >= 2.0s -> Phạt +35% Oán Khí & đóng sập cửa Chính điện 20s!
 */
UCLASS()
class OANKHIEN_API AOanKhienSnakeStatueActor : public AActor
{
	GENERATED_BODY()

public:
	AOanKhienSnakeStatueActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> HeadMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rule7")
	float LookBeamMaxDistance = 1400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rule7")
	float ViolationThresholdSeconds = 2.0f;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnStatueTriggered OnStatueTriggered;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStatueTriggered, float, Intensity01);

protected:
	virtual void Tick(float DeltaTime) override;

private:
	float ExposureSeconds = 0.0f;
	float CooldownSeconds = 0.0f;
};
